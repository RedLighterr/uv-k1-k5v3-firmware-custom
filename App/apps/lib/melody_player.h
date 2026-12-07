/*
 * lib/melody_player.h: a complete melody player overlay app. An app is its
 * song (gen_assets.py with lib/melody_assets.py) and three lines:
 *
 *   #include "<app>_assets.h"
 *   #define MEL_TITLE "MELODY"         status-bar title
 *   #include "../lib/melody_player.h"
 *
 * It plays the song on the BK4829 tone generator and shows it as a
 * scrolling piano roll.
 *
 * The song is a list of {note, ticks} pairs; a tick is 1/48 of a whole
 * note, its length in ms is 60000 / (bpm * TPB). note: bits 0-4 the pitch
 * (0 rest, 1.. an index in the note table), bit 5 legato, bits 6-7 an
 * effect: bend up 1 or 2 semitones (a 128 ms glide, then held) or vibrato
 * (a quarter tone either way, 128 ms period). A note ends with MUS_GAP_MS
 * of silence, so repeated notes are heard apart, unless it is legato. The
 * tone generator itself is driven with lib/music.h (mus_enable, mus_tone,
 * mus_mute); the player has its own sequencer because music.h's song
 * format has no D4, no ties of 5 sixteenths, no triplets and no effects.
 *
 * Screen: bar number and tempo; the piano roll (time to the right, pitch
 * up; the playhead is the vertical line, the note playing is thicker);
 * the song progress; the note playing and the state.
 *
 * Keys: MENU play/pause (at the end: again); * from the start; UP/DOWN
 * (UV-K1: LEFT/RIGHT) tempo -/+5 BPM; 1 loop on/off; EXIT quit. Tempo and
 * loop are saved.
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
#define BPM_DEF    DEF_BPM
#define HEAD_X     24              /* playhead column; 1 px per tick        */
#define ROLL_TOP   8
#define ROLL_BOT   43              /* pitch 1                               */
#define PROG_Y     47
#define TEXT_Y     50
#define CFG_MAGIC  0x6Du
#define CFG_LEN    4u

/* px per semitone x 16: the song's range fills the roll, 1.5 px at most */
#define ROLL_FIT   ((ROLL_BOT - ROLL_TOP - 2) * 16 / (P_MAX > 1 ? P_MAX - 1 : 1))
#define ROLL_K     (ROLL_FIT < 24 ? ROLL_FIT : 24)

#define MEL_PITCH  0x1Fu           /* note byte: pitch                      */
#define MEL_LEGATO 0x20u           /*            no gap at its end          */
#define MEL_FX     0xC0u           /*            effect: 0x40 bend +1,      */
#define MEL_VIB    0xC0u           /*   0x80 bend +2, 0xC0 vibrato          */

_Static_assert(ROLL_BOT - (((P_MAX - 1) * ROLL_K) >> 4) - 2 >= ROLL_TOP,
               "the highest note does not fit the piano roll");
_Static_assert(P_MAX <= MEL_PITCH, "too many pitches for the note byte");

enum { ST_PLAY, ST_PAUSE, ST_END };

static struct {
    const app_api_t *api;
    const uint16_t *notes;         /* REG_71 per pitch, stack            */
    const uint8_t  *song;          /* NOTE_COUNT x {pitch, ticks}, stack */
    uint32_t at;                   /* ticks_ms when the note began       */
    uint32_t len;                  /* its length, ms                     */
    uint32_t held;                 /* paused: ms of it already played    */
    uint16_t idx, tick;            /* note playing, its first tick       */
    int16_t  drawn;                /* position on screen; -1 = redraw    */
    uint8_t  bpm, state, key;
    bool     loop, on;             /* on: the note's tone is heard       */
    char     s[24];
} g;
#define A (g.api)

/* The compiler may emit these for struct copies / zeroing. */
void *memset(void *p, int c, size_t n) { uint8_t *b = p; while (n--) *b++ = (uint8_t)c; return p; }
void *memcpy(void *d, const void *s, size_t n) { uint8_t *o = d; const uint8_t *i = s; while (n--) *o++ = *i++; return d; }

static uint32_t udiv(uint32_t n, uint32_t d) { return (uint32_t)A->uidivmod(n, d); }

static char *put(char *o, const char *s) { while (*s) *o++ = *s++; return o; }

static uint8_t pitch(uint16_t i) { return g.song[2u * i] & MEL_PITCH; }
static uint8_t dur(uint16_t i)   { return g.song[2u * i + 1u]; }

/* ---- sequencer ---- */

