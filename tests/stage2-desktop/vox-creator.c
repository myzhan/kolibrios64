#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../../user/voxel/tree.h"
#include "../../user/vox_creator/sections.h"
static Tree tree;
static U top[64],side[64],front[64],ring[192];
static Byte data[CAP];
int main(void) {
    Sections s={.texture={top,side,front},.width={8,8,7}};
    assert(!prepare_sections(&s,&tree,0,ring));
    s.width[2]=8;
    for(int i=0;i<64;i++) {top[i]=0xff0000;side[i]=0xff00;front[i]=255;}
    assert(prepare_sections(&s,&tree,0,ring));
    assert(next_section(&s,&tree)==1);
    assert(voxel(&tree,3,0,3,0,0)==255 && voxel(&tree,3,1,3,0,0)==EMPTY);
    while(next_section(&s,&tree)>0) {}
    unsigned count=0;
    for(int z=0;z<8;z++) for(int y=0;y<8;y++) for(int x=0;x<8;x++) {
        U c=voxel(&tree,x,y,z,0,0);
        if(c!=EMPTY) count++;
        if(x==7) assert(c==0xff00);
        else if(z==7) assert(c==0xff0000);
        else if(!x || !z || !y || y==7) assert(c==255);
        else assert(c==EMPTY);
    }
    assert(count==512-216);
    memset(top,0,sizeof top);
    top[4*8+3]=0xabcdef;
    assert(prepare_sections(&s,&tree,1,ring));
    while(next_section(&s,&tree)>0) {}
    assert(voxel(&tree,3,3,3,0,0)==0xff00 && voxel(&tree,0,0,0,0,0)==255);
    assert(prepare_sections(&s,&tree,0,ring));
    while(next_section(&s,&tree)>0) {}
    assert(voxel(&tree,0,0,0,0,0)==EMPTY);
    rotate_tree(&tree,0);
    U n=encode_tree(&tree,data);
    assert(decode_tree(&tree,data,n));
    assert(voxel(&tree,4,3,3,0,0)==0xff00);
    // Odd-sized masks must not wrap the final row onto the first one.
    for(int i=0;i<3;i++) s.width[i]=5;
    for(int i=0;i<25;i++) top[i]=0xffff00;
    assert(prepare_sections(&s,&tree,0,ring));
    while(next_section(&s,&tree)>0) {}
    assert(tree.header[0]==3 && voxel(&tree,4,4,4,0,0)==0xff00);
    assert(voxel(&tree,5,4,4,0,0)==EMPTY);
    puts("PASS Vox Creator colors, hollow shell, interruption, append, transparency and rotation");
}
