/*
 * Deep Delve overlay app: a turn-based dungeon crawler with RPG elements.
 *
 * Each floor is generated from the game seed and the depth, so the save
 * (16 bytes, the app config) holds the character and the seed, never the
 * map: it is a checkpoint taken on the stairs. Continuing, or dying, goes
 * back to the start of the floor with the character as it arrived there.
 *
 * Screen: the status bar shows HP, level, depth, potions and gold; pages
 * 0-5 a 16 x 6 tile view of the 32 x 18 floor (8 x 8 sprites, a dead-zone
 * camera); page 6 the last message.
 *
 * Keys: 2/4/6/8 move or attack, 5 wait, 0 drink a potion, 1 sound on/off,
 * MENU take the stairs, EXIT quit (the checkpoint is kept).
 *
 * Music and effects: lib/music.h (the BK4829 tone generator, without
 * blocking; off until switched on). The map and the asset data block live on
 * app_main's stack, off the 4 KiB overlay.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../app_api.h"
#include "delve_assets.h"
#include "../lib/music.h"

#define MW        32
#define MH        18
#define VIEW_W    16
#define VIEW_H    6
#define MAX_MON   12
#define SEEN      0x80u
#define REVEAL    3          /* map revealed around the player (square)  */
#define SIGHT     5          /* monsters seen and awake within this      */
#define DZ_X0     4          /* dead zone: view columns 4-11, rows 2-3  */
#define DZ_X1     11
#define DZ_Y0     2
#define DZ_Y1     3
#define MSG_LINE  6
#define MSG_CHARS 18
#define SAVE_MAGIC 0xD1u
#define LV_MAX    30

enum { T_WALL, T_FLOOR, T_STAIRS, T_POTION, T_GOLD, T_WEAPON, T_ARMOR };
enum { SPR_PLAYER = 7, SPR_MON = 8 };
enum { MSG_NONE, MSG_DRINK, MSG_NOPOT, MSG_WEAPON, MSG_ARMOR, MSG_GOLD,
       MSG_POTION, MSG_STAIRS, MSG_LEVEL, MSG_NOSTAIRS, MSG_SNDON, MSG_SNDOFF };
enum { FX_HIT, FX_HURT, FX_KILL, FX_PICK, FX_DRINK, FX_LEVEL, FX_STAIRS };
enum { M_HP, M_ATK, M_DEF, M_XP, M_DEPTH, M_STRIDE = 6 };
enum { S_TITLE, S_PLAY, S_DEAD };

/* The checkpoint, exactly the 16-byte app config. */
typedef struct {
    uint8_t  magic, depth;
    uint16_t seed;
    uint8_t  lv, hp;
    uint16_t xp, gold;
    uint8_t  wpn, arm, pot, best;
    uint8_t  snd;                  /* 1: sound on (kept even without a game) */
    uint8_t  spare;
} save_t;
_Static_assert(sizeof(save_t) == 16, "the save must fit the 16-byte app config");

typedef struct { uint8_t x, y, type, hp; } mon_t;

static struct {
    const app_api_t *api;
    uint8_t *map;                  /* MW * MH, on the stack            */
    const uint8_t *spr, *mt;       /* the asset data block (stack):    */
    const uint16_t *fx;            /* sprites, monsters, effects       */
    save_t cur, chk;               /* playing / last checkpoint        */
    mon_t mon[MAX_MON];
    uint32_t rng, turn;
    uint8_t px, py, nmon, state, key, cx, cy;
    bool camReset, snd;
    char s[32];
} g;
#define A (g.api)

void *memset(void *p, int c, size_t n) { uint8_t *b = p; while (n--) *b++ = (uint8_t)c; return p; }
void *memcpy(void *d, const void *s, size_t n) { uint8_t *o = d; const uint8_t *i = s; while (n--) *o++ = *i++; return d; }

/* ---- small helpers ---- */

static uint32_t rnd32(void)
{
    uint32_t x = g.rng;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    return g.rng = x;
}

/* 0 .. n-1, no division */
static unsigned rnd(unsigned n) { return ((rnd32() >> 16) * n) >> 16; }

static char *put(char *o, const char *s) { while (*s) *o++ = *s++; return o; }
static char *num(char *o, unsigned v) { return A->append_u32(o, v); }

static char *text(char *o, unsigned off)
{
    A->asset_read((uint16_t)off, o, TEXT_MAX);
    while (*o) o++;
    return o;
}

