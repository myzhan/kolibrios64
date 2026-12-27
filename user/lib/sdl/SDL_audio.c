// K64 backend for SDL 1.2, based on SDL_kolibri_audio.c. Included by SDL.c.
// The caller owns the device. A single native thread feeds the 48 kHz mixer.
#include "SDL_audio.h"

enum { PCM_HZ=48000, OUT_FRAMES=1024, STACK_BYTES=65536 };
static struct {
    SDL_AudioSpec spec;
    long tid,stack;
    unsigned ready,lock,status;
    Uint8 *data;
    unsigned cursor,phase;
    int last[2],next[2];
    short out[OUT_FRAMES*2];
} device;

static int sample_read(const Uint8 *p,Uint16 format) {
    unsigned u=p[0];
    if ((format&255)==8) u<<=8;
    else u=(format&4096) ? (u<<8)|p[1] : u|(p[1]<<8);
    return (int)(u^((format&32768)?32768:0))-32768;
}
static void sample_write(Uint8 *p,Uint16 format,int sample) {
    if (sample>32767) sample=32767;
    if (sample< -32768) sample=-32768;
    unsigned u=(unsigned)(sample+32768)^((format&32768)?32768:0);
    if ((format&255)==8) p[0]=u>>8;
    else if (format&4096) { p[0]=u>>8; p[1]=u; }
    else { p[0]=u; p[1]=u>>8; }
}
void SDL_MixAudio(Uint8 *dst,const Uint8 *src,Uint32 len,int volume) {
    if (volume<=0) return;
    if (volume>SDL_MIX_MAXVOLUME) volume=SDL_MIX_MAXVOLUME;
    Uint16 fmt=device.spec.format;
    unsigned stride=(fmt&255)/8;
    if (!stride) return;
    for (;len>=stride;len-=stride,dst+=stride,src+=stride)
        sample_write(dst,fmt,sample_read(dst,fmt)+sample_read(src,fmt)*volume/128);
}

#ifdef __TINYC__
/* KTCC 0.9.26 has no __atomic intrinsics. The guest glue implements
 * acquire/release on the aligned status and lock words. */
static unsigned audio_load(unsigned *);
static unsigned audio_exchange(unsigned *);
static void audio_store(unsigned *,unsigned);
#else
#define audio_load(p) __atomic_load_n(p,__ATOMIC_ACQUIRE)
#define audio_store(p,v) __atomic_store_n(p,v,__ATOMIC_RELEASE)
#define audio_exchange(p) __atomic_exchange_n(p,1,__ATOMIC_ACQUIRE)
#endif
static unsigned audio_status(void) { return audio_load(&device.status); }
static void audio_set(unsigned value) { audio_store(&device.status,value); }
SDL_audiostatus SDL_GetAudioStatus(void) { return (SDL_audiostatus)audio_status(); }
void SDL_LockAudio(void) {
    if (!device.tid) return;
    while (audio_exchange(&device.lock)) SDL_Delay(10);
}
void SDL_UnlockAudio(void) {
    audio_store(&device.lock,0);
}

