/* Native port of drivers/audio/infinity. A single service owns the device.
 * All client data arrives by value via the kernel's IOCTL queue. */
#include "sound.h"

extern long sound_call(long nr, long op, long a, long b, long c);
typedef struct { long blocks, depth; } QueueStatus;
extern QueueStatus sound_pending(void);
enum { MAX_STREAMS=32, RATE=48000, FRAMES=1024, QUEUE=4, BUSY=-12 };
enum { THREAD_OWNER=36, THREAD_LOOKUP=37, BLOCK_ALLOC=48, BLOCK_FREE=49, SIGNAL_SEND=56 };
enum { PCM_WRITE=61, PCM_PENDING=62, PCM_STOP=81, PCM_POSITION=215 };
typedef unsigned char Byte;
typedef struct {
    unsigned long id, code, input_bytes, output_bytes;
    unsigned data[1024];
} Packet;

typedef struct {
    long pid, tid;
    unsigned handle, mode, format, rate, stride, phase;
    Byte *data;
    unsigned size, pos, count;
    int playing, failed;
    int volume[2], pan, gain[2];
    /* Retire each stream's contribution only after DMA consumes the block. */
    unsigned pending[QUEUE];
    long played;
    double base;
} Voice;

static Voice voices[MAX_STREAMS];
static unsigned serial, queued, sweep;
static short output_pcm[2*FRAMES];
static int accumulator[2*FRAMES];

static int clamp(int x, int lo, int hi)
{
    return x < lo ? lo : x > hi ? hi : x;
}

/* Original volume law 2^(level/600), rounded to Q15. Reduce the
 * exponent to [-ln(2),0] before evaluating the remaining fraction. */
static int amplitude(int level)
{
    double scale=32768;
    while (level<=-600) { scale*=0.5; level+=600; }
    double x=level*(0.6931471805599453/600), v=1;
    for (int i=8;i;i--) v=1+x*v/i;
    return (int)(scale*v+0.5);
}

static void gains(Voice *v)
{
    v->gain[0]=amplitude(v->volume[0]-(v->pan>0?v->pan:0));
    v->gain[1]=amplitude(v->volume[1]+(v->pan<0?v->pan:0));
}

static void configure(Voice *v, unsigned fmt)
{
    static const unsigned rates[]={48000,44100,32000,24000,22050,16000,12000,11025,8000};
    v->format=fmt;
    v->rate=fmt ? rates[(fmt-1)%18/2] : 0;
    v->stride=(fmt&1 ? 2:1)*(fmt<=18 ? 2:1);
}

static int active(Voice *v)
{
    for (unsigned i=0;i<QUEUE;i++) if (v->pending[i]) return 1;
    return v->playing;
}

void infinity_shutdown(void)
{
    if (queued) sound_call(13,PCM_STOP,0,0,0);
    queued=0;
}

static long elapsed(Voice *v)
{
    long now=v->played;
    if (v->pending[0]) {
        long progress=sound_call(13,PCM_POSITION,0,0,0);
        if (progress>0) now+=progress<v->pending[0] ? progress:v->pending[0];
    }
    return now;
}

static void stop_voice(Voice *v)
{
    v->played=elapsed(v);
    v->playing=0;
    __builtin_memset(v->pending,0,sizeof v->pending);
    for (unsigned i=0;i<MAX_STREAMS;i++)
        if (active(&voices[i])) return;
    infinity_shutdown();
}

static void release_voice(Voice *v)
{
    stop_voice(v);
    sound_call(10,BLOCK_FREE,(long)v->data,0,0);
    *v=(Voice){0};
}

static void reap(void)
{
    for (unsigned i=0;i<MAX_STREAMS;i++) {
        Voice *v=&voices[i];
        if (v->handle && sound_call(10,THREAD_LOOKUP,v->pid,-1,0)<0)
            release_voice(v);
    }
}

static void reset_voice(Voice *v, unsigned clear)
{
    v->pos=v->phase=v->count=v->failed=v->played=0;
    v->base=0;
    if (clear) __builtin_memset(v->data,v->format>18?128:0,v->size);
}

