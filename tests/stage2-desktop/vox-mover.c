#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../../user/voxel/tree.h"
#include "../../user/vox_mover/translate.h"
static Tree src,dst;
static Byte raw[CAP],encoded[CAP];
static const int shift[]={-1,1,-1};
static U check_level(U i,U x,U y,U z,U half,U mask) {
    if(!half) {
        U c=voxel(&dst,(x+mask)&mask,(y+1)&mask,(z+mask)&mask,0,0);
        assert(c==(src.pool[i].color&0xffffff));
        return 1;
    }
    U count=0;
    for(U j=src.pool[i].child;j;j=src.pool[j].next) {
        U b=src.header[4+(src.pool[j].color>>24)];
        count+=check_level(j,x+half*(b&1),y+half*(b>>1&1),z+half*(b>>2&1),half/2,mask);
    }
    return count;
}
int main(int argc,char **argv) {
    assert(argc==10);
    for(int k=1;k<argc;k++) {
        FILE *f=fopen(argv[k],"rb");assert(f);
        U n=fread(raw,1,CAP,f);
        fclose(f);
        assert(decode_tree(&src,raw,n));
        assert(translate_tree(&src,&dst,shift));
        assert(encode_tree(&src,encoded)==n && !memcmp(raw,encoded,n));
        U width=1u<<raw[0];
        assert(check_level(1,0,0,0,width/2,width-1)>0);
    }
    Byte blank[]={2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0};
    assert(decode_tree(&src,blank,sizeof blank));
    assert(voxel(&src,0,0,0,0xff0000,1)!=EMPTY);
    assert(voxel(&src,3,3,3,0x0000ff,1)!=EMPTY);
    rotate_tree(&src,0);
    assert(translate_tree(&src,&dst,shift));
    assert(voxel(&dst,2,1,3,0,0)==0xff0000 && voxel(&dst,3,0,2,0,0)==255);
    assert(dst.live==4);
    src.header[0]=1;
    assert(translate_tree(&src,&dst,shift) && dst.live==3);
    src.header[0]=3;
    assert(translate_tree(&src,&dst,shift) && dst.live==1);
    assert(!translate_tree(&src,&src,shift));
    puts("PASS Vox Mover nine source trees, wraparound, orientation and depth");
}