// Keep both interpolation endpoints across mixer blocks and callback boundaries.
static void audio_frame(int *frame) {
    const SDL_AudioSpec *s=&device.spec;
    unsigned step=(s->format&255)/8;
    if (device.cursor==s->size) {
        for (unsigned i=0;i<s->size;i+=step) sample_write(device.data+i,s->format,0);
        s->callback(s->userdata,device.data,(int)s->size);
        device.cursor=0;
    }
    for (unsigned c=0;c<s->channels;c++,device.cursor+=step)
        frame[c]=sample_read(device.data+device.cursor,s->format);
}
static void audio_render(void) {
    unsigned n=device.spec.channels;
    if (device.phase==~0u) {
        audio_frame(device.last);
        audio_frame(device.next);
        device.phase=0;
    }
    for (unsigned i=0;i<OUT_FRAMES;i++) {
        for (unsigned c=0;c<n;c++) {
            long a=device.last[c],b=device.next[c];
            device.out[i*n+c]=a+(b-a)*device.phase/PCM_HZ;
        }
        device.phase+=device.spec.freq;
        if (device.phase>=PCM_HZ) {
            device.phase-=PCM_HZ;
            for (unsigned c=0;c<n;c++) device.last[c]=device.next[c];
            audio_frame(device.next);
        }
    }
}
#ifdef __TINYC__
extern void k64_worker(void);
#else
extern void sdl_audio_entry(void);
#endif
void sdl_audio_worker(void) {
    while (audio_status()!=SDL_AUDIO_STOPPED) {
        if (audio_status()!=SDL_AUDIO_PLAYING || audio_exchange(&device.lock)) {
            SDL_Delay(10);
            continue;
        }
        long pending=SYSTEM(62,0,0,0,0).value;
        if (audio_status()==SDL_AUDIO_PLAYING && pending>=0 && pending<2) {
            audio_render();
            unsigned bytes=OUT_FRAMES*device.spec.channels*2;
            if (SYSTEM(61,device.out,bytes,device.spec.channels,0).value!=bytes) pending=-1;
        }
        if (pending<0) audio_set(SDL_AUDIO_STOPPED);
        SDL_UnlockAudio();
        if (pending>=1) SDL_Delay(10);
    }
}

int SDL_AudioInit(const char *driver) {
    (void)driver;
    device.ready=1;
    return 0;
}
char *SDL_AudioDriverName(char *dst,int capacity) {
    if (!device.ready || !dst || capacity<=0) return 0;
    const char *s="KolibriAudio";
    int i=0;
    while (i+1<capacity && s[i]) { dst[i]=s[i]; i++; }
    dst[i]=0;
    return dst;
}
static int audio_valid(const SDL_AudioSpec *s) {
    if (s->channels!=1 && s->channels!=2) return 0;
    switch (s->format) {
        case AUDIO_U8: case AUDIO_S8: case AUDIO_S16LSB: case AUDIO_U16LSB:
        case AUDIO_S16MSB: case AUDIO_U16MSB: break;
        default: return 0;
    }
    return s->freq>=8000 && s->freq<=PCM_HZ;
}
static void audio_size(SDL_AudioSpec *s) {
    s->silence=s->format==AUDIO_U8 ? 128 : 0;
    s->size=s->samples*s->channels*((s->format&255)/8);
}
int SDL_OpenAudio(SDL_AudioSpec *desired,SDL_AudioSpec *obtained) {
    if (!device.ready) return fail("Audio is not initialized");
    if (device.tid) return fail("Audio is already open");
    if (!desired || !desired->callback || !audio_valid(desired))
        return fail("Invalid audio callback or format");
    if (SYSTEM(62,0,0,0,0).value<0) return fail("PCM unavailable");
    device.spec=*desired;
    if (!device.spec.samples) device.spec.samples=1024;
    audio_size(&device.spec);
    device.cursor=device.spec.size;
    device.phase=~0u;
    long stack=OS(10,48,STACK_BYTES+device.spec.size,0,0,0).value;
    if (stack<=0) return fail("Audio buffer allocation failed");
    // The callback buffer lives below the worker stack, in the same pinned block.
    device.data=(Uint8 *)stack;
    device.stack=stack;
    device.lock=0;
    audio_set(SDL_AUDIO_PAUSED);
#ifdef __TINYC__
    /* KTCC's startup.inc enters the callback passed to CREATE_IDENTIFIED
     * in RDX, aligns the pinned stack and exits the worker on return. */
    long tid=OS(10,55,k64_worker,sdl_audio_worker,stack,0).value;
#else
    long tid=OS(10,55,sdl_audio_entry,0,stack,0).value;
#endif
    if (tid<=0) {
        audio_set(SDL_AUDIO_STOPPED);
        OS(10,49,stack,0,0,0);
        return fail("Cannot start audio thread");
    }
    device.tid=tid;
    if (obtained) *obtained=device.spec;
    return 0;
}
void SDL_PauseAudio(int paused) {
    if (!device.tid) return;
    SDL_LockAudio();
    if (audio_status()!=SDL_AUDIO_STOPPED) {
        audio_set(paused ? SDL_AUDIO_PAUSED : SDL_AUDIO_PLAYING);
        if (paused) SYSTEM(81,0,0,0,0);
    }
    SDL_UnlockAudio();
}
void SDL_CloseAudio(void) {
    if (!device.tid) return;
    audio_set(SDL_AUDIO_STOPPED);
    // THREAD_OWNER resolves lifetime IDs, even if a slot is immediately reused.
    while (OS(10,36,device.tid,0,0,0).value>=0) SDL_Delay(10);
    SYSTEM(81,0,0,0,0);
    OS(10,49,device.stack,0,0,0);
    device.tid=0;
    device.spec.format=0;
}
void SDL_AudioQuit(void) {
    SDL_CloseAudio();
    device.ready=0;
}

