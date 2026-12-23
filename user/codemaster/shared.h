// CodeMaster imagek.inc and drawk.inc primitives. BMP rows are bottom-up.
typedef unsigned char Byte;
typedef struct { int offset,w,h,stride,bpp,bias; } Bitmap;
#include "images.h"
enum { BLACK=0, WHITE=0xffffff, GRAY=0x808080, RED=0xff0000 };
static const Byte *assets;
unsigned *pixels;
static unsigned seed;
static int rnd(int limit) {
    seed=seed*0x343fdu+0x269ec3u;
    return ((seed>>16)&32767)%limit;
}
static int iw(int id) { return images[id].w; }
static int ih(int id) { return images[id].h; }
static unsigned pixel(int id,int x,int y) {
    const Bitmap *im=images+id;
    const Byte *p=assets+im->offset+(im->h-y-1)*im->stride+x*im->bpp;
    if(im->bpp==1) p=assets+im->offset-1024+4*(*p);
    return p[0]|p[1]<<8|p[2]<<16;
}
static void dot(int x,int y,unsigned color) {
    if((unsigned)x<W && (unsigned)y<H) pixels[y*W+x]=color;
}
static void image(int id,int x,int y) {
    for(int j=0;j<ih(id);j++) for(int i=0;i<iw(id);i++)
        dot(x+i,y+j,pixel(id,i,j));
}
static void tint(int id,int x,int y,unsigned color,int flip) {
    for(int j=0;j<ih(id);j++) for(int i=0;i<iw(id);i++) {
        int a=pixel(id,i,j)&255;
        int dx=x+i,dy=y+(flip?ih(id)-j:j);
        if(!a || (unsigned)dx>=W || (unsigned)dy>=H) continue;
        a+=images[id].bias;
        if(a<=0) continue;
        if(a>255) a=255;
        unsigned *out=pixels+dy*W+dx;
        if(a==255 && images[id].bpp==3) { *out=color; continue; }
        unsigned result=0;
        for(int k=0;k<=16;k+=8) {
            int c=(color>>k)&255,b=(*out>>k)&255;
            result|=(b+(((c-b)*a)>>8))<<k;
        }
        *out=result;
    }
}
static void rect(int x,int y,int w,int h,unsigned color) {
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) dot(x+i,y+j,color);
}
static void outline(int x,int y,int w,int h,unsigned color) {
    rect(x,y,w,1,color);
    rect(x,y+h-1,w,1,color);
    rect(x,y,1,h,color);
    rect(x+w-1,y,1,h,color);
}
#ifdef GAME_binary
static void text(int x,int y,const char *s,unsigned color) {
    // Original 95-cell atlas, ASCII 32..127. Cell 63 means blank.
    static const Byte index[]={
        63,72,69,74,75,76,78,68,80,81,79,87,70,88,64,91,
        0,1,2,3,4,5,6,7,8,9,67,66,89,86,90,65,
        73,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,
        25,26,27,28,29,30,31,32,33,34,35,82,92,83,77,62,
        94,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,
        51,52,53,54,55,56,57,58,59,60,61,84,93,85,71,63};
    int start=x;
    (void)color;
    for(;*s;s++,x+=12) {
        if(*s=='\n') { x=start-12; y+=22; continue; }
        int c=index[*s-32];
        if(c==63) continue;
        for(int j=0;j<22;j++) for(int i=0;i<12;i++)
            dot(x+i,y+j,pixel(IMG_FONT,c*12+i,j));
    }
}
#endif
