// Exercise the runtime against a moving allocation and a stale drag target.
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#define CMM_RESIZE 1
#include "runtime.h"

dword *frame,frame_w;
int frame_h;
static long requested,committed,capacity;
static int fail_alloc,stale,placements;
qword cmm_ticks(void) { return 10; }
static long bytes(long size) { return (word)size*(size>>16)*4; }

long cmm_call(long sys,long op,long a,long b,long c) {
    if (sys==10 && op==50) {
        assert(a==(long)frame && b>=bytes(committed));
        if (fail_alloc) return -12;
        void *next=malloc(b);
        assert(next);
        if (capacity) memcpy(next,frame,b<capacity ? b : capacity);
        free(frame);
        capacity=b;
        return (long)next;
    }
    assert(sys==13);
    if (op==31) {
        assert(++placements==1 && bytes(a)==capacity);
        committed=a;
        return 0;
    }
    if (op==35) return 0;
    assert(op==99);
    if (a==7) {
        assert(c==(560|(406<<16)));
        return 0;
    }
    assert(a==8);
    if (!c) return requested;
    assert(c==requested && capacity>=bytes(c));
    if (stale) return -16;
    committed=c;
    return c;
}

int main(void) {
    EnableWindowResize(560,406);
    DefineAndDrawWindow(100,100,700,516,0,123,"A",0);
    long initial=committed;
    DefineHiddenButton(1,1,10,10,15);
    requested=1024|(710<<16);
    fail_alloc=1;
    assert(!cmm_resize_canvas() && cmm_retry_at==35);
    assert(committed==initial && frame[699+515*700]==123);
    fail_alloc=0;
    stale=1;
    assert(!cmm_resize_canvas() && cmm_retry_at==15);
    assert(capacity==bytes(initial) && frame[699+515*700]==123 && cmm_count==1);
    stale=0;
    assert(cmm_resize_canvas() && !cmm_retry_at && !cmm_count);
    assert(frame_w==1024 && frame_h==710);
    DefineAndDrawWindow(100,100,700,516,0,77,"B",0);
    assert(frame[1024*710-1]==77 && placements==1);
    requested=560|(406<<16);
    assert(cmm_resize_canvas() && capacity==bytes(requested));
    assert(frame_w==560 && frame_h==406);
    cmm_draw_grip();
    assert(frame[403*560+557]==0x788690);
    free(frame);
}
