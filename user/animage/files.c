#include "raster-bmp.h"
#include "raster-image.h"
typedef unsigned U;
enum { AREA=MAX_PIXELS };
#include "decode-raster.h"

extern int decode_editor_gif(int,long,const Byte *,Pixel *);
static int open_raster(int fd,unsigned long preserve,struct k64_decoded_image *image) {
    Byte header[13];
    long size=OS(7,fd,0,2,0);
    if(size<13 || OS(7,fd,0,0,0)<0 || !read_exact(fd,header,13)) return 0;
    if(get32(header)!=0x38464947) return decode_raster(fd,preserve,0,image);
    unsigned w=get16(header+6),h=get16(header+8);
    if(!dimensions(w,h)) return 0;
    long base=k64_image_resize(preserve+4UL*w*h);
    if(base<0) return 0;
    image->heap=(Byte *)base;
    image->pixels=(Pixel *)(base+preserve);
    image->width=w; image->height=h;
    return decode_editor_gif(fd,size,header,image->pixels);
}
static int load_file(const char *name) {
    int fd=OS(4,name,0,0,0);
    if(fd<0) return 0;
    /* A failed load must preserve even the full-sized pre-crop slots. */
    unsigned long preserve=16UL*stride+28;
    struct k64_decoded_image image;
    int ok=open_raster(fd,preserve,&image);
    OS(6,fd,0,0,0);
    if(!ok || k64_install_image(&image,16UL*image.width*image.height+28,preserve)) {
        k64_image_resize(preserve);
        return 0;
    }
    arena=(Pixel *)image.heap;
    install(image.width,image.height);
    copy_name(filename,name); status=0;
    return 1;
}
static int suffix(const char *s,const char *ext) {
    int n=count(s),k=count(ext);
    if(n<k) return 0;
    for(int i=0;i<k;++i) if((s[n-k+i]|32)!=(ext[i]|32)) return 0;
    return 1;
}
/* ANIMAGE palette.inc and bmplib.inc: assign indices on first encounter
 * before reversing scanlines. Store one index per pixel in the work slot
 * so that saving never changes the image or either undo slot. */
static int save_bmp(void) {
    unsigned short slots[512]={0};
    Byte *indices=(Byte *)scratch();
    unsigned colors=0;
    memset(palette,0,sizeof(palette));
    for(unsigned i=0;i<area;++i) {
        Pixel rgb=canvas[i]&0xffffff;
        unsigned hash=(rgb*2654435761u)>>23;
        while(slots[hash] && palette[slots[hash]-1]!=rgb) hash=(hash+1)&511;
        if(!slots[hash]) {
            if(colors==256) return write_bmp(canvas,width,height);
            palette[colors++]=rgb;
            slots[hash]=colors;
        }
        indices[i]=slots[hash]-1;
    }
    unsigned bits=colors<=2?1:colors<=16?4:8;
    unsigned pitch=(width*bits+31)/32*4,offset=54+(4u<<bits);
    Byte h[54]={0};
    h[0]='B'; h[1]='M'; put32(h+2,offset+height*pitch); put32(h+10,offset);
    put32(h+14,40); put32(h+18,width); put32(h+22,height); h[26]=1; h[28]=bits;
    put32(h+34,height*pitch);
    if(OS(11,7,h,sizeof(h),0)<0 || OS(11,7,palette,offset-54,0)<0) return 0;
    for(int y=height-1;y>=0;--y) {
        memset(row_bytes,0,pitch);
        for(int x=0;x<width;++x) {
            unsigned bit=x*bits;
            row_bytes[bit/8]|=indices[y*width+x]<<(8-bits-bit%8);
        }
        if(OS(11,7,row_bytes,pitch,0)<0) return 0;
    }
    return 1;
}
static int save_file(const char *name) {
    if(!suffix(name,".bmp") && !suffix(name,".png")) { status="Choose a .bmp or .png filename"; return 0; }
    if(OS(11,6,name,0,0)>=0) {
        int ok=suffix(name,".png")?encode_png(canvas,width,height)==0:save_bmp();
        if(ok && OS(11,8,0,0,0)==0) {
            copy_name(filename,name); status="Saved"; return 1;
        }
        OS(11,9,0,0,0);
    }
    status="Cannot save file"; return 0;
}
extern long image_count(unsigned long *);
extern long image_read(long,void *,unsigned long,unsigned long,long);
static int copy_selection(void) {
    if(!sel) return 0;
    Byte *buf=(Byte *)scratch();
    int w=x2-x1+1,h=y2-y1+1;
    unsigned bytes=w*h*3+28;
    memset(buf,0,28);
    put32(buf,bytes); put32(buf+4,1); put32(buf+8,w); put32(buf+12,h); put32(buf+16,24);
    Byte *dst=buf+28;
    for(int y=y1;y<=y2;++y) for(int x=x1;x<=x2;++x) {
        Pixel p=canvas[y*width+x]; *dst++=p; *dst++=p>>8; *dst++=p>>16;
    }
    return OS(13,6,buf,bytes,1)>=0;
}
/* menu_instruments.inc::ReadCB_Img walks backwards past text slots.
 * Query, validate and copy against a single revision. Stage only the
 * visible pixels before creating an undo entry, even for UHD sources. */
static void paste(void) {
    unsigned long revision;
    long items=image_count(&revision);
    for(long index=items-1;index>=0;--index) {
        long len=image_read(index,0,0,revision,-1);
        Byte header[28];
        if(len<0) break;
        if(len<31 || len>64*1024*1024) continue;
        if(image_read(index,header,28,revision,0)!=28) break;
        unsigned w=get32(header+8),h=get32(header+12),bits=get32(header+16);
        if(get32(header)!=len || get32(header+4)!=1 || !w || !h || w>65535 || h>65535 ||
           (bits!=24 && bits!=32) || 28UL+(bits/8UL)*w*h!=(unsigned long)len) continue;

        int left=sel?x1:0,top=sel?y1:0;
        int cols=min(w,sel?x2-x1+1:width),rows=min(h,sel?y2-y1+1:height);
        unsigned step=bits/8,row=cols*step;
        Byte *buf=(Byte *)scratch();
        if(cols==(int)w) {
            if(image_read(index,buf,row*rows,revision,28)!=row*rows) break;
        } else {
            int y;
            for(y=0;y<rows;++y) {
                if(image_read(index,buf+row*y,row,revision,28UL+step*w*y)!=row) break;
            }
            if(y!=rows) break;
        }
        snapshot();
        for(int y=0;y<rows;++y) for(int x=0;x<cols;++x) {
            Byte *p=buf+row*y+step*x;
            canvas[(top+y)*width+left+x]=p[0]|(p[1]<<8)|(p[2]<<16);
        }
        return;
    }
    status="No clipboard image";
}
