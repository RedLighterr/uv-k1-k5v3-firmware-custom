/*
 * lib/melody_player.h: a complete melody player overlay app. An app is its
 * songs (gen_assets.py with lib/melody_assets.py) and three lines:
 *
 *   #include "<app>_assets.h"
 *   #define MEL_TITLE "MELODY"         status-bar title of the song list
 *   #include "../lib/melody_player.h"
 *
 * It plays a song on the BK4829 tone generator and shows it as a
 * scrolling piano roll. With several songs it opens on a list; with one
 * it plays it at once.
 *
 * The assets hold a directory (SONGS: SONG_COUNT song_t, then the songs'
 * data blocks) and the titles (T_TITLE). A song's block is its note table
 * (REG_71 values), then song_t.n pairs {note, ticks}. The table is read
 * onto app_main's stack, the notes WIN at a time around the one playing,
 * so a song may fill the assets. A tick is 1/48 of a whole note, its
 * length in ms is 60000 / (bpm * TPB). note: bits 0-4 the pitch (0 rest,
 * 1.. an index in the note table), bit 5 legato, bits 6-7 an effect: bend
 * up 1 or 2 semitones (a 128 ms glide, then held) or vibrato (a quarter
 * tone either way, 128 ms period). A wide song (SONG_WIDE) has no effects:
 * bits 0-5 the pitch (63 semitones), bit 6 legato. A note ends with
 * MUS_GAP_MS of silence, so
 * repeated notes are heard apart, unless it is legato. The tone generator
 * itself is driven with lib/music.h (mus_enable, mus_tone, mus_mute); the
 * player has its own sequencer because music.h's song format has no D4,
 * no ties of 5 sixteenths, no triplets and no effects.
 *
 * List: UP/DOWN (UV-K1: LEFT/RIGHT) choose; MENU play; 1-9 play that song;
 * EXIT quit.
 * Song: bar number and tempo; the piano roll (time to the right, pitch
 * up; the playhead is the vertical line, the note playing is thicker);
 * the song progress; the note playing and the state. MENU play/pause (at
 * the end: again); * from the start; UP/DOWN tempo -/+5 BPM; 1 loop
 * on/off; EXIT back to the list (one song: quit).
 * Saved: loop, the last song, each song's tempo (the first CFG_SONGS).
 *
 * No TX. While the app runs the receiver is silent (tone mode); on exit
 * mus_enable(false) gives it back.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../app_api.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"   /* music.h: unused song player */
#include "music.h"
#pragma GCC diagnostic pop

#define TICK_BPM   (60000u / TPB)  /* ms per tick x bpm                     */
#define BPM_MIN    40u
#define BPM_MAX    240u
#define BPM_STEP   5u
#define HEAD_X     24              /* playhead column; 1 px per tick        */
#define ROLL_TOP   8
#define ROLL_BOT   43              /* pitch 1                               */
#define PROG_Y     47
#define TEXT_Y     50
#define LIST_ROWS  6u
#define CFG_MAGIC  0x6Eu
#define CFG_LEN    16u             /* magic, loop, song, tempo per song     */
#define CFG_SONGS  (CFG_LEN - 3u)

#define MEL_PITCH  0x1Fu           /* note byte: pitch                      */
#define MEL_LEGATO 0x20u           /*            no gap at its end          */
#define MEL_FX     0xC0u           /*            effect: 0x40 bend +1,      */
#define MEL_VIB    0xC0u           /*   0x80 bend +2, 0xC0 vibrato          */
#define WIDE_PITCH  0x3Fu          /* a wide song's note byte: pitch        */
#define WIDE_LEGATO 0x40u          /*                          legato       */
#define SONG_WIDE  0x01u           /* song_t.flags                          */
#define WIN        128u            /* notes read at a time                  */
#define WIN_BACK   16u             /* of them before the one playing        */
#define WIN_AHEAD  64u             /*   and at least these from it on       */

/* One song in the asset directory (lib/melody_assets.py writes it). */
typedef struct {
    uint16_t off, len;             /* its data block, from SONGS            */
    uint16_t n, total;             /* notes; ticks in all                   */
    uint8_t  tab;                  /* note table entries (the song follows) */
    uint8_t  low;                  /* MIDI number of pitch 1                */
    uint8_t  bars, pick;           /* bar count; ticks of the first bar     */
    uint8_t  bpm;                  /* default tempo                         */
    uint8_t  rollk;                /* piano roll px per semitone x 16       */
    uint8_t  flags;                /* SONG_WIDE                             */
    uint8_t  spare;
} song_t;
_Static_assert(sizeof(song_t) == 16, "song_t is 16 bytes in the assets");

