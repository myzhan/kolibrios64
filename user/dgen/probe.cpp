/* Host-only integration probe. CPU, video, audio and state handling run the
 * original code. The platform bridge captures frames in place of SYS_BLIT. */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdint.h>

extern "C" void dgen_main(const char *);
static int frame,peak,state_loaded,menus,session,cursor;
static unsigned ticks;
static unsigned char gst[0x22478],cart[0x4200],font[256*9];
static char settings[16385]="# retained\r\nkey_pad2_RIGHT = KP_Right # alias\r\nint_volume = 85\nbool_sound = true\n";
static size_t cart_size;
static void *arena;
extern "C" unsigned clock_ticks() {return ticks;}
extern "C" const unsigned char *glyphs() {return font;}
extern "C" int key_event() {
    const int keys[]={
        333,461,60,331,459,61,0,0,15,0,0, // P1, save, restore, reset
        77,205,75,203,                    // P2 keypad right and left
        62,333,336,336,336,28,38,12,62,   // F4, P2 Right = L, volume -5, F4
        38,166,75,203,1};
    const int reload[]={38,166,75,203,1};
    if(session) {
        assert(cursor<int(sizeof reload/sizeof *reload));
        return reload[cursor++]<<8;
    }
    assert(cursor<int(sizeof keys/sizeof *keys));
    return keys[cursor++]<<8;
}
extern "C" long load_bounded(const char *path,void *p,unsigned long n) {
    if(!strcmp(path,"/SETTINGS/DGENRC")) {
        if(cart_size==16384 && !session) return -3;
        assert(n>=strlen(settings));
        memcpy(p,settings,strlen(settings));
        return strlen(settings);
    }
    if(strstr(path,".gs0")) {
        assert(n==sizeof gst && !memcmp(gst,"GST",3));
        memcpy(p,gst,n);
        state_loaded++;
        return n;
    }
    assert(!strcmp(path,"/KOLIBRIOS/EMUL/DGEN/TEST ROM.GEN"));
    assert(n>=cart_size);
    memcpy(p,cart,cart_size);
    return cart_size;
}
extern "C" long native_call(long nr,long arg,long x,long y,long w,long h) {
    if(nr==0) abort();
    if(nr==13 && arg==57) return (long)(arena=calloc(x,1));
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
        if(!strcmp((const char *)x,"/SETTINGS/DGENRC")) {
            assert(w>0 && w<(long)sizeof settings);
            memcpy(settings,(void *)y,w);
            settings[w]=0;
            assert(strstr(settings,"key_pad2_right = l\n") && strstr(settings,"key_pad1_right = right\n"));
            if(cart_size==16384) assert(strstr(settings,"int_volume = 95\n"));
            else {
                assert(strstr(settings,"int_volume = 80\n"));
                assert(strstr(settings,"# retained\r\n") && strstr(settings,"bool_sound = true\n"));
            }
            assert(!strstr(settings,"KP_Right"));
            return 0;
        }
        assert(w==sizeof gst && !memcmp((void *)y,"GST",3));
        memcpy(gst,(void *)y,w);
        assert(gst[0x574]==0x42);
    }
    if(nr==1) {
        assert(w==640 && h==448);
        auto p=(unsigned *)arg;
        if(p[0]==0x122033) {menus++;return 0;}
        int count=0,title=0,cyan=0;
        for(int i=0;i<w*h;i++) {
            count+=p[i]==0xe0e0e0;
            if(i/640>=128 && i/640<144 && i%640>=220 && i%640<420) {
                title+=p[i]==0xe06000;
                cyan+=p[i]==0x40c0e0;
            }
        }
        if(frame>=2) {
            assert(peak && count>1000);
            // First scanline after a register write may still be the preceding color.
            if(frame!=11) {
                bool orange=!session && ((frame>=3 && frame<=5) || (frame>=8 && frame<=10));
                assert(p[60000]==(orange?0xe06020u:0x002080u));
            }
            bool gold=session?(frame==3 || frame==4):((frame==14 || frame==15) || frame==19 || frame==20);
            if(frame!=11) assert((title>100)==gold && (cyan>100)!=gold);
        }
        frame++;
    }
    return 0;
}
int main() {
    cart_size=fread(cart,1,sizeof cart,stdin);
    dgen_main("\"/KOLIBRIOS/EMUL/DGEN/TEST ROM.GEN\"");
    assert(frame==23 && menus==8 && state_loaded==1);
    free(arena);
    frame=cursor=0;
    session=1;
    dgen_main("/KOLIBRIOS/EMUL/DGEN/TEST ROM.GEN");
    assert(frame==7);
    free(arena);
    puts("PASS DGen Musashi, CZ80, VDP, stereo PSG, GST, both pads, DGENRC save and reload");
}
