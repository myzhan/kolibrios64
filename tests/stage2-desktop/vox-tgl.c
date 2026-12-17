#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/voxel/tree.h"
#include "../../user/vox_tgl/mesh.h"
static Tree model;
static Mesh mesh;
static Byte raw[CAP],copy[CAP];
static void blank(int level) {
    Byte root[]={2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0};
    root[0]=level;
    assert(decode_tree(&model,root,sizeof root));
}
int main(int argc,char **argv) {
    assert(argc==10);
    blank(2);
    mesh_build(&model,&mesh);
    assert(!mesh.count && !mesh.facets);
    for(U i=0;i<64;i++) assert(voxel(&model,i%4,i/4%4,i/16,i,1)==i);
    for(U axis=0;axis<3;axis++) {
        rotate_tree(&model,axis);
        mesh_build(&model,&mesh);
        assert(mesh.count==64 && mesh.facets==96);
        for(U i=0;i<64;i++) {
            Cell *c=mesh.cells+i;
            assert(voxel(&model,c->x,c->y,c->z,0,0)==c->color);
            assert(c->faces==(U)((c->x==0)|((c->x==3)<<1)|((c->y==0)<<2)|
                             ((c->y==3)<<3)|((c->z==0)<<4)|((c->z==3)<<5)));
        }
    }
    model.header[0]=1;
    mesh_build(&model,&mesh);
    assert(mesh.count==8 && mesh.facets==24);
    blank(2);
    at_level(&model,0,0,0,1,1,1);
    for(U i=0;i<4;i++) voxel(&model,2,i%2,i/2,2,1);
    mesh_build(&model,&mesh);
    assert(mesh.count==5 && mesh.facets==17 && !(mesh.cells[0].faces&2));
    voxel(&model,2,1,1,EMPTY,1);
    mesh_build(&model,&mesh);
    assert(mesh.count==4 && (mesh.cells[0].faces&2));
    blank(2);
    voxel(&model,1,1,1,1,1);
    mesh_build(&model,&mesh);
    assert(normal_component(mesh.cells,1,3,1)==-1);
    voxel(&model,2,2,1,1,1);
    mesh_build(&model,&mesh);
    assert(mesh.cells[0].diagonals==(1u<<3) && mesh.cells[1].diagonals==1);
    assert(normal_component(mesh.cells,1,3,1)==1);
    assert(normal_component(mesh.cells,1,3,0)==-1);
    blank(11);
    assert(voxel(&model,2047,2047,2047,0xff1020,1)==0xff1020);
    U len=encode_tree(&model,raw);
    assert(decode_tree(&model,raw,len));
    mesh_build(&model,&mesh);
    assert(mesh.cells[0].x==2047 && mesh.facets==6);
    raw[0]=12;
    assert(!decode_tree(&model,raw,len));
    for(int k=1;k<argc;k++) {
        FILE *f=fopen(argv[k],"rb");assert(f);
        len=fread(raw,1,CAP,f);fclose(f);
        assert(decode_tree(&model,raw,len));
        mesh_build(&model,&mesh);
        assert(mesh.count && mesh.count<=model.live && mesh.facets<=6*mesh.count);
        assert(encode_tree(&model,copy)==len && !memcmp(raw,copy,len));
    }
    puts("PASS Vox TGL face masks, mixed depths, level 11 and nine source models");
}
