#include <assert.h>
#include <stdio.h>
#include <string.h>

static unsigned char field[65536];
static int width,height,mode,player;
#include "../../user/soko/levels.h"

static void check_errors(void) {
    static const unsigned char ok[]={0xf1,3,1,1,'A',0x20,0x60,0x10,255,0xf0};
    static const unsigned char invalid[][9]={
        {0xf4,3,1,0,0x20,0x60,0x10,255,0xf0},
        {0xf1,3,1,0,0x20,0x60,0x11,255,0xf0},
        {0xf1,3,1,0,0x20,0x21,255,0xf0,0xf0},
        {0xf1,3,1,0,0x20,0x60,0xc0,255,0xf0},
        {0xf1,3,1,0,0x20,0x60,0x10,255,0xf1}
    };
    assert(load_levels(ok,sizeof ok));
    for (unsigned i=0;i<sizeof ok-1;++i) assert(!load_levels(ok,i));
    for (unsigned i=0;i<sizeof invalid/sizeof invalid[0];++i)
        assert(!load_levels(invalid[i],sizeof invalid[i]));
    assert(level_count==1 && strcmp(level_name(0),"A")==0);
    assert(!decode_level(-1) && !decode_level(1) && decode_level(0));
    assert(player==0 && field[1]==6 && field[2]==1);
}

int main(int argc,char **argv) {
    static unsigned char data[131072];
    int count=0,playable=0;
    check_errors();
    assert(argc>1);
    for (int i=1;i<argc;++i) {
        FILE *fp=fopen(argv[i],"rb");
        assert(fp);
        size_t size=fread(data,1,sizeof data,fp);
        assert(!ferror(fp) && feof(fp));
        fclose(fp);
        if (!load_levels(data,(unsigned)size)) {
            fprintf(stderr,"Cannot load %s\n",argv[i]);
            return 1;
        }
        const unsigned char *record=data;
        for (int j=0;j<level_count;++j) {
            const char *name=level_name(j);
            assert(strlen(name)==record[3] && !memcmp(record+4,name,record[3]));
            memset(field,0xef,sizeof field);
            if (decode_level(j)) {
                assert(mode==record[0] && width==record[1] && height==record[2]);
                assert(player>=0 && player<width*height && (field[player]&0xfe)==2);
                const unsigned char *run=record+4+record[3];
                int end=0;
                for (int k=0;k<width*height;++k) {
                    if (k==end) end+=1+(*run++&15);
                    assert(field[k]==(run[-1]>>4));
                }
                assert(end==width*height && field[end]==0xef);
                ++playable;
            } else {
                assert(!strcmp(name,"Reus") || !strcmp(name,"Sergeev"));
            }
            record=memchr(record,255,(size_t)(data+size-record));
            assert(record);
            ++record;
            ++count;
        }
        assert(record==data+size);
    }
    if (argc==67) assert(count==3809 && playable==3807);
    printf("PASS Soko %d files, %d entries, %d playable boards\n",argc-1,count,playable);
    return 0;
}