static uint8_t *at(unsigned x, unsigned y) { return &g.map[y * MW + x]; }
static unsigned tile(unsigned x, unsigned y) { return *at(x, y) & 7u; }

static unsigned dist(int a, int b) { return a > b ? a - b : b - a; }

static unsigned maxHp(void) { return 8u + 4u * g.cur.lv; }
static unsigned def(void)   { return g.cur.arm + (g.cur.lv >> 1); }

static mon_t *monAt(unsigned x, unsigned y)
{
    for (mon_t *m = g.mon; m < g.mon + g.nmon; m++)
        if (m->hp && m->x == x && m->y == y)
            return m;
    return NULL;
}

/* damage = attack - defence + (-1..1), at least 1 */
static unsigned hit(int a, int d)
{
    const int v = a - d + (int)rnd(3) - 1;
    return v < 1 ? 1 : (unsigned)v;
}

static void msg(unsigned id)
{
    A->asset_read((uint16_t)(T_MSG + id * T_MSG_STRIDE), g.s, T_MSG_STRIDE);
}

/* ---- sound (lib/music.h) ---- */

static void fx(unsigned id)
{
    const uint16_t *f = g.fx + id * 3u;
    mus_fx(f[0], f[1], (uint8_t)f[2]);
}

/* the tune of the current screen: title, dungeon (looping) or death */
static void tune(void)
{
    static const uint16_t SONG[3] = { SONG_TITLE - SPR, SONG_DUNGEON - SPR, SONG_DEATH - SPR };
    mus_play(g.spr + SONG[g.state], g.state != S_DEAD);
}

/* ---- floor generation (deterministic: seed + depth) ---- */

static void randFloor(uint8_t *x, uint8_t *y)
{
    do { *x = (uint8_t)rnd(MW); *y = (uint8_t)rnd(MH); } while (*at(*x, *y) != T_FLOOR);
}

static void carve(unsigned x0, unsigned y0, unsigned x1, unsigned y1)
{
    if (x0 > x1) { unsigned t = x0; x0 = x1; x1 = t; }
    if (y0 > y1) { unsigned t = y0; y0 = y1; y1 = t; }
    for (unsigned y = y0; y <= y1; y++)
        for (unsigned x = x0; x <= x1; x++)
            *at(x, y) = T_FLOOR;
}

static void generate(void)
{
    unsigned cx = 0, cy = 0;
    uint8_t x, y;

    g.rng = (uint32_t)g.cur.seed * 0x9E3779B1u + g.cur.depth * 0x85EBCA6Bu + 1u;
    memset(g.map, T_WALL, MW * MH);

    for (unsigned r = 0; r < 8; r++) {
        const unsigned w = 3 + rnd(6), h = 3 + rnd(3);
        const unsigned x0 = 1 + rnd(MW - w - 1), y0 = 1 + rnd(MH - h - 1);
        carve(x0, y0, x0 + w - 1, y0 + h - 1);
        const unsigned nx = x0 + (w >> 1), ny = y0 + (h >> 1);
        if (r == 0) {
            g.px = (uint8_t)nx; g.py = (uint8_t)ny;
        } else {                          /* L corridor from the last room */
            carve(cx, cy, nx, cy);
            carve(nx, cy, nx, ny);
        }
        cx = nx; cy = ny;
    }
    *at(cx, cy) = T_STAIRS;

    /* items: gold 45 %, potion 35 %, weapon / armor 10 % each */
    for (unsigned i = 3 + rnd(3); i; i--) {
        randFloor(&x, &y);
        const unsigned r = rnd(20);
        *at(x, y) = r < 9 ? T_GOLD : r < 16 ? T_POTION : r < 18 ? T_WEAPON : T_ARMOR;
    }

    /* monsters: the deeper, the more and the stronger */
    unsigned types = 0;
    while (types < MON_COUNT && g.mt[types * M_STRIDE + M_DEPTH] <= g.cur.depth)
        types++;
    memset(g.mon, 0, sizeof(g.mon));      /* hp 0: monAt() ignores them */
    unsigned n = 3u + (g.cur.depth >> 1);
    g.nmon = (uint8_t)(n > MAX_MON ? MAX_MON : n);
    for (mon_t *m = g.mon; m < g.mon + g.nmon; m++) {
        unsigned tries = 0;
        do randFloor(&m->x, &m->y);       /* away from the player, while it can */
        while ((++tries < 100 && dist(m->x, g.px) + dist(m->y, g.py) < 6) ||
               monAt(m->x, m->y) || (m->x == g.px && m->y == g.py));
        const unsigned a = rnd(types), b = rnd(types);
        m->type = (uint8_t)(a > b ? a : b);   /* biased to the newest type */
        m->hp = (uint8_t)(g.mt[m->type * M_STRIDE + M_HP] + (g.cur.depth >> 2));
    }
    g.turn = 0;
}

