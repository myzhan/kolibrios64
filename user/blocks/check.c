// Build with the stock TinyGL headers. Only the parser and resize path run.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <GL/gl.h>
#define glEnable(...) ((void)0)
#define glClearColor(...) ((void)0)
#define glViewport(...) ((void)0)
#define glLightfv(a,b,c) ((void)(c))
#define glColorMaterial(...) ((void)0)
#define glMaterialfv(a,b,c) ((void)(c))
#define glMaterialf(...) ((void)0)
#define glLightModelfv(a,b) ((void)(b))
#include "blocks.c"

static long allocated,target;
static int fail_commit,fail_growth,opens;
static Byte *base;

long load_bounded(const char *path,void *buf,long cap) {
    FILE *f=fopen(strstr(path,"BLOCK.BIN")?"user/blocks/geometry.raw":path,"rb");
    assert(f);
    long n=fread(buf,1,cap,f);
    assert(fgetc(f)==EOF && !ferror(f));
    fclose(f);
    return n;
}

long native_call(long call,long kind,long op,long pid,long arg) {
    assert(call==13);
    if(kind==35) return 0; /* set caption */
    if(kind==57) {
        if(fail_growth && op>allocated) return -1;
        allocated=op;
        return (long)base;
    }
    assert(pid==0);
    assert(kind==99 && op==8);
    return arg && fail_commit ? -1 : target;
}

void tgl_open(U *pixels,int w,int h,void *arena,size_t bytes) {
    assert(w==W && h==H-TOP && pixels==frame+W*TOP);
    assert((Byte *)(pixels+w*h)<=(Byte *)arena);
    assert((size_t)arena%16==0 && bytes==ARENA+2UL*w*h);
    assert((Byte *)arena+bytes==base+allocated);
    opens++;
}

int main(int argc,char **argv) {
    assert(argc==18);
    base=malloc(64u<<20);
    assert(base && geometry(base) && nblocks==35);
    for(int i=1;i<argc;i++) {
        open_model(argv[i]);
        assert(!error && count && step==last);
        U saved=active,old=count;
        char *end=strchr(strstr(source,"model_list"),';');
        assert(end);
        *end=0;
        assert(!parse(source) && saved==active && old==count);
    }
    W=640;H=480;
    frame=(U *)(base+GEOM);
    long initial=allocated=heap_bytes(W,H);
    target=751|(561<<16);
    fail_growth=1;
    assert(!resize() && retry_resize && allocated==initial);
    fail_growth=0;fail_commit=1;
    assert(!resize() && retry_resize && allocated==initial && !opens);
    fail_commit=0;
    blocks[0].list=42;
    angle_x=72;az=41;single=1;step=1;drag=1;
    assert(resize() && !retry_resize && W==751 && H==561 && !drag);
    assert(opens==1 && !blocks[0].list && angle_x==72 && az==41 && single && step==1);
    target=MIN_W|(MIN_H<<16);
    assert(resize() && W==MIN_W && H==MIN_H && allocated<initial && opens==2);
    target=3840L|(2160L<<16);
    assert(heap_bytes(3840,2160)<=(64L<<20) && resize() && opens==3);
    free(base);
    puts("PASS 35 geometries, 17 BJS files, truncation, resize, rollback and camera state");
}
