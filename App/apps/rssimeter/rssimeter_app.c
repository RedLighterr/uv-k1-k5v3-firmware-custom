/*
 * RSSI Meter — minimal overlay-app skeleton (radio tool).
 *
 * Shows the RX VFO frequency, the corrected RSSI in dBm, a bar and the peak.
 * Keys: MENU reset peak · EXIT / PTT quit.
 *
 * Rules of the overlay (see ../app_api.h):
 *   - code + rodata + data + bss <= 4 KiB, no libc (-nostdlib)
 *   - every firmware service goes through the api table
 *   - no division unless through api->idivmod (Cortex-M0+ has no divider)
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../app_api.h"

#define TICK_MS    100
#define DBM_FLOOR  (-141)
#define DBM_CEIL   (-53)
#define BAR_X0     4
#define BAR_X1     123
#define BAR_Y0     36
#define BAR_Y1     45

/* All state in one struct (cheaper on Thumb-1). The loader zeroes .bss. */
static struct {
    const app_api_t *api;
    int32_t dbm, peak;
    uint8_t prevKey;
    bool    running;
} g;
#define A (g.api)

/* The compiler may emit these for struct copies / zeroing. */
void *memset(void *p, int c, size_t n) { uint8_t *b = p; while (n--) *b++ = (uint8_t)c; return p; }
void *memcpy(void *d, const void *s, size_t n) { uint8_t *o = d; const uint8_t *i = s; while (n--) *o++ = *i++; return d; }

static char *put(char *o, const char *s) { while (*s) *o++ = *s++; return o; }

/* dBm -> bar width in px: (dbm - FLOOR) * 120 / 88 ~= x * 11 / 8, no division */
static int16_t barWidth(int32_t dbm)
{
    if (dbm <= DBM_FLOOR) return 0;
    if (dbm >= DBM_CEIL)  return BAR_X1 - BAR_X0;
    int32_t w = ((dbm - DBM_FLOOR) * 11) >> 3;
    return (int16_t)(w > BAR_X1 - BAR_X0 ? BAR_X1 - BAR_X0 : w);
}

static void draw(void)
{
    char s[20];

    A->display_clear();
    A->status_clear();
    A->print_inverse("RSSI", 2, 0, true, true, 20);
    A->draw_battery();

    /* frequency, as the main screen draws it (lines 0-1) */
    A->draw_frequency(A->rx_freq(), 16, 0);

    /* current dBm, big-ish (line 3) */
    *put(A->append_i32(s, g.dbm), " dBm") = '\0';
    A->print_bold(s, 0, 127, 3);

    /* bar (pixel rows BAR_Y0..BAR_Y1, i.e. line 4-5) */
    A->draw_rect(A->fb, BAR_X0, BAR_Y0, BAR_X1, BAR_Y1, true);
    int16_t w = barWidth(g.dbm);
    for (int16_t x = 0; x < w; x++)
        A->draw_line(A->fb, BAR_X0 + x, BAR_Y0 + 2, BAR_X0 + x, BAR_Y1 - 2, true);
    /* peak marker */
    int16_t px = BAR_X0 + barWidth(g.peak);
    A->draw_line(A->fb, px, BAR_Y0 - 2, px, BAR_Y1 + 2, true);

    /* footer (line 6) */
    *A->append_i32(put(s, "PK "), g.peak) = '\0';
    A->print_tiny(s, 2, 50, false, true);
    A->print_tiny("MENU:RST EXIT", 74, 50, false, true);

    A->blit_status();
    A->blit_full();
}

static void handleKeys(void)
{
    uint8_t key = A->get_key();
    if (key == APP_KEY_INVALID || key == g.prevKey) { g.prevKey = key; return; }
    g.prevKey = key;
    A->backlight_on();

    switch (key) {
    case APP_KEY_EXIT:
    case APP_KEY_PTT:  g.running = false;  break;
    case APP_KEY_MENU: g.peak = g.dbm;     break;
    default: break;
    }
}

__attribute__((section(".text.entry"), used))
void app_main(const app_api_t *api)
{
    A = api;
    g.prevKey = APP_KEY_INVALID;
    g.running = true;

    A->backlight_on();
    g.dbm = g.peak = A->rssi_dbm();

    while (g.running) {
        handleKeys();
        if (!g.running) break;

        g.dbm = A->rssi_dbm();
        if (g.dbm > g.peak) g.peak = g.dbm;

        draw();
        A->battery_sample();
        for (uint8_t i = 0; i < TICK_MS / 10; i++) { A->delay_ms(10); A->backlight_update(); }
    }
}