static void reveal(void)
{
    for (int y = g.py - REVEAL; y <= g.py + REVEAL; y++)
        for (int x = g.px - REVEAL; x <= g.px + REVEAL; x++)
            if ((unsigned)x < MW && (unsigned)y < MH)
                *at(x, y) |= SEEN;
}

static void startFloor(void)
{
    generate();
    reveal();
    g.camReset = true;
    g.state = S_PLAY;
    msg(MSG_NONE);
    tune();
}

static void save(void)
{
    g.chk.snd = g.snd;
    A->cfg_save((const uint8_t *)&g.chk, sizeof(g.chk));
}

static void checkpoint(void)
{
    g.chk = g.cur;
    save();
}

static void toggleSound(void)
{
    g.snd = !g.snd;
    mus_enable(g.snd);
    tune();
    msg(g.snd ? MSG_SNDON : MSG_SNDOFF);
    save();
}

/* ---- drawing ---- */

static void sprite(unsigned vx, unsigned vy, unsigned idx)
{
    memcpy(&A->fb[vy][vx * 8u], g.spr + idx * 8u, 8);
}

static void drawHud(void)
{
    char b[32], *o = num(put(b, "HP"), g.cur.hp);
    *o++ = '/';
    o = num(o, maxHp());
    o = num(put(o, " L"), g.cur.lv);
    o = num(put(o, " D"), g.cur.depth);
    o = num(put(o, " P"), g.cur.pot);
    *num(put(o, " $"), g.cur.gold) = '\0';
    A->status_clear();
    A->print_tiny(b, 0, 1, true, true);
    A->draw_battery();
    A->blit_status();
}

/* Dead-zone camera on one axis: the view moves only when the player leaves
 * columns lo..hi of it (lo = hi = the centre recentres it). */
static unsigned follow(int c, int p, int lo, int hi, int max)
{
    if (p < c + lo) c = p - lo;
    else if (p > c + hi) c = p - hi;
    return c < 0 ? 0 : c > max ? (unsigned)max : (unsigned)c;
}

static void drawPlay(void)
{
    const bool r = g.camReset;
    const unsigned cx = follow(g.cx, g.px, r ? VIEW_W / 2 : DZ_X0, r ? VIEW_W / 2 : DZ_X1, MW - VIEW_W);
    const unsigned cy = follow(g.cy, g.py, r ? VIEW_H / 2 : DZ_Y0, r ? VIEW_H / 2 : DZ_Y1, MH - VIEW_H);
    g.cx = (uint8_t)cx;
    g.cy = (uint8_t)cy;
    g.camReset = false;

    A->display_clear();
    for (unsigned vy = 0; vy < VIEW_H; vy++)
        for (unsigned vx = 0; vx < VIEW_W; vx++) {
            const unsigned t = *at(cx + vx, cy + vy);
            if (t & SEEN) sprite(vx, vy, t & 7u);
        }
    for (const mon_t *m = g.mon; m < g.mon + g.nmon; m++) {
        const unsigned vx = m->x - cx, vy = m->y - cy;
        if (m->hp && dist(m->x, g.px) <= SIGHT && dist(m->y, g.py) <= SIGHT &&
            vx < VIEW_W && vy < VIEW_H)
            sprite(vx, vy, SPR_MON + m->type);
    }
    sprite(g.px - cx, g.py - cy, SPR_PLAYER);
    A->print_normal(g.s, 0, 0, MSG_LINE);
    drawHud();
    A->blit_full();
}

/* one centred line of the title / death screens: an asset text, then n */
static void line(unsigned off, unsigned row, int n)
{
    char b[32], *o = text(b, off);
    if (n >= 0) o = num(o, (unsigned)n);
    *o = '\0';
    A->print_normal(b, 0, 127, (uint8_t)row);
}

