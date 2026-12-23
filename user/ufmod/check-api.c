/* Host harness for uFMOD's caller-driven mixer and memory ownership. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ufmod.h"
typedef struct { long addr; unsigned long bytes; } Loaded;
static int blocks,writes,audible,queued;
long native_call(long sys,long op,long arg,long size,long channels) {
    if (sys==10 && op==48) {
        void *p=malloc(arg);
        assert(p);
        blocks++;
        return (long)p;
    }
    if (sys==10 && op==49) {
        assert(blocks>0 && arg);
        free((void*)arg);
        --blocks;
        return 0;
    }
    assert(sys==13);
    if (op==81) { queued=0; return 0; }
    if (op==62) return queued;
    assert(op==61 && channels==2 && size==4096);
    short *pcm=(void*)arg;
    writes++;
    for (int i=0;i<2048;i++) if (pcm[i]) { audible++; break; }
    return size;
}
Loaded read_song(const char *path) {
    FILE *f=fopen(path,"rb");
    if (!f) return (Loaded){-1,0};
    fseek(f,0,SEEK_END);
    long n=ftell(f);
    rewind(f);
    long p=native_call(10,48,n,0,0);
    assert(fread((void*)p,1,n,f)==(unsigned long)n);
    fclose(f);
    return (Loaded){p,n};
}
int main(void) {
    Loaded xm=read_song("BLITZXMK.XM");
    assert(uFMOD_LoadSong((void*)xm.addr,xm.bytes,XM_MEMORY|XM_SUSPENDED));
    assert(*(unsigned char*)xm.addr==0);
    native_call(10,49,xm.addr,0,0);
    assert(!strcmp(uFMOD_GetTitle(),"Norki's NES Trax"));
    assert(!uFMOD_WaveOut() && !writes && !uFMOD_GetTime());
    uFMOD_Jump2Pattern(11);
    assert(uFMOD_GetRowOrder()==(11u<<16));
    uFMOD_Resume();
    queued=2;
    assert(!uFMOD_WaveOut() && !writes);
    queued=0;
    for (int i=0;i<48;i++) assert(!uFMOD_WaveOut());
    assert(audible && uFMOD_GetTime()==1024 && uFMOD_GetStats());
    uFMOD_Pause();
    assert(!uFMOD_GetStats() && !uFMOD_WaveOut() && uFMOD_GetTime()==1024);
    uFMOD_Jump2Pattern(8);
    assert(uFMOD_GetRowOrder()==(8u<<16));
    uFMOD_Jump2Pattern(999);
    assert(!uFMOD_GetRowOrder());
    int before=audible;
    uFMOD_SetVolume(0);
    uFMOD_Resume();
    for (int i=0;i<32;i++) assert(!uFMOD_WaveOut());
    assert(!uFMOD_GetStats() && before==audible);
    uFMOD_SetVolume(100);
    for (int i=0;i<32;i++) assert(!uFMOD_WaveOut());
    assert(audible>before);
    assert(uFMOD_LoadSong("mini.xm",0,XM_FILE|XM_NOLOOP));
    assert(!strcmp(uFMOD_GetTitle(),"soft maniac-minimal"));
    before=audible;
    for (int i=0;i<4096;i++) assert(!uFMOD_WaveOut());
    unsigned end=uFMOD_GetTime();
    assert(audible>before && end && !uFMOD_GetStats());
    for (int i=0;i<40;i++) assert(!uFMOD_WaveOut());
    assert(end==uFMOD_GetTime());
    uFMOD_Jump2Pattern(0);
    for (int i=0;i<40;i++) assert(!uFMOD_WaveOut());
    assert(uFMOD_GetTime()>end);
    assert(!uFMOD_LoadSong("bad",3,XM_MEMORY) && !blocks);
    assert(uFMOD_WaveOut() && !uFMOD_GetTime());
    uFMOD_StopSong();
    assert(!blocks);
    puts("PASS uFMOD memory, file, order, pause, no-loop, RMS, time, gain and ownership");
    return 0;
}
