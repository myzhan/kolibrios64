#include "raster-bmp.h"
#include "raster-image.h"
static int load_file(const char *name) {
    int fd=OS(4,name,0,0,0);
    if(fd<0) return 0;
    long size=OS(7,fd,0,2,0);
    Byte h[54];
    int ok=0;
    if(size>=54 && OS(7,fd,0,0,0)==0 && read_exact(fd,h,sizeof(h))) {
        if (get16(h)==0xd8ff) {
            struct k64_decoded_image jpeg;
            unsigned long preserve=12UL*area+scratch_capacity;
            if (!k64_jpeg_file(fd,size,preserve,&jpeg,MAX_SIDE,MAX_PIXELS) &&
                !k64_install_image(&jpeg,16UL*jpeg.width*jpeg.height+28,preserve)) {
                arena=(Pixel *)jpeg.heap;
                install(jpeg.width,jpeg.height);
                copy_name(filename,name);
                status=0;
                ok=1;
            }
            goto close;
        }
        int png=get32(h)==0x474e5089 && get32(h+4)==0x0a1a0a0d;
        unsigned w=png?__builtin_bswap32(get32(h+16)):get32(h+18);
        unsigned ht=png?__builtin_bswap32(get32(h+20)):get32(h+22);
        if(!png && (int)ht<0) ht=0u-ht;
        if((png || get16(h)==0x4d42) && dimensions(w,ht)) {
            unsigned n=w*ht, offset=3*max(area,n);
            if(allocate(4UL*(offset+n)+28)) {
                Pixel *dest=arena+offset;
                ok=png?decode_png(fd,size,dest,w,ht)==0:read_bmp(fd,h,w,ht,dest,size);
                if(ok) {
                    memcpy(arena,dest,4*n); install(w,ht);
                    copy_name(filename,name); status=0;
                }
                allocate(16UL*area+28);
                scratch_capacity=area*4+28;
            }
        }
    }
close:
    OS(6,fd,0,0,0); return ok;
}
static int suffix(const char *s,const char *ext) {
    int n=count(s),k=count(ext);
    if(n<k) return 0;
    for(int i=0;i<k;++i) if((s[n-k+i]|32)!=(ext[i]|32)) return 0;
    return 1;
}
static int save_file(const char *name) {
    if(!suffix(name,".bmp") && !suffix(name,".png")) { status="Choose a .bmp or .png filename"; return 0; }
    if(OS(11,6,name,0,0)>=0) {
        int ok=suffix(name,".png")?encode_png(canvas,width,height)==0:write_bmp(canvas,width,height);
        if(ok && OS(11,8,0,0,0)==0) {
            copy_name(filename,name); status="Saved"; return 1;
        }
        OS(11,9,0,0,0);
    }
    status="Cannot save file"; return 0;
}
extern long image_item_size(unsigned index);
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
static void paste(void) {
    long items=OS(13,4,0,0,0);
    if(items<=0) return;
    long len=image_item_size(items-1);
    if(len<28 || len>8*1024*1024) return;
    if((unsigned long)len>scratch_capacity) {
        if(!allocate(12UL*area+len)) return;
        scratch_capacity=len;
    }
    Byte *buf=(Byte *)scratch();
    if(OS(13,5,items-1,buf,len)!=len) return;
    unsigned w=get32(buf+8),h=get32(buf+12);
    if(get32(buf)!=len || get32(buf+4)!=1 || !dimensions(w,h) ||
       get32(buf+16)!=24 || w*h*3+28!=(unsigned)len) return;
    int left=sel?x1:0,top=sel?y1:0;
    snapshot();
    for(int y=0;y<min(h,height-top);++y) for(int x=0;x<min(w,width-left);++x) {
        Byte *p=buf+28+3*(y*w+x);
        canvas[(top+y)*width+left+x]=p[0]|(p[1]<<8)|(p[2]<<16);
    }
}
