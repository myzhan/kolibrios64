#include <math.h>
#include <assert.h>
#include <stdio.h>

#define CLOSE(a,b) assert(fabs((a)-(b))<1e-12)
typedef union { double d; unsigned long bits; } Number;
int main(void) {
    volatile unsigned long long u=0x8000000000000800ULL;
    volatile float f=(float)u;
    volatile double d=(double)u;
    volatile long double x=(long double)u;
    assert((unsigned long long)f==0x8000000000000000ULL);
    assert((unsigned long long)d==u && (unsigned long long)x==u);
    u=~0ULL;
    x=(long double)u;
    assert((unsigned long long)x==u);
    f=1.75f; d=1234.875; x=.5L;
    assert((unsigned long long)f==1 && (unsigned long long)d==1234 &&
           (unsigned long long)x==0);
    Number tiny,inf,nan,z;
    tiny.bits=1;
    inf.bits=0x7ff0000000000000UL;
    nan.bits=0x7ff8000000000000UL;
    int n;
    double ip;
    long double lp;
    unsigned short before,after;
    __asm__ volatile("fnstcw %0":"=m"(before));
    for(int i=0;i<32;i++) {
        assert(sqrt(144)==12);
        CLOSE(sin(M_PI_2),1);
        CLOSE(cos(M_PI),-1);
        CLOSE(tan(M_PI_4),1);
        CLOSE(atan(1),M_PI_4);
        CLOSE(atan2(-1,-1),-3*M_PI_4);
        CLOSE(asin(.5),M_PI/6);
        CLOSE(acos(-.5),2*M_PI/3);
        CLOSE(exp(1),M_E);
        CLOSE(log(M_E),1);
        CLOSE(log10(1000),3);
        assert(log2(.125)==-3);
        CLOSE(pow10(2),100);
        assert(pow2(-4)==.0625 && pow(-2,3)==-8);
        CLOSE(pow(9,.5),3);
        assert(fmod(-11,3)==-2 && fmod(ldexp(1,1000),3)==1);
        assert(modf(-2.25,&ip)==-.25 && ip==-2);
        assert(modfl(-3.75L,&lp)==-.75L && lp==-3);
        assert(ceil(-2.1)==-2 && floor(-2.1)==-3 && round(-2.5)==-3);
        CLOSE(sinh(asinh(-.75)),-.75);
        CLOSE(cosh(acosh(2.5)),2.5);
        CLOSE(tanh(atanh(.125)),.125);
        assert(hypot(3,4)==5);
    }
    __asm__ volatile("fnstcw %0":"=m"(after));
    assert(before==after);
    /* Exercise both ties, negative zero and all four x87 directions. */
    const int pos[] = {2,2,3,2}, neg[] = {-2,-3,-2,-2};
    for (int mode=0; mode<4; mode++) {
        unsigned short control=(before & ~0xc00) | (mode<<10);
        __asm__ volatile("fldcw %0"::"m"(control));
        assert(rint(2.5)==pos[mode] && rint(-2.5)==neg[mode]);
        __asm__ volatile("fnstcw %0":"=m"(after));
        assert(control==after);
    }
    __asm__ volatile("fldcw %0"::"m"(before));
    assert(rint(1.5)==2 && rint(-3.5)==-4);
    z.d=rint(-tiny.d);
    assert(z.bits==0x8000000000000000UL);
    assert(rint(inf.d)==inf.d && isnan(rint(nan.d)));
    assert(rint(0x1p53)==0x1p53);
    assert(frexp(tiny.d,&n)==.5 && n==-1073);
    assert(ldexp(.5,n)==tiny.d);
    assert(frexp(0,&n)==0 && n==0);
    assert(frexp(inf.d,&n)==inf.d && n==0);
    z.d=modf(-3,&ip);
    assert(z.bits==0x8000000000000000UL);
    assert(hypot(nan.d,inf.d)==inf.d);
    assert(hypot(3e300,4e300)/1e300>4.999);
    assert(pow(1,nan.d)==1 && pow(nan.d,0)==1);
    assert(pow(-2,.5)!=pow(-2,.5));
    assert(sqrt(-1)!=sqrt(-1));
    puts("math OK");
    return 0;
}
