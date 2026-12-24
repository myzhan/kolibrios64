/* Exercise the actual K64LIB03 -> MINIMP3.K64 import chain in the guest. */
#include <stddef.h>
#define MPG123_NO_CONFIGURE
typedef long off_t, ssize_t;
#include "mpg123.h"

enum { SAMPLES = 25920, BYTES = SAMPLES*2 };
static unsigned char linear[BYTES+1], part[8192];

static int pcm_matches(size_t start, size_t n) {
    for (size_t i=0; i<n; ++i)
        if (part[i]!=linear[start+i]) return 0;
    return 1;
}

static int verify(mpg123_handle *h) {
    long rate;
    int channels, encoding;
    size_t n;
    if (mpg123_open(h,"/mono.mp3")) return 2;
    if (mpg123_read(h,linear,17,&n)!=MPG123_NEW_FORMAT || n ||
        mpg123_getformat(h,&rate,&channels,&encoding) || rate!=24000 ||
        channels!=1 || encoding!=MPG123_ENC_SIGNED_16) return 3;
    if (mpg123_read(h,linear,17,&n) || n!=17 || mpg123_tell(h)!=8 ||
        mpg123_length(h)!=SAMPLES || mpg123_tell(h)!=8) return 4;
    if (mpg123_read(h,linear+17,sizeof linear-17,&n)!=MPG123_DONE ||
        n!=BYTES-17 || mpg123_tell(h)!=SAMPLES) return 5;
    int nonzero=0;
    for (size_t i=0; i<BYTES; ++i) nonzero+=linear[i]!=0;
    if (nonzero<BYTES/2) return 5;
    if (mpg123_seek(h,-99,2)!=SAMPLES-99 ||
        mpg123_read(h,part,512,&n)!=MPG123_DONE || n!=198 || !pcm_matches(BYTES-198,n)) return 6;
    if (mpg123_seek(h,73,0)!=73 || mpg123_seek(h,33,1)!=106 ||
        mpg123_read(h,part,sizeof part,&n) || n!=sizeof part || !pcm_matches(212,n)) return 7;
    if (mpg123_seek(h,-1,0)!=MPG123_ERR || mpg123_seek(h,0,0) ||
        mpg123_getformat(h,&rate,NULL,NULL) || rate!=24000 ||
        mpg123_read(h,part,sizeof part,&n) || n!=sizeof part || !pcm_matches(0,n)) return 8;
    return mpg123_close(h) ? 9 : 0;
}

int probe(void) {
    if (mpg123_init()) return 1;
    int error;
    mpg123_handle *h=mpg123_new(NULL,&error);
    int status=h && !error ? verify(h) : 1;
    mpg123_delete(h);
    mpg123_exit();
    return status;
}
