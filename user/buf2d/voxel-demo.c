// Original e6_vox_1g and e7_vox_3g use the same four Z-axis rotations.
#include "voxel.h"
extern const Byte vaz2106[26744];
static void vox_rotate(Byte *data) {
    for (int i=4;i<12;i+=4) {
        Byte tmp=data[i];
        data[i]=data[i+2]; data[i+2]=data[i+3];
        data[i+3]=data[i+1]; data[i+1]=tmp;
    }
}

static int vox_show(int id) {
    static const unsigned depth[42]={
        0,0,1,1,0,0, 0,2,2,2,2,0, 2,2,2,2,2,2, 2,3,2,2,3,2,
        2,3,3,3,3,2, 0,3,3,3,3,0, 0,0,3,3,0,0
    };
    int w=id==6?256:384,h=id==6?256:448;
    if (!create(&a,5,5,w,h,0xffffff,0)) return 0;
    Buf z={0,0,0,w,h,0,32};
    if (!buf2d_create(&z)) return 0;
    long addr=OS(10,48,sizeof vaz2106,0,0);
    int ok=addr>0;
    if (ok) {
        Byte *p=(Byte *)addr;
        for (unsigned i=0;i<sizeof vaz2106;i++) p[i]=vaz2106[i];
        VoxModel model={p,sizeof vaz2106};
        if (id==6) {
            for (int i=0;i<4 && ok;i++) {
                ok=buf2d_vox_obj_draw_1g(&a,&z,&model,(i&1)*128,(i>>1)*128,7);
                vox_rotate(p);
            }
        } else {
            VoxBrush brush={6,7,4,3,{{0}}};
            ok=buf2d_vox_brush_create(&brush,depth) &&
               buf2d_vox_obj_draw_3g(&a,&z,&brush,&model,0,0,0,6) &&
               buf2d_vox_obj_draw_3g_shadows(&a,&z,&brush,0,0,0,6,3);
            for (int i=0;i<3 && ok;i++) {
                vox_rotate(p);
                ok=buf2d_vox_obj_draw_3g(&a,&z,&brush,&model,i*100,0,0,5);
            }
            buf2d_vox_brush_delete(&brush);
        }
        OS(10,49,addr,0,0);
    }
    buf2d_delete(&z);
    return ok;
}
