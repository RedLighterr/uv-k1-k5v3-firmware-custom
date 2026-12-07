/* CSS Finder - CTCSS / DCS detector for the F4HWN Labs overlay apps.
 * Copyright 2026 TA6YCE, Apache License 2.0.
 *
 * Listens on the selected VFO and reports the CTCSS tone or DCS code of the
 * signal, with the frequency the chip measured for a CTCSS tone, the last
 * tones heard and how many times each was heard, and writes the selected one
 * to the VFO on exit.
 *
 * Detection is the BK4819's own CxCSS scan, as the firmware's R_CTCS / R_DCS
 * scan and range scanner use it (driver/bk4819.c, app/scanner.c): REG_51 in
 * scan mode (no TX sub-audio, automatic CTCSS/CDCSS bandwidth off), then every
 * 200 ms REG_69 bit 15 = 0 gives a 23-bit CDCSS word (REG_69/6A), REG_68 bit
 * 15 = 0 a CTCSS frequency word; the receiver is re-armed after each result.
 * A CTCSS tone counts after two equal readings, as the firmware's scanner
 * does; a DCS word must be a valid Golay code word. Every inverted DCS code
 * is, on the air, the same bit stream as a normal one (D023N = D047I): the
 * code is reported as the normal one, with its inverted alias. Results are
 * read only while the squelch is open.
 *
 * Keys: UP/DOWN select a tone in the list (UV-K1: LEFT/RIGHT) · MENU write
 * the selected tone to the VFO, RX and TX · * write it to TX only (repeater
 * access; RX unchanged) · 1 speaker on/off (saved) · 2 clear the list · EXIT
 * quit. A write leaves the app; the firmware applies it to the current VFO
 * and opens the main screen, as a keypad entry would.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../app_api.h"

/* ---- BK4819 ---- */
#define REG_0C      0x0Cu   /* <1> squelch open                                  */
#define REG_30      0x30u
#define REG_37      0x37u
#define REG_51      0x51u
#define REG_68      0x68u   /* <15> 0 = CTCSS found, <12:0> frequency word       */
#define REG_69      0x69u   /* <15> 0 = CDCSS found, <11:0> code word high 12    */
#define REG_6A      0x6Au   /* <11:0> code word low 12                           */
#define REG51_SCAN  0x0300u /* BK4819_SetScanFrequency: CxCSS TX off, CDCSS mode,
                               23 bit, automatic CDCSS / CTCSS bandwidth off     */
#define REG37_RX    0x1F0Fu /* BK4819_RX_TurnOn                                  */
#define REG30_RX    0xBFF1u /* BK4819_RX_TurnOn: VCO calib, RX link, AF DAC, disc,
                               PLL/VCO, RX DSP                                    */

/* ---- timing ---- */
#define LOOP_MS       50u
#define POLL_LOOPS    4u    /* a CSS reading every 200 ms (firmware: 210 ms)      */
#define REFRESH_LOOPS 10u   /* a redraw every 500 ms at least (RSSI, live fade)   */
#define BATT_LOOPS    100u  /* a battery sample every 5 s                         */
#define LIVE_MS       2000u /* the live result fades 2 s after the last reading   */
#define MSG_MS        2000u

/* ---- codes (dcs.h CODE_TYPE_*: the VFO's rx/tx_codetype values). Detection
 * only yields T_CTCSS and T_DCS; T_DCSI formats the inverted alias. ---- */
enum { T_NONE = 0, T_CTCSS = 1, T_DCS = 2, T_DCSI = 3 };
#define CTCSS_HITS  2u
#define CTCSS_TOL   50u     /* 5.0 Hz: nearest standard tone within this         */
#define HIST        4u
#define CFG_MAGIC   0xC5u

