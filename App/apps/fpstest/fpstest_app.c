/*
 * FPS Test overlay app: how many frames per second the LCD can show.
 *
 * A block moves on every frame, bouncing between the screen edges. The frame
 * period is set in milliseconds and timed with cycles_48mhz (delay_ms only
 * has the 10 ms SysTick resolution); 0 runs flat out. Once a second the app
 * shows the measured frame rate, the frame period and the time the full
 * screen blit takes.
 *
 * Keys, run screen: UP/DOWN (UV-K1: LEFT/RIGHT) frame period -/+ 1 ms, held
 * to repeat; MENU the settings; EXIT quit.
 * Settings: UP/DOWN row; digits type the value; * deletes; MENU/EXIT back.
 *
 * Receive only, no TX, no register writes: only the standard API.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../app_api.h"

#define CYC_PER_MS   48000u
#define STATS_CYC    48000000u     /* 1 s statistics window              */
#define FRAME_MAX    999u          /* frame period limit, ms             */
#define BLK_W        16            /* block: 16 x 16 px, pages 4-5       */
#define BLK_PAGE     4u
#define X_MAX        (128 - BLK_W)
#define REP_FIRST    400u          /* key repeat: first delay, then step */
#define REP_NEXT     80u
#define CFG_MAGIC    0xF5u
#define CFG_LEN      4u

static struct {
    const app_api_t *api;
    uint32_t start, prevStart;     /* cycles: this and the previous frame */
    uint32_t winCyc, blitCyc, n;   /* statistics window accumulators      */
    uint32_t fps10, per10, blit10; /* shown values, tenths                */
    uint32_t repAt;
    uint16_t frameMs;
    int16_t  x;
    int8_t   dir;
    uint8_t  step, key, row, cfg[CFG_LEN];
    bool     menu, typed, havePrev, haveStats;
    char     s[24];
} g;
#define A (g.api)

/* The compiler may emit these for struct copies / zeroing. */
void *memset(void *p, int c, size_t n) { uint8_t *b = p; while (n--) *b++ = (uint8_t)c; return p; }
void *memcpy(void *d, const void *s, size_t n) { uint8_t *o = d; const uint8_t *i = s; while (n--) *o++ = *i++; return d; }

static uint32_t udiv(uint32_t n, uint32_t d) { return (uint32_t)A->uidivmod(n, d); }

static char *put(char *o, const char *s) { while (*s) *o++ = *s++; return o; }

/* v in tenths -> "12.3" */
static char *put10(char *o, uint32_t v)
{
    const uint32_t q = udiv(v, 10u);
    o = A->append_u32(o, q);
    *o++ = '.';
    *o++ = (char)('0' + (v - q * 10u));
    return o;
}

static char *putFrame(char *o)
{
    return g.frameMs ? put(A->append_u32(o, g.frameMs), " ms") : put(o, "max");
}

static void resetStats(void)
{
    g.havePrev = false;
    g.winCyc = g.blitCyc = g.n = 0;
}

/* get_key with edge detection; the navigation keys repeat while held on the
 * run screen. */
static uint8_t pollKey(void)
{
    const uint8_t k = A->get_key();
    const uint32_t now = A->ticks_ms();

    if (k == APP_KEY_SAVER || k == APP_KEY_WAKE)
        return k;
    if (k != g.key) {
        g.key = k;
        g.repAt = now + REP_FIRST;
        return k;
    }
    if (k != APP_KEY_INVALID && !g.menu && A->nav_dir(k) &&
        (int32_t)(now - g.repAt) >= 0) {
        g.repAt = now + REP_NEXT;
        return k;
    }
    return APP_KEY_INVALID;
}

static void drawStatus(const char *title, uint8_t chars)
{
    A->status_clear();
    A->print_inverse(title, 2, 0, true, true, (uint8_t)(2u + 4u * chars));
    A->draw_battery();
    A->blit_status();
}

static void drawMenu(void)
{
    char *o;

    A->display_clear();
    o = put(g.s, g.row == 0 ? ">Frame " : " Frame ");
    *putFrame(o) = '\0';
    A->print_normal(g.s, 0, 0, 0);
    o = put(g.s, g.row == 1 ? ">Step  " : " Step  ");
    *put(A->append_u32(o, g.step), " px") = '\0';
    A->print_normal(g.s, 0, 0, 1);
    A->print_tiny("0-9 TYPE   * DELETE   0 = MAX", 2, 34, false, true);
    A->print_tiny("UP/DN ROW   MENU/EXIT BACK", 2, 42, false, true);
    drawStatus("MENU", 4);
    A->blit_full();
}

static void drawRun(void)
{
    uint8_t (*fb)[128] = A->fb;
    char *o;

    A->display_clear();

    o = put(g.s, "Set ");
    o = putFrame(o);
    *put(A->append_u32(put(o, "  "), g.step), " px") = '\0';
    A->print_normal(g.s, 0, 0, 0);

    if (g.haveStats) {
        o = put(put10(g.s, g.fps10), " fps  ");
        *put(put10(o, g.per10), " ms") = '\0';
        A->print_normal(g.s, 0, 0, 1);
        *put(put10(put(g.s, "blit "), g.blit10), " ms") = '\0';
        A->print_normal(g.s, 0, 0, 2);
    } else {
        A->print_normal("measuring...", 0, 0, 1);
    }

    for (int16_t i = 0; i < BLK_W; i++) {
        fb[BLK_PAGE][g.x + i] = 0xFF;
        fb[BLK_PAGE + 1][g.x + i] = 0xFF;
    }

    A->print_tiny("UP/DN MS   MENU SET   EXIT", 2, 50, false, true);
}

