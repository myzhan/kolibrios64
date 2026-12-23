/* Host check: compare decoded frames after random seeks with linear PCM. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "library.c"
typedef unsigned long u64;
static struct Input { FILE *file; long offset,size; int error; } source;
static unsigned hz,channels;
static u64 total;
static long library;
#define PROC(op,a,b) 0
#define drflac_seek_origin_start SEEK_SET
static int seek_file(struct Input *s,int off,int origin) {
    if (fseek(s->file,off,origin)) return 0;
    s->offset=off;
    return 1;
}
static size_t read_file(struct Input *s,void *dst,size_t bytes) {
    size_t n=fread(dst,1,bytes,s->file);
    s->offset+=n;
    s->error=ferror(s->file);
    return n;
}
#include "stream.h"

static void check(const char *name,unsigned rate,unsigned nch,u64 length) {
    source.file=fopen(name,"rb");
    assert(source.file);
    fseek(source.file,0,SEEK_END);
    source.size=ftell(source.file);
    hz=0;
    mp3_init=mp3dec_init;
    mp3_decode=mp3dec_decode_frame;
    assert(!open_mp3());
    assert(hz==rate && channels==nch && total==length);
    short *pcm=malloc(total*channels*sizeof(short));
    short buf[MINIMP3_MAX_SAMPLES_PER_FRAME];
    unsigned n;
    u64 pos=0;
    while ((n=read_mp3(buf))) {
        assert(pos+n<=total);
        memcpy(pcm+pos*channels,buf,n*channels*sizeof(short));
        pos+=n;
    }
    assert(!source.error && pos==total);
    for (unsigned i=0;i<64;i++) {
        pos=i?((u64)i*104729)%total:total-1;
        assert(seek_mp3(pos));
        for (int j=0;j<3 && pos<total;j++) {
            n=read_mp3(buf);
            assert(n && pos+n<=total);
            assert(!memcmp(pcm+pos*channels,buf,n*channels*sizeof(short)));
            pos+=n;
        }
    }
    free(pcm);
    fclose(source.file);
    printf("PASS %s %lu samples, 64 sample-exact seeks\n",name,total);
}
int main(void) {
    check("stereo.mp3",44100,2,176400);
    check("mono.mp3",24000,1,24000);
    return 0;
}
