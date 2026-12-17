#include <assert.h>
#include <stdio.h>
#include "../../user/img_transform/transform.h"

int main(void) {
    unsigned src[64*32],dst[64*32];
    for(unsigned i=0;i<64*32;i++) src[i]=i+1;
    Texture t={64,32,64,32,0,0,{{0,0},{64,0},{64,32},{0,32}},src,dst};
    transform(&t,0);
    for(int i=0;i<64*32;i++) assert(dst[i]==src[i]);
    t.p[0]=(Point){8,2};t.p[1]=(Point){61,5};
    t.p[2]=(Point){56,29};t.p[3]=(Point){3,26};
    Point q[5];
    target(&t,0,q);
    assert(q[0].x==5 && q[0].y==3 && q[2].x==58 && q[2].y==27);
    assert(q[4].x==32 && q[4].y==15);
    transform(&t,0);
    for(int y=0;y<32;y++) for(int x=0;x<64;x++)
        assert((dst[y*64+x]!=0)==(x>=5 && x<58 && y>=3 && y<27));
    // Full-size mapping of a skewed parallelogram against its affine map.
    t.p[0]=(Point){8,0};t.p[1]=(Point){64,4};
    t.p[2]=(Point){56,32};t.p[3]=(Point){0,28};
    transform(&t,1);
    for(int y=0;y<32;y++) for(int x=0;x<64;x++) {
        int a=(1024+56*(2*x+1)-16*(2*y+1))/128;
        int b=(4*(2*x+1)+56*(2*y+1))/128;
        assert(dst[y*64+x]==src[b*64+a]);
    }
    t.p[1]=t.p[0];t.p[2]=t.p[3];
    transform(&t,0);
    for(int i=0;i<64*32;i++) assert(!dst[i]);
    puts("PASS image transform identity, odd bounds, skew and zero width");
}
