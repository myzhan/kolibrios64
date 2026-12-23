// KolibriOS programs/develop/libraries/pixlib/pixlib.h, native SysV AMD64.
#pragma once
typedef unsigned color_t;
typedef struct {
    unsigned width,height,format,flags,pitch;
    color_t *mapped;
    unsigned handle;
} pixmap_t;
typedef struct {
    color_t bkcolor,fcolor;
    union { unsigned bmp[2]; unsigned char bits[8]; };
} brush_t;
#define SCR_PIXMAP ((pixmap_t *)-1L)
enum { ARGB32=0x20028888, PX_MEM_SYSTEM=0, PX_MEM_LOCAL=1, PX_MEM_GART=2,
       HS_HORIZONTAL=0,HS_VERTICAL,HS_FDIAGONAL,HS_BDIAGONAL,HS_CROSS,HS_DIAGCROSS };
int START(int state);
extern const unsigned version;
pixmap_t *CreatePixmap(unsigned w,unsigned h,unsigned format,unsigned flags);
int DestroyPixmap(pixmap_t *p);
void *LockPixmap(pixmap_t *p);
int UnlockPixmap(pixmap_t *p);
int GetPixmapPitch(pixmap_t *p);
brush_t *CreateHatch(int hatch,color_t bg,color_t fg);
brush_t *CreateMonoBrush(color_t bg,color_t fg,unsigned lo,unsigned hi);
void DestroyBrush(brush_t *p);
int ClearPixmap(pixmap_t *p,color_t color);
int Line(pixmap_t *p,int x,int y,int u,int v,color_t color);
int DrawRect(pixmap_t *p,int x,int y,int w,int h,color_t color,color_t border);
int FillRect(pixmap_t *p,int x,int y,int w,int h,brush_t *brush,color_t border);
int Blit(pixmap_t *dst,int x,int y,pixmap_t *src,int sx,int sy,int w,int h);
int TransparentBlit(pixmap_t *dst,int x,int y,pixmap_t *src,int sx,int sy,int w,int h,color_t key);
int BlitAlpha(pixmap_t *dst,int x,int y,pixmap_t *src,int sx,int sy,int w,int h,unsigned alpha);
