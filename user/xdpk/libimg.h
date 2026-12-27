/* XD Pascal LibImg bindings for the native KTCC Image ABI. The generator
 * embeds clayer/libimg.h here so Pascal programs need no installed C SDK. */
#ifndef XDPK_LIBIMG_H
#define XDPK_LIBIMG_H

typedef unsigned long size_t;
typedef unsigned uint32_t;
typedef unsigned long uint64_t;
typedef int int32_t;
typedef _Bool bool;
typedef void FILE;
#define true 1
#define false 0
#define NULL ((void *)0)
#define UINT32_MAX 0xffffffffu
#define SEEK_END 2
#define SEEK_SET 0
extern void *calloc(size_t,size_t),*realloc(void *,size_t),*memcpy(void *,const void *,size_t);
extern int snprintf(char *,size_t,const char *,...);
#ifndef XP_FILES
extern long k64_call6(long,long,long,long,long,long,long);
#endif
#ifndef XDPK_FILES_H
extern void *fopen(const char *,const char *);
extern int fclose(void *),fseek(void *,long,int),ferror(void *);
extern long ftell(void *);
extern size_t fread(void *,size_t,size_t,void *);
#endif

typedef struct { long handle; } ksys_dll_t;
static ksys_dll_t *_ksys_dlopen(const char *path) {
    ksys_dll_t *lib=malloc(sizeof *lib);
    if(!lib) return 0;
    lib->handle=k64_call(10,23,(long)path,0,0);
    if(lib->handle<0) { free(lib); return 0; }
    return lib;
}
static void *_ksys_dlsym(ksys_dll_t *lib,const char *name) {
    long p=k64_call(10,29,lib->handle,(long)name,0);
    return p>0 ? (void *)p : 0;
}
static void _ksys_dlclose(ksys_dll_t *lib) {
    k64_call(10,25,lib->handle,0,0);
    free(lib);
}
static void ksys_draw_bitmap_palette(void *pixels,unsigned x,unsigned y,unsigned w,unsigned h,
                                      unsigned depth,void *palette,unsigned offset) {
    if(!pixels || x>65535 || y>65535 || !w || !h || w>65535 || h>65535) return;
    k64_call6(13,154,(long)pixels,(w<<16)|h,(x<<16)|y,(long)palette,
              ((unsigned long)offset<<32)|depth);
}

/* XDPK_KTCC_LIBIMG */

typedef Image xp_timage;
typedef struct { int usedsize,backgroundcolor; } xp_timagedecodeoptions;
typedef int (*xp_tformatisfunction)(void *,int);
typedef Image *(*xp_tformatdecodefunction)(void *,int,xp_timagedecodeoptions *);
typedef void *(*xp_tformatencodefunction)(Image *,int,void *);
typedef struct {
    int formatid;
    xp_tformatisfunction isformat;
    xp_tformatdecodefunction decode;
    xp_tformatencodefunction encode;
    int capabilities;
} xp_tformatstableentry;

#define LIBIMG_FORMAT_GIF 4
#define IMAGE_BPP1 6
#define IMAGE_BPP8G 7
static int xp_img_format(void *file,int size) {
    unsigned char *p=file;
    if(!p || size<2) return 0;
    if(size>=8 && p[0]==137 && p[1]=='P' && p[2]=='N' && p[3]=='G' &&
       p[4]==13 && p[5]==10 && p[6]==26 && p[7]==10) return LIBIMG_FORMAT_PNG;
    if(p[0]=='B' && p[1]=='M') return LIBIMG_FORMAT_BMP;
    if(p[0]=='P' && p[1]>='1' && p[1]<='6') return LIBIMG_FORMAT_PNM;
    if(size>=6 && p[0]=='G' && p[1]=='I' && p[2]=='F' && p[3]=='8' &&
       (p[4]=='7' || p[4]=='9') && p[5]=='a') return LIBIMG_FORMAT_GIF;
    if(size>=3 && p[0]==255 && p[1]==216 && p[2]==255) return 6;
    return 0;
}
static int xp_img_is_img(void *file,int size) { return xp_img_format(file,size)!=0; }

static unsigned xp_img_bits(unsigned type) {
    return type==IMAGE_BPP1?1:type==8?2:type==9?4:(type==1 || type==IMAGE_BPP8G)?8:0;
}

