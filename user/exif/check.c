// Test the same freestanding parser against independent JPEG fixtures.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define EXIF_HOST
#include "exif.c"
#ifdef __APPLE__
#define LABEL "_tags"
#else
#define LABEL "tags"
#endif
__asm__(".text\n.globl " LABEL "\n" LABEL ":\n.incbin \"tags.raw\"\n");

static void probe(const byte *bytes,uint n,int complete) {
    Metadata m;
    Line line;
    int parsed=parse(&m,(Span){bytes,n,0});
    if (complete) {
        assert(parsed==1 && m.main.count==4 && m.exif.count==3 && m.gps.count==2);
        assert(m.jpg.p && m.jpg.n>100 && m.maker.group==NIKON);
        describe(&line,GPS,find(&m.gps,2));
        assert(!strcmp(line.text,"GPS latitude: 35/1, 5/1, 21/2"));
        describe(&line,EXIF,find(&m.exif,0x829a));
        assert(!strcmp(line.text,"Exposure time: 1/125"));
        describe(&line,NIKON,find(&m.maker,2));
        assert(!strcmp(line.text,"ISO: 400"));
    }
    Directory *dirs[]={&m.main,&m.exif,&m.gps,&m.maker,&m.interop,&m.preview};
    for (unsigned i=0;i<6;i++) {
        Directory *d=dirs[i];
        for (uint j=0;j<d->count;j++) {
            describe(&line,d->group,entry(d,j));
            assert(line.length<=LIMIT && !line.text[line.length]);
        }
    }
}
int main(int argc,char **argv) {
    assert(argc==3);
    for (int i=1;i<argc;i++) {
        byte bytes[8192];
        FILE *f=fopen(argv[i],"rb");
        assert(f);
        uint n=fread(bytes,1,sizeof bytes,f);
        assert(n && n<sizeof bytes);
        fclose(f);
        probe(bytes,n,1);
        for (uint j=0;j<n;j++) probe(bytes,j,0);
        for (uint j=0;j<512;j++) {
            bytes[j]^=255;
            probe(bytes,n,0);
            bytes[j]^=255;
        }
    }
    puts("PASS EXIF II/MM, every truncation and damaged IFD offsets/types");
}
