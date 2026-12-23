/* Shared streaming player for FLAC, Ogg and minimp3. Each frontend
 * supplies its decoder, keeping file access and PCM output common. */
#define DR_FLAC_NO_STDIO
#define DR_FLAC_NO_SIMD
#include "dr_flac.h"
typedef unsigned long u64;
extern long native_call(long,long,long,long,long);
extern unsigned key_event(void),click_event(void);
extern void present(int,int),draw_text(int,int,unsigned,const char *);
extern unsigned frame[] __attribute__((visibility("hidden")));
extern long open_file_dialog(void);
extern const char *picked_file(void);
extern u64 dialog_pid __attribute__((visibility("hidden")));
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define SYSTEM(op,b,c,d) OS(13,op,b,c,d)
#define PROC(op,b,c) OS(10,op,b,c,0)

static long library;
static __typeof__(&drflac_open) open_stream;
static __typeof__(&drflac_close) close_stream;
static __typeof__(&drflac_read_pcm_frames_s16) decode;
static __typeof__(&drflac_seek_to_pcm_frame) seek_frame;

static int load_decoder(void) {
#ifdef VORBIS_PLAYER
    if (library>0) return 1;
#endif
    library=PROC(23,"/LIB/DR_FLAC.K64",0);
    if (library<=0) return 0;
    const unsigned *version=(void*)PROC(29,library,"version");
    int (*init)(void)=(void*)PROC(29,library,"lib_init");
    if ((long)version<=0 || *version!=0x10001 || (long)init<=0 || init()!=1) goto failed;
    open_stream=(void*)PROC(29,library,"open");
    close_stream=(void*)PROC(29,library,"close");
    decode=(void*)PROC(29,library,"read_pcm_frames_s16");
    seek_frame=(void*)PROC(29,library,"seek_to_pcm_frame");
    if ((long)open_stream>0 && (long)close_stream>0 && (long)decode>0 && (long)seek_frame>0) return 1;
failed:
    PROC(25,library,0);
    library=0;
    return 0;
}

enum { RATE=48000, INPUT=2048, OUTPUT=1024 };
static struct Input { long file, size, offset; int error; } source;
static drflac *track;
static char name[4096];
static const char *status;
static int playing, repeat_track, dirty;
static short samples[(INPUT+1)*8], output[OUTPUT*2];
static unsigned valid, channels, hz, bits;
static u64 first, total, position; // source frames, position in 1/RATE units

static size_t read_file(void *context,void *dst,size_t count) {
    struct Input *s=context;
    size_t got=0;
    while (got<count && s->offset<s->size) {
        unsigned amount=count-got>16384?16384:count-got;
        long n=OS(5,s->file,(char*)dst+got,amount,0);
        if (n<=0) { s->error=1; break; }
        s->offset+=n;
        got+=n;
    }
    return got;
}

static drflac_bool32 seek_file(void *context,int offset,drflac_seek_origin origin) {
    struct Input *s=context;
    long target=(origin==drflac_seek_origin_start?0:s->offset)+offset;
    if (offset<0 || target>s->size || OS(7,s->file,target,0,0)!=target) return 0;
    s->offset=target;
    return 1;
}

static const char *open_flac(void) {
    track=open_stream(read_file,seek_file,&source,0);
    if (!track) return "Invalid FLAC";
    channels=track->channels;
    bits=track->bitsPerSample;
    hz=track->sampleRate;
    total=track->totalPCMFrameCount;
    return 0;
}

#ifdef MINIMP3_PLAYER
#include "../minimp3/stream.h"
#define open_decoder open_mp3
#define active mp3_active
#define decoder_seek seek_mp3
#define decoder_read read_mp3
#define decoder_init load_mp3
#define LIB_ERROR "MINIMP3 unavailable"
#elif defined(VORBIS_PLAYER)
#include "../stb_vorbis/stream.h"
#define open_decoder open_ogg
#define active (track || ogg)
#define decoder_seek(t) (ogg?vorbis.seek(ogg,t):seek_frame(track,t))
#define decoder_read(p) (ogg?read_vorbis(p):decode(track,INPUT,p))
#define decoder_init() 1  // Resolve only the decoder selected by the BOS packet.
#define LIB_ERROR "DR_FLAC.K64 unavailable"
#else
#define open_decoder open_flac
#define active track
#define decoder_seek(t) seek_frame(track,t)
#define decoder_read(p) decode(track,INPUT,p)
#define decoder_init load_decoder
#define LIB_ERROR "DR_FLAC.K64 unavailable"
#define PLAYER_PROMPT "Open a FLAC file"
#define PLAYER_NAME "FLAC Player"
#define TRUNCATED "Truncated FLAC"
#endif

static void playback(int running,const char *message) {
    playing=running;
    status=message;
    dirty=1;
}

