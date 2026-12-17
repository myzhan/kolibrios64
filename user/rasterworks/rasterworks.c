// Native counterpart to develop/ktcc/libc.obj/samples/clayer/rasterworks.c.
#include "rasterworks.h"
extern long native_call(long,long,long,long,long);
#define PROC(op,a,b) native_call(10,op,(long)(a),(long)(b),0)
#define IMPORT(name,label) __typeof__(&name) name=(void*)PROC(29,h,label); if((long)name<=0)goto fail

Canvas *demo_main(void) {
    long h=PROC(23,"/LIB/RASTERWORKS.K64",0);
    if(h<=0) return 0;
    IMPORT(drawText,"drawText");
    IMPORT(countUTF8Z,"cntUTF-8");
    IMPORT(charsFit,"charsFit");
    IMPORT(strWidth,"strWidth");
    long count=PROC(29,h,"countUTF8Z");
    if(count!=(long)countUTF8Z) goto fail;
    const unsigned x_size=768,y_size=256;
    const char *string="Пример/Example";
    unsigned ln_str=countUTF8Z(string,-1);
    if(ln_str!=14 || charsFit(x_size,24)<ln_str || strWidth(ln_str,24)!=168) goto fail;
    Canvas *buffi=(void*)PROC(48,x_size*y_size*3+8,0);
    if((long)buffi<=0) goto fail;
    buffi->width=x_size;
    buffi->height=y_size;
    for(unsigned i=0;i<x_size*y_size*3;i++) buffi->pixels[i]=255;

    // Same string, positions, colours and packed style words as the sample.
    const unsigned styles[]={0x30C18,0x1030C18,0x2030C18,0x4030C18,0x8030C18,0x0F031428};
    for(unsigned i=0;i<6;i++) {
        Layout l=drawText(buffi,5,i*32,string,ln_str,0xFF000000,styles[i]);
        if(l.start!=5 || l.width!=(i==5?20:12)) goto fail;
    }
    PROC(25,h,0);
    return buffi;
fail:
    PROC(25,h,0);
    return 0;
}
