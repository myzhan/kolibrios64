// SPDX-License-Identifier: LGPL-2.1-or-later
// Native port of programs/develop/libraries/libs-dev/libgfx/libgfx.asm
// by mike.dld (2006-2008). The native compositor does not require a
// function 12 redraw pair. Retain the caller's flag in AGfxContext.
#include "libgfx.h"
extern long native_call(long,long,long,long,long);
int lib_init(void) { return 0; }
Gfx *gfx_open(int redraw) {
    long p=native_call(10,48,sizeof(Gfx),0,0);
    if(p<=0) return 0;
    Gfx *g=(Gfx*)p;
    g->flags=!redraw;
    g->brush=0xffffff;
    return g;
}
void gfx_close(Gfx *g) { if(g) native_call(10,49,(long)g,0,0); }
int gfx_bind(Gfx *g,unsigned *pixels,unsigned width,unsigned height) {
    if(pixels && (!width || !height || width>65535 || height>65535)) return 0;
    g->pixels=pixels;
    g->width=width;
    g->height=height;
    return 1;
}
void gfx_pen_color(Gfx *g,unsigned color) { g->pen=color; }
void gfx_brush_color(Gfx *g,unsigned color) { g->brush=color; }
static unsigned packed(unsigned a,unsigned b) { return (a<<16)|(b&65535); }
static void dot(Gfx *g,int x,int y) {
    if((unsigned)x>=g->width || (unsigned)y>=g->height) return;
    unsigned *p=g->pixels+((unsigned long)y*g->width+x);
    if(g->pen&0x1000000) *p^=0xffffff;
    else *p=g->pen&0xffffff;
}
void gfx_pixel(Gfx *g,int x,int y) {
    if(g->pixels) dot(g,x,y);
    else native_call(13,156,x,y,g->pen);
}
void gfx_move_to(Gfx *g,int x,int y) { g->caret=(Point){x,y}; }
void gfx_line(Gfx *g,int x,int y,int a,int b) {
    gfx_move_to(g,a,b);
    if(!g->pixels) {
        native_call(13,158,packed(x,a),packed(y,b),g->pen);
        return;
    }
    // Bound work for off-screen endpoints to the original 16-bit domain.
    if(x < -65535 || x>65535 || y < -65535 || y>65535 ||
       a < -65535 || a>65535 || b < -65535 || b>65535) return;
    int dx=a>x?a-x:x-a,dy=b>y?y-b:b-y;
    int sx=x<a?1:-1,sy=y<b?1:-1,error=dx+dy;
    for(;;) {
        dot(g,x,y);
        if(x==a && y==b) return;
        int twice=error*2;
        if(twice>=dy) { error+=dy; x+=sx; }
        if(twice<=dx) { error+=dx; y+=sy; }
    }
}
void gfx_line_to(Gfx *g,int x,int y) { gfx_line(g,g->caret.x,g->caret.y,x,y); }
void gfx_polyline_to(Gfx *g,const Point *p,unsigned count) {
    for(unsigned i=0;i<count;i++) gfx_line_to(g,p[i].x,p[i].y);
}
void gfx_polyline(Gfx *g,const Point *p,unsigned count) {
    if(count) { gfx_move_to(g,p->x,p->y); gfx_polyline_to(g,p+1,count-1); }
}
void gfx_fillrect(Gfx *g,int x,int y,int a,int b) {
    if(x<0) x=0;
    if(y<0) y=0;
    int w=g->pixels?(int)g->width:65535;
    int h=g->pixels?(int)g->height:65535;
    if(a>=w) a=w-1;
    if(b>=h) b=h-1;
    if(x>a || y>b) return;
    if(!g->pixels) {
        native_call(13,157,packed(x,a-x+1),packed(y,b-y+1),g->brush);
        return;
    }
    unsigned color=g->brush&0xffffff;
    for(int j=y;j<=b;j++) {
        unsigned *p=g->pixels+(unsigned long)j*w;
        for(int i=x;i<=a;i++) p[i]=color;
        if((g->brush&0x80000000) && (color&255)) color--;
    }
}
void gfx_framerect(Gfx *g,int x,int y,int a,int b) {
    gfx_move_to(g,x,y);
    gfx_line_to(g,a,y);
    gfx_line_to(g,a,b);
    gfx_line_to(g,x,b);
    gfx_line_to(g,x,y);
}
void gfx_rectangle(Gfx *g,int x,int y,int a,int b) {
    gfx_framerect(g,x,y,a,b);
    if((long)a-x>1 && (long)b-y>1) gfx_fillrect(g,x+1,y+1,a-1,b-1);
}
#define EX(op) void op##_ex(Gfx *g,const Rect *r) { op(g,r->left,r->top,r->right,r->bottom); }
EX(gfx_fillrect)
EX(gfx_framerect)
EX(gfx_rectangle)