static void unload(const char *message) {
#ifdef MINIMP3_PLAYER
    if (active) { SYSTEM(81,0,0,0); active=0; }
#elif defined(VORBIS_PLAYER)
    if (ogg) {
        SYSTEM(81,0,0,0);
        vorbis.close(ogg);
        ogg=0;
        SYSTEM(57,0,0,0);
    }
#endif
    if (track) { SYSTEM(81,0,0,0); close_stream(track); }
    if (source.file>=0) OS(6,source.file,0,0,0);
    track=0;
    source.file=-1;
    playback(0,message);
}

static void open_track(const char *path) {
    unload(PLAYER_PROMPT);
    position=first=total=valid=hz=0;
    unsigned quoted=path[0]=='"', n=0;
    path+=quoted;
    while (*path && n<sizeof(name)-1 && (!quoted || *path!='"')) name[n++]=*path++;
    name[n]=0;
    source.file=OS(4,name,0,0,0);
    if (source.file<0) { unload("File not found"); return; }
    source.offset=source.error=0;
    source.size=OS(7,source.file,0,2,0);
    if (source.size<=0 || !seek_file(&source,0,drflac_seek_origin_start)) {
        unload("Cannot read file"); return;
    }
    const char *error=open_decoder();
    if (error) { unload(error); return; }
    if (!channels || channels>8 || !hz || hz>655350) {
        unload("Unsupported format"); return;
    }
    playback(1,"Playing");
}

static int seek(u64 target) {
    if (!active) return 0;
    if (total && target>=total) target=total-1;
    SYSTEM(81,0,0,0);
    int ok=decoder_seek(target);
    if (!ok) { unload("Seek failed"); return 0; }
    position=target*RATE;
    first=target;
    valid=0;
    dirty=1;
    return 1;
}

/* Keep one frame between decode blocks for linear interpolation. */
static int ensure_frame(u64 index) {
    while (index+1>=first+valid) {
        unsigned keep=valid?1:0;
        if (keep) {
            first+=valid-1;
            for (unsigned c=0;c<channels;c++) samples[c]=samples[(valid-1)*channels+c];
        }
        short *dst=samples+keep*channels;
        unsigned got=decoder_read(dst);
        valid=keep+got;
        if (source.error) return -1;
        if (!got) {
            if (total && first+valid!=total) return -1;
            total=first+valid;
            return index<total?1:0;
        }
    }
    return 1;
}

static int channel(unsigned index,unsigned c) {
    short *p=samples+index*channels;
    if (channels<=2) return p[c];
    // Fold the centre and surround channels into the stereo output.
    int sum=2*p[c], weight=2;
    if (channels!=4) { sum+=p[2]; weight++; }
    unsigned rear=channels==4?2:channels==5?3:4;
    if (channels==7) { sum+=p[rear++]; weight++; }
    for (unsigned k=rear+c;k<channels;k+=2) { sum+=p[k]; weight++; }
    return sum/weight;
}

static void pump(void) {
    long pending=SYSTEM(62,0,0,0);
    if (pending<0) { playback(0,pending==-12?"PCM busy":"No PCM device"); return; }
    if (pending>=2) return;
    unsigned n=0, out_channels=channels>1?2:1;
    u64 next=position;
    while (n<OUTPUT && (!total || next/RATE<total)) {
        u64 index=next/RATE;
        int ok=ensure_frame(index);
        if (ok<0) { unload(TRUNCATED); return; }
        if (!ok) break;
        unsigned i=index-first, j=i+1<valid?i+1:i;
        for (unsigned c=0;c<out_channels;c++) {
            int a=channel(i,c), b=channel(j,c);
            output[n*out_channels+c]=a+(long)(b-a)*(long)(next%RATE)/RATE;
        }
        n++;
        next+=hz;
    }
    if (!n) {
        if (!total) { unload("No audio frames"); return; }
        if (pending) return;
        if (repeat_track) seek(0);
        else playback(0,"Finished");
        return;
    }
    unsigned bytes=n*out_channels*2;
    long written=SYSTEM(61,output,bytes,out_channels);
    if (written<0 || written!=bytes) { playback(0,"PCM write failed"); return; }
    position=next;
    dirty=1;
}

enum { WIDTH=464,HEIGHT=180,WHITE=0xe9edf2,ACCENT=0xade8f4,PANEL=0x263b4c };
static void rect(unsigned x,unsigned y,unsigned w,unsigned h,unsigned color) {
    for (unsigned j=y;j<y+h;j++)
        for (unsigned i=x;i<x+w;i++) frame[j*WIDTH+i]=color;
}

static void number(unsigned x,unsigned y,unsigned n) {
    char buf[12];
    unsigned i=11;
    buf[i]=0;
    do { buf[--i]='0'+n%10; n/=10; } while (n);
    draw_text(x,y,WHITE,buf+i);
}

