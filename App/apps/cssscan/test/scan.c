/* Host test: the scan stepping (wrap at the end, lockouts skipped, a range
 * typed in either order) and the range entry, with fake radio services. */
#include <stdio.h>
#include <string.h>
#include "../cssscan_app.c"
#include "tables.h"
static uint32_t vfo = 14550000u;                 /* 145.500 MHz, 10 Hz units */
static uint32_t rx(void){ return vfo; }
static uint32_t ticks(void){ return 0; }
static void bkw(uint8_t r, uint16_t v){ (void)r; (void)v; }
static uint64_t udiv(uint32_t n, uint32_t d){ return (uint64_t)(n % d) << 32 | (n / d); }
static char *apu(char *o, uint32_t u){ return o + sprintf(o, "%u", (unsigned)u); }
static int bad;
static void expectStr(const char *what, uint32_t f, const char *want){
    char b[16]; *putFreq(b, f) = 0;
    printf("%-40s %s%s\n", what, b, strcmp(b, want) ? "   <- WRONG" : "");
    if (strcmp(b, want)) { printf("   expected %s\n", want); bad++; }
}
static void expect(const char *what, uint32_t got, uint32_t want){
    printf("%-40s %u%s\n", what, (unsigned)got, got == want ? "" : "   <- WRONG");
    if (got != want) { printf("   expected %u\n", (unsigned)want); bad++; }
}
static void type(uint8_t item, const char *digits){
    g.nd = 0;
    for (const char *p = digits; *p; p++) g.dig[g.nd++] = *p;
    commitEdit(item);
}
int main(void){
    static app_api_t api; api.rx_freq = rx; api.ticks_ms = ticks; api.bk_write = bkw; api.uidivmod = udiv; api.append_u32 = apu;
    A = &api;
    static uint32_t locks[LOCKS]; g.lock = locks;
    load_tables();
    g.scan = true; g.reg30 = REG30_RX;

    rangeDefault();
    expect("default start = VFO - 1 MHz", g.lo, 14450000u);
    expect("default end   = VFO + 1 MHz", g.hi, 14650000u);

    type(M_START, "145");      expect("'145' = 145.000 MHz",           g.lo, 14500000u);
    type(M_END,   "145050");   expect("'145050' = 145.050 MHz",        g.hi, 14505000u);
    type(M_START, "1451");     expect("start > end: swapped, start",   g.lo, 14505000u);
    expect("                        end",                              g.hi, 14510000u);
    type(M_START, "145");      expect("start back to 145.000",         g.lo, 14500000u);
    type(M_END,   "145050");   expect("end 145.050",                   g.hi, 14505000u);
    type(M_END,   "435000");   expect("UHF on a VHF VFO: refused",     g.hi, 14505000u);
    expect("    and the message",                                      g.msg, MSG_BAND);

    type(M_START, "44600625"); expect("PMR on a VHF VFO: refused",      g.lo, 14500000u);
    /* PMR446 on a UHF VFO: channel 1 to 16, 12.5 kHz, 6.25 kHz off the raster */
    vfo = 44600625u;
    type(M_END,   "44619375"); expect("PMR end 446.19375",               g.hi, 44619375u);
    type(M_START, "44600625"); expect("PMR start 446.00625",             g.lo, 44600625u);
    expectStr("putFreq PMR 1",                  44600625u, "446.00625");
    expectStr("putFreq 145.5",                  14550000u, "145.50000");
    expectStr("putFreq 1300 MHz",              130000000u, "1300.00000");
    g.step = 3;                /* 12.5 kHz */
    tune(g.lo);
    for (unsigned ch = 2; ch <= 16; ch++) scanNext();
    expect("PMR: 15 steps reach channel 16",                           g.f, 44619375u);
    scanNext();                expect("    then back to channel 1",    g.f, 44600625u);

    vfo = 14550000u; g.lo = 14500000u; g.hi = 14505000u;
    tune(g.lo);
    uint32_t want[] = { 14501250u, 14502500u, 14503750u, 14505000u, 14500000u, 14501250u };
    for (unsigned i = 0; i < sizeof want / sizeof want[0]; i++) { scanNext(); expect("step / wrap", g.f, want[i]); }

    tune(14501250u);
    skipFreq(true);            expect("lock 145.0125: scanning again",  g.stopped, 0);
    scanNext();                expect("    the next batch steps to",   g.f, 14502500u);
    expect("    locks",                                                g.nLock, 1);
    tune(14500000u); scanNext(); expect("the locked one is skipped",   g.f, 14502500u);
    g.nLock = 0;

    printf("scan: %d errors\n", bad);
    return bad;
}
