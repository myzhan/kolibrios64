/* Ogg player bindings. Probe the first packet, since .oga and .ogg
 * can contain either Vorbis or FLAC. The library handles page parsing. */
#define STB_VORBIS_HEADER_ONLY
#include "stb_vorbis.c"
#define PLAYER_NAME "Ogg Player"
#define PLAYER_PROMPT "Open an Ogg file"
#define TRUNCATED "Truncated Ogg"
#define VORBIS_API(X) \
    X(open_file_section) X(close) X(get_info) X(get_samples_short_interleaved) \
    X(seek) X(stream_length_in_samples)
#define FIELD(n) __typeof__(&stb_vorbis_##n) n;
static struct { VORBIS_API(FIELD) } vorbis;
#undef FIELD
static long vorbis_lib;
static FILE input;
static stb_vorbis *ogg;
static int load_vorbis(void) {
    if (vorbis.open_file_section) return 1;
    long lib=PROC(23,"/LIB/STB_VORBIS.K64",0);
    if (lib<=0) return 0;
    const unsigned *version=(void*)PROC(29,lib,"version");
    int (*init)(void)=(void*)PROC(29,lib,"lib_init");
    if ((long)version<=0 || *version!=0x10001 || (long)init<=0 || init()!=1) goto bad;
#define BIND(n) vorbis.n=(void*)PROC(29,lib,#n); if ((long)vorbis.n<=0) goto bad;
    VORBIS_API(BIND)
#undef BIND
    vorbis_lib=lib;
    return 1;
bad:
    PROC(25,lib,0);
    vorbis.open_file_section=0;
    return 0;
}
static int file_seek(void *s,unsigned offset) {
    return seek_file(s,offset,drflac_seek_origin_start);
}

static int different(const unsigned char *p,const char *signature,unsigned n) {
    for (unsigned i=0;i<n;i++) if (p[i]!=signature[i]) return 1;
    return 0;
}
static const char *open_ogg(void) {
    unsigned char h[27],lacing[255],id[7];
    if (read_file(&source,h,27)!=27 || different(h,"OggS",4)
        || h[4] || h[5]!=2 || !h[26] || read_file(&source,lacing,h[26])!=h[26]
        || lacing[0]<7 || read_file(&source,id,7)!=7 || !file_seek(&source,0))
        return "Invalid Ogg";
    if (!different(id,"\177FLAC",5)) {
        if (!load_decoder()) return "DR_FLAC.K64 unavailable";
        return open_flac();
    }
    if (different(id,"\1vorbis",7)) return "Unsupported Ogg";
    if (source.size>0x7fffffff) return "Ogg too large";
    if (!load_vorbis()) return "STB_VORBIS unavailable";
    const int bytes=8*1024*1024;
    long arena=SYSTEM(57,bytes,0,0);
    if (arena<=0) return "Out of memory";
    stb_vorbis_alloc mem={(char*)arena,bytes};
    input.user=&source;
    input.read=read_file;
    input.seek=file_seek;
    input.size=source.size;
    input.pos=input.begin=input.end=0;
    int error=0;
    ogg=vorbis.open_file_section(&input,0,&error,&mem,source.size);
    if (!ogg) {
        SYSTEM(57,0,0,0);
        return error==VORBIS_outofmem?"Out of memory":"Invalid Vorbis";
    }
    stb_vorbis_info info=vorbis.get_info(ogg);
    channels=info.channels;
    hz=info.sample_rate;
    bits=0;
    total=vorbis.stream_length_in_samples(ogg);
    if (!total || source.error) return TRUNCATED;
    return 0;
}

static unsigned read_vorbis(short *dst) {
    int n=vorbis.get_samples_short_interleaved(ogg,channels,dst,INPUT*channels);
    // Put the centre after L/R and the LFE before the rear channels,
    // matching the FLAC channel order used by the shared downmixer.
    if (channels==3 || channels>=5) {
        for (int i=0;i<n;i++,dst+=channels) {
            short c=dst[1]; dst[1]=dst[2]; dst[2]=c;
            if (channels>=6) {
                short last=dst[channels-1];
                for (int j=channels-1;j>3;j--) dst[j]=dst[j-1];
                dst[3]=last;
                if (channels==7) {
                    c=dst[6]; dst[6]=dst[5]; dst[5]=dst[4]; dst[4]=c;
                }
            }
        }
    }
    return n;
}