static void stamp(unsigned x,u64 seconds) {
    char text[10];
    unsigned h=seconds/3600%1000,m=seconds/60%60,s=seconds%60;
    text[0]='0'+h/100;
    text[1]='0'+h/10%10;
    text[2]='0'+h%10;
    text[3]=text[6]=':';
    text[4]='0'+m/10;
    text[5]='0'+m%10;
    text[7]='0'+s/10;
    text[8]='0'+s%10;
    text[9]=0;
    draw_text(x,86,WHITE,text+(h<100));
}

static void button(unsigned x,unsigned width,const char *label) {
    rect(x,116,width,24,PANEL);
    draw_text(x+8,120,WHITE,label);
}

static void draw(void) {
    rect(0,0,WIDTH,HEIGHT,0x182532);
    const char *leaf=name;
    for (char *p=name;*p;p++) if (*p=='/') leaf=p+1;
    draw_text(16,12,ACCENT,*leaf?leaf:PLAYER_NAME);
    draw_text(16,38,WHITE,status);
    if (active) {
        number(202,38,hz);
        draw_text(258,38,WHITE,"Hz");
#ifdef MINIMP3_PLAYER
        draw_text(290,38,WHITE,"MP3");
#else
#ifdef VORBIS_PLAYER
        if (ogg) draw_text(290,38,WHITE,"Vorbis");
        else
#endif
        {
            number(290,38,bits);
            draw_text(310,38,WHITE,"bit");
        }
#endif
        number(349,38,channels);
        draw_text(360,38,WHITE,"channels");
    }
    rect(16,68,432,10,PANEL);
    if (active && total) {
        unsigned w=position/RATE>=total?432:(position/RATE)*432/total;
        rect(16,68,w,10,0x51c2bd);
        stamp(376,total/hz);
    }
    stamp(16,active?position/RATE/hz:0);
    button(16,56,"Open");
    button(80,72,playing?"Pause":"Play");
    button(160,56,"Stop");
    button(224,112,repeat_track?"Repeat on":"Repeat off");
    button(344,28,"-");
    button(420,28,"+");
    long level=SYSTEM(80,0,0,0);
    number(384,120,(level>>32)?0:(unsigned)level);
    draw_text(16,152,0xacbccd,"F3 Open   Space Pause   Left/Right Seek   R Repeat");
    present(WIDTH,HEIGHT);
    dirty=0;
}

static void browse(void) {
    if (!dialog_pid && open_file_dialog()<0) playback(0,"Files unavailable");
}
static void toggle(void) {
    if (!active) { browse(); return; }
    if (playing) { playback(0,"Paused"); return; }
    if (total && position/RATE>=total && !seek(0)) return;
    playback(1,"Playing");
}
static void rewind_track(void) {
    if (seek(0)) playback(0,"Stopped");
}
static void volume(int up) { SYSTEM(80,up?2:3,0,0); }

static void click(unsigned x,unsigned y) {
    if (y>=64 && y<83 && x>=16 && x<448 && total) seek(total*(x-16)/432);
    if (y<116 || y>=140) return;
    if (x>=16 && x<72) browse();
    if (x>=80 && x<152) toggle();
    if (x>=160 && x<216) rewind_track();
    if (x>=224 && x<336) repeat_track=!repeat_track;
    if (x>=344 && x<372) volume(0);
    if (x>=420 && x<448) volume(1);
}

static int key(unsigned scan) {
    u64 now=position/RATE,step=5*hz;
    switch (scan&255) {
        case 1: return 0;
        case 61: browse(); break;
        case 57: toggle(); break;
        case 19: repeat_track=!repeat_track; break;
        case 31: rewind_track(); break;
        case 75: seek(now>step?now-step:0); break;
        case 77: if (total) seek(now+step); break;
        case 72: volume(1); break;
        case 80: volume(0); break;
    }
    return 1;
}

int player_main(const char *arg) {
    source.file=-1;
    int loaded=decoder_init();
    if (!loaded) playback(0,LIB_ERROR);
    else if (arg && *arg) open_track(arg);
    else playback(0,PLAYER_PROMPT);
    for (;;) {
        if (dialog_pid) {
            const char *selected=picked_file();
            if (selected) open_track(selected);
        }
        if (playing) pump();
        if (dirty) draw();
        long event=OS(15,1|2|8|32|2048|(dialog_pid?256:0),playing?1:-1,0,dialog_pid);
        if (event<0) break;
        if (!event) continue;
        dirty=1;
        if (event&1) {
            unsigned scan=key_event()>>8;
            if (scan==1 || (loaded && !key(scan))) break;
        }
        if (event&2) {
            unsigned xy=click_event();
            if (loaded) click(xy&65535,xy>>16);
        }
        if (event&8) volume(SYSTEM(50,0,0,0)<0);
    }
    unload("Stopped");
#ifdef VORBIS_PLAYER
    if (vorbis_lib>0) PROC(25,vorbis_lib,0);
#endif
    if (library>0) PROC(25,library,0);
    return 0;
}
