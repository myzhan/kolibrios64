// SPDX-License-Identifier: LGPL-2.1-or-later
// Build with cc check.c libgfx.c. Verify the drawing routines in both
// client syscall and caller-owned surface modes.
#include <assert.h>
#include <stdlib.h>
#include "libgfx.h"
static long op,u,v,ink;
long native_call(long n,long a,long b,long c,long d) {
    if(n==10 && a==48) return (long)calloc(1,b);
    if(n==10 && a==49) { free((void*)b); return 0; }
    assert(n==13);
    op=a; u=b; v=c; ink=d;
    return 0;
}
int main(void) {
    Gfx *g=gfx_open(0);
    assert(g && g->pen==0 && g->brush==0xffffff && g->flags==1);
    gfx_pen_color(g,1);
    gfx_brush_color(g,2);
    gfx_pixel(g,3,4);
    assert(op==156 && u==3 && v==4 && ink==1);
    gfx_line_to(g,7,8);
    gfx_line_to(g,9,10);
    assert(op==158 && u==0x70009 && v==0x8000a && ink==1);
    Rect r={1,1,5,5};
    gfx_fillrect_ex(g,&r);
    assert(op==157 && u==0x10005 && v==0x10005 && ink==2);
    unsigned image[7][7]={0};
    assert(gfx_bind(g,image[0],7,7));
    gfx_rectangle_ex(g,&r);
    assert(g->caret.x==1 && g->caret.y==1);
    for(int y=0;y<7;y++) for(int x=0;x<7;x++) {
        unsigned want=x==0 || x==6 || y==0 || y==6 ? 0 :
                      x==1 || x==5 || y==1 || y==5 ? 1 : 2;
        assert(image[y][x]==want);
    }
    gfx_polyline(g,0,0);
    Point p[]={{-2,-2},{8,8},{0,0}};
    gfx_polyline(g,p,1);
    assert(g->caret.x==-2 && g->caret.y==-2);
    gfx_polyline_to(g,p+1,2);
    for(int i=0;i<7;i++) assert(image[i][i]==1);
    gfx_pen_color(g,0x1000000);
    gfx_pixel(g,0,0);
    assert(image[0][0]==0xfffffe);
    gfx_framerect_ex(g,&r);
    assert(image[1][2]==0xfffffe);
    gfx_close(g);
}