static int create_voice(long pid, long tid, unsigned format, unsigned size, unsigned *handle)
{
    unsigned mode=format & ~0xffffu, fmt=format & 0xffff;
    if (!mode) mode=PCM_OUT;
    if ((mode!=PCM_RING && mode!=PCM_OUT && mode!=PCM_STATIC) ||
        fmt>36 || (!fmt && mode!=PCM_OUT)) return -1;
    if (mode==PCM_STATIC && (!size || size>32*1024*1024)) return -1;
    reap();
    unsigned i=0;
    while (i<MAX_STREAMS && voices[i].handle) i++;
    if (i==MAX_STREAMS || serial==~0u) return -1;
    Voice *v=&voices[i];
    configure(v,fmt);
    if (mode==PCM_OUT) size=65536;
    if (mode==PCM_RING) {
        unsigned frames=v->rate>=24000 ? 8192 : v->rate>=12000 ? 4096 : 2048;
        size=frames*v->stride;
        if (fmt>18 && v->rate==RATE) size*=2;
    }
    long mem=sound_call(10,BLOCK_ALLOC,size,0,0);
    if (mem<=0) return -1;
    v->data=(Byte *)mem;
    v->size=size;
    v->mode=mode;
    v->pid=pid;
    v->tid=tid;
    *handle=v->handle=++serial;
    gains(v);
    reset_voice(v,fmt>18);
    return 4;
}

static int read_sample(Voice *v, unsigned pos, unsigned channel)
{
    Byte *p=v->data+pos;
    if (!(v->format&1)) channel=0;
    if (v->format>18) return (p[channel]-128)*256;
    p+=channel*2;
    return (short)(p[0]+256*p[1]);
}

/* The fractional cursor remains exact across 4096-byte output blocks.
 * Ring halves become writable once their last source frame is mixed. */
static unsigned render_voice(Voice *v)
{
    unsigned n=0;
    while (n<FRAMES && v->playing) {
        unsigned next=v->pos+v->stride;
        if (next+v->stride>v->size) next=v->mode==PCM_STATIC ? v->pos:0;
        if (v->mode==PCM_OUT && v->count<2*v->stride) next=v->pos;
        for (unsigned c=0;c<2;c++) {
            int a=read_sample(v,v->pos,c), b=read_sample(v,next,c);
            int sample=a+(int)(((long)(b-a)*v->phase)/RATE);
            accumulator[n*2+c]+=(sample*v->gain[c])>>15;
        }
        n++;
        v->phase+=v->rate;
        if (v->phase<RATE) continue;
        v->phase-=RATE;
        v->pos+=v->stride;
        if (v->mode==PCM_STATIC) {
            if (v->pos+v->stride>v->size) v->pos=v->playing=0;
            continue;
        }
        if (v->pos==v->size) v->pos=0;
        if (v->mode==PCM_OUT) {
            v->count-=v->stride;
            if (v->count<v->stride) v->playing=0;
        } else if (!v->pos || v->pos==v->size/2) {
            unsigned event[]={0xff000001,0,v->handle,v->pos?0:v->size/2,0,0};
            if (sound_call(10,SIGNAL_SEND,v->tid,(long)event,0)<0) {
                v->failed=1;
                v->playing=0;
            }
        }
    }
    return n;
}

int infinity_pump(void)
{
    if (!(++sweep%32)) reap();
    int live=0, playing=0;
    for (unsigned i=0;i<MAX_STREAMS;i++) {
        live|=voices[i].handle!=0;
        playing|=voices[i].playing;
    }
    if (!queued && !playing) return live;
    QueueStatus status=sound_pending();
    if (status.blocks==BUSY) return 1;
    if (status.blocks<0) goto failed;
    while (queued>status.blocks) {
        for (unsigned i=0;i<MAX_STREAMS;i++) {
            Voice *v=&voices[i];
            v->played+=v->pending[0];
            for (unsigned j=1;j<QUEUE;j++) v->pending[j-1]=v->pending[j];
            v->pending[QUEUE-1]=0;
        }
        queued--;
    }
    /* Restore HDA's lead in a single burst after a slow client request.
       Smaller cyclic buffers need time to advance before a second write. */
    unsigned depth=status.depth>0 && status.depth<=QUEUE ? status.depth:2;
    while (playing && queued<depth) {
        __builtin_memset(accumulator,0,sizeof accumulator);
        playing=0;
        for (unsigned i=0;i<MAX_STREAMS;i++) {
            voices[i].pending[queued]=render_voice(&voices[i]);
            playing|=voices[i].playing;
        }
        for (unsigned i=0;i<2*FRAMES;i++)
            output_pcm[i]=clamp(accumulator[i],-32768,32767);
        if (sound_call(13,PCM_WRITE,(long)output_pcm,sizeof output_pcm,2)!=sizeof output_pcm)
            goto failed;
        queued++;
        if (depth<=2) break;
    }
    return 1;
failed:
    for (unsigned i=0;i<MAX_STREAMS;i++) {
        Voice *v=&voices[i];
        if (active(v)) { v->failed=1; stop_voice(v); }
    }
    return live;
}

