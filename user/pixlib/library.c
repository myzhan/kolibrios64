// Native software path for pixlib.c, brush.inc, pixmap.inc, clip.inc and draw.inc.
#include "pixlib.h"
extern long native_call(long,long,long,long,long);
extern unsigned client_size(void);
const unsigned version=0x10001;
static const unsigned patterns[][2]={
    {0xff000000,0xff000000},{0x22222222,0x22222222},
    {0x11224488,0x11224488},{0x44221188,0x44221188},
    {0xff111111,0xff111111},{0x10284482,0x01824428}
};
static pixmap_t maps[64],screen;
static brush_t brushes[256];
static unsigned char used[256];
static unsigned locks;
static int index_of(const void *p,const void *a,unsigned bytes,unsigned stride) {
    unsigned long delta=(unsigned long)p-(unsigned long)a;
    return delta<bytes && delta%stride==0 ? (int)(delta/stride) : -1;
}
static pixmap_t *resolve(pixmap_t *p) {
    if (p==SCR_PIXMAP) p=&screen;
    else if (index_of(p,maps,sizeof maps,sizeof *maps)<0) return 0;
    return p->mapped?p:0;
}
static int allocate(pixmap_t *p,unsigned w,unsigned h,unsigned flags) {
    if (!w || !h || w>2048 || h>2048) return 0;
    unsigned pitch=((w+7)&~7u)*4;
    long addr=native_call(10,48,pitch*h,0,0);
    if (addr<=0) return 0;
    *p=(pixmap_t){w,h,ARGB32,flags&~3u,pitch,(color_t *)addr,0};
    return 1;
}
static void release(pixmap_t *p) {
    if (p->mapped) native_call(10,49,(long)p->mapped,0,0);
    p->mapped=0;
}
int START(int state) {
    (void)state;
    unsigned size=client_size(),w=size&65535,h=size>>16;
    if (screen.mapped && w==screen.width && h==screen.height) return 1;
    pixmap_t next;
    if (locks || !allocate(&next,w,h,0)) return 0;
    release(&screen);
    screen=next;
    return 1;
}
pixmap_t *CreatePixmap(unsigned w,unsigned h,unsigned format,unsigned flags) {
    if (format!=ARGB32) return 0;
    for (unsigned i=0;i<64;i++) if (!maps[i].mapped)
        return allocate(maps+i,w,h,flags)?maps+i:0;
    return 0;
}
int DestroyPixmap(pixmap_t *p) {
    if (p==SCR_PIXMAP || !resolve(p)) return -1;
    release(p);
    return 0;
}

static int present(pixmap_t *p) {
    if (p!=&screen || locks) return 0;
    struct { int x,y,w,h,sx,sy,sw,sh; color_t *data; int pitch,reserved; }
        cmd={0,0,p->width,p->height,0,0,p->width,p->height,p->mapped,p->pitch,0};
    return native_call(13,155,1<<29,(long)&cmd,0);
}
void *LockPixmap(pixmap_t *p) {
    p=resolve(p);
    if (!p) return 0;
    if (p==&screen) locks++;
    return p->mapped;
}
int UnlockPixmap(pixmap_t *p) {
    p=resolve(p);
    if (!p) return -1;
    if (p==&screen && locks) locks--;
    return present(p);
}
int GetPixmapPitch(pixmap_t *p) {
    p=resolve(p);
    return p?(int)p->pitch:-1;
}
brush_t *CreateMonoBrush(color_t bg,color_t fg,unsigned lo,unsigned hi) {
    for (unsigned i=0;i<256;i++) if (!used[i]) {
        used[i]=1;
        brushes[i]=(brush_t){bg,fg,{{lo,hi}}};
        return brushes+i;
    }
    return 0;
}
brush_t *CreateHatch(int hatch,color_t bg,color_t fg) {
    if ((unsigned)hatch>=sizeof patterns/sizeof *patterns) return 0;
    return CreateMonoBrush(bg,fg,patterns[hatch][0],patterns[hatch][1]);
}
void DestroyBrush(brush_t *p) {
    int i=index_of(p,brushes,sizeof brushes,sizeof *p);
    if (i>=0) used[i]=0;
}

