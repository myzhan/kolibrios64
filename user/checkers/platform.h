// Native runtime for the KolibriOS NO_FILES build of Checkers.
using Byte=unsigned char;
using size_t=__SIZE_TYPE__;
using clock_t=long;
#define CLOCKS_PER_SEC 100
#define M_PI 3.14159265358979323846
#define INT_MAX 2147483647
#define INT_MIN (-INT_MAX-1)
#define NULL nullptr
#define assert(x) ((void)0)
extern "C" {
    long native_call(long,long,long,long,long),clock_ticks();
    int key_event();
    unsigned long pointer_state();
    void present(int,int);
    const Byte *glyphs();
    unsigned *pixels;
    double sin(double),cos(double);
}

#define GAME_MEMORY_ONLY
#include "game-platform.cpp"

static clock_t clock() { return clock_ticks(); }
static long time(void *) { return clock_ticks()^native_call(13,3,0,0,0); }
static unsigned seed;
static void srand(unsigned n) { seed=n; }
static int rand() {
    seed=seed*1103515245u+12345;
    return (seed>>16)&32767;
}
static double fabs(double x) { return __builtin_fabs(x); }
static double floor(double x) { long n=(long)x; return n-(n>x); }
static int abs(int x) { return x<0?-x:x; }
static bool isdigit(int x) { return x>='0' && x<='9'; }
static bool islower(int x) { return x>='a' && x<='z'; }
static int atoi(const char *s) {
    int n=0;
    while(isdigit(*s)) n=10*n+*s++-'0';
    return n;
}
static char *strcat(char *s,const char *suffix) {
    strcpy(s+strlen(s),suffix);
    return s;
}
static int memcmp(const void *a,const void *b,size_t n) {
    auto x=(const Byte *)a,y=(const Byte *)b;
    for(size_t i=0;i<n;i++) if(x[i]!=y[i]) return x[i]-y[i];
    return 0;
}
static int strncmp(const char *a,const char *b,size_t n) {
    while(n && *a && *a==*b) { a++; b++; n--; }
    return n ? (Byte)*a-(Byte)*b : 0;
}
static int strcmp(const char *a,const char *b) { return strncmp(a,b,~size_t(0)); }
static char *strncpy(char *dst,const char *s,size_t n) {
    for(size_t i=0;i<n;i++) dst[i]=*s?*s++:0;
    return dst;
}
void operator delete[](void *p,size_t) noexcept { ::operator delete(p); }
