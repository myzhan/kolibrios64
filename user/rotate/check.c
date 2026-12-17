// Exercise packed rotations and all byte boundaries without a guest machine.
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "rotate.c"
static int live,deny;
long process_call(long op,long value) {
    if(op==48) {
        if(deny) return -1;
        live++;
        return (long)memset(malloc(value),0xaa,value);
    }
    assert(op==49 && live>0);
    free((void*)value);
    live--;
    return 0;
}
void transform(const Byte *p,Byte *q,unsigned w,unsigned h,unsigned b,unsigned d) {
    (void)p;(void)q;(void)w;(void)h;(void)b;(void)d;
    abort(); // byte-aligned transforms are tested in QEMU
}
static unsigned pixel(Byte *p,unsigned w,unsigned b,unsigned x,unsigned y) {
    unsigned row=(w*b+7)/8;
    return p[y*row+x*b/8]>>(8-b-x*b%8)&((1u<<b)-1);
}
int main(void) {
    for(unsigned b=1;b<=4;b*=2) for(unsigned w=1;w<=19;w++)
    for(unsigned h=1;h<=17;h++) for(unsigned d=1;d<=4;d++) {
        unsigned size=((w*b+7)/8)*h;
        Byte *data=malloc(44+size);
        *(RawHeader*)data=(RawHeader){0x20574152,w,h,b,b,1,0,0,44,size,0,0};
        Byte src[180];
        for(unsigned i=0;i<size;i++) data[44+i]=src[i]=i*51+119;
        Request r={.raw=data,.length=43+size};
        assert(START(&r,d)==1 && !live);
        r.length++;
        deny=1;
        assert(START(&r,d)==2 && !live && r.raw==data);
        deny=0;
        assert(!START(&r,d));
        RawHeader *result=(void*)r.raw;
        unsigned nw=d<=2?h:w,nh=d<=2?w:h;
        assert(result->width==nw && result->height==nh && result->bits==b);
        assert(r.length==44+((nw*b+7)/8)*nh && result->pixels_size==r.length-44);
        for(unsigned y=0;y<nh;y++) for(unsigned x=0;x<nw;x++) {
            unsigned ix=d==1?y:d==2?w-1-y:d==3?w-1-x:x;
            unsigned iy=d==1?h-1-x:d==2?x:d==3?y:h-1-y;
            assert(pixel(r.raw+44,nw,b,x,y)==pixel(src,w,b,ix,iy));
        }
        if(r.raw!=data) process_call(49,(long)r.raw);
        free(data);
        assert(!live);
    }
}
