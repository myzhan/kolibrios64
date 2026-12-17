#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "../../user/log_el/circuit.h"

static Circuit a,b;
static char data[FILE_CAP+1];
static void run(int n) {for(int i=0;i<n;i++) tick(&a,4);}
static int bit(int x,int y) {return cell(&a,(Pos){x,y})==HIGH;}
int main(int argc,char **argv) {
    assert(argc==17);
    int products=0;
    for(int i=1;i<argc;i++) {
        FILE *f=fopen(argv[i],"rb");assert(f);
        size_t n=fread(data,1,FILE_CAP,f);fclose(f);
        data[n]=0;
        if(!parse(&a,data)) {fprintf(stderr,"parse %s\n",argv[i]);return 1;}
        assert(serialize(&a,data) && parse(&b,data));
        assert(a.w==b.w && a.h==b.h && a.ng==b.ng && a.nl==b.nl);
        assert(!memcmp(a.gate,b.gate,sizeof(Gate)*a.ng));
        for(int j=0;j<a.nl;j++) {
            assert(!strcmp(a.label[j].name,b.label[j].name));
            assert(a.label[j].state==b.label[j].state);
            assert(index_of(a.label[j].at)==index_of(b.label[j].at));
        }
        if(memcmp(a.cell,b.cell,CELLS)) {fprintf(stderr,"roundtrip %s\n",argv[i]);return 1;}
        if(strstr(argv[i],"mn_4bit")) {
            for(int x=0;x<16;x++) for(int y=0;y<16;y++) {
                stop(&a);
                for(int j=0;j<8;j++) a.label[j].state=((x+16*y)>>j)&1?'o':'z';
                run(900);
                int v=0;
                for(int j=0;j<8;j++) v|=bit(190-12*j,183)<<j;
                if(v!=x*y) {fprintf(stderr,"%d x %d got %d\n",x,y,v);return 1;}
                products++;
            }
        }
        if(strstr(argv[i],"and_2")) {
            a.label[0].state='o';run(100);assert(!bit(56,26));
            a.label[1].state='o';run(100);assert(bit(56,26));
            a.label[0].state='z';run(100);assert(!bit(56,26));
        }
    }
    assert(products==256);
    assert(!parse(&a,"size 513 12"));
    assert(!parse(&a,"size 16 16 points 1 5 16 1"));
    assert(!parse(&a,"size 16 16 elements 1 2 3 0 bogus"));
    assert(!parse(&a,"size 16 16 points 2 1 1 1"));
    puts("PASS 16 LogEl round trips, live inputs, all 256 four-bit products and invalid files");
}
