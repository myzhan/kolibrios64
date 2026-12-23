// Original KolibriOS truetype.c API, implemented on the same stb 1.02
// rasterizer. Inputs are UTF-8 and widths use the original 3/4 line scale.
#include "truetype.h"
#include <string.h>
#include "../common/utf8-cell.h"
extern long native_call(long,long,long,long,long);
static void *alloc(unsigned long bytes) {
    long p=native_call(10,48,bytes,0,0);
    return p>0 ? (void *)p : 0;
}
static void release(void *p) {if (p) native_call(10,49,(long)p,0,0);}

// Most stb allocations are small, short-lived edge records. Reuse one arena
// per line and reset it for each glyph, without a syscall per edge.
enum {SCRATCH=512*1024};
#if __STDC_HOSTED__
#include <setjmp.h>
typedef jmp_buf Trap;
#define catch_error setjmp
#define fail(trap) longjmp(trap,1)
#else
typedef void *Trap[5];
#define catch_error __builtin_setjmp
#define fail(trap) __builtin_longjmp(trap,1)
#endif
typedef struct { Trap trap; unsigned long pos; Byte bytes[SCRATCH]; } Arena;
static void *reserve(Arena *a,unsigned long bytes) {
    if (!a || bytes>SCRATCH-a->pos) {
        if (a) fail(a->trap);
        return 0;
    }
    Byte *p=a->bytes+a->pos;
    a->pos+=(bytes+7)&~7UL;
    return p;
}
static void sort_edges(void *data,int n,unsigned size,int (*cmp)(const void *,const void *)) {
    Byte *p=data;
    for (int gap=n/2;gap;gap/=2) for (int i=gap;i<n;i++)
        for (int j=i;j>=gap;j-=gap) {
            Byte *a=p+(j-gap)*size,*b=p+j*size;
            if (cmp(a,b)<=0) break;
            for (unsigned k=0;k<size;k++) {Byte t=a[k];a[k]=b[k];b[k]=t;}
        }
}
static int down(float x) {return (int)x-(x<(int)x);}
#define zfree(p) ((void)(p))
#define STBTT_sort sort_edges
#define STBTT_ifloor(x) down(x)
#define STBTT_iceil(x) (-down(-(x)))
#define STBTT_sqrt(x) __builtin_sqrtf(x)
#define STBTT_malloc(n,u) reserve(u,n)
#define STBTT_free(p,u) ((void)(p),(void)(u))
#define STBTT_memset memset
#define STBTT_memcpy memcpy
#define STBTT_strlen strlen
#define STBTT_assert(x) ((void)0)
#define STB_TRUETYPE_IMPLEMENTATION
// Give stb's public declarations internal linkage in this one translation
// unit. Only the adapter's exported functions are part of TRUETYPE.K64.
#define extern static
#include "stb_truetype.h"
#undef extern
#include "validate.h"

_Static_assert(sizeof(stbtt_fontinfo)<=sizeof(TTFont),"TTFont ABI");
int START(void) {return 1;}
int version(void) {return 1;}
int version_min(void) {return 0;}
int init_font(TTFont *out,const Byte *data,unsigned long bytes) {
    if (!out) return 0;
    *out=(TTFont){0};
    stbtt_fontinfo f={0};
    if (!load_font(&f,data,bytes)) return 0;
    memcpy(out,&f,sizeof f);
    return 1;
}
static int prepare(stbtt_fontinfo *f,const TTFont *font,int height,float *scale) {
    if (!font || height<2 || height>1024) return 0;
    memcpy(f,font,sizeof *f);
    if (!f->data) return 0;
    *scale=stbtt_ScaleForPixelHeight(f,height*3/4);
    return 1;
}
static int glyph_for(const stbtt_fontinfo *f,unsigned cp) {
    int id=stbtt_FindGlyphIndex(f,cp);
    return (unsigned)id<(unsigned)f->numGlyphs?id:0;
}
static int measure(const char *s,const TTFont *font,int height,int limit) {
    stbtt_fontinfo f;
    float scale,x=0;
    if (!s || !prepare(&f,font,height,&scale)) return -1;
    int bytes=0;
    while(s[bytes]) {
        unsigned cp;
        int step=utf8_cell(s+bytes,4,&cp),advance;
        stbtt_GetGlyphHMetrics(&f,glyph_for(&f,cp),&advance,0);
        x+=advance*scale;
        if (advance<0 || x>0x40000000 || bytes>0x40000000) return -1;
        if (limit>=0 && (int)x>limit) return bytes;
        bytes+=step;
    }
    return limit>=0 ? bytes : (int)x;
}
int get_length(const char *s,const TTFont *font,int height,int limit) {
    return limit<0 ? -1 : measure(s,font,height,limit);
}
int get_width(const char *s,const TTFont *font,int height) {return measure(s,font,height,-1);}

