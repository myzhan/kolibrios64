/* Standalone host test. Link this file with library.c. */
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "voxel.h"
typedef unsigned U;
#include "../voxel/projection.h"

static int blocks,fail_after=-1;
long native_call(long sys,long op,long arg,long x,long y) {
    assert(sys==10 && !x && !y);
    if (op==48) {
        assert(arg>0);
        if (!fail_after) return -1;
        if (fail_after>0) --fail_after;
        void *p=malloc(arg);
        assert(p);
        memset(p,0xab,arg); // Never assume the allocator supplies zeroed depth.
        blocks++;
        return (long)p;
    }
    assert(op==49 && arg && blocks>0);
    free((void *)arg);
    --blocks;
    return 0;
}

enum { W=64,H=64,BG=0x111223,INK=0x918273,EDGE=0xe0a040,
       RED=0xe00001,GREEN=0x03b004,BLUE=0x0506d0,CYAN=0x07cccc };
static Buf image={0,0,0,W,H,BG,24},depth={0,0,0,W,H,0,32};
static Color rgb(int x,int y) {return buf2d_get_pixel(&image,x,y);}
static U z(int x,int y) {return buf2d_get_pixel(&depth,x,y);}
static void clear(void) {
    assert(buf2d_clear(&image,BG));
    assert(buf2d_clear(&depth,0));
}
static void unchanged(void) {
    for (int y=0;y<H;y++) for (int x=0;x<W;x++)
        assert(rgb(x,y)==BG && !z(x,y));
}

// 12-byte header, BGR plus child mask, then present children in bit order.
static const Byte solid_data[]={0,0,0,0, 0,1,2,3,4,5,6,7, 0x73,0x82,0x91,0};
static const Byte branch_data[]={
    1,0,0,0, 0,1,2,3,4,5,6,7,
    0x73,0x82,0x91,0x17,
    1,0,0xe0,0, 4,0xb0,3,0, 0xd0,6,5,0, 0xcc,0xcc,7,0
};
static const VoxModel solid={solid_data,sizeof solid_data},branch={branch_data,sizeof branch_data};

static void check_brush(int camera) {
    U table[42];
    int h=camera?4:7;
    for (int j=0;j<h*6;j++) table[j]=camera?side_depth[j%6]:front_depth[j];
    VoxBrush b={6,h,camera?0:4,3,{{0}}};
    int start=blocks;
    // An interrupted creation must release the partially built pyramid.
    fail_after=1;
    assert(!buf2d_vox_brush_create(&b,table) && blocks==start);
    for (int i=0;i<=3;i++) assert(!b.layer[i].data);
    fail_after=-1;
    assert(buf2d_vox_brush_create(&b,table) && blocks==start+3);
    assert(!buf2d_vox_brush_create(&b,table));
    assert(b.layer[0].data==(Byte *)table);
    for (int k=0;k<=3;k++) {
        int w=6<<k,rows=h<<k;
        assert(buf2d_vox_obj_get_img_w_3g(&b,k)==w);
        assert(buf2d_vox_obj_get_img_h_3g(&b,k)==rows);
        assert(b.layer[k].w==w && b.layer[k].h==rows && b.layer[k].bits==32);
        for (int y=0;y<rows;y++) for (int x=0;x<w;x++)
            assert(buf2d_get_pixel(&b.layer[k],x,y)==brushes[camera][k][y*w+x]);
    }
    // Compare clipped rendering and nearest depth with the editor's brushes.
    clear();
    assert(buf2d_vox_obj_draw_3g(&image,&depth,&b,&solid,-3,5,7,3));
    int rows=h<<3;
    for (int y=0;y<H;y++) for (int x=0;x<W;x++) {
        U d=x+3<48 && y>=5 && y<5+rows ? brushes[camera][3][(y-5)*48+x+3] : 0;
        assert(z(x,y)==(d?7+d:0) && rgb(x,y)==(d?INK:BG));
    }
    assert(buf2d_vox_obj_draw_3g_shadows(&image,&depth,&b,-3,5,0,3,3));
    for (int y=0;y<H;y++) for (int x=0;x<W;x++) {
        U d=z(x,y);
        assert(rgb(x,y)==(d?depth_color(INK,d,8):BG));
    }
    clear();
    // A brush without cached higher levels must compose the same pixels.
    VoxBrush unit={6,h,camera?0:4,0,{{0}}};
    assert(buf2d_vox_brush_create(&unit,table));
    assert(buf2d_vox_obj_draw_3g(&image,&depth,&unit,&solid,0,0,0,2));
    for (int j=0;j<24*h*4;j++) assert(z(j%24,j/24)==brushes[camera][2][j]);
    buf2d_vox_brush_delete(&unit);
    buf2d_vox_brush_delete(&b);
    buf2d_vox_brush_delete(&b);
    assert(blocks==start && !b.layer[0].data);
    for (int j=0;j<h*6;j++) assert(table[j]==brushes[camera][0][j]);
}

