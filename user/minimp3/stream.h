/* Indexed Layer III streaming client. Index samples, not byte fractions:
 * consecutive MPEG frames may have very different bit rates. */
#include "../ac97snd/minimp3.h"

#define PLAYER_NAME "minimp3 Player"
#define PLAYER_PROMPT "Open an MP3 file"
#define TRUNCATED "Truncated MP3"

static __typeof__(&mp3dec_init) mp3_init;
static __typeof__(&mp3dec_decode_frame) mp3_decode;
static int mp3_active;
static mp3dec_t decoder;
enum { STEP=32, MAX_POINTS=32768 };
static unsigned points[MAX_POINTS],frame_samples,lead,tail,skip;
static unsigned char compressed[16384];
static unsigned start,limit;
static long data_end;
static u64 left;

static int load_mp3(void) {
    library=PROC(23,"/LIB/MINIMP3.K64",0);
    if (library<=0) return 0;
    int (*init)(void)=(void*)PROC(29,library,"START");
    int (*major)(void)=(void*)PROC(29,library,"version");
    int (*minor)(void)=(void*)PROC(29,library,"version_min");
    mp3_init=(void*)PROC(29,library,"init");
    mp3_decode=(void*)PROC(29,library,"decode");
    return (long)init>0 && (long)major>0 && (long)minor>0 &&
           (long)mp3_init>0 && (long)mp3_decode>0 &&
           init()==1 && major()==1 && minor()==0;
}

static int tag(const unsigned char *p,const char *text) {
    while (*text) if (*p++!=*text++) return 0;
    return 1;
}
static int mp3_position(long pos) {
    start=limit=0;
    mp3_init(&decoder);
    return seek_file(&source,pos,drflac_seek_origin_start);
}
static int skip_tags(void) {
    unsigned char buf[32];
    data_end=source.size;
    if (data_end>=128) {
        if (!mp3_position(data_end-128) || read_file(&source,buf,3)!=3) return 0;
        if (tag(buf,"TAG")) data_end-=128;
    }
    if (data_end>=32) {
        if (!mp3_position(data_end-32) || read_file(&source,buf,32)!=32) return 0;
        if (tag(buf,"APETAGEX")) {
            unsigned bytes=buf[12]|buf[13]<<8|buf[14]<<16|(unsigned)buf[15]<<24;
            if (bytes<32 || bytes>data_end) return 0;
            data_end-=bytes;
        }
    }
    long pos=0;
    while (pos+10<data_end) {
        if (!mp3_position(pos) || read_file(&source,buf,10)!=10) return 0;
        if (!tag(buf,"ID3")) break;
        if (buf[3]<2 || buf[3]>4 || ((buf[6]|buf[7]|buf[8]|buf[9])&128)) return 0;
        pos+=10+(buf[6]<<21)+(buf[7]<<14)+(buf[8]<<7)+buf[9];
        if (buf[3]==4 && (buf[5]&16)) pos+=10;
    }
    return pos<data_end && mp3_position(pos);
}

static int refill(void) {
    unsigned remain=limit-start;
    if (remain<7000 && source.offset<data_end) {
        for (unsigned i=0;i<remain;i++) compressed[i]=compressed[start+i];
        start=0;
        unsigned room=sizeof(compressed)-remain;
        if (data_end-source.offset<room) room=data_end-source.offset;
        limit=remain+read_file(&source,compressed+remain,room);
        if (source.error) return 0;
    }
    return start<limit;
}

// A Xing/Info frame carries metadata only. LAME and Lavc store 12-bit
// encoder delay and padding values; minimp3 adds a 529-sample delay.
static int xing(const unsigned char *frame,int bytes) {
    int p=4+((frame[1]&8)?(channels==1?17:32):(channels==1?9:17));
    if (p+8>bytes || (!tag(frame+p,"Xing") && !tag(frame+p,"Info"))) return 0;
    unsigned flags=frame[p+7];
    p+=8+((flags&1)?4:0)+((flags&2)?4:0)+((flags&4)?100:0)+((flags&8)?4:0);
    if (p+24<=bytes && (tag(frame+p,"LAME") || tag(frame+p,"Lavc") || tag(frame+p,"Lavf"))) {
        unsigned delay=(frame[p+21]<<4)|(frame[p+22]>>4);
        unsigned padding=((frame[p+22]&15)<<8)|frame[p+23];
        if (padding>=529) { lead=delay+529; tail=padding-529; }
    }
    return 1;
}

static int seek_mp3(u64 target) {
    // Warm the MPEG bit reservoir and synthesis filter before the target.
    u64 sample=target+lead;
    unsigned group=sample/(STEP*frame_samples);
    if (group) group--;
    skip=sample-(u64)group*STEP*frame_samples;
    left=total-target;
    return mp3_position(points[group]);
}

static const char *open_mp3(void) {
    if (source.size>0x7fffffff) return "MP3 too large";
    if (!skip_tags()) return "Invalid MP3";
    unsigned frames=0;
    lead=tail=0;
    while (refill()) {
        mp3dec_frame_info_t info={0};
        unsigned char *p=compressed+start;
        int n=mp3_decode(&decoder,p,limit-start,0,&info);
        if (!n || info.frame_bytes<=0 || (unsigned)info.frame_bytes>limit-start ||
            info.frame_offset<0 || info.frame_offset+4>info.frame_bytes)
            return frames?TRUNCATED:"Invalid MP3";
        if (info.layer!=3) return "Not Layer III";
        if (!hz) {
            channels=info.channels;
            hz=info.hz;
            frame_samples=n;
            if (xing(p+info.frame_offset,info.frame_bytes-info.frame_offset)) {
                start+=info.frame_bytes;
                continue;
            }
        }
        if ((unsigned)n!=frame_samples || info.channels!=(int)channels || info.hz!=(int)hz)
            return "Format changed";
        if (frames && info.frame_offset) return "Damaged MP3";
        if (frames>=MAX_POINTS*STEP) return "MP3 too long";
        if (frames%STEP==0)
            points[frames/STEP]=source.offset-(limit-start)+info.frame_offset;
        start+=info.frame_bytes;
        frames++;
    }
    if (source.error || (u64)frames*frame_samples<=lead+tail) return "Invalid MP3";
    total=(u64)frames*frame_samples-lead-tail;
    if (!seek_mp3(0)) return "Seek failed";
    mp3_active=1;
    return 0;
}

static unsigned read_mp3(short *dst) {
    while (left && refill()) {
        mp3dec_frame_info_t info={0};
        int n=mp3_decode(&decoder,compressed+start,limit-start,dst,&info);
        if (info.frame_bytes<=0 || (unsigned)info.frame_bytes>limit-start || info.frame_offset ||
            info.layer!=3 || info.channels!=(int)channels || info.hz!=(int)hz) break;
        start+=info.frame_bytes;
        // Early frames can be undecodable until the reservoir refills.
        if (skip>=frame_samples) { skip-=frame_samples; continue; }
        if ((unsigned)n!=frame_samples) break;
        unsigned got=frame_samples-skip;
        if (got>left) got=left;
        if (skip) {
            for (unsigned i=0;i<got*channels;i++) dst[i]=dst[skip*channels+i];
            skip=0;
        }
        left-=got;
        return got;
    }
    if (left) source.error=1;
    return 0;
}
