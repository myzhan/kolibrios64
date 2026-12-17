// Graphics Board Library 0.5 by A. Bogomaz (Albom), 2009.
// Native port of programs/develop/libraries/gblib/gblib.c. Keep the
// original pixel order, Bresenham tie rule and midpoint circle recurrence.
// Work in long coordinates until clipping, including rectangle endpoints.
#include "gblib.h"
static long lower(long a,long b) { return a<b?a:b; }
static long upper(long a,long b) { return a>b?a:b; }
static int valid(GB_BMP *b) { return b && b->bmp && b->w>0 && b->h>0; }
static unsigned char *pixel(GB_BMP *b,long x,long y) {
    return b->bmp+3ul*((unsigned long)y*b->w+x);
}
static void plot(GB_BMP *b,long x,long y,unsigned c) {
    if(x<0 || x>=b->w || y<0 || y>=b->h) return;
    unsigned char *p=pixel(b,x,y);
    p[0]=c; p[1]=c>>8; p[2]=c>>16;
}
void gb_pixel_set(GB_BMP *b,int x,int y,unsigned c) {
    if(valid(b)) plot(b,x,y,c);
}
int gb_pixel_get(GB_BMP *b,int x,int y,unsigned *c) {
    if(!valid(b) || !c || x<0 || x>=b->w || y<0 || y>=b->h) return 0;
    unsigned char *p=pixel(b,x,y);
    *c=(p[2]<<16)|(p[1]<<8)|p[0];
    return 1;
}

void gb_line(GB_BMP *b,int x1,int y1,int x2,int y2,unsigned c) {
    if(!valid(b)) return;
    long x=x1,y=y1;
    long dx=(long)x2-x,dy=(long)y2-y;
    int incx=dx<0?-1:1,incy=dy<0?-1:1;
    dx*=incx; dy*=incy;
    long dist=upper(dx,dy);
    if(!dist) { plot(b,x,y,c); return; }
    // The upstream loop initially draws the same pixel twice. Advance
    // directly to the first visible major-axis step with that same phase.
    long origin=dx>=dy?x:y, limit=dx>=dy?b->w:b->h;
    int sign=dx>=dy?incx:incy;
    long first=upper(0,sign>0?-origin:origin-limit+1);
    long last=lower(dist,sign>0?limit-origin-1:origin);
    if(first>last) return;
    unsigned long tx=dx?(first+1ul)*dx-1:0,ty=dy?(first+1ul)*dy-1:0;
    x+=incx*(long)(tx/dist);
    y+=incy*(long)(ty/dist);
    long xerr=dx?tx%dist+1:0,yerr=dy?ty%dist+1:0;
    for(long t=first;t<=last;t++) {
        plot(b,x,y,c);
        xerr+=dx;
        yerr+=dy;
        if(xerr>dist) { xerr-=dist; x+=incx; }
        if(yerr>dist) { yerr-=dist; y+=incy; }
    }
}

void gb_bar(GB_BMP *b,int x,int y,int w,int h,unsigned c) {
    if(!valid(b) || w<=0 || h<=0) return;
    long left=upper(0,x),right=lower(b->w,(long)x+w);
    long top=upper(0,y),bottom=lower(b->h,(long)y+h);
    if(left>=right) return;
    for(long j=top;j<bottom;j++) {
        unsigned char *p=pixel(b,left,j);
        for(long i=left;i<right;i++,p+=3) {
            p[0]=c; p[1]=c>>8; p[2]=c>>16;
        }
    }
}
void gb_rect(GB_BMP *b,int x,int y,int w,int h,unsigned c) {
    if(!valid(b) || w<=0 || h<=0) return;
    long last_x=(long)x+w-1,last_y=(long)y+h-1;
    gb_bar(b,x,y,w,1,c);
    if(last_y<b->h) gb_bar(b,x,last_y,w,1,c);
    gb_bar(b,x,y,1,h,c);
    if(last_x<b->w) gb_bar(b,last_x,y,1,h,c);
}

// Resume the midpoint test at a clipped octant. The nearest integral
// ordinate is the first j such that j*(j+1) >= r*r - i*i.
static void octants(GB_BMP *b,long x,long y,long r,long i,long end,unsigned c) {
    if(i>r || i>end) return;
    long lo=0,j=r,q=r*r-i*i;
    if(i) while(lo<j) {
        long mid=(lo+j)/2;
        if(mid*(mid+1)<q) lo=mid+1;
        else j=mid;
    }
    long d=2*(j*(j-1)-q+2*i+1)+1; // d(0) = 3 - 2*r
    while(j>=i && i<=end) {
        plot(b, i+x, j+y,c);
        plot(b, i+x,-j+y,c);
        plot(b,-i+x, j+y,c);
        plot(b,-i+x,-j+y,c);
        plot(b, j+x, i+y,c);
        plot(b, j+x,-i+y,c);
        plot(b,-j+x, i+y,c);
        plot(b,-j+x,-i+y,c);
        if(d<0) d+=4*i+6;
        else { d+=4*(i-j)+10; j--; }
        i++;
    }
}
void gb_circle(GB_BMP *b,int x,int y,int r,unsigned c) {
    if(!valid(b) || r<0) return;
    long a=upper(0,upper(-(long)x,(long)x-b->w+1));
    long z=upper(0,upper(-(long)y,(long)y-b->h+1));
    long stop_x=upper(x,(long)b->w-1-x),stop_y=upper(y,(long)b->h-1-y);
    if(a>stop_y || z>stop_x) {
        octants(b,x,y,r,a,stop_x,c);
        octants(b,x,y,r,z,stop_y,c);
    } else octants(b,x,y,r,lower(a,z),upper(stop_x,stop_y),c);
}

static void image(GB_BMP *dst,long xd,long yd,GB_BMP *src,long xs,long ys,
                  long w,long h,int transparent,unsigned key) {
    if(!valid(dst) || !valid(src)) return;
    long x0=upper(0,upper(-xs,-xd)),y0=upper(0,upper(-ys,-yd));
    long x1=lower(w,lower(src->w-xs,dst->w-xd)),y1=lower(h,lower(src->h-ys,dst->h-yd));
    if(x0>=x1 || y0>=y1) return;
    int shared=dst->bmp==src->bmp && dst->w==src->w;
    int step_y=shared && yd>ys?-1:1;
    int step_x=shared && yd==ys && xd>xs?-1:1;
    for(long y=step_y>0?y0:y1-1;y>=y0 && y<y1;y+=step_y)
        for(long x=step_x>0?x0:x1-1;x>=x0 && x<x1;x+=step_x) {
            unsigned d;
            if(gb_pixel_get(src,xs+x,ys+y,&d) && (!transparent || d!=key))
                plot(dst,xd+x,yd+y,d);
        }
}
void gb_image_set(GB_BMP *dst,int xd,int yd,GB_BMP *src,int xs,int ys,int w,int h) {
    image(dst,xd,yd,src,xs,ys,w,h,0,0);
}
void gb_image_set_t(GB_BMP *dst,int xd,int yd,GB_BMP *src,int xs,int ys,int w,int h,unsigned c) {
    image(dst,xd,yd,src,xs,ys,w,h,1,c);
}