/* dcs.c: CTCSS_Options (0.1 Hz) and DCS_OptionsLow (bit 8 set from index 64) */
static const uint16_t CTCSS[50] = {
     670,  693,  719,  744,  770,  797,  825,  854,  885,  915,
     948,  974, 1000, 1035, 1072, 1109, 1148, 1188, 1230, 1273,
    1318, 1365, 1413, 1462, 1514, 1567, 1598, 1622, 1655, 1679,
    1713, 1738, 1773, 1799, 1835, 1862, 1899, 1928, 1966, 1995,
    2035, 2065, 2107, 2181, 2257, 2291, 2336, 2418, 2503, 2541
};
#define DCS_COUNT   104u
#define DCS_HI_FROM 64u
static const uint8_t DCS_LO[DCS_COUNT] = {
    0x13, 0x15, 0x16, 0x19, 0x1A, 0x1E, 0x23, 0x27,
    0x29, 0x2B, 0x2C, 0x35, 0x39, 0x3A, 0x3B, 0x3C,
    0x4C, 0x4D, 0x4E, 0x52, 0x55, 0x59, 0x5A, 0x5C,
    0x63, 0x65, 0x6A, 0x6D, 0x6E, 0x72, 0x75, 0x7A,
    0x7C, 0x85, 0x8A, 0x93, 0x95, 0x96, 0xA3, 0xA4,
    0xA5, 0xA6, 0xA9, 0xAA, 0xAD, 0xB1, 0xB3, 0xB5,
    0xB6, 0xB9, 0xBC, 0xC6, 0xC9, 0xCD, 0xD5, 0xD9,
    0xDA, 0xE3, 0xE6, 0xE9, 0xEE, 0xF4, 0xF5, 0xF9,
    0x09, 0x0A, 0x0B, 0x13, 0x19, 0x1A, 0x25, 0x26,
    0x2A, 0x2C, 0x2D, 0x32, 0x34, 0x35, 0x36, 0x43,
    0x46, 0x4E, 0x53, 0x56, 0x5A, 0x66, 0x75, 0x86,
    0x8A, 0x94, 0x97, 0x99, 0x9A, 0xAC, 0xB2, 0xB4,
    0xC3, 0xCA, 0xD3, 0xD9, 0xDA, 0xDC, 0xE3, 0xEC,
};

enum { MSG_NONE = 0, MSG_EMPTY, MSG_FAIL };

typedef struct { uint8_t type, code; uint16_t seen; } tone_t;

/* All the state in one struct (one base address in Thumb code); bytes first.
 * The loader zeroes the overlay at launch. */
static struct {
    uint8_t  prevKey, spk, sel, n, tick, poll, batt;
    uint8_t  cand, candHits;          /* CTCSS index waiting for confirmation   */
    uint8_t  liveType, liveCode, msg;
    bool     running, sq, redraw;
    bool     pinned;                  /* UP/DOWN chose a tone: keep it selected */
    uint16_t meas;                    /* last CTCSS frequency measured, 0.1 Hz  */
    const app_api_t *A;
    uint32_t liveAt, msgAt;           /* ticks_ms                               */
    tone_t   h[HIST];                 /* newest first                           */
    char     s[24];
} g;
#define A (g.A)

void *memset(void *d, int c, size_t n) { uint8_t *p = d; while (n--) *p++ = (uint8_t)c; return d; }
void *memcpy(void *d, const void *s, size_t n) { uint8_t *p = d; const uint8_t *q = s; while (n--) *p++ = *q++; return d; }

/* ---- formatting ---- */
static char *put(char *o, const char *s) { while (*s) *o++ = *s++; return o; }
/* v in 0.1 units -> "88.5" (no division: v < 4000) */
static char *putTenths(char *o, uint32_t v)
{
    uint32_t q = 0;
    while (v >= 10u) { v -= 10u; q++; }
    o = A->append_u32(o, q);
    *o++ = '.';
    *o++ = (char)('0' + v);
    return o;
}
/* "88.5 Hz" or "D023N" / "D023I" */
static char *putCode(char *o, uint8_t type, uint8_t code)
{
    if (type == T_CTCSS) return put(putTenths(o, CTCSS[code]), " Hz");
    uint16_t v = (uint16_t)(DCS_LO[code] | (code >= DCS_HI_FROM ? 0x100u : 0u));
    *o++ = 'D';
    *o++ = (char)('0' + ((v >> 6) & 7u));
    *o++ = (char)('0' + ((v >> 3) & 7u));
    *o++ = (char)('0' + (v & 7u));
    *o++ = type == T_DCSI ? 'I' : 'N';
    return o;
}

