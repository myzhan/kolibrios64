/* Exercise the installed archive and module ABIs. Keep inline header
   implementations out of the probe so it must link the exported code. */
#define K64_LIBIMG_EXTERNAL 1
#include <clayer/libimg.h>
#include <clayer/ini.h>
#include <clayer/network.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct { unsigned long width, start; } Layout;
extern Layout drawText(void *, unsigned, unsigned, const void *, unsigned, unsigned, unsigned);
extern unsigned cntUTF_8(const char *, int);
extern unsigned charsFit(unsigned, unsigned);
extern unsigned strWidth(unsigned, unsigned);

/* Credit a trace only when the entire process returns success. */
#define CALL(name) (puts("CALL " #name), name)
#define CHECK(test) do { if (!(test)) { printf("failed line %d\n",__LINE__); return 1; } } while (0)

static int resolver(void) {
    unsigned ip=CALL(inet_addr)("127.1");
    CHECK(ip==0x0100007f && !strcmp(CALL(inet_ntoa)(ip),"127.0.0.1"));
    addrinfo *list=0, hints={0};
    hints.ai_flags=AI_NUMERICHOST;
    CHECK(!CALL(getaddrinfo)("127.0.0.1","32001",&hints,&list));
    CHECK(list && list->ai_addr && list->ai_addr->sin_port==htons(32001));
    CALL(freeaddrinfo)(list);
    CHECK(CALL(getaddrinfo)("name.test",0,&hints,&list)==EAI_NONAME && !list);
    return 0;
}

static const char path[]="/sdk.ini";
static int sections, keys;
static int on_section(const char *file, const char *group) {
    if (!strcmp(file,path) && !strcmp(group,"test")) ++sections;
    return 1;
}
static int on_key(const char *file, const char *group, const char *name, const char *value) {
    if (!strcmp(file,path) && !strcmp(group,"test") && !strcmp(name,"n") && !strcmp(value,"-42"))
        ++keys;
    return 1;
}

static int settings(void) {
    char value[8];
    unsigned mods=0;
    /* The FAT fixture's preinstalled files are read-only. */
    CHECK(CALL(ini_set_str)("/locked.ini","test","hot","Delete",6)==-1);
    CHECK(!CALL(ini_set_str)(path,"test","hot","Delete",6));
    CHECK(!CALL(ini_get_str)(path,"test","hot",value,sizeof value,0) && !strcmp(value,"Delete"));
    CHECK(CALL(ini_get_shortcut)(path,"test","hot",-1,&mods)==0x53 && !mods);
    CHECK(!CALL(ini_set_int)(path,"test","n",-42));
    CHECK(CALL(ini_get_int)(path,"test","n",0)==-42);
    CHECK(!CALL(ini_set_color)(path,"test","color",0x102030));
    CHECK(CALL(ini_get_color)(path,"test","color",0)==0x102030);
    CHECK(!CALL(ini_enum_sections)(path,on_section) && sections==1);
    CHECK(!CALL(ini_enum_keys)(path,"test",on_key) && keys==1);
    CHECK(!CALL(ini_del_section)(path,"test"));
    CHECK(CALL(ini_get_int)(path,"test","n",67)==67);
    return 0;
}

static int font(void) {
    struct { unsigned width,height,pixels[32*16],end; } canvas={32,16};
    canvas.end=0x12345678;
    CHECK(CALL(charsFit)(31,16)==3 && CALL(strWidth)(3,16)==24);
    const char text[]="A\xe4\xb8\xad\xf0\x9f\x8d\x8b";
    CHECK(CALL(cntUTF_8)(text,-1)==3 && CALL(cntUTF_8)(text,5)==2);
    Layout l=CALL(drawText)(&canvas,0,0,"A",1,0xffffffff,0x80030010);
    CHECK(l.width==8 && !l.start && canvas.end==0x12345678);
    unsigned ink=0;
    for(int i=0;i<32*16;i++) ink|=canvas.pixels[i];
    CHECK(ink && !(ink>>24));
    return 0;
}

static int image(void) {
    Image *a=CALL(img_create)(2,1,IMAGE_BPP32);
    CHECK(a && a->Data);
    a->Data[0]=0xff112233;
    a->Data[1]=0xff445566;
    unsigned char bgr[6];
    CALL(img_to_rgb2)(a,bgr);
    CHECK(!memcmp(bgr,"\x33\x22\x11\x66\x55\x44",6));
    unsigned *rgb=(unsigned *)CALL(img_to_rgb)(a);
    CHECK(rgb && rgb[0]==2 && rgb[1]==1 && !memcmp(rgb+2,bgr,6));
    free(rgb);
    void *png=CALL(img_encode)(a,LIBIMG_FORMAT_PNG,0);
    CHECK(png);
    /* The encoder emits one stored RGBA scanline in an uncompressed block. */
    const unsigned bytes=57+6+5+1+8;
    Image *b=CALL(img_decode)(png,bytes,0);
    CHECK(b && !memcmp(a->Data,b->Data,8));
    FILE *out=fopen("/sdk.png","wb");
    CHECK(out && fwrite(png,1,bytes,out)==bytes && !fclose(out));
    free(png);
    Image *c=CALL(img_from_file)("/sdk.png");
    CHECK(c && c->Width==2 && !memcmp(c->Data,b->Data,8));
    CHECK(CALL(img_flip_layer)(b,FLIP_HORIZONTAL) && b->Data[0]==a->Data[1]);
    /* The original img._.composite_rgb_00 weights the foreground by
       255/256 even for alpha 255, then shifts the sum down by eight. */
    CHECK(CALL(img_blend)(c,b,0,0,0,0,2,1)==c);
    CHECK(c->Data[0]==0xff435465 && c->Data[1]==0xff112233);
    Image *d=CALL(img_scale)(a,0,0,2,1,0,LIBIMG_SCALE_TILE,0,4,2);
    CHECK(d && d->Width==4 && d->Height==2 && d->Data[7]==a->Data[1]);
    Image *e=CALL(img_convert)(a,0,IMAGE_BPP24,0,0);
    CHECK(e && !memcmp(e->Data,bgr,6));
    CHECK((void *)CALL(img_resize_data)(e,2,2)==e->Data && e->Height==2);
    CHECK(CALL(img_rotate_layer)(d,ROTATE_90_CW) && d->Width==2 && d->Height==4);
    unsigned saved=d->Data[0];
    CALL(img_draw)(d,0,0,1,1,0,0);
    CHECK(d->Data[0]==saved);
    a->Next=b; b->Previous=a; b->Next=c; c->Previous=b;
    CHECK(CALL(img_count)(b)==3 && CALL(img_destroy_layer)(b));
    CHECK(a->Next==c && c->Previous==a);
    CHECK(CALL(img_flip)(a,FLIP_HORIZONTAL) && a->Data[0]==0xff445566);
    CHECK(CALL(img_rotate)(a,ROTATE_90_CW) && a->Height==2 && c->Height==2);
    CHECK(CALL(img_destroy)(a) && CALL(img_destroy)(d) && CALL(img_destroy)(e));
    return 0;
}

int main(void) {
    return resolver() || settings() || font() || image();
}
