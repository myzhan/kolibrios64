// Check the native PixLib ABI and memory backend independently of the UI.
#include "pixlib.h"
#include <assert.h>
#include <stdlib.h>
#include <limits.h>
#include <stdio.h>

static unsigned geometry=320+(216<<16),frames,blocks;
unsigned client_size(void) {return geometry;}
long native_call(long n,long op,long p,long q,long ignored) {
    (void)ignored;
    if (n==13) {
        assert(op==155 && p==(1<<29) && q);
        frames++;
        return 0;
    }
    assert(n==10);
    if (op==48) {blocks++;return (long)calloc(1,p);}
    assert(op==49 && blocks);
    free((void*)p);
    blocks--;
    return 0;
}

static color_t pixel(pixmap_t *p,int x,int y) {
    return p->mapped[y*(p->pitch/4)+x];
}
int main(void) {
    assert(version==0x10001 && START(1));
    assert(!CreatePixmap(0,4,ARGB32,0) && !CreatePixmap(4,2049,ARGB32,0));
    assert(!CreatePixmap(8,8,0,0) && DestroyPixmap(SCR_PIXMAP)==-1);
    assert(LockPixmap(SCR_PIXMAP) && !ClearPixmap(SCR_PIXMAP,0xabc));
    assert(!frames && GetPixmapPitch(SCR_PIXMAP)==1280);
    geometry=401+(215<<16);
    assert(!START(1));
    assert(!UnlockPixmap(SCR_PIXMAP) && frames==1 && START(1));
    assert(GetPixmapPitch(SCR_PIXMAP)==408*4);
    pixmap_t *pool[64];
    for (int i=0;i<64;i++) {
        pool[i]=CreatePixmap(11,9,ARGB32,PX_MEM_LOCAL);
        assert(pool[i] && pool[i]->pitch==64 && !pool[i]->flags);
    }
    assert(!CreatePixmap(1,1,ARGB32,0));
    pixmap_t *a=pool[0],*b=pool[1];
    assert(!ClearPixmap(a,0x123456));
    assert(!DrawRect(a,-2,-3,9,8,0xabcdef,0xff000011));
    assert(pixel(a,0,0)==0xabcdef && pixel(a,6,0)==0xff000011 && pixel(a,7,0)==0x123456);
    assert(!Line(a,INT_MIN,INT_MIN,INT_MAX,INT_MAX,0x111));
    for (int k=0;k<9;k++) assert(pixel(a,k,k)==0x111);
    assert(!Line(a,5,INT_MAX,5,INT_MIN,0x222));
    for (int k=0;k<9;k++) assert(pixel(a,5,k)==0x222);
    assert(!Line(a,-80,0,-2,8,0));
    assert(!CreateHatch(-1,0,0) && !CreateHatch(6,0,0));
    brush_t *brush[256];
    for (int k=0;k<256;k++) assert((brush[k]=CreateHatch(k%6,0,1)));
    assert(!CreateMonoBrush(0,1,0,0));
    for (int k=0;k<256;k++) DestroyBrush(brush[k]);
    brush_t *mono=CreateMonoBrush(3,4,0x80808080,0x80808080);
    assert(!FillRect(a,0,0,11,9,mono,0));
    assert(pixel(a,0,0)==4 && pixel(a,8,8)==4 && pixel(a,7,7)==3);
    DestroyBrush(mono);
    assert(FillRect(a,0,0,1,1,mono,0)==-1);
    ClearPixmap(b,7);
    assert(!TransparentBlit(b,0,0,a,0,0,11,9,3));
    assert(pixel(b,0,0)==4 && pixel(b,1,0)==7);
    assert(!Blit(b,-2,-1,a,0,0,11,9));
    assert(pixel(b,6,0)==4 && pixel(b,0,0)==3 && pixel(b,10,8)==7);
    ClearPixmap(a,0xff0000ff);
    ClearPixmap(b,0x80ff0000);
    assert(!BlitAlpha(b,0,0,a,0,0,11,9,128) && pixel(b,1,1)==0xbf7e007f);
    assert(BlitAlpha(b,0,0,a,0,0,1,1,256)<0);
    for (int y=0;y<9;y++) for (int x=0;x<11;x++) a->mapped[y*16+x]=16*y+x;
    assert(!Blit(a,1,0,a,0,0,10,9) && pixel(a,10,0)==9);
    assert(!Blit(a,0,1,a,0,0,11,8) && pixel(a,10,8)==121);
    assert(!Blit(a,INT_MIN,INT_MIN,a,0,0,INT_MAX,INT_MAX));
    for (int i=0;i<64;i++) {
        assert(!DestroyPixmap(pool[i]));
        assert(DestroyPixmap(pool[i])==-1 && !LockPixmap(pool[i]));
    }
    assert(blocks==1); // Only the process screen is still live.
    puts("PASS PixLib clipping, pitch, pools, hatch, overlap, alpha and transparency");
}
