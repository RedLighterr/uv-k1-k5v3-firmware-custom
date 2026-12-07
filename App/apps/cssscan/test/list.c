/* Host test: the tone list (frequency + tone) and the selection, with a fake
 * ticks_ms. */
#include <stdio.h>
#include <string.h>
#include "../cssscan_app.c"
#include "tables.h"
static uint32_t now;
static uint32_t ticks(void){ return now; }
static int bad;
static void show(const char *what, const char *want){
    char got[96], *o = got;
    for (uint8_t i = 0; i < g.n; i++)
        o += sprintf(o, "%s%u%c%u:%u", i ? " " : "", (unsigned)(g.h[i].f / 100u),
                     g.h[i].type == T_CTCSS ? 'C' : 'D', g.h[i].code, g.h[i].seen);
    sprintf(o, " sel=%u", g.sel);
    printf("%-36s %s\n", what, got);
    if (strcmp(got, want)) { printf("   expected %s\n", want); bad++; }
}
static void hear(uint32_t khz, uint8_t t, uint8_t c){ g.f = khz * 100u; found(t, c); }
int main(void){
    static app_api_t api; api.ticks_ms = ticks; A = &api;
    static tone_t hist[HIST]; g.h = hist;
    load_tables();
    now = 1000;  hear(145500, T_CTCSS, 8);  show("88.5 on 145.500",            "145500C8:1 sel=0");
    now += 200;  hear(145500, T_CTCSS, 8);  show("again, still live: no count", "145500C8:1 sel=0");
    now += 5000; hear(145500, T_CTCSS, 8);  show("after it faded: count 2",     "145500C8:2 sel=0");
    now += 5000; hear(145600, T_CTCSS, 8);  show("same tone, other freq: new",  "145600C8:1 145500C8:2 sel=0");
    g.sel = 1; g.pinned = true;             show("user selects 145.500",        "145600C8:1 145500C8:2 sel=1");
    now += 5000; hear(145700, T_DCS, 0);    show("D023 on 145.700, kept on 145.500", "145700D0:1 145600C8:1 145500C8:2 sel=2");
    now += 5000; hear(145800, T_CTCSS, 12); show("list full",                   "145800C12:1 145700D0:1 145600C8:1 145500C8:2 sel=3");
    now += 5000; hear(145900, T_CTCSS, 20); show("oldest (selected) drops",     "145900C20:1 145800C12:1 145700D0:1 145600C8:1 sel=0");
    now += 5000; hear(145600, T_CTCSS, 8);  show("145.600 re-heard: to the top", "145600C8:2 145900C20:1 145800C12:1 145700D0:1 sel=1");
    printf("list: %d errors\n", bad);
    return bad;
}
