// Host-side tests of the exact freestanding parser used by both clients.
#include <stdio.h>
#include <assert.h>
#include <string.h>
typedef unsigned char Byte;
typedef unsigned int U;
#include "../../user/info3ds/model.h"
#include "../../user/info3ds/coords.h"
static Byte buf[CAP],stl[CAP];
int main(int argc,char **argv) {
    float x;
    assert(decimal_coord("-12.25",&x) && x==-12.25f);
    assert(decimal_coord("+.5",&x) && x==.5f);
    assert(!decimal_coord("-.",&x) && !decimal_coord("1.2.3",&x));
    assert(!decimal_coord("12345678901234",&x));
    U len=make_mesh(buf,3,1);
    assert(index_file(buf,len) && count==4);
    Byte *points=buf+20;
    Byte marked[3]={1,0,1};
    for(U k=0;k<9;k++) set_coord(points+4*k,k);
    for(U k=0;k<3;k++) assert(average_coord(points,3,marked,k));
    for(U k=0;k<9;k++) assert(number(points+4*k)==3+k%3);
    marked[0]=0;
    assert(!average_coord(points,3,marked,0));
    Change change={1,{0x3f800000,0xbf800000,0}};
    assert(apply_change(points,3,&change) && number(points+12)==1 && number(points+16)==-1);
    change.xyz[0]=0;change.xyz[2]=0x7fc00000;
    assert(!apply_change(points,3,&change) && number(points+12)==1);
    change.index=3;
    assert(!apply_change(points,3,&change));
    assert(index_file(buf,make_mesh(buf,65535,65535)));
    assert(!make_mesh(buf,65536,1));
    assert(argc>2);
    FILE *f=fopen(argv[1],"rb");
    assert(f);
    U size=fread(buf,1,CAP,f);
    fclose(f);
    assert(index_file(buf,size));
    assert(!remove_chunk(0));
    for(U i=0;i<count;i++) {
        Node *n=&nodes[i];
        printf("%u %04x %s\n",i,n->id,description(n->id));
        if(n->id==0x4110 || n->id==0x4120) assert(!remove_chunk(i));
    }
    static U colors[65536];
    for(int a=2;a<argc;a++) {
        f=fopen(argv[a],"rb");
        assert(f);
        U n=fread(stl,1,CAP,f),colored=0;
        fclose(f);
        assert(index_file(stl,n));
        for(U j=0;j<count;j++) if(nodes[j].id==0x4120) {
            face_colors(j,colors);
            for(U k=0;k<i3_word(stl+nodes[j].off+6);k++)
                if(colors[k]!=default_color) colored++;
        }
        if(strstr(argv[a],"knight.3ds")) assert(colored==792);
    }
    for(U i=6;i<size;i++) {
        put32(buf+2,i);
        index_file(buf,i);
    }
    for(U num=1;num<85000;num+=21845) {
        put32(stl+80,num);
        size=from_stl(buf,stl,84+num*50);
        assert(index_file(buf,size));
        U parts=(num+21844)/21845;
        assert(count==2+4*parts);
        assert(i3_word(buf+nodes[4].off+6)==3*(num>21845?21845:num));
        assert(remove_chunk(2) && count==2+4*(parts-1));
        assert(i3_dword(buf+2)==bytes && i3_dword(buf+8)==bytes-6);
        assert(!from_stl(buf,stl,83+num*50));
    }
    header(buf,0x4d4d,12);
    header(buf+6,0x4000,6);
    assert(!index_file(buf,12));
    header(buf+6,0x4110,0xffffffff);
    assert(!index_file(buf,12));
    for(U i=0;i<21;i++) header(buf+i*6,0x4100,(21-i)*6);
    put16(buf,0x4d4d);
    assert(!index_file(buf,126));
}