/* ---- decoding ---- */
/* nearest standard tone within CTCSS_TOL, else 0xFF (dcs.c DCS_GetCtcssCode) */
static uint8_t ctcssIndex(uint16_t f)
{
    uint8_t best = 0xFFu;
    uint16_t bestD = CTCSS_TOL;
    for (uint8_t i = 0; i < 50u; i++) {
        uint16_t d = f > CTCSS[i] ? (uint16_t)(f - CTCSS[i]) : (uint16_t)(CTCSS[i] - f);
        if (d < bestD) { bestD = d; best = i; }
    }
    return best;
}

/* the 23-bit Golay code word of a 12-bit data word (dcs.c DCS_CalculateGolay) */
static uint32_t golay(uint32_t cw)
{
    uint32_t w = cw;
    for (uint8_t i = 0; i < 12u; i++) {
        w <<= 1;
        if (w & 0x1000u) w ^= 0x08EAu;
    }
    return cw | ((w & 0x0FFEu) << 11);
}

/* the DCS index of a received 23-bit word, at any of its 23 rotations, else
 * 0xFF (dcs.c DCS_GetCdcssCode) */
static uint8_t dcsIndex(uint32_t code)
{
    for (uint8_t r = 0; r < 23u; r++) {
        if (((code >> 9) & 7u) == 4u && golay(code & 0xFFFu) == code) {
            const uint16_t v = (uint16_t)(code & 0x1FFu);
            for (uint8_t j = 0; j < DCS_COUNT; j++)
                if ((DCS_LO[j] | (j >= DCS_HI_FROM ? 0x100u : 0u)) == v) return j;
        }
        code = (code >> 1) | ((code & 1u) << 22);
    }
    return 0xFFu;
}

/* The inverted name of a normal DCS code: its complement is another normal
 * code word, rotated (host test: true for all 104 codes). */
static uint8_t dcsAlias(uint8_t j)
{
    const uint32_t w = golay((uint32_t)(DCS_LO[j] | (j >= DCS_HI_FROM ? 0x100u : 0u)) | 0x800u);
    return dcsIndex(~w & 0x7FFFFFu);
}

/* ---- results ---- */
static void rearm(void)
{
    A->bk_write(REG_30, 0);
    A->bk_write(REG_51, REG51_SCAN);
    A->bk_write(REG_37, REG37_RX);
    A->bk_write(REG_30, REG30_RX);
}

/* A confirmed tone: the live result; a new sighting (another tone, or the same
 * after it faded) goes to the top of the list with its count. */
static void found(uint8_t type, uint8_t code)
{
    const uint32_t now = A->ticks_ms();
    const bool same = g.liveType == type && g.liveCode == code && now - g.liveAt < LIVE_MS;
    g.liveType = type; g.liveCode = code; g.liveAt = now;
    g.redraw = true;
    if (same) return;

    uint8_t k = 0;
    while (k < g.n && !(g.h[k].type == type && g.h[k].code == code)) k++;
    tone_t t = { type, code, 0 };
    if (k < g.n) t = g.h[k];
    else if (g.n < HIST) g.n++;
    else k = HIST - 1u;                       /* the oldest makes room */
    if (t.seen < 999u) t.seen++;
    for (uint8_t i = k; i; i--) g.h[i] = g.h[i - 1u];
    g.h[0] = t;
    /* The selection follows the newest tone, unless UP/DOWN chose one: then
     * it stays on that tone as the list moves (the newest if it fell out). */
    if (!g.pinned || g.sel == k) g.sel = 0;
    else if (g.sel < k) g.sel++;
}