/* Retain packed indices, including row padding. The palette shares the
 * pixel allocation so KTCC's layer and list destructors free it once. */
static Image *xp_img_create(unsigned w,unsigned h,unsigned type) {
    unsigned depth=xp_img_bits(type);
    if(!depth) return img_create(w,h,type);
    if(!w || !h || w>65535 || h>65535) return 0;
    size_t bytes=(size_t)((w*depth+7)/8)*h;
    size_t offset=(bytes+3)&~3UL;
    Image *img=calloc(1,sizeof *img);
    if(!img) return 0;
    img->Data=calloc(1,type==IMAGE_BPP8G?bytes:offset+(4u<<depth));
    if(!img->Data) { free(img); return 0; }
    if(type!=IMAGE_BPP8G) img->Palette=img->Data+offset/4;
    if(type==IMAGE_BPP1) img->Palette[0]=0xffffff;
    img->Width=w;
    img->Height=h;
    img->Type=type;
    return img;
}

/* LibImg pnm/pnm.asm (dunkaist, 2012, LGPL 2.1 or later). P1/P4 store
 * white as zero. P2/P5 have one byte per pixel and no palette. */
static int xp_pnm_space(unsigned c) { return c==' ' || (c>=9 && c<=13); }
static const unsigned char *xp_pnm_comment(const unsigned char *p,const unsigned char *end) {
    while(p<end && *p!='\r' && *p!='\n') p++;
    return p;
}
static int xp_pnm_number(const unsigned char **cursor,const unsigned char *end,int bit) {
    const unsigned char *p=*cursor;
    while(p<end) {
        if(*p=='#') p=xp_pnm_comment(p,end);
        else if(xp_pnm_space(*p)) p++;
        else break;
    }
    if(p==end || *p<'0' || *p>'9') return -1;
    int n=*p++-'0';
    if(!bit) {
        while(p<end && *p>='0' && *p<='9') {
            n=n*10+(*p++-'0');
            if(n>65535) return -1;
        }
        if(p<end && *p!='#' && !xp_pnm_space(*p)) return -1;
    }
    *cursor=p;
    return n;
}

static Image *xp_pnm_decode(const unsigned char *file,unsigned size) {
    const unsigned char *p=file+2,*end=file+size;
    if(p==end || (!xp_pnm_space(*p) && *p!='#')) return 0;
    int raw=file[1]>='4',kind=file[1]-(raw?'4':'1');
    int w=xp_pnm_number(&p,end,0);
    int h=xp_pnm_number(&p,end,0);
    int max=kind?xp_pnm_number(&p,end,0):1;
    if(w<=0 || h<=0 || max<=0) return 0;
    size_t samples=(size_t)w*h*(kind==2?3:1);
    size_t stride=(w+7)/8;
    if(raw) {
        /* Consume exactly the header delimiter. The first sample may
         * itself be whitespace, a NUL byte, or a '#' character. */
        if(p<end && *p=='#') p=xp_pnm_comment(p,end);
        if(p==end || !xp_pnm_space(*p)) return 0;
        if(*p++=='\r' && p<end && *p=='\n') p++;
        size_t length=kind?samples*(max>255?2:1):stride*h;
        if(length>(size_t)(end-p)) return 0;
    } else if(samples>(size_t)(end-p)) return 0;
    Image *img=xp_img_create(w,h,kind==0?IMAGE_BPP1:kind==1?IMAGE_BPP8G:IMAGE_BPP24);
    if(!img) return 0;
    unsigned char *out=(unsigned char *)img->Data;
    if(raw && !kind) memcpy(out,p,stride*h);
    else if(!kind) {
        for(int y=0;y<h;y++,out+=stride) for(int x=0;x<w;x++) {
            int bit=xp_pnm_number(&p,end,1);
            if(bit<0 || bit>1) goto invalid;
            out[x>>3]|=bit<<(7-(x&7));
        }
    } else {
        int channels=kind==2?3:1;
        for(size_t i=0;i<samples;i+=channels) for(int k=channels-1;k>=0;k--) {
            int v;
            if(raw) {
                v=*p++;
                if(max>255) v=(v<<8)|*p++;
            } else v=xp_pnm_number(&p,end,0);
            if(v<0 || v>max) goto invalid;
            out[i+k]=v*255/max;
        }
    }
    return img;
invalid:
    img_destroy(img);
    return 0;
}

