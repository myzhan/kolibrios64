#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <stdarg.h>
static char out[1536];
extern double __floatundidf(unsigned long long);
extern unsigned long long __fixunsdfdi(double);
static int same(const char *expected,const char *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    int n=vsnprintf(out,sizeof(out),fmt,ap);
    va_end(ap);
    return n==strlen(expected) && !strcmp(out,expected);
}
#define CHECK(x) do { if(!(x)) { printf("format error %d\n%s\n",__LINE__,out); return 1; } } while(0)
int main(void) {
    CHECK(__floatundidf(0xc000000000000000ULL)==13835058055282163712.0);
    CHECK(__fixunsdfdi(13835058055282163712.0)==0xc000000000000000ULL);
    const int wide[]={0x4e2d,0x1f680,'!',0};
    CHECK(same("a 0x1234 c","%C 0x%lx %lc",L'a',0x1234UL,L'c'));
    CHECK(same("  \xe4\xb8\xad|\xe4\xb8\xad\xf0\x9f\x9a\x80  |\xc3\xa9", "%5.6ls|%-9.7S|%lc",wide,wide,0xe9));
    CHECK(snprintf(out,sizeof(out),"%lc",0xd800)<0);
    CHECK(snprintf(out,sizeof(out),"%C",0x110000)<0);
    CHECK(snprintf(out,sizeof(out),"a%lcb",0)==3 && !memcmp(out,"a\0b",4));
    CHECK(same("-9223372036854775808 ffffffffffffffff","%Ld %Lx",LONG_MIN,ULONG_MAX));
    CHECK(same("0x1.8p+0|0X1.2P-1|-0x0p+0","%a|%A|%a",1.5,0.5625,-0.0));
    CHECK(same("0x1.0p+0 0x1.2p+0 0x2.p+0","%.1a %.1a %#.0a",1.03125,1.09375,1.9375));
    CHECK(same("+0x0001.8p+0|0X1P+4   ","%+012.1a|%-9A",1.5,16.0));
    CHECK(same("0x8p-3 0XCP-3 0x1p+1","%La %LA %.0La",1.0L,1.5L,1.96875L));
    CHECK(same("0x8.000000000000001p-3","%La",0x1.0000000000000002p0L));
    CHECK(snprintf(NULL,0,"%.1074a",1.0)==1081);
    CHECK(same("345.358980","%f",345.35898));
    CHECK(same("2 4 0.12 0.38 10.00","%.0f %.0f %.2f %.2f %.2f",2.5,3.5,0.125,0.375,9.999));
    CHECK(same("-0000.00|+1.250E+01|0.0012|2e+06","%08.2f|%+.3E|%g|%.1g",-0.0,12.5,0.0012,1999999.0));
    CHECK(same("0.0001 1e-05 1.00 0.","%.1g %.1g %#.3g %#.0f",0.00009999,0.00001,1.0,0.1));
    CHECK(same("1a2b3c4d5e6f7g8h9i","%.0f%c%.0f%c%.0f%c%.0f%c%.0f%c%.0f%c%.0f%c%.0f%c%.0f%c",
        1.,'a',2.,'b',3.,'c',4.,'d',5.,'e',6.,'f',7.,'g',8.,'h',9.,'i'));
    CHECK(same("-9223372036854775808 18446744073709551615","%ld %lu",LONG_MIN,ULONG_MAX));
    CHECK(same("0x00002a  007 hi  ","%#08x %.*u %03d %-*.*s",42,0,0,7,4,2,"hide"));
    union { unsigned long bits; double d; } v;
    v.bits=1;
    CHECK(same("0x0.0000000000001p-1022","%a",v.d));
    CHECK(same("4.9406564584124654e-324","%.17g",v.d));
    v.bits=0x7fefffffffffffffUL;
    CHECK(same("0x1.fffffffffffffp+1023","%a",v.d));
    CHECK(same("1.7976931348623157e+308","%.17g",v.d));
    v.bits=0xfff0000000000000UL;
    CHECK(same("-INF","%F",v.d));
    v.bits++;
    CHECK(same("-nan","%g",v.d));
    CHECK(snprintf(NULL,0,"%.*f",1074,1.0)==1076);
    CHECK(snprintf(out,5,"%+08.2f",1.5)==8 && !strcmp(out,"+000"));
    FILE *f=fopen("/FMT.OUT","wb");
    CHECK(f && fprintf(f,"%0513d%c%.3f",7,0,1.25)==519 && !fclose(f));
    puts("format OK");
    return 0;
}
