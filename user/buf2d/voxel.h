// Native fun_voxel.inc. A model is the original .vox file plus its byte count.
#pragma once
#include "buf2d.h"
typedef struct { const Byte *data; unsigned length; } VoxModel;
// Initialize the first four bytes and zero the remainder before creation.
// Unit brush depth samples belong to the caller, higher levels to the library.
typedef struct {
    Byte width,height,base,levels;
    Buf layer[12];
} VoxBrush;
int buf2d_vox_brush_create(VoxBrush *,const unsigned *);
void buf2d_vox_brush_delete(VoxBrush *);
int buf2d_vox_obj_get_img_w_3g(const VoxBrush *,int);
int buf2d_vox_obj_get_img_h_3g(const VoxBrush *,int);
int buf2d_vox_obj_draw_1g(Buf *,Buf *,const VoxModel *,int x,int y,int scale);
int buf2d_vox_obj_draw_3g(Buf *,Buf *,const VoxBrush *,const VoxModel *,int x,int y,int z,int scale);
int buf2d_vox_obj_draw_3g_scaled(Buf *,Buf *,const VoxBrush *,const VoxModel *,int x,int y,int z,int scale,
                                 int sx,int sy,int sz,int subscale,Color);
int buf2d_vox_obj_draw_pl(Buf *,const VoxModel *,int x,int y,int size,int scale,int plane,Color);
int buf2d_vox_obj_draw_pl_scaled(Buf *,const VoxModel *,int x,int y,int size,int scale,int plane,Color,
                                 int sx,int sy,int sz,int subscale);
int buf2d_vox_obj_draw_3g_shadows(Buf *,Buf *,const VoxBrush *,int x,int y,Color,int scale,int prop);
