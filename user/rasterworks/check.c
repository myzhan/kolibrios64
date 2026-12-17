// Host checks for the library's layout, resampling and clipped writes.
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "rasterworks.h"
long native_call(long n,long op,long arg,long rdx,long r10) {
    (void)rdx; (void)r10;
    assert(n==10 && (op==48 || op==49));
    if(op==48) return (long)calloc(1,arg);
    free((void*)arg);
    return 0;
}
static unsigned expected;
long render_glyphs(void *buffer,const void *text,unsigned count,unsigned mode) {
    unsigned *p=buffer;
    unsigned scale=1+((mode>>24)&7);
    assert((mode>>28)==expected && (mode&(1<<27)));
    assert(p[0]==(count+1)*scale*8 && p[1]==scale*16);
    if(!*(const Byte*)text) return -1;
    for(unsigned y=0;y<p[1];y++) for(unsigned x=0;x<p[0]-8*scale;x++)
        p[2+y*p[0]+x]=~0u;
    return 0;
}
int main(void) {
    assert(strWidth(8,17)==64 && charsFit(65,17)==8 && !charsFit(15,1));
    assert(countUTF8Z("Aж中🙂",-1)==4);
    assert(countUTF8Z("Aж中🙂",5)==2);
    assert(countUTF8Z("A\x80\xc0\xaf\xed\xa0\x80Z",-1)==2);
    assert(countUTF8Z("A\0B",3)==1 && countUTF8Z("A",0)==0);
    char incomplete[]={-30,-126};
    assert(!countUTF8Z(incomplete,2));
    unsigned size=64*32*4;
    Canvas *canvas=malloc(8+size);
    canvas->width=64; canvas->height=32;
    memset(canvas->pixels,0xff,size);
    expected=1;
    Layout l=drawText(canvas,8,0,"x",1,0x80ff0000,0x90010010);
    assert(l.width==8 && l.start==48);
    Byte *p=canvas->pixels+(8*64+50)*4;
    assert(p[0]==127 && p[1]==127 && p[2]==255 && p[3]==255);
    assert(canvas->pixels[(8*64+47)*4]==255);
    expected=2;
    l=drawText(canvas,40*65536+10,31,"x\0y\0",2,0xff0000ff,0xe0021428);
    assert(l.width==10 && l.start==10);
    assert(!drawText(canvas,0,32,"x",1,0xff000000,0x20101).width);
    assert(!drawText(canvas,0,0,"",1,0xff000000,0x20010).width);
    assert(!drawText(canvas,0,0,"x",65,0xff000000,0x20010).width);
    expected=3;
    l=drawText(canvas,(3<<16)|61,16,"x",1,0xff000000,0x600300ff);
    assert(l.width==21 && l.start==11);
    for(unsigned i=0;i<256;i++)
        drawText(canvas,0,0,"x",1,0xff000000,(i<<24)|0x30000|((i%22)<<8)|(i+1)%256);
    free(canvas);
}
