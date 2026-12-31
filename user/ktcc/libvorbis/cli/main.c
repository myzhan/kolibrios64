/* SPDX-License-Identifier: MIT
 * File arguments for the original Xiph.Org stdin/stdout examples.
 * Keep metadata and errors on stderr when redirecting binary output. */
#undef main
#undef fopen
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int vorbis_example(void);

#ifdef ov_open_callbacks
#undef ov_open_callbacks
/* Match the original include order to fit the K64 open-file limit. */
#include <vorbis/codec.h>
#include <vorbis/vorbisfile.h>

/* With a short first link libvorbisfile 1.3.7 may finish its initial
 * scan at the next link. Start decoding at sample zero even in that
 * case, without changing the upstream library or example. */
int open_from_start(void *src, OggVorbis_File *vf, const char *initial,
                    long bytes, ov_callbacks callbacks) {
    int status=ov_open_callbacks(src,vf,initial,bytes,callbacks);
    if (!status && ov_seekable(vf) && ov_streams(vf)>1 && ov_pcm_tell(vf)!=0) {
        status=ov_pcm_seek(vf,0);
        if (status) ov_clear(vf);
    }
    return status;
}
#endif

#ifdef ENCODE
/* The example searches the first 60 bytes for "da" and always interprets
 * the following payload as 16-bit stereo at 44100 Hz. Accept plain PCM
 * WAV only, so an unsupported header cannot silently change the sound. */
static unsigned le32(const unsigned char *p) {
    return (unsigned)p[0] | (unsigned)p[1]<<8 | (unsigned)p[2]<<16 | (unsigned)p[3]<<24;
}

static int wave_header(void) {
    unsigned char h[44];
    long size;
    if (fseek(stdin,0,SEEK_END) || (size=ftell(stdin))<=44 ||
        fseek(stdin,0,SEEK_SET) || fread(h,1,sizeof(h),stdin)!=sizeof(h) ||
        memcmp(h,"RIFF",4) || le32(h+4)!=size-8 || memcmp(h+8,"WAVEfmt ",8) ||
        le32(h+16)!=16 || le32(h+20)!=0x00020001 || le32(h+24)!=44100 ||
        le32(h+28)!=176400 || le32(h+32)!=0x00100004 || memcmp(h+36,"data",4) ||
        le32(h+40)!=size-44 || size%4)
        return 0;
    /* A valid RIFF length can itself contain "da". Begin the original
     * two-byte search at the data chunk we just checked. */
    return !fseek(stdin,36,SEEK_SET);
}
#endif

#ifdef SEEK_TEST
/* The original verifier opens a.m and b.m for diagnostics on a mismatch.
 * Never truncate an existing file in the current working directory. */
FILE *seek_trace(const char *path, const char *mode) {
    FILE *file = fopen(path,"wx");
    if (!file) file = tmpfile();
    if (!file) exit(2);
    return file;
}
#endif

#ifdef BINARY_OUTPUT
static const char *partial;
static void discard(void) {
    if (partial) {
        fclose(stdout);
        remove(partial);
    }
}
#endif

int main(int argc, char **argv) {
#ifdef BINARY_OUTPUT
    if (argc!=3) {
        fprintf(stderr,"Usage: %s input new-output\n",argv[0]);
#elif defined(SEEK_TEST)
    if (argc!=2 && argc!=3) {
        fprintf(stderr,"Usage: %s input.ogg [new-log]\n",argv[0]);
#else
    if (argc!=2) {
        fprintf(stderr,"Usage: %s input.ogg\n",argv[0]);
#endif
        return 2;
    }
    if (!freopen(argv[1],"rb",stdin)) {
        fprintf(stderr,"Cannot open %s\n",argv[1]);
        return 2;
    }
#ifdef ENCODE
    if (!wave_header()) {
        fprintf(stderr,"Expected a 44-byte WAV header and 44100 Hz stereo 16-bit PCM\n");
        return 2;
    }
#endif
#ifdef BINARY_OUTPUT
    if (atexit(discard) || !freopen(argv[2],"wbx",stdout)) {
        fprintf(stderr,"Cannot create %s\n",argv[2]);
        return 2;
    }
    partial=argv[2];
#elif defined(SEEK_TEST)
    if (argc==3) {
        if (!freopen(argv[2],"wbx",stderr)) {
            printf("Cannot create %s\n",argv[2]);
            return 2;
        }
        setvbuf(stderr,NULL,_IOFBF,16384);
    }
#endif
    int status=vorbis_example();
    if (status) return status;
    if (ferror(stdin)) return 1;
#ifdef BINARY_OUTPUT
    if (ferror(stdout) || fflush(stdout) || ftell(stdout)<=0) {
        fprintf(stderr,"No output or write error\n");
        return 1;
    }
    partial=NULL;
    if (fclose(stdout)) {
        remove(argv[2]);
        return 1;
    }
#elif defined(SEEK_TEST)
    if (argc==3 && (ferror(stderr) || fflush(stderr))) return 1;
#endif
    return 0;
}