static color_t *row(pixmap_t *p,unsigned y) { return p->mapped+y*(p->pitch/4); }
static long min(long a,long b) {return a<b?a:b;}
static long max(long a,long b) {return a>b?a:b;}
static long distance(long a,long b) {return a>b?a-b:b-a;}
static int region(long x,long y,pixmap_t *p) {
    return (x<0?1:x>=p->width?2:0)|(y<0?4:y>=p->height?8:0);
}
// Clip before rasterization. The product of two unsigned 32-bit distances
// fits in a 64-bit unsigned long, including INT_MIN to INT_MAX segments.
static void intersect(long *x,long *y,long u,long v,long bound) {
    unsigned long d=distance(*x,u);
    unsigned long n=(unsigned long)distance(*y,v)*distance(*x,bound);
    long dy=n/d+(n%d*2>=d);
    *y+=v>*y?dy:-dy;
    *x=bound;
}
int Line(pixmap_t *p,int x0,int y0,int x1,int y1,color_t color) {
    p=resolve(p);
    if (!p) return -1;
    long x=x0,y=y0,u=x1,v=y1;
    for (;;) {
        int a=region(x,y,p),b=region(u,v,p);
        if (!(a|b)) break;
        if (a&b) return 0;
        if (!a) {
            long t=u; u=x; x=t; t=v; v=y; y=t;
            a=b;
        }
        if (a&12) intersect(&y,&x,v,u,(a&4)?0:p->height-1);
        else intersect(&x,&y,u,v,(a&1)?0:p->width-1);
    }
    long dx=distance(x,u),dy=-distance(y,v),err=dx+dy;
    for (;;) {
        row(p,y)[x]=color;
        if (x==u && y==v) break;
        long twice=2*err;
        if (twice>=dy) {err+=dy; x+=x<u?1:-1;}
        if (twice<=dx) {err+=dx; y+=y<v?1:-1;}
    }
    return present(p);
}

static int rect(pixmap_t *p,int x,int y,int w,int h,color_t color,color_t border,const brush_t *b) {
    if (!p || w<=0 || h<=0) return -1;
    long right=(long)x+w,bottom=(long)y+h;
    int left=max(x,0),end=min(right,p->width);
    for (int j=max(y,0);j<min(bottom,p->height);j++) {
        color_t *out=row(p,j);
        for (int i=left;i<end;i++) {
            int edge=i==x || j==y || i==right-1 || j==bottom-1;
            if (edge && (border>>24)) out[i]=border;
            else if (b) out[i]=(b->bits[j&7]&(128u>>((i-left)&7)))?b->fcolor:b->bkcolor;
            else out[i]=color;
        }
    }
    return present(p);
}
int ClearPixmap(pixmap_t *p,color_t color) {
    p=resolve(p);
    return p?rect(p,0,0,p->width,p->height,color,0,0):-1;
}
int DrawRect(pixmap_t *p,int x,int y,int w,int h,color_t color,color_t border) {
    return rect(resolve(p),x,y,w,h,color,border,0);
}
int FillRect(pixmap_t *p,int x,int y,int w,int h,brush_t *b,color_t border) {
    int slot=index_of(b,brushes,sizeof brushes,sizeof *b);
    if (slot<0 || !used[slot]) return -1;
    return rect(resolve(p),x,y,w,h,0,border,b);
}
static color_t mix(color_t dst,color_t src,unsigned alpha) {
    color_t result=0;
    for (int shift=0;shift<32;shift+=8) {
        unsigned n=((src>>shift)&255)*alpha+((dst>>shift)&255)*(255-alpha);
        result|=(n>>8)<<shift;
    }
    return result;
}
static int transfer(pixmap_t *d,long x,long y,pixmap_t *s,long u,long v,int w,int h,int mode,unsigned arg) {
    d=resolve(d); s=resolve(s);
    if (!d || !s || w<=0 || h<=0) return -1;
    long left=max(0,max(-x,-u)),right=min(w,min(d->width-x,s->width-u));
    long top=max(0,max(-y,-v)),bottom=min(h,min(d->height-y,s->height-v));
    if (right<=left || bottom<=top) return 0;
    int reverse_y=d==s && y>v,reverse_x=d==s && y==v && x>u;
    for (long j=top;j<bottom;j++) {
        long r=reverse_y?bottom-1-(j-top):j;
        color_t *out=row(d,y+r)+(x+left),*in=row(s,v+r)+(u+left);
        for (int k=0;k<right-left;k++) {
            int i=reverse_x?right-left-1-k:k;
            if (mode==1 && in[i]==arg) continue;
            out[i]=mode==2?mix(out[i],in[i],arg):in[i];
        }
    }
    return present(d);
}
int Blit(pixmap_t *d,int x,int y,pixmap_t *s,int u,int v,int w,int h) {
    return transfer(d,x,y,s,u,v,w,h,0,0);
}
int TransparentBlit(pixmap_t *d,int x,int y,pixmap_t *s,int u,int v,int w,int h,color_t key) {
    return transfer(d,x,y,s,u,v,w,h,1,key);
}
int BlitAlpha(pixmap_t *d,int x,int y,pixmap_t *s,int u,int v,int w,int h,unsigned alpha) {
    return alpha>255?-1:transfer(d,x,y,s,u,v,w,h,2,alpha);
}
