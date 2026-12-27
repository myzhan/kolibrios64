/* Port of ktcc/lib/libgb/gb.c. Packed BGR pixels, with the original
 * separate (untouched) alpha plane. Clip both planes of a blit together. */
#include <clayer/gb.h>

static unsigned char *pixel(GB_BMP *b,long x,long y)
{
    if (!b || !b->bmp || x<0 || y<0 || x>=b->w || y>=b->h) return 0;
    return (unsigned char *)b->bmp+3*((unsigned long)y*b->w+x);
}

static void put(GB_BMP *b,long x,long y,unsigned color)
{
    unsigned char *p=pixel(b,x,y);
    if (p) {
        p[0]=color;
        p[1]=color>>8;
        p[2]=color>>16;
    }
}

void gb_pixel_set(GB_BMP *b,int x,int y,unsigned c) { put(b,x,y,c); }

int gb_pixel_get(GB_BMP *b,int x,int y,unsigned *c)
{
    unsigned char *p=pixel(b,x,y);
    if (!p || !c) return 0;
    *c=p[0]|(p[1]<<8)|(p[2]<<16);
    return 1;
}

/* The upstream error accumulators advance on > dist (strict).
 * Skip invisible steps along the major axis without changing the phase. */
void gb_line(GB_BMP *b,int x,int y,int x2,int y2,unsigned c)
{
    if (!b || !b->bmp || b->w<=0 || b->h<=0) return;
    long dx=(long)x2-x, dy=(long)y2-y;
    int sx=dx<0?-1:1, sy=dy<0?-1:1;
    dx*=sx;
    dy*=sy;
    long dist=dx>dy?dx:dy;
    if (!dist) { put(b,x,y,c); return; }
    long start=dx>dy?x:y, last=(dx>dy?b->w:b->h)-1;
    int step=dx>dy?sx:sy;
    long lo=step>0?-start:start-last, hi=step>0?last-start:start;
    if (lo<0) lo=0;
    if (hi>dist) hi=dist;
    for (long i=lo;i<=hi;i++) {
        unsigned long n=i+1;
        long u=dx?(n*dx-1)/dist:0, v=dy?(n*dy-1)/dist:0;
        put(b,x+sx*u,y+sy*v,c);
    }
}

void gb_bar(GB_BMP *b,int x,int y,int w,int h,unsigned c)
{
    if (!b || !b->bmp || w<=0 || h<=0) return;
    long right=(long)x+w, bottom=(long)y+h;
    if (right>b->w) right=b->w;
    if (bottom>b->h) bottom=b->h;
    if (x<0) x=0;
    if (y<0) y=0;
    if (x>=right) return;
    for (long j=y;j<bottom;j++)
        for (long i=x;i<right;i++) put(b,i,j,c);
}

void gb_rect(GB_BMP *b,int x,int y,int w,int h,unsigned c)
{
    if (w<=0 || h<=0) return;
    long right=(long)x+w-1, bottom=(long)y+h-1;
    gb_bar(b,x,y,w,1,c);
    gb_bar(b,x,y,1,h,c);
    if (bottom<=2147483647) gb_bar(b,x,bottom,w,1,c);
    if (right<=2147483647) gb_bar(b,right,y,1,h,c);
}

void gb_circle(GB_BMP *b,int x,int y,int r,unsigned c)
{
    long i=0,j=r,d=3-2L*r;
    while (i<=j) {
        put(b,x+i,y+j,c); put(b,x+i,y-j,c);
        put(b,x-i,y+j,c); put(b,x-i,y-j,c);
        put(b,x+j,y+i,c); put(b,x+j,y-i,c);
        put(b,x-j,y+i,c); put(b,x-j,y-i,c);
        if (d<0) d+=4*i+6;
        else { d+=4*(i-j)+10; j--; }
        i++;
    }
}

static void copy(GB_BMP *dst,long x,long y,GB_BMP *src,long sx,long sy,
                 long w,long h,unsigned key,int transparent)
{
    if (!src || !dst || !src->bmp || !dst->bmp) return;
    long left=x<sx?-x:-sx, top=y<sy?-y:-sy;
    if (left<0) left=0;
    if (top<0) top=0;
    if (w>dst->w-x) w=dst->w-x;
    if (h>dst->h-y) h=dst->h-y;
    if (w>src->w-sx) w=src->w-sx;
    if (h>src->h-sy) h=src->h-sy;
    if (left>=w) return;
    for (long j=top;j<h;j++)
        for (long i=left;i<w;i++) {
            unsigned c;
            if (gb_pixel_get(src,sx+i,sy+j,&c) && (!transparent || key!=c))
                put(dst,x+i,y+j,c);
        }
}

void gb_image_set(GB_BMP *dst,int x,int y,GB_BMP *src,int sx,int sy,int w,int h)
{
    copy(dst,x,y,src,sx,sy,w,h,0,0);
}

void gb_image_set_t(GB_BMP *dst,int x,int y,GB_BMP *src,int sx,int sy,int w,int h,unsigned key)
{
    copy(dst,x,y,src,sx,sy,w,h,key,1);
}
