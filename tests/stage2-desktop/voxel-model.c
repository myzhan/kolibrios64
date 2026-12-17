#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/voxel/tree.h"
#include "../../user/voxel/projection.h"
static Tree model;
static Byte original[CAP],saved[CAP];
int main(int argc,char **argv) {
    assert(argc==10);
    assert(shade_mix(255,0xefffff)==0x777ffe);
    make_brushes();
    assert(brushes[0][0][2]==1 && brushes[0][0][0]==0);
    assert(brushes[1][0][3]==3 && brushes[1][1][5]==9);
    assert(depth_color(0xff00ff,9,4)==0xb600b6);
    assert(depth_color(0xffffff,128,64)==0xdedede);
    for(int camera=0;camera<2;camera++) for(int level=0;level<4;level++) {
        int width=6<<level,height=(camera?4:7)<<level;
        Byte *p=brushes[camera][level];
        for(int y=0;y<height;y++) for(int x=0;x<width;x++)
            assert(p[y*width+x]==p[y*width+width-1-x]);
    }
    for(int i=1;i<argc;i++) {
        FILE *file=fopen(argv[i],"rb");
        assert(file);
        U n=fread(original,1,CAP,file);
        fclose(file);
        assert(decode_tree(&model,original,n));
        assert(!decode_tree(&model,original,n-4));
        for(U axis=0;axis<3;axis++)
            for(int step=0;step<4;step++) rotate_tree(&model,axis);
        assert(encode_tree(&model,saved)==n && !memcmp(original,saved,n));
    }
    Byte root[]={2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0};
    assert(decode_tree(&model,root,sizeof root));
    assert(voxel(&model,1,2,3,0xff0088,1)==0xff0088);
    rotate_tree(&model,0);
    assert(voxel(&model,1,1,3,0,0)==0xff0088);
    assert(voxel(&model,1,1,3,EMPTY,1)==0);
    assert(voxel(&model,1,1,3,0,0)==EMPTY);
    assert(at_level(&model,0,0,1,0,0,1)==0xff0088);
    assert(at_level(&model,0,0,1,0x123456,1,1)==0x123456);
    assert(voxel(&model,1,1,3,0,0)==EMPTY);
    for(U i=0;i<64;i++) voxel(&model,i%4,i/4%4,i/16,i,1);
    assert(model.live==73 && model.high==73);
    U size=encode_tree(&model,saved);
    assert(decode_tree(&model,saved,size));
    for(U i=0;i<64;i++) assert(voxel(&model,i%4,i/4%4,i/16,0,0)==i);
    root[5]=0;
    assert(!decode_tree(&model,root,sizeof root));
    root[5]=1;root[15]=1;
    assert(!decode_tree(&model,root,sizeof root));
    puts("PASS nine stock VOX round trips, rotations, edits and malformed trees");
}
