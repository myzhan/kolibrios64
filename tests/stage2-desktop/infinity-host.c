/* Exercise the production mixer with a deterministic one-block DMA sink. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../../drivers/audio/infinity.c"

static int live_pid=1;
static short capture[2*48000];
static unsigned written;

QueueStatus sound_pending(void)
{
    return (QueueStatus){0,2};
}

long sound_call(long nr, long op, long a, long b, long c)
{
    if (nr==10) {
        switch (op) {
        case THREAD_OWNER: return a;
        case THREAD_LOOKUP: return a==live_pid ? 0 : -3;
        case BLOCK_ALLOC: return (long)calloc(1,a);
        case BLOCK_FREE: free((void *)a); return 0;
        }
    }
    if (nr==13) {
        if (op==PCM_POSITION || op==PCM_PENDING || op==PCM_STOP) return 0;
        if (op==PCM_WRITE) {
            assert(c==2 && b==4096 && written+b/2<=sizeof(capture)/sizeof(short));
            memcpy(capture+written,(void *)a,b);
            written+=b/2;
            return b;
        }
    }
    abort();
}

static unsigned xfer(unsigned op, unsigned h, unsigned value)
{
    Packet p={.code=op,.input_bytes=8,.data={h,value}};
    unsigned reply=0;
    if (op==SND_CREATE_BUFF) p.output_bytes=4;
    if (op==SND_DESTROY_BUFF) p.input_bytes=4;
    assert(service_proc(&p,&reply,1)==p.output_bytes);
    return reply;
}

static void formats(void)
{
    unsigned code=0, rates[]={48000,44100,32000,24000,22050,16000,12000,11025,8000};
    for (int bytes=2;bytes;bytes--) for (int r=0;r<9;r++) for (int chans=2;chans;chans--) {
        /* A fifth of a second. Use samples exactly representable in both widths. */
        unsigned frames=rates[r]/5, size=frames*chans*bytes;
        unsigned h=xfer(SND_CREATE_BUFF,PCM_STATIC | ++code,size);
        for (unsigned i=0;i<size;) {
            Packet p={.code=SND_SETBUFF,.data={h,i}};
            unsigned n=size-i<4087 ? size-i : 4087;
            p.input_bytes=8+n;
            for (unsigned j=0;j<n;j++,i++) {
                unsigned channel=(i/bytes)%chans;
                int sample=channel ? -8192 : 16384;
                ((Byte *)(p.data+2))[j]=bytes==1 ? 128+sample/256 : (i%2 ? sample/256 : 0);
            }
            assert(!service_proc(&p,NULL,1));
        }
        written=0;
        xfer(SND_PLAY,h,0);
        for (int n=0;n<11;n++) assert(infinity_pump());
        assert(written==20480 && voices[0].played==9600);
        for (unsigned i=0;i<written;i++)
            assert(capture[i]==(i>=19200 ? 0 : i%2 && chans==2 ? -8192 : 16384));
        xfer(SND_DESTROY_BUFF,h,0);
    }
    assert(code==36);
}

static void fifo(void)
{
    /* Cross the ring end while the queue is nonempty. An unsuccessful
       append to a full buffer must leave its existing samples unchanged. */
    unsigned h=xfer(SND_CREATE_BUFF,PCM_OUT|PCM_2_16_48,0);
    written=0;
    Packet p={.code=SND_OUT,.input_bytes=4008,.data={h,0}};
    for (int i=0;i<32;i++) {
        memset(p.data+2,i,4000);
        int result=service_proc(&p,NULL,1);
        if (i>=16) {
            assert(result==BUSY);
            assert(infinity_pump());
            result=service_proc(&p,NULL,1);
        }
        assert(!result);
    }
    for (int n=0;n<17;n++) assert(infinity_pump());
    assert(written==65536 && voices[0].played==32000);
    for (unsigned i=0;i<written;i++) assert(capture[i]==(i>=64000 ? 0 : i/2000*257));
    live_pid=2;
    for (int n=0;n<32;n++) infinity_pump();
    assert(!voices[0].handle && !infinity_pump());
}

int main(void)
{
    formats();
    fifo();
    puts("PASS INFINITY all 36 PCM formats, partial frames, FIFO wrap, backpressure and exit cleanup");
    return 0;
}