/* pnm.inc defines Encode_PNM as two dwords, Size and Mode (raw=0,
 * ASCII=1). Default P6 output still uses the KTCC encoder. */
static void *xp_pnm_encode(Image *img,unsigned flags,void *specific) {
    unsigned w=img->Width,h=img->Height,type=img->Type;
    if(!img->Data || !w || !h || w>65535 || h>65535) return 0;
    unsigned *options=specific,plain=0;
    if(options) {
        /* A KTCC caller may pass a 32-bit option word in this slot.
         * K64 program pointers occupy addresses above the first 4 GiB. */
        if((size_t)options>UINT32_MAX && options[0]>=8 && options[1]<=1) plain=options[1];
        else if(flags&LIBIMG_ENCODE_STRICT_SPECIFIC) return 0;
    }
    int mono=type==IMAGE_BPP1,gray=type==IMAGE_BPP8G;
    if(!mono && !gray) {
        if(!plain) return img_encode(img,LIBIMG_FORMAT_PNM|(flags<<16),0);
        if(!k64_img_step(img) || (type==IMAGE_BPP32 && (flags&LIBIMG_ENCODE_STRICT_BIT_DEPTH))) return 0;
    }
    char header[32];
    int n=snprintf(header,sizeof header,mono?"P4\n%u %u\n":"P5\n%u %u\n255\n",w,h);
    if(n<=0 || n>=(int)sizeof header) return 0;
    header[1]=(plain?'1':'4')+(mono?0:gray?1:2);
    unsigned channels=mono || gray?1:3;
    size_t stride=mono?(w+7)/8:w;
    size_t limit=plain?(size_t)w*h*channels*(mono?2:4):stride*h;
    if(limit+n+plain>UINT32_MAX) return 0;
    unsigned char *data=malloc(n+limit+plain);
    if(!data) return 0;
    memcpy(data,header,n);
    unsigned char *p=data+n,*src=(unsigned char *)img->Data;
    if(!plain) memcpy(p,src,limit);
    else {
        unsigned line=0;
        for(unsigned y=0;y<h;y++) for(unsigned x=0;x<w;x++) {
            for(unsigned k=0;k<channels;k++) {
                unsigned v;
                if(mono) v=(src[y*stride+(x>>3)]>>(7-(x&7)))&1;
                else if(gray) v=src[y*stride+x];
                else v=src[((size_t)y*w+x)*(type==IMAGE_BPP32?4:3)+2-k];
                if(v>=100) *p++='0'+v/100;
                if(v>=10) *p++='0'+v/10%10;
                *p++='0'+v%10;
                if(++line==16 || (x+1==w && k+1==channels)) { *p++='\n'; line=0; }
                else *p++=' ';
            }
        }
        *p=0;
    }
    return data;
}

static unsigned *xp_img_raw(const char *path,void *file,unsigned size) {
    typedef struct { void *input; unsigned *raw; unsigned status,bytes; } Request;
    ksys_dll_t *lib=_ksys_dlopen(path);
    if(!lib) return 0;
    Request req={file,0,1,size};
    int (*decode)(Request *)=_ksys_dlsym(lib,"START");
    if(decode) decode(&req);
    _ksys_dlclose(lib);
    if(req.status) { free(req.raw); return 0; }
    return req.raw;
}
static Image *xp_img_indexed_png(void *file,unsigned size,unsigned depth) {
    unsigned *r=xp_img_raw("/LIB/CNV_PNG.K64",file,size);
    Image *img=0;
    if(r && r[0]==0x20574152 && r[1]<=65535 && r[2]<=65535 &&
       r[3]==depth && (r[4]&65535)==depth && r[5]==44 && r[6] && !(r[6]&3) &&
       r[6]<=(4u<<depth) && r[7]==44+r[6] && r[8]==((r[1]*depth+7)/8)*r[2]) {
        img=xp_img_create(r[1],r[2],depth==1?6:depth==2?8:depth==4?9:1);
        if(img) {
            memcpy(img->Palette,r+11,r[6]);
            memcpy(img->Data,(unsigned char *)r+r[7],r[8]);
        }
    }
    free(r);
    return img;
}

/* CNV_GIF returns one RAW1 allocation (user/common/zsea-raw.h). Each
 * rectangle has its own decoded indices and BGR palette, even for
 * interlaced frames or GIFs with local color tables. */
