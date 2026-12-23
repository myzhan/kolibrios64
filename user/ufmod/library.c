/* NORMAL-mode uFMOD on K64 PCM, sharing AC97snd's native XM mixer. */
#include "ufmod.h"
#include <stdint.h>
#include <limits.h>
#define XM_VERBOSE 0
#define XM_LINEAR_INTERPOLATION 1
#define XM_RAMPING 1
#define XM_LIBXM_DELTA_SAMPLES 1
#define XM_STRINGS 0
#define XM_TIMING_FUNCTIONS 0
#define XM_MUTING_FUNCTIONS 0
#define XM_SAMPLE_RATE 48000
#define XM_MICROSTEP_BITS 12
#define XM_PANNING_TYPE 8
#define XM_LOOPING_TYPE 2
#define XM_DISABLED_EFFECTS 0ULL
#define XM_DISABLED_VOLUME_EFFECTS 0ULL
#define XM_DISABLED_FEATURES 0ULL
#include "libxm/load.c"
#include "libxm/play.c"
#include "libxm/xm.c"

extern long native_call(long,long,long,long,long);
typedef struct { long addr; unsigned long bytes; } Loaded;
extern Loaded read_song(const char *);
#define PCM(op,p,n,ch) native_call(13,op,(long)p,n,ch)
static void *allocate(unsigned bytes) {
    long ptr=native_call(10,48,bytes,0,0);
    return ptr>0?(void*)ptr:0;
}
static void release(void *p) {
    if (p) native_call(10,49,(long)p,0,0);
}

enum { FRAMES=1024, MAX_BYTES=64*1024*1024 };
static xm_context_t *song;
static unsigned flags,paused,stats,position,gain,draining;
static unsigned long frames;
static char title[21];
static float mix[2*FRAMES];
static int16_t pcm[2*FRAMES];

void uFMOD_StopSong(void) {
    if (song) {
        PCM(81,0,0,0);
        release(song);
        song=0;
    }
    title[0]=0;
    position=stats=flags=paused=draining=0;
    frames=0;
}

static unsigned word_at(const unsigned char *p) { return p[0]|(unsigned)p[1]<<8; }
static unsigned dword_at(const unsigned char *p) { return word_at(p)|word_at(p+2)<<16; }

