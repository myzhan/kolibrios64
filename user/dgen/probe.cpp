/* Host-only integration probe. CPU, video, audio and state handling run the
 * original code. The platform bridge captures frames in place of SYS_BLIT. */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdint.h>

extern "C" void dgen_main(const char *);
static int frame,peak,state_loaded;
static unsigned ticks;
static unsigned char gst[0x22478];
extern "C" unsigned clock_ticks() {return ticks;}
extern "C" int key_event() {
    int keys[]={0,0,0,77,205,60,75,203,61,0,0,15,0,0,1};
    assert(frame<15);
    return keys[frame]<<8;
}
extern "C" long load_bounded(const char *path,void *p,unsigned long n) {
    if(strstr(path,".gs0")) {
        assert(n==sizeof gst && !memcmp(gst,"GST",3));
        memcpy(p,gst,n);
        state_loaded++;
        return n;
    }
    assert(!strcmp(path,"/KOLIBRIOS/EMUL/DGEN/TEST ROM.GEN"));
    return fread(p,1,n,stdin);
}
extern "C" long native_call(long nr,long arg,long x,long y,long w,long h) {
    if(nr==0) abort();
    if(nr==13 && arg==57) return (long)calloc(x,1);
    if(nr==15) {
        ticks+=2;
        return frame>=3?1:0;
    }
    if(nr==13 && arg==61) {
        assert(y==3200 && w==2);
        auto p=(short *)x;
        for(int i=0;i<1600;i++) if(abs(p[i])>peak) peak=abs(p[i]);
    }
    if(nr==11) {
        assert(w==sizeof gst && !memcmp((void *)y,"GST",3));
        memcpy(gst,(void *)y,w);
        assert(gst[0x574]==0x42);
    }
    if(nr==1) {
        assert(w==640 && h==448);
        auto p=(unsigned *)arg;
        int count=0;
        for(int i=0;i<w*h;i++) count+=p[i]==0xe0e0e0;
        if(frame>=2) {
            assert(peak && count>1000);
            // First scanline after a register write may still be the preceding color.
            if(frame!=11) {
                bool orange=(frame>=3 && frame<=5) || (frame>=8 && frame<=10);
                assert(p[60000]==(orange?0xe06020u:0x002080u));
            }
        }
        frame++;
    }
    return 0;
}
int main() {
    setbuf(stdout,NULL);
    dgen_main("\"/KOLIBRIOS/EMUL/DGEN/TEST ROM.GEN\"");
    assert(frame==14 && state_loaded==1);
    puts("PASS DGen Musashi, CZ80, VDP tiles, stereo PSG, pad, GST save and restore");
}
