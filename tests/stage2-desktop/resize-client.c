/* Drive the native canvas through an out-of-memory retry and a racing drag. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

static long native_call(long,long,long,long,long);
#include "../../user/common/resize.h"

static unsigned arena[1024*768+8];
static long allocated,target,acknowledged;
static int fail_growth,stale;
static long native_call(long syscall,long op,long a,long b,long c) {
    assert(syscall==13 && !b);
    if(op==57) {
        assert(a>=32 && (unsigned long)a<=sizeof arena);
        if(a>allocated && fail_growth) return -2;
        allocated=a;
        return (long)(intptr_t)arena;
    }
    assert(op==99);
    if(a==7) {
        assert(c==(400|(116<<16)));
        return 0;
    }
    assert(a==8);
    if(!c) return target;
    assert(allocated>=32+4L*(c&65535)*(c>>16));
    if(stale) {target=650|(321<<16);return -12;}
    assert(c==target);
    acknowledged=c;
    target=0;
    return c;
}
int main(void) {
    long base=create_canvas(23,500,326,400,116);
    assert(base==(long)(intptr_t)arena && frame==arena+8);
    long original=allocated;
    frame[500*326-1]=42;
    target=1024|(720<<16);
    fail_growth=1;
    assert(!resize_canvas() && retry_resize && !acknowledged && allocated==original);
    fail_growth=0;stale=1;
    assert(!resize_canvas() && retry_resize && !acknowledged && allocated==original);
    assert(client_width==500 && client_height==326 && frame[500*326-1]==42);
    stale=0;
    assert(resize_canvas() && !retry_resize && client_width==650 && client_height==321);
    assert(allocated==32+4*650*321);
    draw_grip();
    assert(frame[650*318+647]==0x788690);
    target=400|(116<<16);
    assert(resize_canvas() && allocated==32+4*400*116);
    assert(!resize_canvas() && !retry_resize);
    puts("PASS canvas allocation retry, stale resize, grip and shrink");
}