static Uint16 wav16(const Uint8 *s) { return s[0]|s[1]<<8; }
static Uint32 wav32(const Uint8 *s) { return wav16(s)|((Uint32)wav16(s+2)<<16); }
static int wav_read(long fd,long pos,Uint8 *p,long n) {
    return OS(7,fd,pos,0,0,0).value==pos && OS(5,fd,p,n,0,0).value==n;
}
// Read only the selected data chunk, including when metadata precedes fmt.
static int wav_pcm(long fd, SDL_AudioSpec *s,Uint8 **out,Uint32 *size) {
    Uint8 h[16];
    long bytes=OS(7,fd,0,2,0,0).value;
    if (bytes<12 || !wav_read(fd,0,h,12) || wav32(h)!=0x46464952 ||
        wav32(h+8)!=0x45564157) return 0;
    long end=8L+wav32(h+4),align=0;
    if (end>bytes) return 0;
    for (long pos=12;pos+8<=end;) {
        if (!wav_read(fd,pos,h,8)) return 0;
        Uint32 id=wav32(h);
        long n=wav32(h+4);
        pos+=8;
        if (n>end-pos) return 0;
        if (id==0x20746d66) {
            if (n<16 || !wav_read(fd,pos,h,16) || wav16(h)!=1 ||
                wav16(h+2)>2 || (wav16(h+14)!=8 && wav16(h+14)!=16)) return 0;
            s->freq=wav32(h+4);
            s->channels=wav16(h+2);
            s->format=wav16(h+14)==8 ? AUDIO_U8 : AUDIO_S16LSB;
            align=s->channels*(wav16(h+14)/8);
            if (!audio_valid(s) || wav16(h+12)!=align || wav32(h+8)!=s->freq*align) return 0;
        } else if (id==0x61746164 && align) {
            if (!n || n%align) return 0;
            long p=OS(10,48,n,0,0,0).value;
            if (p<=0) return 0;
            if (!wav_read(fd,pos,(Uint8 *)p,n)) {
                SDL_FreeWAV((Uint8 *)p);
                return 0;
            }
            s->samples=4096;
            audio_size(s);
            *out=(Uint8 *)p;
            *size=n;
            return 1;
        }
        pos+=n+(n&1);
    }
    return 0;
}
SDL_AudioSpec *SDL_LoadWAV(const char *path,SDL_AudioSpec *spec,Uint8 **out,Uint32 *size) {
    if (!path || !spec || !out || !size) { fail("Missing WAV argument"); return 0; }
    *out=0;
    *size=0;
    long fd=OS(4,path,0,0,0,0).value;
    if (fd<0) { fail("Cannot open WAV file"); return 0; }
    SDL_AudioSpec s={0};
    int ok=wav_pcm(fd,&s,out,size);
    OS(6,fd,0,0,0,0);
    if (!ok) { fail("Cannot load PCM WAV"); return 0; }
    *spec=s;
    return spec;
}
void SDL_FreeWAV(Uint8 *data) {
    if (data) OS(10,49,data,0,0,0);
}

#ifndef __TINYC__
#undef audio_load
#undef audio_store
#undef audio_exchange
#endif
