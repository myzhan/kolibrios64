#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <stdarg.h>
static char out[1536];
static int same(const char *expected,const char *fmt,...) {
    va_list ap;
    va_start(ap,fmt);
    int n=vsnprintf(out,sizeof(out),fmt,ap);
    va_end(ap);
    return n==strlen(expected) && !strcmp(out,expected);
}
#define CHECK(x) do { if(!(x)) { printf("format error %d\n%s\n",__LINE__,out); return 1; } } while(0)
int main(void) {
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
    CHECK(same("4.9406564584124654e-324","%.17g",v.d));
    v.bits=0x7fefffffffffffffUL;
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
