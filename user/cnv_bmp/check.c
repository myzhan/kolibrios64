// Run under AddressSanitizer/UBSan with a nonzero mock process allocator.
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "cnv_bmp.c"
static int live,deny;
long process_call(long op,long value) {
    if(op==48) {
        if(deny) return -1;
        assert(!live++);
        return (long)memset(malloc(value),0x55,value);
    }
    assert(op==49 && live--==1);
    free((void*)value);
    return 0;
}
int main(void) {
    Byte src[72]={'B','M',[10]=62,[14]=40,[18]=1,[22]=1,[26]=1,[28]=1,
                  [61]=0xaa,[62]=128,[63]=0xff};
    Request r={.input=src};
    for(unsigned n=0;n<66;n++) {
        r.length=n;
        assert(START(&r)==1 && !r.raw && !live);
    }
    r.length=66;
    deny=1;
    assert(START(&r)==2 && !live);
    deny=0;
    assert(!START(&r) && r.raw[51]==0xaa && r.raw[52]==128);
    process_call(49,(long)r.raw);
    src[28]=8; src[30]=1; src[46]=2;
    // Exercise every first command with a bounded, truncated payload.
    for(unsigned n=62;n<=sizeof src;n++) for(unsigned i=0;i<=255;i++) {
        r.length=n;
        src[62]=0;
        src[63]=i;
        src[64]=src[65]=0;
        int code=START(&r);
        if(!code) {
            assert(i==1 && n>=64);
            process_call(49,(long)r.raw);
        } else assert(!r.raw);
        assert(!live);
    }
    src[62]=2;
    src[63]=1;
    src[65]=1;
    assert(START(&r)==1 && !live); // two-pixel run on a one-pixel row
    memset(src+18,0x7f,8);
    assert(START(&r)==1 && !live);
}