typedef struct {
    unsigned offset,x,y;
    unsigned short delay;
    unsigned char flags,key;
} xp_gif_rect;

static Image *xp_gif_frame(unsigned w,unsigned h,unsigned *canvas,unsigned bg,
                           xp_gif_rect *f,unsigned *r,int visible) {
    unsigned rw=r[1],rh=r[2],dispose=(f->flags>>2)&7;
    unsigned key=(f->flags&1)?f->key:256;
    unsigned *pal=r+11;
    unsigned char *indices=(unsigned char *)r+1068;
    Image *img=visible?xp_img_create(w,h,1):0;
    if(visible && !img) return 0;
    int direct=visible && rw==w && rh==h && key==256;
    if(direct) {
        for(unsigned i=0;i<256;i++) img->Palette[i]=pal[i]|0xff000000u;
        memcpy(img->Data,indices,w*h);
        if(!canvas) return img;
    }
    /* The canvas always holds the next frame's starting state. For
     * restore-previous it is left untouched, so consecutive restores
     * need no save buffers or special handling of zero-delay frames. */
    unsigned short slots[512]={0};
    unsigned used=0;
    for(unsigned y=0;y<h;y++) for(unsigned x=0;x<w;x++) {
        unsigned i=y*w+x,c=canvas?canvas[i]:bg;
        if(x-f->x<rw && y-f->y<rh) {
            unsigned idx=indices[(y-f->y)*rw+x-f->x];
            if(idx!=key) c=pal[idx]|0xff000000u;
            if(canvas && dispose!=3) canvas[i]=dispose==2?bg:c;
        }
        if(!img || direct) continue;
        if(img->Palette) {
            unsigned slot=(c*2654435761u)>>23;
            while(slots[slot] && img->Palette[slots[slot]-1]!=c) slot=(slot+1)&511;
            if(!slots[slot] && used<256) {
                img->Palette[used]=c;
                slots[slot]=++used;
            }
            if(slots[slot]) {
                ((unsigned char *)img->Data)[i]=slots[slot]-1;
                continue;
            }
            /* The merged palettes do not fit in BPP8I. Expand the
             * already composed prefix, then finish directly in BGR. */
            Image *rgb=img_create(w,h,IMAGE_BPP24);
            if(!rgb) { img_destroy(img); return 0; }
            unsigned char *p=(unsigned char *)rgb->Data;
            for(unsigned j=0;j<i;j++) {
                unsigned color=img->Palette[((unsigned char *)img->Data)[j]];
                *p++=color;
                *p++=color>>8;
                *p++=color>>16;
            }
            img_destroy(img);
            img=rgb;
        }
        unsigned char *p=(unsigned char *)img->Data+3*i;
        p[0]=c; p[1]=c>>8; p[2]=c>>16;
    }
    return img;
}

