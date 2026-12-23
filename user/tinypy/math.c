/* Small libm surface for TinyPy's own std_modules/math. */
extern double sin(double),cos(double),atan2(double,double),log10(double),fmod(double,double);
extern double sqrt(double);
static double atan(double x) {return atan2(x,1);}
static double acos(double x) {return atan2(sqrt((1-x)*(1+x)),x);}
static double asin(double x) {return atan2(x,sqrt((1-x)*(1+x)));}
static double tan(double x) {return sin(x)/cos(x);}
static double exp(double x) {return positive_power(2.7182818284590452354,x);}
static double cosh(double x) {return (exp(x)+exp(-x))*.5;}
static double sinh(double x) {return (exp(x)-exp(-x))*.5;}
static double tanh(double x) {
    double u=exp(-2*fabs(x)),r=(1-u)/(1+u);
    return x<0 ? -r:r;
}
static double hypot(double x,double y) {
    x=fabs(x); y=fabs(y);
    if (x<y) {double t=x;x=y;y=t;}
    if (!x) return 0;
    y/=x;
    return x*sqrt(1+y*y);
}
static double floor(double x) {
    if (fabs(x)>=0x1p52 || __builtin_isnan(x)) return x;
    long i=(long)x;
    return i-(x<i);
}
static double ceil(double x) {return -floor(-x);}
static double modf(double x,double *whole) {
    *whole=x<0 ? ceil(x):floor(x);
    return x-*whole;
}
static double frexp(double x,int *power) {
    *power=0;
    if (!x || !__builtin_isfinite(x)) return x;
    while (fabs(x)<.5) {x*=2;--*power;}
    while (fabs(x)>=1) {x*=.5;++*power;}
    return x;
}
static double log(double x) {return log10(x)*2.302585092994045684;}