enum { ST_PLAY, ST_PAUSE, ST_END };
enum { M_LIST, M_PLAY };

static struct {
    const app_api_t *api;
    uint16_t *notes;               /* REG_71 per pitch (stack, TAB_MAX)     */
    uint8_t  *win;                 /* WIN x {note, ticks} (stack)           */
    uint16_t  wbase;               /* index of the first note in win        */
    uint8_t   pmask, lmask, fxmask;   /* note byte fields of this song      */
    song_t   hd;                   /* the song open                         */
    uint32_t at;                   /* ticks_ms when the note began          */
    uint32_t len;                  /* its length, ms                        */
    uint32_t held;                 /* paused: ms of it already played       */
    uint16_t idx, tick;            /* note playing, its first tick          */
    int16_t  drawn;                /* position on screen; -1 = redraw       */
    uint8_t  bpm, state, key, sel, mode;
    bool     loop, on;             /* on: the note's tone is heard          */
    uint8_t  cfg[CFG_LEN];
    char     title[T_TITLE_STRIDE];
    char     s[24];
} g;
#define A (g.api)

/* The compiler may emit these for struct copies / zeroing. */
void *memset(void *p, int c, size_t n) { uint8_t *b = p; while (n--) *b++ = (uint8_t)c; return p; }
void *memcpy(void *d, const void *s, size_t n) { uint8_t *o = d; const uint8_t *i = s; while (n--) *o++ = *i++; return d; }

static uint32_t udiv(uint32_t n, uint32_t d) { return (uint32_t)A->uidivmod(n, d); }

static char *put(char *o, const char *s) { while (*s) *o++ = *s++; return o; }

/* Note i, which must be in the window (see winAt). */
static uint8_t note(uint16_t i)  { return g.win[2u * (uint16_t)(i - g.wbase)]; }
static uint8_t pitch(uint16_t i) { return note(i) & g.pmask; }
static uint8_t dur(uint16_t i)   { return g.win[2u * (uint16_t)(i - g.wbase) + 1u]; }

/* Read the window so note i has WIN_BACK notes before it and WIN_AHEAD
 * from it on (as far as the song goes). */
static void winAt(uint16_t i)
{
    if (i >= g.hd.n) return;
    const uint32_t w = g.wbase;    /* 0xFFFF: nothing read yet */
    const bool back = i >= w + WIN_BACK || w == 0u;
    const bool ahead = i + WIN_AHEAD <= w + WIN || w + WIN >= g.hd.n;
    if (back && ahead) return;
    uint16_t b = i > WIN_BACK ? (uint16_t)(i - WIN_BACK) : 0u;
    if (g.hd.n <= WIN) b = 0u;
    else if (b > g.hd.n - WIN) b = (uint16_t)(g.hd.n - WIN);
    g.wbase = b;
    const uint16_t left = (uint16_t)(g.hd.n - b);
    const uint16_t cnt = left < WIN ? left : (uint16_t)WIN;
    A->asset_read((uint16_t)(SONGS + g.hd.off + 2u * (g.hd.tab + b)), g.win, (uint16_t)(2u * cnt));
}

/* ---- sequencer ---- */

static void startNote(uint32_t at)
{
    if (g.idx >= g.hd.n) {
        if (!g.loop) {
            g.state = ST_END;
            g.on = false;
            mus_mute(true);
            return;
        }
        g.idx = 0;
        g.tick = 0;
    }
    winAt(g.idx);
    const uint8_t p = pitch(g.idx);
    g.at = at;
    g.len = udiv((uint32_t)dur(g.idx) * TICK_BPM, g.bpm);
    g.on = p != 0;
    if (g.on) mus_tone(g.notes[p]); else mus_mute(true);
}

static void restart(uint32_t now)
{
    g.idx = 0;
    g.tick = 0;
    g.state = ST_PLAY;
    startNote(now);
}

