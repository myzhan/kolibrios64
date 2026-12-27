/* Verify rounding using object representations so the compiler's literal
   conversion is not the oracle for its own runtime. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#define CHECK(x) do { if(!(x)) {printf("hexfloat error %d\n",__LINE__); return 1;} } while(0)
typedef union { double d; unsigned long bits; } D;
typedef union { float f; unsigned bits; } F;
typedef union { long double x; struct {unsigned long mant; unsigned short se;} raw; } X;

int main(void) {
    D d;
    F f;
    X x;
    char *end, buf[96];
    int n;
    d.d=strtod(" -0X1.8p+3!",&end);
    CHECK(d.d==-12 && *end=='!');
    d.d=strtod("0x1.00000000000008p0",0);
    CHECK(d.bits==0x3ff0000000000000UL);
    d.d=strtod("0x1.0000000000000800000000000001p0",0);
    CHECK(d.bits==0x3ff0000000000001UL);
    f.f=strtof("0x1.000001000000000001p0",0);
    CHECK(f.bits==0x3f800001);
    f.f=strtof("-0x1p-150",0);
    CHECK(f.bits==0x80000000);
    f.f=strtof("0x1.000001p-150",0);
    CHECK(f.bits==1);
    d.d=strtod("0x1.fffffffffffffp1023",0);
    CHECK(d.bits==0x7fefffffffffffffUL);
    errno=0;
    d.d=strtod("-0x1.fffffffffffff8p1023",0);
    CHECK(d.bits==0xfff0000000000000UL && errno==ERANGE);
    errno=0;
    d.d=strtod("0x1p-99999999999999999999!",&end);
    CHECK(!d.bits && errno==ERANGE && *end=='!');
    d.d=strtod("0x3p-1075",0);
    CHECK(d.bits==2);
    x.x=strtold("0x1p-16445",0);
    CHECK(x.raw.mant==1 && !x.raw.se);
    x.x=strtold("0x1.ffffffffffffffffp+0",0);
    CHECK(x.raw.mant==0x8000000000000000UL && x.raw.se==16384);
    x.x=strtold("0x1.fffffffffffffffep+16383",0);
    CHECK(x.raw.mant==~0UL && x.raw.se==32766);
    CHECK(snprintf(buf,sizeof(buf),"%La",x.x)>0);
    CHECK(strtold(buf,&end)==x.x && !*end);

    d.d=strtod("-INFINITY?", &end);
    CHECK(d.bits==0xfff0000000000000UL && *end=='?');
    d.d=strtod("NaN(tag_9)+",&end);
    CHECK(d.bits==0x7ff8000000000000UL && *end=='+');
    d.d=strtod("nan(tag!",&end);
    CHECK(d.bits==0x7ff8000000000000UL && *end=='(');
    CHECK(!strtod("0x.p3",&end) && *end=='x');
    CHECK(strtod("0x1.8p+",&end)==1.5 && *end=='p');
    char raw[6]={'0','x','3','p','-','1'};
    CHECK(strntold(raw,&end,6)==1.5L && end==raw+6);
    CHECK(strntold(raw,&end,5)==3 && end==raw+3);
    CHECK(sscanf("0x1p+4:0x1.8p1", "%6a:%lG%n",&f.f,&d.d,&n)==2);
    CHECK(f.f==16 && d.d==3 && n==14);
    FILE *file=tmpfile();
    CHECK(file!=0);
    CHECK(fputs("0x1.000001000000000001p0|0x1p-1074|0x.8p1;inf nan(a) 0x1p+!",file)>=0);
    rewind(file);
    CHECK(fscanf(file,"%A|%lf|%La",&f.f,&d.d,&x.x)==3);
    CHECK(f.bits==0x3f800001 && d.bits==1 && x.x==1 && fgetc(file)==';');
    CHECK(fscanf(file,"%*e %lA",&d.d)==1 && d.bits==0x7ff8000000000000UL);
    CHECK(fscanf(file,"%a",&f.f)==0 && fgetc(file)=='!');
    CHECK(!fclose(file));
    puts("hexfloat OK");
    return 0;
}
