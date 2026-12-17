// Bounds and ownership for the original zSea rotation routines.
#include "zsea-raw.h"
typedef unsigned char Byte;
typedef unsigned long Size;
typedef struct { unsigned magic,count,width,height; } Animation;
typedef struct { unsigned offset,x,y; unsigned short delay; Byte flags,key; } Frame;
extern long process_call(long,long);
extern void transform(const Byte *,Byte *,unsigned,unsigned,unsigned,unsigned);

static unsigned bytes_per_pixel(unsigned bits) {
    if(bits==15) return 2;
    if(bits==8 || bits==16 || bits==24 || bits==32 || bits==48 || bits==64) return bits/8;
    return 0;
}
static void swap(unsigned *a,unsigned *b) { unsigned old=*a; *a=*b; *b=old; }

// As in plugins/png/cnv_png.asm and plugins/convert/convert.asm, each row
// starts on a new byte and the first index is the most significant field.
static Size row_size(unsigned width,unsigned bits) {
    return ((Size)width*bits+7)/8;
}
static void packed(const Byte *src,Byte *dst,const RawHeader *h,unsigned direction) {
    unsigned w=h->width,height=h->height,bits=h->bits;
    unsigned mask=(1u<<bits)-1;
    Size stride=row_size(w,bits);
    Size pitch=direction<=2?row_size(height,bits):stride;
    for(unsigned y=0;y<height;y++) {
        for(unsigned x=0;x<w;x++) {
            Size at=(Size)x*bits;
            unsigned index=(src[at/8]>>(8-bits-(at&7)))&mask;
            unsigned u=direction==2 || direction==3?w-1-x:x;
            unsigned v=direction==1 || direction==4?height-1-y:y;
            if(direction<=2) swap(&u,&v);
            at=(Size)u*bits;
            dst[v*pitch+at/8]|=index<<(8-bits-(at&7));
        }
        src+=stride;
    }
}
static void copy(Byte *dst,const Byte *src,unsigned n) {
    for(unsigned i=0;i<n;i++) dst[i]=src[i];
}

// Size the complete output before touching the input. A quarter turn may
// change the number of padding bits and move all following RAW1 records.
static unsigned visit(Request *r,unsigned direction,Byte *output,unsigned limit) {
    Byte *raw=r->raw;
    unsigned length=r->length;
    if(!raw || length<44 || ((Size)raw&3)) return 0;
    Animation *a=(Animation*)raw;
    unsigned multi=a->magic==0x31574152;
    unsigned count=multi?a->count:1;
    if(multi && (!count || count>(length-16)/16 || !a->width || !a->height)) return 0;
    unsigned lower=multi?16+16*count:0;
    Size used=lower;
    if(output && multi) {
        if(used>limit) return 0;
        copy(output,raw,lower);
        Animation *target=(Animation*)output;
        if(direction<=2) swap(&target->width,&target->height);
    }
    for(unsigned i=0;i<count;i++) {
        Frame *f=multi?(Frame*)(raw+16)+i:0;
        unsigned start=f?f->offset:0;
        if((start&3) || start<lower || start>length-44) return 0;
        RawHeader *h=(RawHeader*)(raw+start);
        if(h->magic!=0x20574152 || !h->width || !h->height) return 0;
        if(f && (f->x>a->width || h->width>a->width-f->x ||
                 f->y>a->height || h->height>a->height-f->y)) return 0;
        if(h->pixels_offset<44 || h->pixels_offset>length-start ||
           h->pixels_size>length-start-h->pixels_offset || h->transparency_size) return 0;
        if(h->palette_size && (h->palette_offset<44 || h->palette_offset>h->pixels_offset ||
                              h->palette_size>h->pixels_offset-h->palette_offset)) return 0;
        unsigned bpp=bytes_per_pixel(h->bits);
        Size size=h->pixels_size;
        if(bpp) {
            if((Size)h->width*h->height!=size/bpp || size%bpp) return 0;
        } else {
            if((h->bits!=1 && h->bits!=2 && h->bits!=4) ||
               h->channels!=1 || h->depth!=h->bits ||
               row_size(h->width,h->bits)*h->height!=size) return 0;
            if(direction<=2) size=row_size(h->height,h->bits)*h->width;
        }
        lower=start+h->pixels_offset+h->pixels_size;
        Size offset=(used+3)&~3ul;
        Size next=offset+h->pixels_offset+size;
        if(next>limit) return 0;
        if(output) {
            while(used<offset) output[used++]=0;
            copy(output+offset,raw+start,h->pixels_offset);
            RawHeader *header=(RawHeader*)(output+offset);
            header->pixels_size=size;
            const Byte *src=raw+start+h->pixels_offset;
            Byte *dst=output+offset+h->pixels_offset;
            if(bpp) transform(src,dst,h->width,h->height,bpp,direction);
            else {
                for(unsigned j=0;j<size;j++) dst[j]=0;
                packed(src,dst,h,direction);
            }
            if(f) {
                Frame *target=(Frame*)(output+16)+i;
                target->offset=offset;
                if(direction==1 || direction==4) target->y=a->height-f->y-h->height;
                if(direction==2 || direction==3) target->x=a->width-f->x-h->width;
                if(direction<=2) swap(&target->x,&target->y);
            }
            if(direction<=2) swap(&header->width,&header->height);
        }
        used=next;
    }
    return used;
}
int START(Request *r,unsigned direction) {
    if(!r) return 1;
    if(direction<1 || direction>4) return r->status=1;
    unsigned bytes=visit(r,direction,0,~0u);
    if(!bytes) return r->status=1;
    long block=process_call(48,bytes);
    if(block<=0) return r->status=2;
    Byte *out=(Byte*)block;
    if(visit(r,direction,out,bytes)!=bytes) {
        process_call(49,block);
        return r->status=1;
    }
    if(bytes>r->length) r->raw=out;
    else {
        copy(r->raw,out,bytes);
        process_call(49,block);
    }
    r->length=bytes;
    return r->status=0;
}