static void pollCss(void)
{
    const uint16_t hi = A->bk_read(REG_69);
    if (!(hi & 0x8000u)) {                    /* CDCSS */
        const uint32_t w = ((uint32_t)(hi & 0xFFFu) << 12) | (A->bk_read(REG_6A) & 0xFFFu);
        const uint8_t j = dcsIndex(w & 0x7FFFFFu);
        if (j != 0xFFu) found(T_DCS, j);
        g.candHits = 0;
        rearm();
        return;
    }
    const uint16_t lo = A->bk_read(REG_68);
    if (lo & 0x8000u) return;                 /* nothing yet: keep listening */
    /* (word * 4843) / 10000 in 0.1 Hz, as BK4819_GetCxCSSScanResult, with the
     * resident divider (quotient in the low word) */
    g.meas = (uint16_t)A->uidivmod((uint32_t)(lo & 0x1FFFu) * 4843u, 10000u);
    const uint8_t i = ctcssIndex(g.meas);
    if (i == 0xFFu) g.candHits = 0;
    else if (i != g.cand) { g.cand = i; g.candHits = 1; }
    else if (++g.candHits >= CTCSS_HITS) { g.candHits = CTCSS_HITS; found(T_CTCSS, i); }
    rearm();
}

/* ---- writing to the VFO (applied by the firmware after the app returns) ---- */
static void writeVfo(bool rxToo)
{
    if (!g.n) { g.msg = MSG_EMPTY; g.msgAt = A->ticks_ms(); return; }
    if (A->api_size < offsetof(app_api_t, vfo_stage) + sizeof(void *) ||
        !A->beam_get || !A->vfo_stage) {
        g.msg = MSG_FAIL; g.msgAt = A->ticks_ms(); return;
    }
    app_beam_channel_t ch;
    A->beam_get(&ch);
    const tone_t *t = &g.h[g.sel];
    ch.tx_codetype = t->type; ch.tx_code = t->code;
    if (rxToo) { ch.rx_codetype = t->type; ch.rx_code = t->code; }
    if (A->vfo_stage(&ch)) g.running = false;
    else { g.msg = MSG_FAIL; g.msgAt = A->ticks_ms(); }
}

/* ---- display ---- */
static void draw(void)
{
    char *o;
    const uint32_t now = A->ticks_ms();
    const bool live = g.liveType && now - g.liveAt < LIVE_MS;
    if (g.msg && now - g.msgAt >= MSG_MS) g.msg = MSG_NONE;

    A->display_clear();
    A->status_clear();
    A->print_inverse("CSS FINDER", 2, 0, true, true, 2u + 10u * 4u);
    A->print_tiny("YCE", 48, 1, true, true);
    if (g.spk) A->print_tiny("SPK", 64, 1, true, true);
    A->draw_battery();

    /* lines 0-1: the live result, big */
    o = live ? putCode(g.s, g.liveType, g.liveCode) : put(g.s, g.sq ? "NO TONE" : "----");
    *o = '\0';
    A->print_string(g.s, 0, 127, 0, 8);

    /* line 2: what it is, or a message */
    if (g.msg) o = put(g.s, g.msg == MSG_EMPTY ? "No tone to write" : "VFO write failed");
    else if (live && g.liveType == T_CTCSS) o = putTenths(put(g.s, "CTCSS  meas "), g.meas);
    else if (live) {                          /* "DCS  = D047I": the same code on the air */
        o = put(g.s, "DCS  = ");
        const uint8_t a = dcsAlias(g.liveCode);
        if (a != 0xFFu) o = putCode(o, T_DCSI, a);
    }
    else o = put(g.s, g.sq ? "Carrier, no tone" : "No signal");
    *o = '\0';
    A->print_normal(g.s, 0, 127, 2);

    /* y = 26-48: the last tones, the selected one marked */
    if (!g.n) A->print_tiny("MENU RX+TX   * TX ONLY", 0, 32, false, true);
    for (uint8_t i = 0; i < g.n; i++) {
        o = g.s;
        *o++ = i == g.sel ? '>' : ' ';
        *o++ = ' ';
        o = putCode(o, g.h[i].type, g.h[i].code);
        while (o < g.s + 15) *o++ = ' ';
        *o++ = 'x';
        o = A->append_u32(o, g.h[i].seen);
        *o = '\0';
        A->print_tiny(g.s, 0, (uint8_t)(26u + i * 6u), false, true);
    }

    /* y = 50: RSSI, then the frequency "145.50000" at the right */
    *put(A->append_i32(g.s, A->rssi_dbm()), "dBm") = '\0';
    A->print_tiny(g.s, 0, 50, false, true);
    o = A->append_u32(g.s, A->rx_freq());     /* 10 Hz units: the point before 5 digits */
    o[1] = '\0';
    for (uint8_t k = 0; k < 5u; k++, o--) o[0] = o[-1];
    o[0] = '.';
    uint8_t len = 0;
    while (g.s[len]) len++;
    A->print_tiny(g.s, (uint8_t)(128u - len * 4u), 50, false, true);

    A->blit_status();
    A->blit_full();
}