static void startNote(uint32_t at)
{
    if (g.idx >= NOTE_COUNT) {
        if (!g.loop) {
            g.state = ST_END;
            g.on = false;
            mus_mute(true);
            return;
        }
        g.idx = 0;
        g.tick = 0;
    }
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
    const uint8_t p = b & MEL_PITCH;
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
    const uint8_t b = g.song[2u * g.idx];
    if (el >= g.len) {
        g.tick += dur(g.idx);
        g.idx++;
        startNote(g.at + g.len);   /* on the beat, even after a slow frame */
    } else if (!g.on) {
        return;
    } else if (!(b & MEL_LEGATO) && el + MUS_GAP_MS >= g.len) {
        g.on = false;
        mus_mute(true);
    } else if (b & MEL_FX) {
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
    if (g.idx >= NOTE_COUNT) return (int16_t)g.tick;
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
    const int16_t y = (int16_t)(ROLL_BOT - (((p - 1) * ROLL_K) >> 4));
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
    for (uint16_t k = 0; k < BAR_COUNT; k++) {
        const int16_t x = (int16_t)(HEAD_X + (k ? PICK_T + (k - 1u) * BAR_T : 0) - pos);
        if (x < 0 || x > 127) continue;
        for (int16_t y = ROLL_TOP; y <= ROLL_BOT; y += 3) dot(x, y);
    }
    /* the playhead */
    for (int16_t y = ROLL_TOP; y <= ROLL_BOT + 1; y++) dot(HEAD_X, y);

    /* notes before the one playing, then from it on */
    int16_t s = (int16_t)g.tick;
    for (int16_t j = (int16_t)g.idx - 1; j >= 0; j--) {
        s = (int16_t)(s - dur((uint16_t)j));
        if (HEAD_X + s + dur((uint16_t)j) - pos <= 0) break;
        noteBar((uint16_t)j, s, pos);
    }
    s = (int16_t)g.tick;
    for (uint16_t j = g.idx; j < NOTE_COUNT; j++) {
        if (HEAD_X + s - pos > 127) break;
        noteBar(j, s, pos);
        s = (int16_t)(s + dur(j));
    }

    /* song progress */
    const int16_t w = (int16_t)udiv((uint32_t)pos * 128u, TOTAL_T);
    hline(0, (int16_t)(w - 1), PROG_Y);
    for (int16_t x = 0; x < 128; x += 4) dot(x, PROG_Y + 1);
}

/* "A5", "Bb4": the name of pitch p */
static char *noteName(char *o, uint8_t p)
{
    static const char NAME[] = "C C#D EbE F F#G AbA BbB ";
    uint8_t m = (uint8_t)(LOW_MIDI + p - 1u), oct = 0;
    while (m >= 12u) { m -= 12u; oct++; }
    *o++ = NAME[2u * m];
    if (NAME[2u * m + 1u] != ' ') *o++ = NAME[2u * m + 1u];
    *o++ = (char)('0' + oct - 1u);
    return o;
}

static void drawStatus(void)
{
    A->status_clear();
    A->print_inverse(MEL_TITLE, 2, 0, true, true, (uint8_t)(2u + 4u * (sizeof(MEL_TITLE) - 1u)));
    if (g.loop) A->print_tiny("LOOP", (uint8_t)(8u + 4u * (sizeof(MEL_TITLE) - 1u)), 1, true, true);
    A->draw_battery();
    A->blit_status();
}

static void draw(int16_t pos)
{
    char *o;
    uint32_t bar = pos < (int16_t)PICK_T ? 1u : 2u + udiv((uint32_t)(pos - PICK_T), BAR_T);
    if (bar > BAR_COUNT) bar = BAR_COUNT;

    A->display_clear();

    o = A->append_u32(put(g.s, "Bar "), bar);
    *A->append_u32(put(o, "/"), BAR_COUNT) = '\0';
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

/* ---- main loop ---- */

__attribute__((section(".text.entry"), used))
void app_main(const app_api_t *api)
{
    uint32_t data[(DATA_LEN + 3u) / 4u];   /* note table + song, aligned */
    uint8_t cfg[CFG_LEN];

    A = api;
    A->asset_read(NOTES, data, DATA_LEN);
    g.notes = (const uint16_t *)data;
    g.song = (const uint8_t *)data + (SONG - NOTES);
    mus_init(api, g.notes);

    A->cfg_load(cfg, CFG_LEN);
    if (cfg[0] == CFG_MAGIC && cfg[1] >= BPM_MIN && cfg[1] <= BPM_MAX) {
        g.bpm = cfg[1];
        g.loop = cfg[2] == 1;
    } else {
        g.bpm = BPM_DEF;
        g.loop = true;
    }

    g.key = APP_KEY_INVALID;
    g.drawn = -1;
    A->backlight_on();
    mus_enable(true);
    restart(A->ticks_ms());
    drawStatus();

    uint32_t batAt = A->ticks_ms();
    for (;;) {
        const uint8_t k = A->get_key();
        const bool press = k != g.key;
        const uint32_t now = A->ticks_ms();
        g.key = k;

        if (k == APP_KEY_WAKE) {
            g.drawn = -1;
            drawStatus();
        } else if (press && k != APP_KEY_INVALID && k != APP_KEY_SAVER) {
            if (k == APP_KEY_EXIT) break;
            if (k == APP_KEY_MENU) {
                pauseResume(now);
            } else if (k == APP_KEY_STAR) {
                restart(now);
            } else if (k == APP_KEY_1) {
                g.loop = !g.loop;
                drawStatus();
            } else {
                const int8_t d = A->nav_dir(k);
                if (d) tempo(d);
            }
            g.drawn = -1;
        }

        play(now);
        if (k != APP_KEY_SAVER) {
            const int16_t pos = position(now);
            if (pos != g.drawn) {
                g.drawn = pos;
                draw(pos);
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

    cfg[0] = CFG_MAGIC;
    cfg[1] = g.bpm;
    cfg[2] = g.loop ? 1u : 0u;
    cfg[3] = 0;
    A->cfg_save(cfg, CFG_LEN);
    mus_enable(false);    /* mute, amplifier off, receiver back */
}