static int transfer(Voice *v, unsigned op, unsigned off, Byte *data, unsigned n)
{
    if (op==SND_SETBUFF) {
        if (v->mode==PCM_OUT || off>=v->size || n>v->size-off) return -1;
        __builtin_memcpy(v->data+off,data,n);
    } else {
        if (v->mode!=PCM_OUT || !v->format || v->failed || off) return -1;
        if (n>v->size-v->count) return BUSY;
        unsigned tail=(v->pos+v->count)%v->size;
        unsigned first=n<v->size-tail ? n:v->size-tail;
        __builtin_memcpy(v->data+tail,data,first);
        __builtin_memcpy(v->data,data+first,n-first);
        v->count+=n;
        v->playing=v->count>=v->stride;
    }
    return 0;
}

int service_proc(const Packet *p, unsigned *reply, long tid)
{
    static const Byte in_size[]={0,8,4,8,4,8,8,4,0,0,8,4,12,4,8,4,4,4,12,4,4};
    static const Byte out_size[]={4,4,0,0,4,0,0,4,0,0,0,0,0,8,0,4,4,4,0,8,4};
    if (p->code>SND_GETSTATE || p->output_bytes!=out_size[p->code]) return -1;
    unsigned op=p->code;
    if (op==SND_SETBUFF || op==SND_OUT) {
        if (p->input_bytes<=8 || p->input_bytes>sizeof p->data) return -1;
    } else if (p->input_bytes!=in_size[op]) return -1;
    if (op==SRV_GETVERSION) {
        long status=sound_call(13,PCM_PENDING,0,0,0);
        if (status<0 && status!=BUSY) return -1;
        *reply=0x01000101;
        return 4;
    }
    long pid=sound_call(10,THREAD_OWNER,tid,0,0);
    if (pid<=0) return -1;
    unsigned h=p->data[0], arg=p->input_bytes>=8?p->data[1]:0;
    if (op==SND_CREATE_BUFF) return create_voice(pid,tid,h,arg,reply);
    unsigned i=0;
    while (i<MAX_STREAMS && voices[i].handle!=h) i++;
    if (!h || i==MAX_STREAMS || voices[i].pid!=pid) return -1;
    Voice *v=&voices[i];
    switch (op) {
    case SND_DESTROY_BUFF: release_voice(v); break;
    case SND_SETFORMAT:
        if (v->mode==PCM_RING || !arg || arg>36) return -1;
        stop_voice(v);
        configure(v,arg);
        reset_voice(v,0);
        break;
    case SND_GETFORMAT: *reply=v->format; break;
    case SND_RESET: stop_voice(v); reset_voice(v,arg&1); break;
    case SND_SETPOS:
        if (v->mode!=PCM_STATIC || arg>=v->size) return -1;
        stop_voice(v);
        v->pos=arg;
        v->phase=0;
        break;
    case SND_GETPOS:
        if (v->mode!=PCM_STATIC) return -1;
        *reply=v->pos;
        break;
    case SND_SETBUFF: case SND_OUT:
        return transfer(v,op,arg,(Byte *)(p->data+2),p->input_bytes-8);
    case SND_PLAY:
        if (v->mode==PCM_OUT || v->pos+v->stride>v->size) return -1;
        v->playing=1;
        v->failed=0;
        break;
    case SND_STOP:
        if (v->mode==PCM_OUT) return -1;
        stop_voice(v);
        break;
    case SND_SETVOLUME:
        v->volume[0]=clamp((int)arg,-10000,0);
        v->volume[1]=clamp((int)p->data[2],-10000,0);
        gains(v);
        break;
    case SND_GETVOLUME: reply[0]=v->volume[0]; reply[1]=v->volume[1]; break;
    case SND_SETPAN: v->pan=clamp((int)arg,-10000,10000); gains(v); break;
    case SND_GETPAN: *reply=v->pan; break;
    case SND_GETBUFFSIZE: *reply=v->size; break;
    case SND_GETFREESPACE:
        if (v->mode!=PCM_OUT) return -1;
        *reply=v->size-v->count;
        break;
    case SND_SETTIMEBASE:
        __builtin_memcpy(&v->base,p->data+1,8);
        v->base-=elapsed(v)/48.0;
        break;
    case SND_GETTIMESTAMP: {
        double value=v->base+elapsed(v)/48.0;
        __builtin_memcpy(reply,&value,8);
        break;
    }
    case SND_GETSTATE:
        if (v->failed) return -1;
        *reply=active(v) ? 1+(v->played&0x7fffffff) : 0;
        break;
    default: return -1;
    }
    return out_size[op];
}
