/* Host test of Deep Delve's game logic: floor generation over many seeds and
 * depths (bounds, stairs reachable, monsters placed legally, determinism),
 * then random play (no out-of-range position, hp and level limits, the
 * checkpoint round trip). Run by test/run.sh. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../delve_app.c"

static uint8_t blob[4096];
static uint8_t fb[7][128], status[128];
static uint8_t saved[16];
static int savedLen, fails;

static uint16_t s_asset_read(uint16_t off, void *buf, uint16_t len) { memcpy(buf, blob + off, len); return len; }
static char *s_u32(char *o, uint32_t v) { return o + sprintf(o, "%u", v); }
static void s_cfg_save(const uint8_t *b, uint8_t len) { memcpy(saved, b, len); savedLen = len; }
static void s_cfg_load(uint8_t *b, uint8_t len) { memset(b, 0xFF, len); }
static uint32_t s_rand32(void) { return (uint32_t)rand() * 2654435761u; }
static uint32_t s_cycles(void) { return 12345u; }
static void s_void(void) {}
static void s_print(const char *s, uint8_t a, uint8_t b, uint8_t c) { (void)a; (void)b; (void)c; if (strlen(s) > 31) { printf("long text %s\n", s); fails++; } }
static void s_tiny(const char *s, uint8_t x, uint8_t y, bool sb, bool f) { (void)x; (void)y; (void)sb; (void)f; if (strlen(s) * 4 + x > 128) { printf("tiny text too wide: %s\n", s); fails++; } }

#define CHECK(c, ...) do { if (!(c)) { printf(__VA_ARGS__); printf("\n"); fails++; } } while (0)

static uint8_t mapbuf[MW * MH];
static uint32_t databuf[(DATA_LEN + 3) / 4];
static uint32_t now_ms;
static int toneWrites, muteState = 1, bkBad;
static uint32_t s_ticks(void) { return now_ms; }
static void s_bk(uint8_t r, uint16_t v) { if (r == 0x50) muteState = v == 0xBB18; else if (r == 0x71) { toneWrites++; if (v < 1000 || v > 30000) bkBad++; } else bkBad++; }
static void s_bool(bool b) { (void)b; }
static uint64_t s_idiv(int32_t n, int32_t d) { return (uint32_t)(d ? n / d : 0); }

static int reachable(uint8_t tx, uint8_t ty)
{
    static uint8_t seen[MW * MH];
    static uint16_t q[MW * MH];
    int h = 0, t = 0;
    memset(seen, 0, sizeof(seen));
    q[t++] = g.py * MW + g.px; seen[g.py * MW + g.px] = 1;
    while (h < t) {
        int p = q[h++], x = p % MW, y = p / MW;
        if (x == tx && y == ty) return 1;
        int n[4] = { p - 1, p + 1, p - MW, p + MW };
        for (int i = 0; i < 4; i++)
            if (n[i] >= 0 && n[i] < MW * MH && !seen[n[i]] && (g.map[n[i]] & 7) != T_WALL) {
                seen[n[i]] = 1; q[t++] = (uint16_t)n[i];
            }
    }
    return 0;
}

static void checkFloor(void)
{
    int stairs = 0;
    for (int y = 0; y < MH; y++)
        for (int x = 0; x < MW; x++) {
            uint8_t t = g.map[y * MW + x] & 7;
            if (x == 0 || y == 0 || x == MW - 1 || y == MH - 1)
                CHECK(t == T_WALL, "border not wall at %d,%d", x, y);
            if (t == T_STAIRS) {
                stairs++;
                CHECK(reachable(x, y), "stairs unreachable seed %u depth %u", g.cur.seed, g.cur.depth);
            }
            CHECK(t <= T_ARMOR, "bad tile %u", t);
        }
    CHECK(stairs == 1, "stairs count %d", stairs);
    CHECK((g.map[g.py * MW + g.px] & 7) != T_WALL, "player in a wall");
    for (int i = 0; i < g.nmon; i++) {
        mon_t *m = &g.mon[i];
        CHECK(m->hp > 0, "monster with hp 0 at start");
        CHECK((g.map[m->y * MW + m->x] & 7) != T_WALL, "monster in a wall");
        CHECK(!(m->x == g.px && m->y == g.py), "monster on the player");
        CHECK(m->type < MON_COUNT, "monster type");
        for (int j = 0; j < i; j++)
            CHECK(!(g.mon[j].x == m->x && g.mon[j].y == m->y), "two monsters on one tile");
    }
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    FILE *f = fopen("/tmp/delve_assets.bin", "rb");
    if (!f) { puts("no assets"); return 1; }
    fread(blob, 1, sizeof(blob), f);
    fclose(f);

    static app_api_t api;
    api.fb = fb;
    api.status_line = status;
    api.asset_read = s_asset_read;
    api.append_u32 = s_u32;
    api.cfg_save = s_cfg_save;
    api.cfg_load = s_cfg_load;
    api.rand32 = s_rand32;
    api.cycles_48mhz = s_cycles;
    api.display_clear = s_void;
    api.status_clear = s_void;
    api.draw_battery = s_void;
    api.blit_status = s_void;
    api.blit_full = s_void;
    api.print_normal = s_print;
    api.print_bold = s_print;
    api.print_tiny = s_tiny;

    api.ticks_ms = s_ticks;
    api.bk_write = s_bk;
    api.prepare_tone = s_void;
    api.audio_path = s_bool;
    api.tones_off_rx = s_void;
    api.idivmod = s_idiv;
    A = &api;
    g.map = mapbuf;
    const uint8_t *d = (const uint8_t *)databuf;
    s_asset_read(SPR, databuf, DATA_LEN);
    g.spr = d; g.mt = d + (MON - SPR); g.fx = (const uint16_t *)(d + (FX - SPR));
    mus_init(&api, (const uint16_t *)(d + (NOTES - SPR)));

    /* generation: seeds x depths, and determinism */
    int floors = 0;
    for (unsigned seed = 0; seed < 3000; seed++)
        for (unsigned depth = 1; depth <= 30; depth += (depth < 20 ? 1 : 5)) {
            memset(&g.cur, 0, sizeof(g.cur));
            g.cur.seed = (uint16_t)seed; g.cur.depth = (uint8_t)depth; g.cur.lv = 1;
            generate();
            checkFloor();
            static uint8_t copy[MW * MH];
            memcpy(copy, g.map, sizeof(copy));
            uint8_t px = g.px, py = g.py;
            generate();
            CHECK(!memcmp(copy, g.map, sizeof(copy)) && px == g.px && py == g.py, "not deterministic");
            floors++;
            if (fails > 20) return 1;
        }
    printf("floors generated: %d\n", floors);

    /* music: every song runs to its end (once) or loops, effects return */
    g.snd = true;
    mus_enable(true);
    const uint16_t songs[3] = { SONG_TITLE, SONG_DUNGEON, SONG_DEATH };
    for (int i = 0; i < 3; i++) {
        bool loop = i != 2;
        toneWrites = 0;
        now_ms = 0;
        mus_play(g.spr + (songs[i] - SPR), loop);
        int heard = 0;
        for (; now_ms < 60000; now_ms += 10) {
            if (now_ms == 1000) fx(FX_LEVEL);
            mus_update(now_ms);
            heard += !muteState;
        }
        CHECK(toneWrites > 5, "song %d wrote %d tones", i, toneWrites);
        CHECK(heard > 100, "song %d barely heard (%d ticks)", i, heard);
        CHECK(loop ? mus.pos != 0 : (mus.pos == 0 && muteState), "song %d end state", i);
        CHECK(!mus.fxMs, "effect did not end");
    }
    CHECK(!bkBad, "%d bad register writes", bkBad);
    printf("music: 3 songs OK\n");
    now_ms = 0;

    /* random play */
    srand(1);
    int deaths = 0, maxDepth = 0, maxLv = 0, turns = 0;
    for (int game = 0; game < 300; game++) {
        memset(&g.chk, 0, sizeof(g.chk));
        newGame();
        CHECK(savedLen == 16 && saved[0] == SAVE_MAGIC, "new game not saved");
        for (int i = 0; i < 3000; i++) {
            if (g.state == S_DEAD) {
                deaths++;
                g.cur = g.chk;
                startFloor();
                CHECK(g.cur.hp > 0, "restored a dead character");
            }
            static const uint8_t keys[] = { 2, 4, 6, 8, 2, 4, 6, 8, 5, 0 };
            uint8_t k = keys[rand() % 10];
            /* walk to the stairs now and then: take them when standing on them */
            if ((*at(g.px, g.py) & 7) == T_STAIRS) descend();
            else act(k);
            turns++;
            for (int t = 0; t < 4; t++) { now_ms += 10; mus_update(now_ms); }
            if (rand() % 500 == 0) toggleSound();
            drawPlay();
            CHECK(g.px > 0 && g.px < MW - 1 && g.py > 0 && g.py < MH - 1, "player out of the map");
            CHECK(g.state != S_PLAY || (g.px >= g.cx && g.px < g.cx + VIEW_W && g.py >= g.cy && g.py < g.cy + VIEW_H), "player outside the view");
            CHECK(g.state == S_DEAD || g.cur.hp <= maxHp(), "hp above max");
            CHECK(g.cur.lv >= 1 && g.cur.lv <= LV_MAX, "level out of range");
            CHECK(strlen(g.s) <= MSG_CHARS + 6, "message too long: %s", g.s);
            if (g.cur.depth > maxDepth) maxDepth = g.cur.depth;
            if (g.cur.lv > maxLv) maxLv = g.cur.lv;
            if (fails > 20) return 1;
        }
        CHECK(!memcmp(saved, &g.chk, 16), "checkpoint not staged");
    }
    CHECK(!bkBad, "%d bad register writes", bkBad);
    printf("random play: %d turns, %d deaths, max depth %d, max level %d\n", turns, deaths, maxDepth, maxLv);
    printf(fails ? "FAILED: %d\n" : "OK\n", fails);
    return fails != 0;
}
