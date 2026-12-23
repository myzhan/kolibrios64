// Test the same freestanding parser against independent JPEG fixtures.
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "exif.h"
#ifdef __APPLE__
#define LABEL "_tags"
#else
#define LABEL "tags"
#endif
__asm__(".text\n.globl " LABEL "\n" LABEL ":\n.incbin \"tags.raw\"\n");

static void probe(const unsigned char *bytes,unsigned n,int complete) {
    ExifDirectory root,exif,gps,maker,interop;
    ExifSpan jpg;
    int parsed=exif_get_app1(bytes,&root,n);
    exif_get_child(&root,&exif,0x8769);
    exif_get_child(&root,&gps,0x8825);
    exif_get_child(&exif,&interop,0xa005);
    exif_get_app2(&root,&maker);
    exif_get_thumbnail(&root,&jpg);
    char line[81];
    if (complete) {
        assert(parsed==1 && root.count==4 && exif.count==3 && gps.count==2);
        assert(jpg.p && jpg.n>100 && maker.count==1);
        assert(exif_get_tag_id(&gps,2,line,sizeof line));
        assert(!strcmp(line,"GPS latitude: 35/1, 5/1, 21/2"));
        assert(exif_get_tag_id(&exif,0x829a,line,sizeof line));
        assert(!strcmp(line,"Exposure time: 1/125"));
        assert(exif_get_tag_id(&maker,2,line,sizeof line));
        assert(!strcmp(line,"ISO: 400"));
        assert(!exif_get_tag(&root,0,line,sizeof line) && !*line);
        assert(!exif_get_tag(&root,5,line,sizeof line) && !*line);
        assert(!exif_get_tag_id(&root,0x7777,line,sizeof line) && !*line);
        memset(line,'!',sizeof line);
        assert(!exif_get_tag(&root,1,line,0) && *line=='!');
        assert(!exif_get_tag(&root,1,line,1) && !*line && line[1]=='!');
        assert(exif_get_tag(&root,1,line,4)==3 && !strcmp(line,"Man") && line[4]=='!');
        ExifDirectory dir=root;
        assert(exif_get_child(&dir,&dir,0x8769) && dir.count==3);
        assert(!exif_get_child(&dir,&dir,0x7777) && !dir.bytes.p && !dir.count);
        assert(exif_get_app1(bytes,&dir,1UL<<32)<0 && !dir.bytes.p);
    }
    ExifDirectory *dirs[]={&root,&exif,&gps,&maker,&interop};
    for (unsigned i=0;i<5;i++) {
        ExifDirectory *d=dirs[i];
        for (unsigned j=1;j<=d->count;j++) {
            int len=exif_get_tag(d,j,line,sizeof line);
            assert(len>0 && len<=80 && !line[len]);
        }
    }
}
int main(int argc,char **argv) {
    assert(argc==3);
    for (int i=1;i<argc;i++) {
        unsigned char bytes[8192];
        FILE *f=fopen(argv[i],"rb");
        assert(f);
        unsigned n=fread(bytes,1,sizeof bytes,f);
        assert(n && n<sizeof bytes);
        fclose(f);
        probe(bytes,n,1);
        for (unsigned j=0;j<n;j++) probe(bytes,j,0);
        for (unsigned j=0;j<512;j++) {
            bytes[j]^=255;
            probe(bytes,n,0);
            bytes[j]^=255;
        }
    }
    puts("PASS EXIF II/MM, every truncation and damaged IFD offsets/types");
}