// The original BLITZXMK.XM omits the signature/version, keeps packed
// pattern lengths and uses 18-byte sample headers. Normalize to XMStrip
// in private memory. Validate each declared packet length before changing it.
static int compact(unsigned char *p,unsigned n) {
    for (int i=0;i<17;i++) if (p[i]) return 0;
    if (p[37] || p[58] || p[59]) return 0;
    unsigned header=dword_at(p+60),channels=word_at(p+68),patterns=word_at(p+70);
    if (header<20 || header>n-60 || !channels || channels>MAX_CHANNELS || patterns>MAX_PATTERNS)
        return 0;
    memcpy(p,"Extended Module: ",17);
    p[37]=26; p[58]=4; p[59]=1;
    unsigned pos=60+header;
    for (unsigned i=0;i<patterns;i++) {
        if (n-pos<9 || dword_at(p+pos)!=9) return 0;
        unsigned rows=word_at(p+pos+5),packed=word_at(p+pos+7);
        if (rows>256 || packed>n-pos-9) return 0;
        if (packed) {
            if (packed!=xm_stripped_pattern_bytes((char*)p+pos+9,packed,rows*channels)) return 0;
            p[pos+7]=1; p[pos+8]=0;
        }
        pos+=9+packed;
    }
    return 1;
}
int uFMOD_LoadSong(const void *src,unsigned n,unsigned options) {
    uFMOD_StopSong();
    if (!src || (options&~(XM_MEMORY|XM_FILE|XM_SUSPENDED|XM_NOLOOP))) return 0;
    unsigned char *owned=0;
    if ((options&3)==XM_FILE) {
        Loaded file=read_song(src);
        if (file.addr<=0) return 0;
        src=owned=(void*)file.addr;
        if (file.bytes>MAX_BYTES) goto done;
        n=file.bytes;
    } else if ((options&3)!=XM_MEMORY) return 0;
    if (n<80 || n>MAX_BYTES) goto done;
    if (memcmp(src,"Extended Module: ",17)) {
        if (!owned) {
            owned=allocate(n);
            if (!owned) goto done;
            memcpy(owned,src,n);
            src=owned;
        }
        if (!compact(owned,n)) goto done;
    }
    xm_prescan_data_t info;
    if (!xm_prescan_module(src,n,&info) ||
        (info.format!=XM_FORMAT_XM0104 && info.format!=XM_FORMAT_XMSTRIP)) goto done;
    unsigned bytes=xm_size_for_context(&info);
    if (!bytes || bytes>MAX_BYTES) goto done;
    char *pool=allocate(bytes);
    if (!pool) goto done;
    song=xm_create_context(pool,&info,src,n);
    if (!song) { release(pool); goto done; }
    memcpy(title,(const char*)src+17,20);
    title[20]=0;
    for (int i=19;i>=0 && title[i]==' ';--i) title[i]=0;
    flags=options;
    paused=options&XM_SUSPENDED;
    gain=32768;
    xm_set_max_loop_count(song,(flags&XM_NOLOOP)!=0);
done:
    release(owned);
    return song!=0;
}
void uFMOD_SetVolume(unsigned value) {
    // ufmod.asm vol_scale, with explicit silence for level zero.
    static const uint16_t scale[]={0,130,164,207,260,328,413,519,654,823,1036,1305,1642,
         2068,2603,3277,4125,5193,6538,8231,10362,13045,16423,20675,26029,32768};
    gain=scale[value>25?25:value];
}
void uFMOD_Pause(void) {
    if (!song) return;
    paused=1;
    stats=0;
    PCM(81,0,0,0);
}
void uFMOD_Resume(void) { paused=0; }
void uFMOD_Jump2Pattern(unsigned order) {
    if (!song) return;
    if (order>=xm_get_module_length(song)) order=0;
    PCM(81,0,0,0);
    // Preserve sounding notes. Drop outstanding control flow from the
    // previous pattern and reset loop detection for a manual jump.
    song->position_jump=song->pattern_break=false;
    song->jump_row=0;
    song->loop_count=0;
    memset(song->row_loop_count,0,MAX_ROWS_PER_PATTERN*xm_get_module_length(song));
    xm_seek(song,order,0,0);
    position=order<<16;
    draining=stats=0;
}
unsigned uFMOD_GetStats(void) { return stats; }
unsigned uFMOD_GetRowOrder(void) { return position; }
unsigned uFMOD_GetTime(void) { return frames/(XM_SAMPLE_RATE/1000); }
const char *uFMOD_GetTitle(void) { return title; }
static unsigned rms(unsigned long energy) {
    unsigned v=(unsigned)__builtin_sqrtf((float)energy/FRAMES);
    return v>32767?32767:v;
}
int uFMOD_WaveOut(void) {
    if (!song) return 1;
    if (paused) return 0;
    long pending=PCM(62,0,0,0);
    if (pending<0) return 1;
    if (draining) {
        if (!pending) stats=0;
        return 0;
    }
    if (pending>=2) return 0;
    xm_generate_samples(song,mix,FRAMES);
    unsigned long energy[2]={0,0};
    for (unsigned i=0;i<2*FRAMES;i++) {
        float value=mix[i]*gain;
        int scaled=value>32767?32767:value< -32768?-32768:(int)value;
        pcm[i]=(int16_t)scaled;
        energy[i&1]+=scaled*scaled;
    }
    if (PCM(61,pcm,sizeof(pcm),2)!=sizeof(pcm)) return 1;
    stats=(rms(energy[0])<<16)|rms(energy[1]);
    frames+=FRAMES;
    uint8_t order,row;
    xm_get_position(song,&order,0,&row,0);
    position=((unsigned)order<<16)|(song->current_row?row:0);
    if (flags&XM_NOLOOP && xm_get_loop_count(song)) draining=1;
    return 0;
}