static void drawScreen(void)
{
    A->display_clear();
    A->status_clear();
    A->draw_battery();
    A->blit_status();

    if (g.state == S_DEAD) {
        line(T_DIED, 1, -1);
        line(T_DEPTH, 3, g.cur.depth);
        line(T_BACK, 5, -1);
    } else {
        line(T_TITLE, 0, -1);
        if (g.chk.magic == SAVE_MAGIC) {
            line(T_DEPTH, 2, g.chk.depth);
            line(T_CONT, 3, -1);
        }
        line(T_NEW, 4, -1);
        line(T_BEST, 5, g.chk.best);
        char b[32];
        text(b, T_KEYS);
        A->print_tiny(b, 2, 50, false, true);
    }
    A->blit_full();
}

/* ---- the turn ---- */

static void gainXp(unsigned xp)
{
    g.cur.xp += xp;
    while (g.cur.lv < LV_MAX && g.cur.xp >= 6u * g.cur.lv * g.cur.lv) {
        g.cur.lv++;
        g.cur.hp += 4;
        msg(MSG_LEVEL);
        fx(FX_LEVEL);
    }
}

/* One step of a monster, if the tile is free. */
static bool step(mon_t *m, int dx, int dy)
{
    const unsigned nx = m->x + dx, ny = m->y + dy;
    if ((!dx && !dy) || tile(nx, ny) == T_WALL ||
        (nx == g.px && ny == g.py) || monAt(nx, ny))
        return false;
    m->x = (uint8_t)nx;
    m->y = (uint8_t)ny;
    return true;
}

/* Monsters act: an adjacent one attacks, an awake one steps closer, along
 * the longer axis first. */
static void monsters(void)
{
    for (mon_t *m = g.mon; m < g.mon + g.nmon; m++) {
        if (!m->hp) continue;
        const unsigned ax = dist(m->x, g.px), ay = dist(m->y, g.py);
        if (ax + ay == 1) {
            const unsigned d = hit(g.mt[m->type * M_STRIDE + M_ATK], def());
            g.cur.hp = d >= g.cur.hp ? 0 : g.cur.hp - d;
            char *o = g.s;
            while (*o) o++;
            if (o - g.s > MSG_CHARS - 7) o = g.s;     /* keep it on one line */
            else if (o != g.s) *o++ = ' ';
            *num(put(o, "You -"), d) = '\0';
            fx(FX_HURT);
            if (!g.cur.hp) { g.state = S_DEAD; tune(); return; }
        } else if (ax <= SIGHT && ay <= SIGHT) {
            const int sx = m->x < g.px ? 1 : m->x > g.px ? -1 : 0;
            const int sy = m->y < g.py ? 1 : m->y > g.py ? -1 : 0;
            if (ax >= ay) { if (!step(m, sx, 0)) step(m, 0, sy); }
            else          { if (!step(m, 0, sy)) step(m, sx, 0); }
        }
    }
}

static void pickUp(void)
{
    uint8_t *t = at(g.px, g.py);
    switch (*t & 7u) {
    case T_POTION: g.cur.pot++; msg(MSG_POTION); break;
    case T_GOLD:   g.cur.gold += 1u + g.cur.depth + rnd(5u + g.cur.depth); msg(MSG_GOLD); break;
    case T_WEAPON: if (g.cur.wpn < 15) g.cur.wpn++; msg(MSG_WEAPON); break;
    case T_ARMOR:  if (g.cur.arm < 15) g.cur.arm++; msg(MSG_ARMOR); break;
    case T_STAIRS: msg(MSG_STAIRS); return;
    default: return;
    }
    fx(FX_PICK);
    *t = T_FLOOR | SEEN;
}

/* A key of the play screen that takes a turn: 0 potion, 2/4/6/8 move or
 * attack, 5 wait. */
