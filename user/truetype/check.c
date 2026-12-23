#include "truetype.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int blocks,blits;
long native_call(long sys,long op,long arg,long x,long y) {
    if (sys==13 && op==155) {
        assert(arg==(1<<29) && x && !y);
        int *blit=(int *)x;
        assert(blit[0]==18 && blit[1]==418 && blit[2]>0 && blit[3]==32);
        ++blits;
        return 0;
    }
    assert(sys==10 && !x && !y);
    if (op==48) {
        void *p=malloc(arg);
        assert(p);
        blocks++;
        return (long)p;
    }
    assert(op==49 && arg && blocks>0);
    free((void *)arg);
    blocks--;
    return 0;
}

static void specimen(const TTFont *f,const char *s,int height,const char *file) {
    int w=get_width(s,f,height);
    assert(w>0 && w<=686);
    TTPicture *pic=text_out_mem(s,f,height,0x005a9b,0xffffff);
    assert(pic && pic->width==w && pic->height==height);
    unsigned n=w*height;
    Byte *mask=malloc(n);
    assert(!truetype(s,f,mask,w,height));
    int clear=0,ink=0,partial=0;
    for (unsigned i=0;i<n;i++) {
        unsigned a=mask[i];
        assert(pic->bgr[3*i+2]==255-a && pic->bgr[3*i+1]==(90*a+255*(255-a))/255);
        if (!a) clear++;
        else if (a==255) ink++;
        else partial++;
    }
    assert(clear && ink && partial);
    FILE *out=fopen(file,"wb");
    assert(out && fwrite(pic,1,8+3*n,out)==8+3*n && !fclose(out));
    free(mask);
    free_picture(pic);
}
static void probe(const char *name,int mono) {
    FILE *src=fopen(name,"rb");
    assert(src && !fseek(src,0,SEEK_END));
    long len=ftell(src);
    rewind(src);
    Byte *data=malloc(len);
    assert(data && fread(data,1,len,src)==(unsigned long)len && !fclose(src));
    TTFont f;
    for (int i=0;i<512;i++) assert(!init_font(&f,data,i));
    assert(!init_font(&f,data,len/2));
    assert(get_width("A",&f,30)<0);
    assert(init_font(&f,data,len));
    assert((get_width("WWW",&f,64)==get_width("iii",&f,64))==mono);
    int w=get_width("Я",&f,64);
    assert(w>0 && get_length("ЯЮ",&f,64,w)==2 && !get_length("Я",&f,64,w-1));
    assert(get_width("",&f,32)==0 && get_width("A",&f,0)<0);
    assert(get_width("\xf0\x9f",&f,32)>0);
    Byte narrow[34];
    memset(narrow,42,sizeof narrow);
    assert(!truetype("jÁ",&f,narrow+1,1,32) && narrow[0]==42 && narrow[33]==42);
    assert(truetype("x",&f,narrow,-1,32)<0);
    specimen(&f,"KolibriOS 64",64,mono?"mono":"istok");
    specimen(&f,"Жизнь Áé",48,mono?"mono-utf8":"istok-utf8");
    if (!mono) {
        specimen(&f,"x",68,"edited");
        specimen(&f,"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ",38,"cyrillic");
        specimen(&f,"The quick brown fox jumps over the lazy dog.",32,"direct");
        assert(!text_out("Direct output",&f,32,0,0xffffff,18,418) && blits==1);
    }
    assert(!blocks);
    free(data);
}
int main(int argc,char **argv) {
    assert(argc==3 && START() && version()==1 && version_min()==0);
    probe(argv[1],0);
    probe(argv[2],1);
    puts("PASS TrueType metrics, UTF-8 boundaries, antialiasing, clipping, allocations and truncated fonts");
}
