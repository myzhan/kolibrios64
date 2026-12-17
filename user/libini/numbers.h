// SPDX-License-Identifier: LGPL-2.1-or-later
static int decimal(const char **p,unsigned *value,unsigned max) {
    const char *s=*p;
    unsigned v=0;
    while(*s>='0' && *s<='9') {
        unsigned digit=*s-'0';
        if(v>(max-digit)/10) return 0;
        v=v*10+digit;
        s++;
    }
    if(s==*p) return 0;
    *value=v;
    *p=s;
    return 1;
}
static int number(const char **p,int *out) {
    unsigned v,negative=**p=='-';
    *p+=negative;
    if(!decimal(p,&v,0x7fffffff+negative)) return 0;
    *out=negative?0u-v:v;
    return 1;
}
static int rgb(const char *p,int *out) {
    unsigned c=0;
    for(int i=0;i<3;i++) {
        unsigned channel;
        while(*p==' ' || *p=='\t') p++;
        if(!decimal(&p,&channel,255)) return 0;
        c=(c<<8)+channel;
        while(*p==' ' || *p=='\t') p++;
        if(i<2 && *p++!=',') return 0;
    }
    *out=c;
    return !*p;
}
static char *format_number(char *p,int n) {
    unsigned u=n;
    if(n<0) { *p++='-'; u=0u-u; }
    char digits[10];
    unsigned i=0;
    do { digits[i++]='0'+u%10; u/=10; } while(u);
    while(i) *p++=digits[--i];
    *p=0;
    return p;
}
static char *format_rgb(char *p,int n) {
    p=format_number(p,(n>>16)&255);
    *p++=',';
    p=format_number(p,(n>>8)&255);
    *p++=',';
    return format_number(p,n&255);
}