/* The REG_71 value of a bent or vibrato note, el ms after its start. */
static uint16_t fxTone(uint8_t b, uint32_t el)
{
    const uint8_t p = b & g.pmask;
    const int32_t f0 = g.notes[p];
    if ((b & MEL_FX) == MEL_VIB) {
        const int32_t d = g.notes[p + 1u] - f0;             /* a semitone */
        const int32_t ph = (int32_t)(el & 127u);
        const int32_t tri = (ph < 64 ? ph : 128 - ph) - 32; /* -32..32    */
        return (uint16_t)(f0 + ((d * tri) >> 6));
    }
    const int32_t f1 = g.notes[p + (b >> 6)];                /* +1 or +2   */
    if (el >= 128u) return (uint16_t)f1;
    return (uint16_t)(f0 + (((f1 - f0) * (int32_t)el) >> 7));
}

static void play(uint32_t now)
{
    if (g.state != ST_PLAY) return;
    const uint32_t el = now - g.at;
    const uint8_t b = note(g.idx);
    if (el >= g.len) {
        g.tick += dur(g.idx);
        g.idx++;
        startNote(g.at + g.len);   /* on the beat, even after a slow frame */
    } else if (!g.on) {
        return;
    } else if (!(b & g.lmask) && el + MUS_GAP_MS >= g.len) {
        g.on = false;
        mus_mute(true);
    } else if (b & g.fxmask) {
        A->bk_write(MUS_REG_TONE, fxTone(b, el));
    }
}

static void pauseResume(uint32_t now)
{
    if (g.state == ST_PLAY) {
        g.held = now - g.at;
        g.state = ST_PAUSE;
        mus_mute(true);
    } else if (g.state == ST_PAUSE) {
        g.at = now - g.held;
        g.state = ST_PLAY;
        if (g.on) mus_tone(g.notes[pitch(g.idx)]);
    } else {
        restart(now);
    }
}

static void tempo(int8_t d)
{
    const int16_t b = (int16_t)(g.bpm + d * (int16_t)BPM_STEP);
    if (b < (int16_t)BPM_MIN || b > (int16_t)BPM_MAX) return;
    g.bpm = (uint8_t)b;
    if (g.state != ST_END)         /* the note playing keeps its elapsed ms */
        g.len = udiv((uint32_t)dur(g.idx) * TICK_BPM, g.bpm);
}

/* Song position in ticks (= px on the roll). */
static int16_t position(uint32_t now)
{
    if (g.idx >= g.hd.n) return (int16_t)g.tick;
    uint32_t t = udiv((g.state == ST_PLAY ? now - g.at : g.held) * g.bpm, TICK_BPM);
    if (t > dur(g.idx)) t = dur(g.idx);
    return (int16_t)(g.tick + t);
}

/* ---- drawing ---- */

static void dot(int16_t x, int16_t y)
{
    A->fb[y >> 3][x] |= (uint8_t)(1u << (y & 7));
}

static void hline(int16_t x0, int16_t x1, int16_t y)
{
    if (x0 < 0) x0 = 0;
    if (x1 > 127) x1 = 127;
    for (; x0 <= x1; x0++) dot(x0, y);
}

static void noteBar(uint16_t j, int16_t s, int16_t pos)
{
    const uint8_t p = pitch(j);
    if (!p) return;
    const int16_t x0 = (int16_t)(HEAD_X + s - pos);
    const int16_t x1 = (int16_t)(x0 + dur(j) - 2);          /* 1 px gap */
    const int16_t y = (int16_t)(ROLL_BOT - (((p - 1) * g.hd.rollk) >> 4));
    hline(x0, x1, y);
    hline(x0, x1, (int16_t)(y - 1));
    if (j == g.idx) {                                       /* playing  */
        hline(x0, x1, (int16_t)(y - 2));
        hline(x0, x1, (int16_t)(y + 1));
    }
}

static void drawRoll(int16_t pos)
{
    /* bar lines, dotted */
    for (uint16_t k = 0; k < g.hd.bars; k++) {
        const int16_t x = (int16_t)(HEAD_X + (k ? g.hd.pick + (k - 1u) * BAR_T : 0) - pos);
        if (x < 0 || x > 127) continue;
        for (int16_t y = ROLL_TOP; y <= ROLL_BOT; y += 3) dot(x, y);
    }
    /* the playhead */
    for (int16_t y = ROLL_TOP; y <= ROLL_BOT + 1; y++) dot(HEAD_X, y);

    /* notes before the one playing, then from it on */
    int16_t s = (int16_t)g.tick;
    for (int16_t j = (int16_t)g.idx - 1; j >= (int16_t)g.wbase; j--) {
        s = (int16_t)(s - dur((uint16_t)j));
        if (HEAD_X + s + dur((uint16_t)j) - pos <= 0) break;
        noteBar((uint16_t)j, s, pos);
    }
    s = (int16_t)g.tick;
    const uint16_t end = g.wbase + WIN < g.hd.n ? (uint16_t)(g.wbase + WIN) : g.hd.n;
    for (uint16_t j = g.idx; j < end; j++) {
        if (HEAD_X + s - pos > 127) break;
        noteBar(j, s, pos);
        s = (int16_t)(s + dur(j));
    }

    /* song progress */
    const int16_t w = (int16_t)udiv((uint32_t)pos * 128u, g.hd.total);
    hline(0, (int16_t)(w - 1), PROG_Y);
    for (int16_t x = 0; x < 128; x += 4) dot(x, PROG_Y + 1);
}

