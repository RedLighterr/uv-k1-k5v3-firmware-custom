/* Host test: the tone list and the selection, with a fake ticks_ms. */
#include <stdio.h>
#include <string.h>
#include "../cssfinderrl_app.c"
static uint32_t now;
static uint32_t ticks(void){ return now; }
static void show(const char *what){
    printf("%-34s n=%u sel=%u |", what, g.n, g.sel);
    for(uint8_t i=0;i<g.n;i++) printf(" %c%u:%u", g.h[i].type==T_CTCSS?'C':'D', g.h[i].code, g.h[i].seen);
    printf("\n");
}
static void hear(uint8_t t, uint8_t c){ found(t,c); }
int main(void){
    static app_api_t api; api.ticks_ms=ticks; A=&api;
    now=1000; hear(T_CTCSS,8);  show("88.5 heard");
    now+=200; hear(T_CTCSS,8);  show("88.5 again, still live (no count)");
    now+=5000; hear(T_CTCSS,8); show("88.5 after fade (count 2)");
    now+=5000; hear(T_DCS,0);   show("D023 new -> selected (not pinned)");
    g.sel=1; g.pinned=true;     show("user selects 88.5 (pinned)");
    now+=5000; hear(T_CTCSS,12);show("100.0 new, 88.5 stays selected");
    now+=5000; hear(T_CTCSS,20);show("131.8 new (list full 4)");
    now+=5000; hear(T_CTCSS,30);show("171.3 new: oldest drops");
    now+=5000; hear(T_DCS,0);   show("D023 re-heard, still listed");
    now+=5000; hear(T_CTCSS,8); show("88.5 re-heard");
    /* invariants */
    return g.sel < g.n ? 0 : 1;
}