/* ---- input ---- */
static void handleKeys(void)
{
    const uint8_t key = A->get_key();
    if (key == APP_KEY_INVALID || key == g.prevKey) { g.prevKey = key; return; }
    g.prevKey = key;
    g.redraw = true;
    A->backlight_on();
    switch (key) {
    case APP_KEY_EXIT: g.running = false; break;
    /* raw keys: the list is spatial (UP is UP on K5, LEFT on K1) */
    case APP_KEY_UP:   if (g.sel) g.sel--; g.pinned = true; break;
    case APP_KEY_DOWN: if (g.sel + 1u < g.n) g.sel++; g.pinned = true; break;
    case APP_KEY_MENU: writeVfo(true); break;
    case APP_KEY_STAR: writeVfo(false); break;
    case APP_KEY_1:    g.spk ^= 1u; break;
    case APP_KEY_2:    g.n = 0; g.sel = 0; g.pinned = false; g.liveType = T_NONE; break;
    default: break;
    }
}

__attribute__((section(".text.entry"), used))
void app_main(const app_api_t *api)
{
    uint8_t c[2];
    A = api;
    g.prevKey = APP_KEY_INVALID;
    g.cand = 0xFFu;
    api->cfg_load(c, sizeof c);
    g.spk = (uint8_t)(c[0] == CFG_MAGIC && c[1] == 1u);

    api->backlight_on();
    api->set_af(APP_AF_FM);
    rearm();                                  /* CSS scan mode on the tuned VFO */

    g.running = true;
    g.redraw = true;
    while (g.running) {
        handleKeys();
        if (!g.running) break;
        g.sq = ((api->bk_read(REG_0C) >> 1) & 1u) != 0;
        api->audio_path(g.spk && g.sq);
        if (++g.poll >= POLL_LOOPS) {
            g.poll = 0;
            if (g.sq) pollCss();
            else g.candHits = 0;
        }
        if (++g.batt >= BATT_LOOPS) { g.batt = 0; api->battery_sample(); }
        if (++g.tick >= REFRESH_LOOPS) g.redraw = true;
        if (g.redraw) { g.redraw = false; g.tick = 0; draw(); }
        api->delay_ms(LOOP_MS);
        api->backlight_update();
    }

    api->audio_path(false);
    api->set_af(APP_AF_MUTE);
    c[0] = CFG_MAGIC; c[1] = g.spk;
    api->cfg_save(c, sizeof c);               /* the loader restores the radio registers */
}
