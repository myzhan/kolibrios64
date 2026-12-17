/* QR Tool reads the same packed raster as the native KIV decoders.
 * Decode at source resolution. Only the GUI preview is resampled. */
typedef unsigned char Byte;
typedef unsigned int Pixel;
extern long native_call(long,long,long,long,long);
extern int decode_png(int,long,Pixel *,unsigned,unsigned);
extern __attribute__((visibility("hidden"))) Pixel qr_preview[];
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { MAX_SIDE=8192, MAX_AREA=4*1024*1024 };
static unsigned min(unsigned a,unsigned b) { return a<b?a:b; }
#include "raster-bmp.h"
#include "raster-image.h"

extern int k64_xbm_file(int,unsigned long,unsigned long,struct k64_decoded_image *);
extern int k64_tiff_file(int,unsigned long,unsigned long,struct k64_decoded_image *,unsigned,unsigned);
extern int k64_xcf_file(int,unsigned long,unsigned long,struct k64_decoded_image *,unsigned,unsigned);

static int fits(unsigned w,unsigned h) {
    return w && h && w<=MAX_SIDE && h<=MAX_SIDE && w*h<=MAX_AREA;
}

static Pixel *read_image(int fd,unsigned *dims) {
    long size=OS(7,fd,0,2,0);
    Byte header[54];
    if (size<8 || OS(7,fd,0,0,0) || !read_exact(fd,header,size<54?size:54)) return 0;
    unsigned magic=get32(header);
    int png=magic==0x474e5089 && get32(header+4)==0x0a1a0a0d;
    if (png || get16(header)==0x4d42) {
        if (size<54) return 0;
        unsigned w=png?__builtin_bswap32(get32(header+16)):get32(header+18);
        unsigned h=png?__builtin_bswap32(get32(header+20)):get32(header+22);
        if (!png && (int)h<0) h=0u-h;
        if (!fits(w,h)) return 0;
        long base=k64_image_resize(4UL*w*h);
        if (base<=0) return 0;
        Pixel *pixels=(Pixel *)base;
        if (png?decode_png(fd,size,pixels,w,h):!read_bmp(fd,header,w,h,pixels,size))
            return 0;
        dims[0]=w; dims[1]=h;
        return pixels;
    }
    struct k64_decoded_image im;
    int error;
    if (get16(header)==0xd8ff)
        error=k64_jpeg_file(fd,size,0,&im,MAX_SIDE,MAX_AREA);
    else if (magic==0x2a004d4d || magic==0x002a4949)
        error=k64_tiff_file(fd,size,0,&im,MAX_SIDE,MAX_AREA);
    else if (magic==0x706d6967 && get32(header+4)==0x66637820)
        error=k64_xcf_file(fd,size,0,&im,MAX_SIDE,MAX_AREA);
    else if (header[0]=='#' || header[0]=='/' || header[0]==' ' || header[0]=='\n')
        error=k64_xbm_file(fd,size,0,&im);
    else return 0;
    if (error || !fits(im.width,im.height) ||
        k64_install_image(&im,4UL*im.width*im.height,0)) return 0;
    dims[0]=im.width; dims[1]=im.height;
    return (Pixel *)im.heap;
}

/* Use independent 8-bit fractions for each axis, with both ends pinned.
 * Each lane of a pair has 16 bits, so channel products cannot overlap. */
static Pixel blend(Pixel a,Pixel b,unsigned t) {
    const Pixel pair=0xff00ff;
    Pixel rb=(a&pair)*(256-t)+(b&pair)*t;
    Pixel g=((a>>8)&255)*(256-t)+((b>>8)&255)*t;
    return (((rb+0x800080)>>8)&pair) | ((g+128)&0xff00);
}

Pixel *qr_image_read(const char *path,unsigned *dims) {
    int fd=OS(4,path,0,0,0);
    if (fd<0) return 0;
    Pixel *pixels=read_image(fd,dims);
    OS(6,fd,0,0,0);
    if (!pixels) {
        k64_image_resize(0);
        return 0;
    }
    unsigned w=dims[0],h=dims[1];
    for (unsigned y=0;y<256;y++) {
        unsigned fy=y*(h-1)*256/255, row=fy>>8;
        Pixel *a=pixels+row*w, *b=pixels+min(row+1,h-1)*w;
        for (unsigned x=0;x<256;x++) {
            unsigned fx=x*(w-1)*256/255, i=fx>>8, j=min(i+1,w-1);
            Pixel top=blend(a[i],a[j],fx&255), bottom=blend(b[i],b[j],fx&255);
            qr_preview[y*256+x]=blend(top,bottom,fy&255);
        }
    }
    return pixels;
}
