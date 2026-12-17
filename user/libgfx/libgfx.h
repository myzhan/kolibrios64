// SPDX-License-Identifier: LGPL-2.1-or-later
// Libs-Dev, mike.dld (2006-2008). Keep libgfx_p.inc's first 32 bytes.
typedef struct { int x,y; } Point;
typedef struct { int left,top,right,bottom; } Rect;
typedef struct {
    Point origin,caret;
    unsigned pen,brush,font,flags;
    unsigned *pixels,width,height;
} Gfx;
_Static_assert(__builtin_offsetof(Gfx,pixels)==32,"AGfxContext prefix");
int lib_init(void);
Gfx *gfx_open(int redraw);
void gfx_close(Gfx *);
void gfx_pen_color(Gfx *,unsigned);
void gfx_brush_color(Gfx *,unsigned);
void gfx_pixel(Gfx *,int,int);
void gfx_move_to(Gfx *,int,int);
void gfx_line_to(Gfx *,int,int);
void gfx_line(Gfx *,int,int,int,int);
void gfx_polyline(Gfx *,const Point *,unsigned);
void gfx_polyline_to(Gfx *,const Point *,unsigned);
void gfx_fillrect(Gfx *,int,int,int,int);
void gfx_fillrect_ex(Gfx *,const Rect *);
void gfx_framerect(Gfx *,int,int,int,int);
void gfx_framerect_ex(Gfx *,const Rect *);
void gfx_rectangle(Gfx *,int,int,int,int);
void gfx_rectangle_ex(Gfx *,const Rect *);
// Native extension: bind caller-owned packed BGRX storage. NULL restores
// direct client drawing. Bindings remain owned by the application.
int gfx_bind(Gfx *,unsigned *pixels,unsigned width,unsigned height);
