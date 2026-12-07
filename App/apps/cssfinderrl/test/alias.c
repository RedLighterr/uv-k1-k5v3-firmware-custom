/* Host test: every DCS code has an inverted alias, both ways (D023N = D047I). */
#include <stdio.h>
#include "../cssfinderrl_app.c"
static unsigned oct(uint8_t j){ uint16_t v=DCS_LO[j]|(j>=64?0x100:0); return ((v>>6)&7)*100+((v>>3)&7)*10+(v&7); }
int main(void){
    int bad=0;
    for(uint8_t j=0;j<104;j++){
        uint8_t a=dcsAlias(j);
        if(a==0xFF || dcsAlias(a)!=j){ printf("j=%u alias %u back %u\n",j,a,a==0xFF?0xFF:dcsAlias(a)); bad++; }
        if(oct(j)==23||oct(j)==25||oct(j)==754) printf("D%03uN = D%03uI\n",oct(j),oct(a));
    }
    printf("alias: %d errors over 104 codes\n",bad);
    return bad;
}
