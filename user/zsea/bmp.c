// Extended BMP path from zSea's Convert_plugin loader. Keep KIV's streaming
// reader for ordinary images. Decode compressed BMPs in CNV_BMP.K64 and
// translate the plugin's RAW result to the shared renderer's BGRX raster.
#include "raster-image.h"
#include "zsea-raw.h"
typedef unsigned char Byte;
typedef unsigned long Size;
typedef int (*Convert)(Request *);
extern long zsea_process(long,long,long);

static unsigned component(unsigned value,unsigned mask) {
    return ((value&mask)*255 + mask/2)/mask;
}

static void expand(const RawHeader *h,unsigned *out) {
    const Byte *base=(const Byte*)h;
    const Byte *pixels=base+h->pixels_offset;
    const unsigned *palette=(const unsigned*)(base+h->palette_offset);
    unsigned w=h->width,bits=h->bits;
    unsigned stride=(w*(bits==15?16:bits)+7)/8;
    for(unsigned y=0;y<h->height;y++,pixels+=stride) {
        for(unsigned x=0;x<w;x++) {
            unsigned rgb;
            if(bits<=8) {
                unsigned at=x*bits;
                unsigned index=(pixels[at/8]>>(8-bits-(at&7)))&((1u<<bits)-1);
                rgb=palette[index];
            } else if(bits<=16) {
                unsigned v=pixels[x*2]|pixels[x*2+1]<<8;
                unsigned green=bits==16?63:31;
                rgb=(component(v>>(bits-5),31)<<16)|(component(v>>5,green)<<8)|component(v,31);
            } else {
                const Byte *p=pixels+4*x;
                rgb=p[0]|p[1]<<8|p[2]<<16;
            }
            *out++=rgb&0xffffff;
        }
    }
}

int zsea_bmp_file(int fd,Size bytes,Size keep,struct k64_decoded_image *result,
                  unsigned max_side,unsigned max_pixels) {
    long lib=zsea_process(23,(long)"/LIB/CNV_BMP.K64",0);
    if(lib<=0) return -1;
    long header=zsea_process(29,lib,(long)"Check_Header");
    long start=zsea_process(29,lib,(long)"START");
    int status=-1;
    if(header<=0 || start<=0) goto close;
    Byte *heap=k64_read_image_file(fd,bytes,keep);
    if(!heap) goto close;
    Request r={.input=heap+keep,.length=bytes};
    if(((Convert)header)(&r) || ((Convert)start)(&r) || r.status || !r.raw) goto release;
    unsigned source_bits=r.input[28];
    RawHeader *raw=(RawHeader*)r.raw;
    unsigned width=raw->width,height=raw->height,bits=raw->bits;
    if(raw->magic!=0x20574152 || !width || !height || width>max_side || height>max_side ||
       (Size)width*height>max_pixels || raw->pixels_offset<44 ||
       (bits!=4 && bits!=8 && bits!=15 && bits!=16 && bits!=32)) goto release;
    if(bits<=8 && (raw->palette_offset!=44 || raw->palette_size!=4u<<bits ||
                   raw->pixels_offset!=44+raw->palette_size)) goto release;
    unsigned stride=(width*(bits==15?16:bits)+7)/8;
    if(raw->pixels_size!=(Size)stride*height) goto release;
    // No more reads from the file buffer. Reuse its space for the decoded
    // raster. The currently displayed image remains intact on failure.
    long address=k64_image_resize(keep+(Size)width*height*4);
    if(address<0) goto release;
    result->heap=(Byte*)address;
    result->pixels=(unsigned*)(result->heap+keep);
    result->width=width;
    result->height=height;
    result->bits=source_bits;
    expand(raw,result->pixels);
    status=0;
release:
    if(r.raw) zsea_process(49,(long)r.raw,0);
    if(status) k64_image_resize(keep);
close:
    zsea_process(25,lib,0);
    return status;
}
