// Exercise the real SDL converter with deterministic callback boundaries.
// The guest test separately checks worker scheduling and hardware output.
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#define K64_SDL_AUDIO
#include "SDL.c"

static int no_thread;
static void *block;
static int video_test;
Result sdl_sys(long nr,long op,long a,long b,long c,long d) {
    if (nr==13 && (op==62 || op==81)) return (Result){0};
    assert(nr==10);
    if (video_test) {
        if (op==48) return (Result){(long)calloc(1,a),0};
        assert(op==49);
        free((void *)a);
        return (Result){0};
    }
    if (op==48) {
        assert(!block);
        block=calloc(1,a);
        return (Result){(long)block,0};
    }
    if (op==49) {
        assert(block==(void *)a);
        free(block);
        block=NULL;
        return (Result){0};
    }
    if (op==55) {
        assert(a==(long)sdl_audio_entry && !b && c==(long)block && !d);
        return (Result){no_thread?-2:99,0};
    }
    assert(op==36 && a==99);
    return (Result){-3,0};
}
Result sdl_keyboard(void) { abort(); }
void sdl_audio_entry(void) { abort(); }

static unsigned frames;
static void callback(void *opaque,Uint8 *dst,int n) {
    const SDL_AudioSpec *s=opaque;
    int chan=s->channels,step=(s->format&255)/8;
    assert(n==(int)s->samples*step*chan);
    for (int i=0;i<n;i+=step*chan,frames++)
        for (int c=0;c<chan;c++) {
            Uint8 *p=dst+i+c*step;
            assert(!sample_read(p,s->format));
            sample_write(p,s->format,(c?-1:1)*((int)(frames%128)-64)*256);
        }
}

static void surfaces(void) {
    video_test=1;
    unsigned pixels[5]={0xff,0xff,0xff,0xff,0xabcdef};
    unsigned short src[4]={0xf800,0x7e0,0x001f,0xffff};
    SDL_Surface *a=SDL_CreateRGBSurfaceFrom(src,4,1,16,8,0,0,0,0);
    SDL_Surface *b=SDL_CreateRGBSurfaceFrom(pixels,4,1,32,16,0,0,0,0);
    assert(a && b && !SDL_CreateRGBSurfaceFrom(src,4,1,16,7,0,0,0,0));
    SDL_Rect clip={0,0,3,1};
    assert(SDL_SetClipRect(b,&clip));
    SDL_SetColorKey(a,SDL_SRCCOLORKEY,0x7e0);
    SDL_SetAlpha(a,SDL_SRCALPHA,128);
    SDL_Rect to={0};
    assert(!SDL_BlitSurface(a,NULL,b,&to) && to.w==3);
    assert(pixels[0]==0x80007f && pixels[1]==255 && pixels[2]==255 && pixels[3]==255);
    SDL_SetClipRect(b,NULL);
    SDL_SetAlpha(a,0,0);
    SDL_SetColorKey(a,0,0);
    assert(!SDL_BlitSurface(a,NULL,b,NULL));
    assert(pixels[0]==0xff0000 && pixels[1]==0xff00 && pixels[2]==0xff && pixels[3]==0xffffff);
    to.x=1;
    assert(!SDL_BlitSurface(b,NULL,b,&to));
    assert(pixels[1]==0xff0000 && pixels[2]==0xff00 && pixels[3]==0xff && pixels[4]==0xabcdef);
    SDL_FreeSurface(a);
    SDL_FreeSurface(b);
    video_test=0;
}
int main(void) {
    surfaces();
    SDL_AudioSpec s={.freq=44100,.format=AUDIO_S16SYS,.channels=2,.samples=17,
                     .callback=callback},got;
    s.userdata=&s;
    char name[16];
    assert(SDL_OpenAudio(&s,NULL)<0);
    assert(!SDL_AudioInit(NULL));
    assert(!strcmp(SDL_AudioDriverName(name,sizeof name),"KolibriAudio"));
    no_thread=1;
    assert(SDL_OpenAudio(&s,NULL)<0 && !block && SDL_GetAudioStatus()==SDL_AUDIO_STOPPED);
    no_thread=0;
    SDL_AudioSpec bad=s;
    bad.channels=3;
    assert(SDL_OpenAudio(&bad,&got)<0 && !block);
    const unsigned rates[]={8000,11025,12000,16000,22050,24000,32000,44100,48000};
    const Uint16 formats[]={AUDIO_U8,AUDIO_S8,AUDIO_U16LSB,AUDIO_S16LSB,AUDIO_U16MSB,AUDIO_S16MSB};
    for (unsigned r=0;r<9;r++) for (unsigned f=0;f<6;f++) for (int channels=1;channels<=2;channels++) {
        frames=0;
        s.freq=rates[r]; s.format=formats[f]; s.channels=channels;
        assert(!SDL_OpenAudio(&s,&got) && SDL_GetAudioStatus()==SDL_AUDIO_PAUSED);
        assert(SDL_OpenAudio(&s,NULL)<0);
        assert(got.size==17*channels*((s.format&255)/8));
        SDL_PauseAudio(0);
        assert(SDL_GetAudioStatus()==SDL_AUDIO_PLAYING);
        for (int j=0;j<3;j++) {
            audio_render();
            for (unsigned i=0;i<OUT_FRAMES;i++) {
                unsigned long pos=(j*OUT_FRAMES+i)*rates[r];
                int a=(int)((pos/48000)%128)-64;
                int b=a==63?-64:a+1;
                int expected=256*a+256*(b-a)*(int)(pos%48000)/48000;
                assert(device.out[i*channels]==expected);
                if (channels==2) assert(device.out[i*channels+1]==-expected);
            }
        }
        Uint8 bytes[4]={0};
        int step=(s.format&255)/8;
        sample_write(bytes,s.format,24576);
        sample_write(bytes+step,s.format,-24576);
        SDL_MixAudio(bytes,bytes,step*2,128);
        assert(sample_read(bytes,s.format)==(step==1?32512:32767));
        assert(sample_read(bytes+step,s.format)==-32768);
        SDL_PauseAudio(1);
        assert(SDL_GetAudioStatus()==SDL_AUDIO_PAUSED);
        SDL_CloseAudio();
        assert(!block && SDL_GetAudioStatus()==SDL_AUDIO_STOPPED);
    }
    SDL_AudioQuit();
    assert(!SDL_AudioDriverName(name,sizeof name));
}
