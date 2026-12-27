/* Build for the same x87 ABI as the guest. Compare all ten payload bytes
 * so that the sign of a zero and the bottom bit of a subnormal count. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <float.h>
#include "../../user/ktcc/strntold.c"

static unsigned long state=0x1064fec147e30;
static unsigned long step(void) {
    state=state*6364136223846793005UL+3571;
    return state;
}
int main(void) {
    _Static_assert(LDBL_MANT_DIG==64 && sizeof(long double)==16, "SysV x87");
    const int prec[3]={24,53,64}, limit[3]={180,1120,16500};
    for(int i=0;i<36000;i++) {
        char s[140],*t=s,*u,*v;
        if(step()>>63) *t++='-';
        *t++='0';
        *t++='x';
        int len=(step()>>32)%80+1,point=step()%(len+1);
        for(int j=0;j<len;j++) {
            if(j==point) *t++='.';
            *t++="0123456789abcdef"[step()>>60];
        }
        int n=i%3, e=(int)(step()%(2*limit[n]+1))-limit[n]-4*point;
        sprintf(t,"p%+d!",e);
        long double ref;
        if(n==0) ref=strtof(s,&u);
        else if(n==1) ref=strtod(s,&u);
        else ref=strtold(s,&u);
        long double got=fp_string(s,&v,(size_t)-1,prec[n]);
        if(u!=v || memcmp(&got,&ref,10)) {
            fprintf(stderr,"mismatch %s %d %La %La\n",s,prec[n],ref,got);
            return 1;
        }
    }
    puts("PASS 36000 hex conversions versus x86-64 system strtof, strtod, strtold");
}