// A base height of one rounds down to zero. The original vox_corect_coords
// then uses half the width for depth, exactly as a two-face brush does.
static void check_subdivision(void) {
    U table[42];
    for (int j=0;j<42;j++) table[j]=front_depth[j];
    Byte payload[16+8*4];
    memcpy(payload,solid_data,16);
    payload[0]=1;
    payload[15]=255;
    for (int i=0;i<8;i++) memcpy(payload+16+4*i,solid_data+12,4);
    VoxModel split={payload,sizeof payload};
    VoxBrush b={6,7,1,1,{{0}}};
    assert(buf2d_vox_brush_create(&b,table));
    clear();
    assert(buf2d_vox_obj_draw_3g(&image,&depth,&b,&split,0,0,0,1));
    for (int y=0;y<14;y++) for (int x=0;x<12;x++)
        assert(z(x,y)==buf2d_get_pixel(&b.layer[1],x,y));
    buf2d_vox_brush_delete(&b);
}
static void check_planar(void) {
    clear();
    assert(buf2d_vox_obj_draw_1g(&image,&depth,&branch,3,4,1));
    // Octants 0 and 2 project onto the same pixel. The nearer red one wins.
    assert(rgb(3,5)==RED && rgb(4,5)==GREEN && rgb(3,4)==CYAN);
    assert(z(3,5)==1 && z(4,5)==1 && z(3,4)==1 && !z(4,4));
    clear();
    assert(buf2d_vox_obj_draw_1g(&image,&depth,&branch,-1,-2,2));
    assert(rgb(0,0)==RED && rgb(1,1)==GREEN && z(0,0)==2 && rgb(3,0)==BG);
    clear();
    assert(buf2d_vox_obj_draw_pl(&image,&branch,2,3,5,1,0,EDGE));
    assert(rgb(4,10)==RED && rgb(9,10)==GREEN && rgb(4,5)==CYAN);
    assert(rgb(5,15)==EDGE && rgb(9,15)==BG);
    clear();
    assert(buf2d_vox_obj_draw_pl(&image,&branch,2,3,5,1,1,EDGE));
    assert(rgb(4,10)==BLUE && rgb(9,10)==BG && rgb(9,15)==EDGE);
    clear();
    assert(buf2d_vox_obj_draw_pl(&image,&solid,0,0,5,1,0,EDGE));
    assert(rgb(0,0)==INK && rgb(1,1)==shade_mix(INK,BG) && rgb(4,4)==INK);
    clear();
    assert(buf2d_vox_obj_draw_pl(&image,&branch,0,0,5,0,0,EDGE));
    assert(rgb(0,0)==INK && rgb(2,2)==BG); // unresolved child is an outline
}

static void check_selection(const VoxBrush *b) {
    // Physical child 1 maps to XYZ 101. Its preceding sibling has a
    // descendant, so skipping just one record would select the wrong color.
    const Byte payload[]={
        2,0,0,0, 2,5,0,1,3,4,6,7,
        0,0,0,3, 1,0,0xe0,4, 0xd0,6,5,0, 4,0xb0,3,0
    };
    VoxModel m={payload,sizeof payload};
    clear();
    assert(buf2d_vox_obj_draw_pl_scaled(&image,&m,1,2,5,1,0,EDGE,1,0,1,1));
    assert(rgb(5,6)==GREEN && rgb(2,3)==shade_mix(GREEN,BG));
    clear();
    assert(buf2d_vox_obj_draw_pl_scaled(&image,&m,1,2,5,1,0,EDGE,0,2,0,2));
    assert(rgb(5,6)==BLUE);
    clear();
    assert(buf2d_vox_obj_draw_pl_scaled(&image,&m,1,2,5,1,0,EDGE,1,1,1,1));
    assert(rgb(5,6)==BG && rgb(1,2)==EDGE);
    clear();
    assert(buf2d_vox_obj_draw_3g_scaled(&image,&depth,b,&m,1,2,9,1,1,0,1,1,EDGE));
    for (int y=0;y<14;y++) for (int x=0;x<12;x++) {
        U d=brushes[0][1][12*y+x];
        assert(rgb(1+x,2+y)==(d?GREEN:BG) && z(1+x,2+y)==(d?d+9:0));
    }
    // X right, Y left and Z top slider positions.
    assert(rgb(5,18)==EDGE && rgb(2,18)==BG);
    assert(rgb(8,18)==EDGE && rgb(11,18)==BG);
    assert(rgb(15,4)==EDGE && rgb(15,12)==BG);
    assert(buf2d_vox_obj_draw_3g(&image,&depth,b,&solid,1,2,8,1));
    assert(rgb(6,8)==GREEN);
    assert(buf2d_vox_obj_draw_3g(&image,&depth,b,&solid,1,2,10,1));
    assert(rgb(6,8)==INK);
    assert(buf2d_vox_obj_draw_3g_shadows(&image,&depth,b,0,0,0,6,3));
    assert(rgb(6,8)==depth_color(INK,z(6,8),64));
}