static void act(unsigned k)
{
    static const int8_t DX[10] = { 0, 0, 0, 0, -1, 0, 1, 0, 0, 0 };
    static const int8_t DY[10] = { 0, 0, -1, 0, 0, 0, 0, 0, 1, 0 };   /* 2 up, 8 down */

    if (k > APP_KEY_9) return;
    msg(MSG_NONE);
    if (k == APP_KEY_0) {
        if (!g.cur.pot) { msg(MSG_NOPOT); return; }
        g.cur.pot--;
        g.cur.hp += 6u + 2u * g.cur.lv;
        msg(MSG_DRINK);
        fx(FX_DRINK);
    } else if (DX[k] | DY[k]) {
        const unsigned nx = g.px + DX[k], ny = g.py + DY[k];
        mon_t *m = monAt(nx, ny);
        if (m) {
            const uint8_t *row = g.mt + m->type * M_STRIDE;
            const unsigned d = hit(2 + g.cur.lv + 2 * g.cur.wpn, row[M_DEF]);
            char *o = put(text(g.s, T_MON + m->type * T_MON_STRIDE), d >= m->hp ? " +" : " -");
            if (d >= m->hp) {
                m->hp = 0;
                *num(o, row[M_XP]) = '\0';
                fx(FX_KILL);
                gainXp(row[M_XP]);
            } else {
                m->hp -= d;
                *num(o, d) = '\0';
                fx(FX_HIT);
            }
        } else if (tile(nx, ny) != T_WALL) {
            g.px = (uint8_t)nx; g.py = (uint8_t)ny;
            pickUp();
        } else {
            return;
        }
    } else if (k != APP_KEY_5) {
        return;
    }

    if ((++g.turn & 7u) == 0) g.cur.hp++;              /* slow regeneration */
    monsters();
    if (g.cur.hp > maxHp()) g.cur.hp = (uint8_t)maxHp();
    reveal();
}

static void newGame(void)
{
    const uint8_t best = g.chk.best;      /* 0 without a valid save */
    memset(&g.cur, 0, sizeof(g.cur));
    g.cur.magic = SAVE_MAGIC;
    g.cur.depth = 1;
    g.cur.seed = (uint16_t)(A->rand32() ^ A->cycles_48mhz());
    g.cur.lv = 1;
    g.cur.hp = 12;
    g.cur.pot = 1;
    g.cur.best = best;
    checkpoint();
    startFloor();
}

static void descend(void)
{
    if (tile(g.px, g.py) != T_STAIRS) { msg(MSG_NOSTAIRS); return; }
    if (g.cur.depth < 255) g.cur.depth++;
    if (g.cur.depth > g.cur.best) g.cur.best = g.cur.depth;
    checkpoint();
    startFloor();
    fx(FX_STAIRS);
}

/* ---- main loop ---- */

__attribute__((section(".text.entry"), used))
void app_main(const app_api_t *api)
{
    uint8_t map[MW * MH];
    uint32_t data[(DATA_LEN + 3u) / 4u];   /* the asset data block, aligned */
    const uint8_t *d = (const uint8_t *)data;

    A = api;
    g.map = map;
    g.spr = d;
    g.mt = d + (MON - SPR);
    g.fx = (const uint16_t *)(d + (FX - SPR));
    g.key = APP_KEY_INVALID;
    A->asset_read(SPR, data, DATA_LEN);
    mus_init(api, (const uint16_t *)(d + (NOTES - SPR)));

    A->cfg_load((uint8_t *)&g.chk, sizeof(g.chk));
    g.snd = g.chk.snd == 1;                /* erased flash reads 0xFF: off */
    if (g.chk.magic != SAVE_MAGIC || !g.chk.lv || !g.chk.depth)
        memset(&g.chk, 0, sizeof(g.chk));

    A->backlight_on();
    mus_enable(g.snd);
    tune();                                /* g.state is S_TITLE (0) */
    drawScreen();

    uint32_t batAt = A->ticks_ms();
    for (;;) {
        const uint8_t k = A->get_key();
        const bool press = k != g.key;
        g.key = k;

        if (k == APP_KEY_WAKE) {
            if (g.state == S_PLAY) drawPlay(); else drawScreen();
        } else if (press && k != APP_KEY_INVALID && k != APP_KEY_SAVER) {
            if (k == APP_KEY_EXIT) break;
            if (k == APP_KEY_1) {
                toggleSound();
                if (g.state == S_PLAY) drawPlay();
            } else if (g.state == S_PLAY) {
                if (k == APP_KEY_MENU) descend();
                else act(k);
                if (g.state == S_DEAD) drawScreen(); else drawPlay();
            } else if (k == APP_KEY_MENU || (k == APP_KEY_STAR && g.state == S_TITLE)) {
                if (k == APP_KEY_MENU && (g.state == S_DEAD || g.chk.magic == SAVE_MAGIC)) {
                    g.cur = g.chk;                 /* continue / back to the save */
                    startFloor();
                } else {
                    newGame();
                }
                drawPlay();
            }
        }

        const uint32_t now = A->ticks_ms();
        mus_update(now);
        A->backlight_update();
        if (now - batAt >= 2000u) {
            batAt = now;
            A->battery_sample();
            if (g.state == S_PLAY) drawHud();
        }
        A->delay_ms(10);
    }
    mus_enable(false);    /* mute, amplifier off, receiver back */
}
