/* Same parser and binary64 conversion as the guest, with host va_list. */
#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "formatter.h"

static int render_host(char *dst,size_t cap,const char *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    int n=_vsnprintf(_out_buffer,dst,cap,fmt,ap);
    va_end(ap);
    return n;
}
static uint64_t state=32064;
static uint64_t next_word(void) {
    state=state*6364136223846793005ULL+1442695040888963407ULL;
    return state^(state>>32);
}
int main(void) {
    static const unsigned prec[]={0,1,2,6,9,17,50,100,1074};
    static const char *flags[]={"","+#","-","0"," "};
    char fmt[32],actual[2048],expected[2048];
    for(unsigned i=0;i<12000;i++) {
        uint64_t bits=next_word();
        /* NaN sign spelling differs by libc. Cover special values in the guest. */
        while(((bits>>52)&2047)==2047) bits=next_word();
        double x;
        memcpy(&x,&bits,sizeof(x));
        unsigned f=next_word()%5,w=1+next_word()%39,p=next_word()%9,c=next_word()%6;
        snprintf(fmt,sizeof(fmt),"%%%s%u.%u%c",flags[f],w,prec[p],"fFgGeE"[c]);
        int n=snprintf(expected,sizeof(expected),fmt,x);
        int m=render_host(actual,sizeof(actual),fmt,x);
        if(n!=m || strcmp(actual,expected)) {
            fprintf(stderr,"%a %s expected %s got %s\n",x,fmt,expected,actual);
            return 1;
        }
    }
    /* A conforming host may normalize hexadecimal exponents differently.
       For normal values with no rounding carry, compare the exact output. */
    for(unsigned i=0;i<4096;i++) {
        uint64_t bits=next_word();
        bits=(bits&0x800fffffffffffffULL)|((1+next_word()%2046)<<52);
        double x;
        memcpy(&x,&bits,sizeof(x));
        snprintf(fmt,sizeof(fmt),"%%%s%u.%u%c",flags[next_word()%5],
                 (unsigned)(1+next_word()%39),13+(unsigned)(next_word()%10),i&1?'a':'A');
        int n=snprintf(expected,sizeof(expected),fmt,x);
        int m=render_host(actual,sizeof(actual),fmt,x);
        if(n!=m || strcmp(actual,expected)) {
            fprintf(stderr,"%a %s expected %s got %s\\n",x,fmt,expected,actual);
            return 1;
        }
    }
    puts("PASS 4096 hexadecimal binary64 formats vs host snprintf");
    puts("PASS 12000 binary64 formats vs host snprintf");
}