static void reject(const VoxBrush *b,VoxModel m) {
    assert(!buf2d_vox_obj_draw_1g(&image,&depth,&m,0,0,1));
    assert(!buf2d_vox_obj_draw_3g(&image,&depth,b,&m,0,0,0,1));
    assert(!buf2d_vox_obj_draw_pl(&image,&m,0,0,3,1,0,EDGE));
    assert(!buf2d_vox_obj_draw_pl_scaled(&image,&m,0,0,3,1,0,EDGE,0,0,0,1));
    assert(!buf2d_vox_obj_draw_3g_scaled(&image,&depth,b,&m,0,0,0,1,0,0,0,1,EDGE));
}
static void check_invalid(const VoxBrush *b) {
    clear();
    for (unsigned len=0;len<branch.length;len++) reject(b,(VoxModel){branch.data,len});
    reject(b,(VoxModel){NULL,16});
    reject(b,(VoxModel){solid_data,UINT_MAX});
    Byte bad[12+13*4]={0};
    memcpy(bad,branch_data,branch.length);
    VoxModel m={bad,branch.length};
    bad[0]=12;reject(b,m);
    bad[0]=1;bad[5]=8;reject(b,m);
    bad[5]=0;reject(b,m);
    bad[5]=1;bad[15]=0;reject(b,m); // unreferenced trailing records
    for (int j=0;j<12;j++) bad[15+4*j]=1;
    reject(b,(VoxModel){bad,sizeof bad});
    Buf wrong=depth;
    wrong.bits=24;
    assert(!buf2d_vox_obj_draw_1g(&image,&wrong,&branch,0,0,1));
    wrong=depth;wrong.w--;
    assert(!buf2d_vox_obj_draw_3g(&image,&wrong,b,&branch,0,0,0,1));
    assert(!buf2d_vox_obj_draw_3g(&image,NULL,b,&branch,0,0,0,1));
    assert(!buf2d_vox_obj_draw_1g(&image,&depth,&branch,INT_MIN,0,1));
    assert(!buf2d_vox_obj_draw_pl(&depth,&branch,0,0,3,1,0,EDGE));
    assert(!buf2d_vox_obj_draw_pl(&image,&branch,0,0,0,1,0,EDGE));
    assert(!buf2d_vox_obj_draw_pl(&image,&branch,0,0,3,1,2,EDGE));
    assert(!buf2d_vox_obj_draw_pl_scaled(&image,&branch,0,0,3,1,0,EDGE,-1,0,0,1));
    assert(!buf2d_vox_obj_draw_3g_scaled(&image,&depth,b,&branch,0,0,0,1,0,2,0,1,EDGE));
    assert(!buf2d_vox_obj_draw_3g_shadows(&image,&depth,b,0,0,0,1,32));
    assert(!buf2d_vox_obj_get_img_w_3g(b,-1) && !buf2d_vox_obj_get_img_h_3g(b,12));
    VoxBrush broken=*b;
    broken.layer[1].w++;
    assert(!buf2d_vox_obj_draw_3g(&image,&depth,&broken,&branch,0,0,0,1));
    VoxBrush empty={6,7,8,1,{{0}}};
    assert(!buf2d_vox_brush_create(&empty,(const U *)b->layer[0].data));
    empty.base=4;
    assert(!buf2d_vox_brush_create(&empty,NULL));
    assert(!buf2d_vox_obj_draw_3g(&image,&depth,&empty,&branch,0,0,0,1));
    unchanged();
}
int main(void) {
    make_brushes();
    assert(buf2d_create(&image) && buf2d_create(&depth));
    check_brush(0);
    check_brush(1);
    check_subdivision();
    check_planar();
    VoxBrush brush={6,7,4,1,{{0}}};
    U table[42];
    for (int j=0;j<42;j++) table[j]=front_depth[j];
    assert(buf2d_vox_brush_create(&brush,table));
    check_selection(&brush);
    check_invalid(&brush);
    buf2d_vox_brush_delete(&brush);
    buf2d_delete(&depth);
    buf2d_delete(&image);
    assert(!blocks);
    puts("PASS BUF2D voxel brush ownership, projection, depth, slices, selection, shadows and rejection");
    return 0;
}