/* "A5", "Bb4": the name of pitch p */
static char *noteName(char *o, uint8_t p)
{
    static const char NAME[] = "C C#D EbE F F#G AbA BbB ";
    uint8_t m = (uint8_t)(g.hd.low + p - 1u), oct = 0;
    while (m >= 12u) { m -= 12u; oct++; }
    *o++ = NAME[2u * m];
    if (NAME[2u * m + 1u] != ' ') *o++ = NAME[2u * m + 1u];
    *o++ = (char)('0' + oct - 1u);
    return o;
}

static void drawStatus(void)
{
    const char *t = g.mode == M_PLAY ? g.title : MEL_TITLE;
    uint8_t n = 0;
    while (t[n]) n++;
    A->status_clear();
    A->print_inverse(t, 2, 0, true, true, (uint8_t)(2u + 4u * n));
    if (g.loop) A->print_tiny("LOOP", (uint8_t)(8u + 4u * n), 1, true, true);
    A->draw_battery();
    A->blit_status();
}

static void draw(int16_t pos)
{
    char *o;
    uint32_t bar = pos < (int16_t)g.hd.pick ? 1u : 2u + udiv((uint32_t)(pos - g.hd.pick), BAR_T);
    if (bar > g.hd.bars) bar = g.hd.bars;

    A->display_clear();

    o = A->append_u32(put(g.s, "Bar "), bar);
    *A->append_u32(put(o, "/"), g.hd.bars) = '\0';
    A->print_normal(g.s, 0, 0, 0);
    o = put(A->append_u32(g.s, g.bpm), " BPM");
    *o = '\0';
    A->print_normal(g.s, (uint8_t)(128 - 7 * (o - g.s)), 0, 0);

    drawRoll(pos);

    if (g.state == ST_END) {
        o = put(g.s, "END   MENU AGAIN");
    } else {
        o = put(g.s, g.state == ST_PLAY ? "PLAY  " : "PAUSE ");
        const uint8_t p = pitch(g.idx);
        o = p ? noteName(o, p) : put(o, "-");
    }
    *o = '\0';
    A->print_tiny(g.s, 2, TEXT_Y, false, true);
    A->print_tiny("* START", 98, TEXT_Y, false, true);

    A->blit_full();
}

static void drawList(void)
{
    const uint8_t top = g.sel >= LIST_ROWS ? (uint8_t)(g.sel - LIST_ROWS + 1u) : 0u;

    A->display_clear();
    for (uint8_t r = 0; r < LIST_ROWS && top + r < SONG_COUNT; r++) {
        const uint8_t i = (uint8_t)(top + r);
        g.s[0] = i == g.sel ? '>' : ' ';
        g.s[1] = i < 9u ? (char)('1' + i) : ' ';
        g.s[2] = ' ';
        A->asset_read((uint16_t)(T_TITLE + i * T_TITLE_STRIDE), g.s + 3, T_TITLE_STRIDE);
        A->print_normal(g.s, 0, 0, r);
    }
    A->print_tiny("MENU PLAY  1-9 PICK  EXIT QUIT", 2, TEXT_Y, false, true);
    A->blit_full();
}

/* ---- songs ---- */

