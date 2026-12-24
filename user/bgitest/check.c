// Exercise sparse CHR directories and malformed glyphs with the viewer's parser.
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bgitest.c"

static Byte storage[FONTS][16384];
static int files, fixture, rejects;

Reply native_call(long n,long service,long arg,long c,long d,long e) {
    (void)c; (void)d; (void)e;
    assert(n==10);
    if(service==49) {
        rejects++;
        return (Reply){0,0};
    }
    assert(service==51 && files<FONTS);
    int id=files++;
    if(fixture && id==0) return (Reply){-1,0};
    const char *name=(const char *)arg;
    char path[40];
    snprintf(path,sizeof path,"fonts/%s",name+11);
    FILE *fp=fopen(path,"rb");
    assert(fp);
    Byte *buf=storage[id];
    size_t size=fread(buf,1,sizeof storage[0],fp);
    assert(feof(fp));
    fclose(fp);
    if(fixture && id==2) size--;
    return (Reply){(long)buf,size};
}

void rotation(float radians,float *cosine,float *sine) {
    *cosine=cosf(radians);
    *sine=sinf(radians);
}

int main(void) {
    init_fonts();
    assert(loaded==FONTS && rejects==0);
    for(int i=0;i<FONTS;i++) {
        Font f=fonts[i];
        assert(f.id==(unsigned)i+4 && selection[i]==i);
        Byte *buf=storage[i];
        size_t n=f.vectors-buf+f.size;
        assert(!prepare(&f,buf,0));
        assert(!prepare(&f,buf,n-1));
        size_t offsets=f.offsets-buf;
        buf[offsets]=1;
        assert(!prepare(&f,buf,n));
        buf[offsets]=0;
        size_t start=f.vectors-buf,end=start+word(f.offsets+2);
        memset(buf+start,0xff,end-start);
        assert(!prepare(&f,buf,n));
    }
    loaded=files=0;
    fixture=1;
    memset(fonts,0,sizeof fonts);
    init_fonts();
    assert(loaded==9 && rejects==1);
    assert(!fonts[0].data && fonts[1].id==4);
    assert(!fonts[2].data && fonts[3].id==5);
    page=2;
    reset();
    assert(current==1);
    keypress(0,0x3c);
    assert(current==3);
    keypress(0,0x57);
    assert(current==3);
    keypress('9',0);
    assert(current==10);
    keypress('r',0);
    assert(current==1);
    assert(nearest(2.5f)==2 && nearest(-1.5f)==-2);
    Point p=transform(6,-2,0,1,0);
    assert(p.x==5 && p.y==1);
    italic=1;
    p=transform(10,5,1,0,1);
    assert(p.x==5 && p.y==12);
    puts("PASS BGITest 11 CHR fonts, corrupt intervals, sparse IDs, rounding and rotation");
    return 0;
}