static int render(stbtt_fontinfo *f,const char *s,Byte *out,int width,int h,float scale,Arena *a) {
    if (catch_error(a->trap)) return -1;
    f->userdata=a;
    float pen=0;
    while (*s && pen<width) {
        unsigned cp;
        s+=utf8_cell(s,4,&cp);
        int id=glyph_for(f,cp),budget=128,advance,x0,y0,x1,y1;
        if (!valid_shape(f,id,0,&budget)) return -1;
        stbtt_GetGlyphHMetrics(f,id,&advance,0);
        if (advance<0) return -1;
        stbtt_GetGlyphBitmapBox(f,id,scale,scale,&x0,&y0,&x1,&y1);
        int w=x1-x0,rows=y1-y0,left=(int)pen+x0,top=h*3/4+y0;
        pen+=advance*scale;
        if (w<0 || rows<0 || w>2048 || rows>2048) return -1;
        if (!w || !rows) continue;
        a->pos=0;
        Byte *bitmap=reserve(a,w*rows);
        memset(bitmap,0,w*rows);
        stbtt_MakeGlyphBitmap(f,bitmap,w,rows,w,scale,scale,id);
        for (int y=0;y<rows;y++) if ((unsigned)(top+y)<(unsigned)h)
            for (int x=0;x<w;x++) if ((unsigned)(left+x)<(unsigned)width) {
                Byte *dst=out+(top+y)*width+left+x;
                unsigned alpha=bitmap[y*w+x];
                *dst+=((255-*dst)*alpha+127)/255;
            }
    }
    return 0;
}
int truetype(const char *s,const TTFont *font,Byte *out,int width,int height) {
    stbtt_fontinfo f;
    float scale;
    if (!s || !out || width<=0 || width>32768 || !prepare(&f,font,height,&scale)) return -1;
    Arena *a=alloc(sizeof *a);
    if (!a) return -1;
    memset(out,0,width*height);
    int result=render(&f,s,out,width,height,scale,a);
    release(a);
    return result;
}
TTPicture *text_out_mem(const char *s,const TTFont *font,int height,int fg,int bg) {
    int width=get_width(s,font,height);
    if (width<0 || width>32768) return 0;
    int n=width*height;
    TTPicture *pic=alloc(sizeof *pic+3UL*n);
    if (!pic) return 0;
    pic->width=width;
    pic->height=height;
    if (!n) return pic;
    // The final third of the output stores coverage until BGR expansion.
    Byte *mask=pic->bgr+2*n;
    if (truetype(s,font,mask,width,height)) {release(pic);return 0;}
    for (int i=0;i<n;i++) {
        int a=mask[i];
        for (int k=0;k<3;k++)
            pic->bgr[3*i+k]=(((fg>>(8*k))&255)*a+((bg>>(8*k))&255)*(255-a))/255;
    }
    return pic;
}
void free_picture(TTPicture *pic) {release(pic);}
int text_out(const char *s,const TTFont *font,int height,int fg,int bg,int x,int y) {
    TTPicture *pic=text_out_mem(s,font,height,fg,bg);
    if (!pic) return -1;
    int w=pic->width,n=w*height;
    if (!n) {release(pic);return 0;}
    unsigned *pixels=alloc(n*4UL);
    if (!pixels) {release(pic);return -1;}
    for (int i=0;i<n;i++) {
        Byte *p=pic->bgr+3*i;
        pixels[i]=p[0]|p[1]<<8|p[2]<<16;
    }
    struct {int x,y,w,h,sx,sy,sw,sh;unsigned *p;int stride,pad;}
        blit={x,y,w,height,0,0,w,height,pixels,w*4,0};
    long result=native_call(13,155,1<<29,(long)&blit,0);
    release(pixels);
    release(pic);
    return result? -1 : 0;
}