static void openSong(uint8_t i, uint32_t now)
{
    g.sel = i;
    A->asset_read((uint16_t)(SONGS + i * sizeof(song_t)), &g.hd, sizeof(song_t));
    A->asset_read((uint16_t)(SONGS + g.hd.off), g.notes, (uint16_t)(2u * g.hd.tab));
    A->asset_read((uint16_t)(T_TITLE + i * T_TITLE_STRIDE), g.title, T_TITLE_STRIDE);
    const bool wide = (g.hd.flags & SONG_WIDE) != 0u;
    g.pmask = wide ? WIDE_PITCH : MEL_PITCH;
    g.lmask = wide ? WIDE_LEGATO : MEL_LEGATO;
    g.fxmask = wide ? 0u : MEL_FX;
    g.wbase = 0xFFFFu;             /* nothing read: winAt reads */

    const uint8_t b = i < CFG_SONGS ? g.cfg[3u + i] : 0u;
    g.bpm = b >= BPM_MIN && b <= BPM_MAX ? b : g.hd.bpm;

    g.mode = M_PLAY;
    g.drawn = -1;
    restart(now);
    drawStatus();
}

static void closeSong(void)
{
    if (g.sel < CFG_SONGS) g.cfg[3u + g.sel] = g.bpm;
    g.on = false;
    mus_mute(true);
    g.mode = M_LIST;
    drawStatus();
    drawList();
}

/* ---- main loop ---- */

__attribute__((section(".text.entry"), used))
void app_main(const app_api_t *api)
{
    uint16_t notes[TAB_MAX];               /* the song's note table */
    uint8_t  win[2u * WIN];                /* its notes around the one playing */

    A = api;
    g.notes = notes;
    g.win = win;
    mus_init(api, 0);                      /* the player passes REG_71 itself */

    A->cfg_load(g.cfg, CFG_LEN);
    if (g.cfg[0] != CFG_MAGIC) {
        memset(g.cfg, 0, CFG_LEN);
        g.cfg[1] = 1;                      /* loop on */
    }
    g.loop = g.cfg[1] == 1;
    g.sel = g.cfg[2] < SONG_COUNT ? g.cfg[2] : 0u;

    g.key = APP_KEY_INVALID;
    A->backlight_on();
    mus_enable(true);
    if (SONG_COUNT == 1u) {
        openSong(0, A->ticks_ms());
    } else {
        g.mode = M_LIST;
        drawStatus();
        drawList();
    }

    uint32_t batAt = A->ticks_ms();
    for (;;) {
        const uint8_t k = A->get_key();
        const bool press = k != g.key;
        const uint32_t now = A->ticks_ms();
        g.key = k;

        if (k == APP_KEY_WAKE) {
            g.drawn = -1;
            drawStatus();
            if (g.mode == M_LIST) drawList();
        } else if (press && k != APP_KEY_INVALID && k != APP_KEY_SAVER) {
            const int8_t d = A->nav_dir(k);
            if (g.mode == M_LIST) {
                if (k == APP_KEY_EXIT) break;
                if (k == APP_KEY_MENU) {
                    openSong(g.sel, now);
                } else if (k >= APP_KEY_1 && k <= APP_KEY_9 && k <= SONG_COUNT) {
                    openSong((uint8_t)(k - APP_KEY_1), now);
                } else if (d) {
                    if (d > 0) g.sel = g.sel + 1u < SONG_COUNT ? (uint8_t)(g.sel + 1u) : 0u;
                    else       g.sel = g.sel ? (uint8_t)(g.sel - 1u) : (uint8_t)(SONG_COUNT - 1u);
                    drawList();
                }
            } else {
                if (k == APP_KEY_EXIT) {
                    if (SONG_COUNT == 1u) break;
                    closeSong();
                } else if (k == APP_KEY_MENU) {
                    pauseResume(now);
                } else if (k == APP_KEY_STAR) {
                    restart(now);
                } else if (k == APP_KEY_1) {
                    g.loop = !g.loop;
                    drawStatus();
                } else if (d) {
                    tempo(d);
                }
                g.drawn = -1;
            }
        }

        if (g.mode == M_PLAY) {
            play(now);
            if (k != APP_KEY_SAVER) {
                const int16_t pos = position(now);
                if (pos != g.drawn) {
                    g.drawn = pos;
                    draw(pos);
                }
            }
        }

        A->backlight_update();
        if (now - batAt >= 2000u) {
            batAt = now;
            A->battery_sample();
            drawStatus();
        }
        A->delay_ms(10);
    }

    if (g.mode == M_PLAY && g.sel < CFG_SONGS) g.cfg[3u + g.sel] = g.bpm;
    g.cfg[0] = CFG_MAGIC;
    g.cfg[1] = g.loop ? 1u : 0u;
    g.cfg[2] = g.sel;
    A->cfg_save(g.cfg, CFG_LEN);
    mus_enable(false);    /* mute, amplifier off, receiver back */
}
