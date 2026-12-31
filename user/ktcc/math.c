/* KTCC libc.obj/source/math, adapted from the i386 x87 routines.
   Copyright (C) 1994, 1995 DJ Delorie, see COPYING.DJ for details.
   The compiler handles the SysV ABI. Each asm block balances its x87
   stack and uses typed memory operands instead of i386 stack offsets. */
typedef union { double d; unsigned long u; } math_bits;
static double math_special(unsigned long bits) {
    math_bits v;
    v.u=bits;
    return v.d;
}
static int math_inf(double x) {
    math_bits v;
    v.d=x;
    return (v.u<<1)==0xffe0000000000000UL;
}
static double math_signed(double x,double sign) {
    math_bits v,s;
    v.d=x; s.d=sign;
    v.u=(v.u&0x7fffffffffffffffUL)|(s.u&0x8000000000000000UL);
    return v.d;
}

/* K64_X87_UNARY */

double log10(double x) {
    double y;
    __asm__("fldlg2; fldl %1; fyl2x; fstpl %0":"=m"(y):"m"(x));
    return y;
}
double atan2(double y,double x) {
    double r;
    __asm__("fldl %1; fldl %2; fpatan; fstpl %0":"=m"(r):"m"(y),"m"(x));
    return r;
}
double asin(double x) {return atan2(x,sqrt((1-x)*(1+x)));}
double acos(double x) {return atan2(sqrt((1-x)*(1+x)),x);}

double fmod(double x,double y) {
    double r;
    __asm__("fldl %2; fldl %1; 1: fprem; fnstsw %%ax; testb $4,%%ah; jnz 1b;"
            "fstpl %0; fstp %%st(0)":"=m"(r):"m"(x),"m"(y):"eax","cc");
    return r;
}

static double angle(double x) {
    /* Outside the x87 trig range the operand is left on the stack. */
    return fabs(x)>=9223372036854775808.0 ? fmod(x,2*M_PI) : x;
}
double sin(double x) {
    double y;
    x=angle(x);
    __asm__("fldl %1; fsin; fstpl %0":"=m"(y):"m"(x));
    return y;
}
double cos(double x) {
    double y;
    x=angle(x);
    __asm__("fldl %1; fcos; fstpl %0":"=m"(y):"m"(x));
    return y;
}
double tan(double x) {
    double y;
    x=angle(x);
    __asm__("fldl %1; fptan; fstp %%st(0); fstpl %0":"=m"(y):"m"(x));
    return y;
}

long double modfl(long double x,long double *whole) {
    unsigned short old, truncate;
    long double i;
    __asm__ volatile("fnstcw %0":"=m"(old));
    truncate=old|0xc00;
    __asm__ volatile("fldcw %2; fldt %1; frndint; fstpt %0; fldcw %3"
                     :"=m"(i):"m"(x),"m"(truncate),"m"(old));
    *whole=i;
    if(x==i) return ((unsigned char *)&x)[9]&128?-0.0L:0.0L;
    return x-i;
}
double modf(double x,double *whole) {
    math_bits v;
    v.d=x;
    int e=(int)((v.u>>52)&2047)-1023;
    if(e<0) { *whole=math_signed(0,x); return x; }
    if(e>=52) { *whole=x; return x!=x?x:math_signed(0,x); }
    v.u&=~((1UL<<(52-e))-1);
    *whole=v.d;
    return math_signed(x-v.d,x);
}
/* Follow the caller's x87 rounding direction. FRNDINT preserves
 * signed zero and raises inexact on non-integral finite inputs. */
double rint(double x) {
    double result;
    __asm__ volatile("fldl %1; frndint; fstpl %0":"=m"(result):"m"(x));
    return result;
}
double trunc(double x) {
    double i;
    modf(x,&i);
    return i;
}
double floor(double x) {
    double i;
    double f=modf(x,&i);
    return f<0?i-1:i;
}
double ceil(double x) {
    double i;
    double f=modf(x,&i);
    return f>0?i+1:i;
}

double ldexp(double x,int e) {
    double r;
    __asm__("fildl %2; fldl %1; fscale; fstpl %0; fstp %%st(0)"
            :"=m"(r):"m"(x),"m"(e));
    return r;
}
double frexp(double x,int *e) {
    if(x==0 || math_inf(x) || x!=x) { *e=0; return x; }
    if(fabs(x)<2.2250738585072014e-308) {
        double f=normalized_frexp(x*18014398509481984.0,e);
        *e-=54;
        return f;
    }
    return normalized_frexp(x,e);
}

double pow2(double x) {
    if(x>1024) return math_special(0x7ff0000000000000UL);
    if(x< -1075) return 0;
    double y;
    __asm__("fldl %1; fld %%st(0); frndint; fxch %%st(1); fsub %%st(1),%%st;"
            "f2xm1; fld1; faddp; fscale; fstpl %0; fstp %%st(0)"
            :"=m"(y):"m"(x));
    return y;
}
double exp(double x) {return pow2(x*M_LOG2E);}
double pow10(double x) {return pow2(x*3.32192809488736234787);}
double pow(double x,double y) {
    if(y==0 || x==1) return 1;
    if(x!=x || y!=y) return x+y;
    double a=fabs(x);
    if(math_inf(y)) {
        if(a==1) return 1;
        return (a>1)==(y>0)?math_special(0x7ff0000000000000UL):0;
    }
    int odd=fmod(fabs(y),2)==1;
    if(x==0 || math_inf(x)) {
        double r=y>0?a:1/a;
        return odd?math_signed(r,x):r;
    }
    if(x<0 && y!=floor(y)) return math_special(0x7ff8000000000000UL);
    double r=pow2(y*log2(a));
    return x<0 && odd?-r:r;
}