static Image *xp_img_gif(unsigned char *file,unsigned size,unsigned bg) {
    unsigned *a=xp_img_raw("/LIB/CNV_GIF.K64",file,size);
    if(!a) return 0;
    unsigned count=a[1],w=a[2],h=a[3];
    unsigned *canvas=0;
    Image *first=0,*last=0;
    xp_gif_rect *frames=(xp_gif_rect *)(a+4);
    size_t offset=16+(size_t)count*sizeof *frames;
    if(a[0]!=0x31574152 || !count || offset>UINT32_MAX ||
       !w || !h || w>65535 || h>65535 || w*h>=0x4000000) goto fail;
    /* Like the original LibImg, a transparent initial frame overrides
     * the global background index with the requested color or white. */
    if(!(frames[0].flags&1) && (file[10]&128) && file[11]<(2u<<(file[10]&7)) &&
       size>=16+3u*file[11]) {
        unsigned char *color=file+13+3*file[11];
        bg=(color[0]<<16)|(color[1]<<8)|color[2];
    }
    if(count>1) {
        canvas=malloc((size_t)w*h*4);
        if(!canvas) goto fail;
        for(unsigned i=0;i<w*h;i++) canvas[i]=bg;
    }
    for(unsigned i=0;i<count;i++) {
        xp_gif_rect *f=frames+i;
        if(f->offset!=offset) goto fail;
        unsigned *r=(unsigned *)((unsigned char *)a+offset);
        if(r[0]!=0x20574152 || !r[1] || !r[2] || r[1]>w || r[2]>h ||
           f->x>w-r[1] || f->y>h-r[2] || r[3]!=8 || r[4]!=0x10008 ||
           r[5]!=44 || r[6]!=1024 || r[7]!=1068 || r[8]!=r[1]*r[2]) goto fail;
        offset=(offset+1068+r[8]+3)&~3UL;
        int visible=f->delay || i+1==count;
        Image *img=xp_gif_frame(w,h,canvas,bg,f,r,visible);
        if(!visible) continue;
        if(!img) goto fail;
        img->Delay=f->delay;
        img->Previous=last;
        if(last) last->Next=img;
        else first=img;
        last=img;
    }
    if(first->Next) first->Flags|=1;
    free(canvas);
    free(a);
    return first;
fail:
    img_destroy(first);
    free(canvas);
    free(a);
    return 0;
}
static Image *xp_img_decode(void *file,int size,xp_timagedecodeoptions *options) {
    int fmt=xp_img_format(file,size);
    if(fmt==LIBIMG_FORMAT_PNM) return xp_pnm_decode(file,size);
    if(fmt==LIBIMG_FORMAT_GIF) return size<13?0:xp_img_gif(file,size,
        options && options->usedsize>=8 ? options->backgroundcolor : 0xffffff);
    if(!fmt || size<33) return 0;
    unsigned char *p=file;
    if(fmt==LIBIMG_FORMAT_PNG && p[25]==3) {
        unsigned depth=p[24];
        if(depth!=1 && depth!=2 && depth!=4 && depth!=8) return 0;
        return xp_img_indexed_png(file,size,depth);
    }
    unsigned bg=options && options->usedsize>=8 ? options->backgroundcolor : 0;
    return img_decode(file,size,bg);
}
static Image *xp_img_convert(Image *src,Image *dst,unsigned type,unsigned flags,unsigned param) {
    if(!src || !src->Data) return 0;
    unsigned depth=xp_img_bits(src->Type);
    int gray=type==IMAGE_BPP8G,mono=type==IMAGE_BPP1;
    if(!depth && !gray && !mono) return img_convert(src,dst,type,flags,param);
    if(depth && src->Type!=IMAGE_BPP8G && !src->Palette) return 0;
    if(!depth && !k64_img_step(src)) return 0;
    if(!gray && !mono && type!=IMAGE_BPP24 && type!=IMAGE_BPP32) return 0;
    if(!dst) dst=xp_img_create(src->Width,src->Height,type);
    if(!dst || !dst->Data || src==dst || dst->Type!=type ||
       dst->Width!=src->Width || dst->Height!=src->Height) return 0;
    if(mono) {
        if(!dst->Palette) return 0;
        dst->Palette[0]=0xffffff;
        dst->Palette[1]=0;
    }
    unsigned step=src->Type==IMAGE_BPP32?4:3;
    unsigned stride=depth?(src->Width*depth+7)/8:src->Width*step;
    unsigned char *out=(unsigned char *)dst->Data;
    for(unsigned y=0;y<src->Height;y++) {
        unsigned char *row=(unsigned char *)src->Data+y*stride;
        for(unsigned x=0;x<src->Width;x++) {
            unsigned c;
            if(depth) {
                unsigned bit=x*depth;
                unsigned idx=(row[bit>>3]>>(8-depth-(bit&7)))&((1u<<depth)-1);
                c=src->Type==IMAGE_BPP8G?idx*0x010101:src->Palette[idx];
            } else {
                unsigned char *p=row+x*step;
                c=p[0]|(p[1]<<8)|(p[2]<<16);
            }
            if(gray || mono) {
                unsigned v=((c&255)+((c>>8)&255)+((c>>16)&255))/3;
                if(gray) *out++=v;
                else {
                    if(!(x&7)) *out++=0;
                    if(v<127) out[-1]|=128>>(x&7);
                }
            } else {
                *out++=c;
                *out++=c>>8;
                *out++=c>>16;
                if(type==IMAGE_BPP32) *out++=255;
            }
        }
    }
    return dst;
}
static int xp_img_count(Image *img) { return img_count(img); }
static int xp_img_destroy(Image *img) { return img_destroy(img); }
static void xp_img_to_rgb2(Image *img,void *output) {
    if(!img || !output) return;
    if(!xp_img_bits(img->Type)) { img_to_rgb2(img,output); return; }
    Image *tmp=xp_img_convert(img,0,IMAGE_BPP24,0,0);
    if(tmp) { img_to_rgb2(tmp,output); img_destroy(tmp); }
}
static void *xp_img_encode(Image *img,int common,void *specific) {
    if(!img) return 0;
    int pnm=(common&255)==LIBIMG_FORMAT_PNM;
    if(pnm && (img->Type==IMAGE_BPP1 || img->Type==IMAGE_BPP8G || !xp_img_bits(img->Type)))
        return xp_pnm_encode(img,(unsigned)common>>16,specific);
    if(!xp_img_bits(img->Type)) return img_encode(img,common,specific!=0);
    if((common>>16)&LIBIMG_ENCODE_STRICT_BIT_DEPTH) return 0;
    Image *tmp=xp_img_convert(img,0,IMAGE_BPP24,0,0);
    if(!tmp) return 0;
    void *file=pnm?xp_pnm_encode(tmp,(unsigned)common>>16,specific):img_encode(tmp,common,specific!=0);
    img_destroy(tmp);
    return file;
}
static void xp_img_draw(Image *img,unsigned x,unsigned y,unsigned w,unsigned h,unsigned sx,unsigned sy) {
    if(!img) return;
    if(!xp_img_bits(img->Type)) { img_draw(img,x,y,w,h,sx,sy); return; }
    Image *tmp=xp_img_convert(img,0,IMAGE_BPP24,0,0);
    if(tmp) { img_draw(tmp,x,y,w,h,sx,sy); img_destroy(tmp); }
}
static Image *xp_img_scale(Image *src,unsigned sx,unsigned sy,unsigned sw,unsigned sh,
                           Image *dst,unsigned mode,unsigned inter,unsigned w,unsigned h) {
    if(!k64_img_rect(src,sx,sy,sw,sh) || !w || w>65535 || h>65535) return 0;
    if(mode==1) {
        if(w>65535/sw || w>65535/sh) return 0;
        h=w*sh;
        w*=sw;
        inter=LIBIMG_INTER_NONE;
    } else if(mode==2) {
        if(!h || src==dst || !k64_img_step(src)) return 0;
        if(!dst) dst=img_create(w,h,src->Type);
        if(!dst || !dst->Data || dst->Type!=src->Type || dst->Width!=w || dst->Height!=h) return 0;
        unsigned step=k64_img_step(src);
        unsigned char *out=(unsigned char *)dst->Data;
        for(unsigned y=0;y<h;y++) for(unsigned x=0;x<w;x++) {
            size_t i=(size_t)(sy+y%sh)*src->Width+sx+x%sw;
            memcpy(out,(unsigned char *)src->Data+i*step,step);
            out+=step;
        }
        return dst;
    } else if(mode>=4 && mode<=7) {
        if(!h && mode!=5) return 0;
        int width=mode==5 || (mode!=6 && ((w*sh<=h*sw)==(mode==4)));
        if(width) h=(w*sh+sw/2)/sw;
        else w=(h*sw+sh/2)/sh;
    } else if(mode!=LIBIMG_SCALE_STRETCH) return 0;
    return img_scale(src,sx,sy,sw,sh,dst,LIBIMG_SCALE_STRETCH,inter,w,h);
}

/* This target links the image API into the program. Keep its export
 * table available as the unit handle instead of a 32-bit DLL address. */
static void *xp_hlibimg;
static void xp_libimg_initialization(void) {
    static xp_tformatstableentry formats[]={
        {LIBIMG_FORMAT_PNG,xp_img_is_img,xp_img_decode,xp_img_encode,0},
        {LIBIMG_FORMAT_BMP,xp_img_is_img,xp_img_decode,xp_img_encode,0},
        {LIBIMG_FORMAT_GIF,xp_img_is_img,xp_img_decode,0,0},
        {LIBIMG_FORMAT_PNM,xp_img_is_img,xp_img_decode,xp_img_encode,
         1|(1<<IMAGE_BPP1)|(1<<IMAGE_BPP8G)|(1<<IMAGE_BPP24)},
        {6,xp_img_is_img,xp_img_decode,0,0},
        {0,0,0,0,0}
    };
    xp_hlibimg=formats;
}
#endif
