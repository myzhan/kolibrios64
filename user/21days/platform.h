// Freestanding services for Maxim Grishin's 21 days.
using size_t=__SIZE_TYPE__;
using Byte=unsigned char;
using time_t=long;
#define NULL nullptr
#define ESCAPE_KEY 27
#define ENTER_KEY 13
extern "C" {
    long native_call(long,long,long,long,long),clock_ticks();
    int key_event();
    void present(int,int);
    const Byte *glyphs();
    unsigned *pixels;
}

#define GAME_MEMORY_ONLY
#include "game-platform.cpp"

static void *malloc(size_t n) { return allocate(n); }
static void free(void *p) { ::operator delete(p); }
static void *realloc(void *p,size_t n) {
    if(!p) return malloc(n);
    size_t old=static_cast<Block *>(p)[-1].size;
    if(old>=n) return p;
    void *next=malloc(n);
    memcpy(next,p,old);
    free(p);
    return next;
}
static unsigned rng;
static int rand() {
    rng=rng*214013u+2531011u;
    return (rng>>16)&32767;
}
static time_t time(time_t *) { return clock_ticks()/100; }
static int abs(int x) { return x<0 ? -x : x; }
// Unread message counts are bounded by elapsed game time.
static long floor(double x) { long n=(long)x; return n-(x<n); }

#include "strings64.h"
#include "console64.h"
