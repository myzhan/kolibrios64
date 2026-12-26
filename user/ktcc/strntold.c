/* Adapted from KTCC libc.obj/source/stdlib/strntold.c.
   Copyright (C) 1994 DJ Delorie, see COPYING.DJ for details.
   Keep the field bound on every read. Accumulate significant digits before
   scaling so a long fractional prefix does not underflow prematurely. */
long double strntold(const char *s,char **end,size_t n) {
    if(end) *end=(char *)s;
    while(n && (*s==' ' || (*s>=9 && *s<=13))) { ++s; --n; }
    int negative=n && *s=='-';
    if(n && (*s=='+' || negative)) { ++s; --n; }
    long double value=0;
    long exponent=0;
    int fraction=0, digits=0, significant=0;
    while(n) {
        if(*s=='.' && !fraction) {
            fraction=1;
        } else if(*s>='0' && *s<='9') {
            digits=1;
            if(significant<19) {
                value=value*10+(*s-'0');
                if(value!=0) ++significant;
                exponent-=fraction;
            } else exponent+=1-fraction;
        } else break;
        ++s; --n;
    }
    if(!digits) return 0;
    if(n && (*s=='e' || *s=='E')) {
        const char *mark=s++;
        --n;
        int minus=n && *s=='-';
        if(n && (*s=='+' || minus)) { ++s; --n; }
        if(!n || *s<'0' || *s>'9') s=mark;
        else {
            long e=0;
            while(n && *s>='0' && *s<='9') {
                if(e<10000000000L) e=e*10+(*s-'0');
                ++s; --n;
            }
            exponent+=minus?-e:e;
        }
    }
    if(end) *end=(char *)s;
    if(value!=0) {
        int divide=exponent<0;
        if(divide) exponent=-exponent;
        /* Scaling in powers of two bounds work even for huge exponents. */
        long double factor=10;
        while(exponent) {
            if(exponent&1) {
                if(divide) value/=factor;
                else value*=factor;
            }
            exponent>>=1;
            if(exponent) factor*=factor;
        }
        if(value==0 || value==value/2) errno=34;
    }
    return negative?-value:value;
}
