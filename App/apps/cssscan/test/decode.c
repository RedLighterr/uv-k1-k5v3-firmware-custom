/* Host test: CSS Finder decoders vs the firmware dcs.c logic (DCS words and
 * nearest CTCSS tone). */
#include <stdio.h>
#include "../cssscan_app.c"
#include "tables.h"

/* firmware reference (App/dcs.c), CodeType 2 = normal */
static uint16_t optRef(uint8_t j){ return DCS_LO[j] | (j >= 64u ? 0x100u : 0u); }
static uint32_t golayRef(uint32_t cw){ uint32_t w=cw; for(int i=0;i<12;i++){ w<<=1; if(w&0x1000) w^=0x08EA; } return cw|((w&0x0FFE)<<11); }
static uint32_t wordRef(int inv, uint8_t j){ uint32_t c=golayRef(optRef(j)+0x800u); return inv? c^0x7FFFFF : c; }
static uint8_t cdcssRef(uint32_t code){
    for(int i=0;i<23;i++){
        if(((code>>9)&7u)==4){ for(unsigned j=0;j<104;j++) if(optRef(j)==(code&0x1FF)) if(wordRef(0,j)==code) return j; }
        uint32_t s=code>>1; if(code&1u) s|=0x400000u; code=s;
    }
    return 0xFF;
}
static uint32_t rot(uint32_t c, int r){ while(r--) c=(c>>1)|((c&1u)<<22); return c; }

int main(void){
    load_tables();
    int bad=0, aliasN=0;
    for(uint8_t j=0;j<104;j++) for(int r=0;r<23;r++){
        uint32_t w=rot(wordRef(0,j),r);
        uint8_t a=dcsIndex(w), b=cdcssRef(w);
        if(a!=j || a!=b){ printf("normal j=%u r=%d got %u ref %u\n",j,r,a,b); bad++; }
        /* inverted: the app tries normal first, then the complement */
        uint32_t wi=rot(wordRef(1,j),r);
        uint8_t n=dcsIndex(wi & 0x7FFFFF);
        if(n!=0xFF){ if(r==0) aliasN++; }            /* also a valid normal code: DCS alias */
        else if(dcsIndex(~wi & 0x7FFFFF)!=j){ printf("inverted j=%u r=%d\n",j,r); bad++; }
    }
    printf("DCS: %d errors; %d of 104 inverted codes read as a normal alias\n", bad, aliasN);

    /* The CTCSS frequency uses the resident divider (uidivmod), the firmware's
     * exact (word * 4843) / 10000: nothing to compare on the host. */

    int cerr=0;
    for(uint16_t f=600; f<2600; f++){
        int best=0xFF, sm=50; for(int i=0;i<50;i++){ int d=f-CTCSS[i]; if(d<0)d=-d; if(sm>d){sm=d;best=i;} }
        if(ctcssIndex(f)!=best){ cerr++; if(cerr<5) printf("f=%u app %u ref %d\n",f,ctcssIndex(f),best); }
    }
    printf("CTCSS nearest: %d mismatches over 60.0-259.9 Hz\n", cerr);
    return bad||cerr;
}