static void move(void)
{
    int16_t x = (int16_t)(g.x + g.dir * g.step);

    if (x <= 0)        { x = 0;     g.dir = 1;  }
    else if (x >= X_MAX) { x = X_MAX; g.dir = -1; }
    g.x = x;
}

static void menuKey(uint8_t k)
{
    if (k == APP_KEY_MENU || k == APP_KEY_EXIT) {
        g.menu = false;
        resetStats();
        g.haveStats = false;
        drawStatus("FPS TEST", 8);
        return;
    }
    if (A->nav_dir(k)) {
        g.row ^= 1u;
        g.typed = false;
    } else if (k <= APP_KEY_9) {
        if (g.row == 0) {
            if (!g.typed)
                g.frameMs = k;
            else if (g.frameMs < 100u)
                g.frameMs = (uint16_t)(g.frameMs * 10u + k);
            g.typed = true;
        } else if (k != APP_KEY_0) {
            g.step = k;
        }
    } else if (k == APP_KEY_STAR && g.row == 0) {
        g.frameMs = (uint16_t)udiv(g.frameMs, 10u);
        g.typed = true;
    } else {
        return;
    }
    drawMenu();
}

/* false: quit */
static bool runKey(uint8_t k)
{
    const int8_t d = A->nav_dir(k);

    if (d) {
        int32_t v = (int32_t)g.frameMs + d;
        if (v < 0) v = 0;
        if (v > (int32_t)FRAME_MAX) v = FRAME_MAX;
        g.frameMs = (uint16_t)v;
        resetStats();
    } else if (k == APP_KEY_MENU) {
        g.menu = true;
        g.row = 0;
        g.typed = false;
        drawMenu();
    } else if (k == APP_KEY_EXIT) {
        return false;
    }
    return true;
}

/* Fold the finished frame into the 1 s window; publish once it is full. */
static void stats(uint32_t blit)
{
    if (g.havePrev) {
        g.winCyc += g.start - g.prevStart;
        g.blitCyc += blit;
        g.n++;
    }
    g.prevStart = g.start;
    g.havePrev = true;

    if (g.winCyc >= STATS_CYC) {
        const uint32_t avg = udiv(g.winCyc, g.n);
        g.fps10 = udiv(480000000u, avg);
        g.per10 = udiv(avg, CYC_PER_MS / 10u);
        g.blit10 = udiv(udiv(g.blitCyc, g.n), CYC_PER_MS / 10u);
        g.haveStats = true;
        g.winCyc = g.blitCyc = g.n = 0;
        A->battery_sample();
        drawStatus("FPS TEST", 8);
    }
}

__attribute__((section(".text.entry"), used))
void app_main(const app_api_t *api)
{
    A = api;
    g.key = APP_KEY_INVALID;
    g.dir = 1;
    g.frameMs = 20;
    g.step = 1;

    A->cfg_load(g.cfg, CFG_LEN);
    if (g.cfg[0] == CFG_MAGIC) {
        const uint16_t ms = (uint16_t)(g.cfg[1] | (g.cfg[2] << 8));
        if (ms <= FRAME_MAX) g.frameMs = ms;
        if (g.cfg[3] >= 1u && g.cfg[3] <= 9u) g.step = g.cfg[3];
    }

    A->backlight_on();
    drawStatus("FPS TEST", 8);

    for (;;) {
        g.start = A->cycles_48mhz();

        const uint8_t k = pollKey();
        if (k == APP_KEY_WAKE) {
            resetStats();
            if (g.menu) drawMenu();
            else drawStatus("FPS TEST", 8);
        } else if (k != APP_KEY_INVALID && k != APP_KEY_SAVER) {
            if (g.menu) menuKey(k);
            else if (!runKey(k)) break;
        }

        A->backlight_update();

        if (g.menu) {
            A->delay_ms(10);
            continue;
        }
        if (k == APP_KEY_SAVER) {   /* the saver owns the screen */
            resetStats();
            A->delay_ms(10);
            continue;
        }

        move();
        drawRun();
        const uint32_t b0 = A->cycles_48mhz();
        A->blit_full();
        stats(A->cycles_48mhz() - b0);

        const uint32_t period = (uint32_t)g.frameMs * CYC_PER_MS;
        while (A->cycles_48mhz() - g.start < period)
            ;
    }

    const uint8_t cfg[CFG_LEN] = {
        CFG_MAGIC, (uint8_t)g.frameMs, (uint8_t)(g.frameMs >> 8), g.step
    };
    if (cfg[0] != g.cfg[0] || cfg[1] != g.cfg[1] || cfg[2] != g.cfg[2] || cfg[3] != g.cfg[3])
        A->cfg_save(cfg, CFG_LEN);
}
