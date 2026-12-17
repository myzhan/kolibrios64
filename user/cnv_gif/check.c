// Test parser and ownership with an isolated stand-in for the KIV LZW decoder.
// The QEMU companion exercises the real assembly code and compares all frames.
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "cnv_gif.c"
static int live,budget=-1,invalid;
long process_call(long op,long value) {
    if(op==48) {
        if(!budget) return -1;
        if(budget>0) budget--;
        live++;
        return (long)memset(malloc(value),0xad,value);
    }
    assert(op==49 && live>0);
    live--;
    free((void*)value);
    return 0;
}
int unpack(void *space,const Byte *src,const Byte *end,Byte *dst,unsigned pixels,unsigned n) {
    assert(space && src<end && n==2 && pixels==1);
    dst[0]=1;
    return invalid;
}
int main(void) {
    Byte input[8192]={'G','I','F','8','9','a',1,0,1,0,128};
    Byte block[]={44,0,0,0,0,1,0,1,0,0,2,2,0x4c,1,0};
    for(unsigned i=0;i<300;i++) memcpy(input+19+sizeof block*i,block,sizeof block);
    unsigned length=19+300*sizeof block+1;
    input[length-1]=59;
    Request r={.input=input};
    for(unsigned n=0;n<length;n++) {
        r.length=n;
        assert(START(&r)==1 && !r.raw && !live);
    }
    r.length=length;
    assert(!START(&r) && live==1);
    Animation *h=(void*)r.raw;
    assert(h->count==300);
    Frame *frame=(void*)(h+1);
    for(unsigned i=0;i<h->count;i++) {
        assert(frame[i].offset==16+16*300+1072*i);
        assert(r.raw[frame[i].offset+1068]==1);
    }
    process_call(49,(long)r.raw);
    invalid=1;
    assert(START(&r)==1 && !r.raw && !live);
    for(int i=0;i<=1;i++) {
        budget=i;
        assert(START(&r)==2 && !r.raw && !live);
    }
}
