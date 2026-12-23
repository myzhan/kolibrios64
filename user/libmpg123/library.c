/* K64 streaming subset of the KolibriOS libmpg123 API. */
#include <stddef.h>
#include <string.h>
#include "../ac97snd/minimp3.h"
#ifdef __K64__
#define MPG123_NO_CONFIGURE
typedef long off_t, ssize_t;
#endif
#include "mpg123.h"

#ifdef __K64__
extern long native_call(long,long,long,long,long);
#define file_open(path) native_call(4,(long)(path),0,0,0)
#define file_read(fd,p,n) native_call(5,fd,(long)(p),n,0)
#define file_close(fd) native_call(6,fd,0,0,0)
#define file_rewind(fd) native_call(7,fd,0,0,0)
#else
#include <fcntl.h>
#include <unistd.h>
#define file_open(path) open(path,O_RDONLY)
#define file_read read
#define file_close close
#define file_rewind(fd) lseek(fd,0,SEEK_SET)
#endif

struct mpg123_handle_struct {
    mp3dec_t decoder;
    unsigned char input[16384];
    short pcm[MINIMP3_MAX_SAMPLES_PER_FRAME];
    size_t start, end, offset, size;
    long frame, rate, fd;
    off_t samples, length;
    int channels, error, open, used;
};

static mpg123_handle pool[2];

int mpg123_init(void) { return MPG123_OK; }
void mpg123_exit(void) {} /* No global codec resources. */

mpg123_handle *mpg123_new(const char *decoder, int *error)
{
    if (decoder && *decoder) {
        if (error) *error = MPG123_BAD_DECODER;
        return NULL;
    }
    for (int i=0; i<2; i++) {
        mpg123_handle *h = pool+i;
        if (__atomic_exchange_n(&h->used, 1, __ATOMIC_ACQUIRE)) continue;
        h->open = h->error = 0;
        h->fd = -1;
        if (error) *error = MPG123_OK;
        return h;
    }
    if (error) *error = MPG123_OUT_OF_MEM;
    return NULL;
}

void mpg123_delete(mpg123_handle *h)
{
    if (h) mpg123_close(h);
    if (h) __atomic_store_n(&h->used, 0, __ATOMIC_RELEASE);
}

int mpg123_close(mpg123_handle *h)
{
    if (!h) return MPG123_ERR;
    if (h->fd>=0) file_close(h->fd);
    h->fd = -1;
    h->open = 0;
    return MPG123_OK;
}

int mpg123_open_feed(mpg123_handle *h)
{
    if (!h) return MPG123_ERR;
    mpg123_close(h);
    memset(h, 0, offsetof(mpg123_handle, used));
    h->fd = h->length = -1;
    mp3dec_init(&h->decoder);
    h->open = 1;
    return MPG123_OK;
}

static int fail(mpg123_handle *h, int code)
{
    if (h) h->error = code;
    return MPG123_ERR;
}

int mpg123_open(mpg123_handle *h, const char *path)
{
    if (!h || !path) return fail(h,MPG123_BAD_FILE);
    mpg123_open_feed(h);
    h->fd=file_open(path);
    if (h->fd<0) {
        h->open=0;
        return fail(h,MPG123_BAD_FILE);
    }
    return MPG123_OK;
}

static void compact(mpg123_handle *h)
{
    size_t left=h->end-h->start;
    if (h->start)
        for (size_t i=0; i<left; i++) h->input[i]=h->input[h->start+i];
    h->start=0;
    h->end=left;
}

int mpg123_feed(mpg123_handle *h, const unsigned char *data, size_t n)
{
    if (!h || !h->open) return fail(h, MPG123_BAD_HANDLE);
    size_t left = h->end - h->start;
    if ((h->fd>=0 && n) || (!data && n) || n > sizeof h->input - left) return fail(h, MPG123_BAD_BUFFER);
    if (n > sizeof h->input - h->end) compact(h);
    if (n) memcpy(h->input+h->end, data, n);
    h->end += n;
    return MPG123_OK;
}

/* Give minimp3 complete Layer III frames only. Its sync search otherwise
 * discards trailing, incomplete frames at arbitrary feed boundaries. */
static int next_frame(mpg123_handle *h)
{
    static const unsigned short kbps[2][15] = {
        {0,8,16,24,32,40,48,56,64,80,96,112,128,144,160},
        {0,32,40,48,56,64,80,96,112,128,160,192,224,256,320}
    };
    static const int rates[] = {44100,48000,32000};
    if (!h || !h->open) return fail(h, MPG123_BAD_HANDLE);
    if (h->offset < h->size) return MPG123_OK;
retry:
    while (h->end-h->start >= 4) {
        const unsigned char *p = h->input+h->start;
        int v=(p[1]>>3)&3, b=p[2]>>4, r=(p[2]>>2)&3;
        if (p[0]!=255 || (p[1]&0xe6)!=0xe2 || v==1 || !b || b==15 || r==3) {
            h->start++;
            continue;
        }
        int rate = rates[r] >> (v==3 ? 0 : v==2 ? 1 : 2);
        int length = (v==3 ? 144000 : 72000)*kbps[v==3][b]/rate + ((p[2]>>1)&1);
        if ((size_t)length > h->end-h->start) break;
        mp3dec_frame_info_t info = {0};
        int count = mp3dec_decode_frame(&h->decoder,p,length,h->pcm,&info);
        h->start += length;
        if (count<=0) continue;
        h->frame++;
        h->samples+=count;
        h->size = count*info.channels*sizeof(short);
        h->offset = 0;
        if (info.hz != h->rate || info.channels != h->channels) {
            h->rate = info.hz;
            h->channels = info.channels;
            return MPG123_NEW_FORMAT;
        }
        return MPG123_OK;
    }
    if (h->fd<0) return MPG123_NEED_MORE;
    compact(h);
    long n=file_read(h->fd,h->input+h->end,sizeof h->input-h->end);
    if (n<0) return fail(h,MPG123_ERR_READER);
    if (!n) {
        h->length=h->samples;
        return MPG123_DONE;
    }
    h->end+=n;
    goto retry;
}

int mpg123_getformat(mpg123_handle *h, long *rate, int *channels, int *encoding)
{
    if (!h || !h->open) return fail(h, MPG123_BAD_HANDLE);
    if (!h->rate) {
        int rc = next_frame(h);
        if (rc != MPG123_NEW_FORMAT) return rc;
    }
    if (rate) *rate = h->rate;
    if (channels) *channels = h->channels;
    if (encoding) *encoding = MPG123_ENC_SIGNED_16;
    return MPG123_OK;
}

int mpg123_decode_frame(mpg123_handle *h, off_t *num, unsigned char **audio, size_t *bytes)
{
    if (bytes) *bytes = 0;
    if (audio) *audio = NULL;
    int rc = next_frame(h);
    if (rc) return rc;
    if (num) *num = h->frame-1;
    if (audio) *audio = (unsigned char *)h->pcm+h->offset;
    if (bytes) *bytes = h->size-h->offset;
    h->offset = h->size;
    return MPG123_OK;
}

int mpg123_decode(mpg123_handle *h, const unsigned char *in, size_t n,
                  unsigned char *out, size_t len, size_t *done)
{
    size_t written=0;
    if (done) *done=0;
    if (!out && len) return fail(h, MPG123_BAD_BUFFER);
    int rc = mpg123_feed(h, in, n);
    if (rc) return rc;
    do {
        rc = next_frame(h);
        if (rc || !len) break;
        size_t count=h->size-h->offset;
        if (count>len-written) count=len-written;
        memcpy(out+written,(unsigned char *)h->pcm+h->offset,count);
        h->offset+=count;
        written+=count;
    } while (written<len);
    if (done) *done=written;
    return rc;
}

int mpg123_read(mpg123_handle *h, unsigned char *out, size_t len, size_t *done)
{
    return mpg123_decode(h,NULL,0,out,len,done);
}

size_t mpg123_safe_buffer(void) { return sizeof pool[0].pcm; }
size_t mpg123_outblock(mpg123_handle *h) { return h ? sizeof h->pcm : 0; }
int mpg123_errcode(mpg123_handle *h) { return h ? h->error : MPG123_BAD_HANDLE; }
const char *mpg123_plain_strerror(int code)
{
    switch (code) {
    case MPG123_OK: return "OK";
    case MPG123_DONE: return "End of file";
    case MPG123_BAD_FILE: return "Cannot open file";
    case MPG123_BAD_WHENCE: return "Invalid seek origin";
    case MPG123_NO_SEEK: return "Cannot seek to requested sample";
    case MPG123_ERR_READER: return "File read failed";
    case MPG123_NEED_MORE: return "More input required";
    case MPG123_NEW_FORMAT: return "New output format";
    case MPG123_BAD_HANDLE: return "Invalid or closed handle";
    case MPG123_BAD_DECODER: return "Use the default decoder";
    case MPG123_BAD_BUFFER: return "Invalid buffer or input queue full";
    case MPG123_OUT_OF_MEM: return "Decoder pool exhausted";
    default: return "Decoder error";
    }
}
const char *mpg123_strerror(mpg123_handle *h) { return mpg123_plain_strerror(mpg123_errcode(h)); }


off_t mpg123_tell(mpg123_handle *h)
{
    if (!h || !h->open) return MPG123_ERR;
    if (!h->channels) return 0;
    size_t stride=2*h->channels;
    return h->samples-(off_t)((h->size-h->offset+stride-1)/stride);
}

/* Rebuild the bit reservoir and synthesis state for exact sample seeking.
 * Backward seeks are linear in the destination offset. */
off_t mpg123_seek(mpg123_handle *h, off_t offset, int whence)
{
    if (!h || !h->open || h->fd<0) return fail(h,MPG123_NO_SEEK);
    off_t base=0;
    if (whence==1) base=mpg123_tell(h);
    else if (whence==2) {
        base=mpg123_length(h);
        if (base<0) return MPG123_ERR;
    } else if (whence!=0) return fail(h,MPG123_BAD_WHENCE);
    off_t target;
    if (__builtin_add_overflow(base,offset,&target) || target<0)
        return fail(h,MPG123_NO_SEEK);
    if (target<h->samples-(off_t)(h->channels?h->size/(2*h->channels):0)) {
        if (file_rewind(h->fd)!=0) return fail(h,MPG123_ERR_READER);
        memset(&h->decoder,0,sizeof h->decoder);
        mp3dec_init(&h->decoder);
        h->start=h->end=h->size=h->offset=0;
        h->samples=h->frame=h->rate=h->channels=0;
    }
    while (h->samples<target) {
        h->offset=h->size;
        int rc=next_frame(h);
        if (rc==MPG123_DONE) return h->samples;
        if (rc!=MPG123_OK && rc!=MPG123_NEW_FORMAT) return MPG123_ERR;
    }
    h->offset=h->size-(h->samples-target)*2*h->channels;
    return target;
}

off_t mpg123_length(mpg123_handle *h)
{
    if (!h || !h->open || h->fd<0) return fail(h,MPG123_NO_SEEK);
    if (h->length>=0) return h->length;
    off_t pos=mpg123_tell(h);
    size_t partial=h->channels?h->offset%(2*h->channels):0;
    int had_format=h->rate!=0;
    int rc;
    do {
        h->offset=h->size;
        rc=next_frame(h);
    } while (rc==MPG123_OK || rc==MPG123_NEW_FORMAT);
    if (rc!=MPG123_DONE || mpg123_seek(h,pos,0)<0) return MPG123_ERR;
    if (partial && h->offset==h->size) {
        rc=next_frame(h);
        if (rc!=MPG123_OK && rc!=MPG123_NEW_FORMAT) return MPG123_ERR;
    }
    h->offset+=partial;
    if (had_format && !h->rate) {
        rc=next_frame(h);
        if (rc!=MPG123_NEW_FORMAT && rc!=MPG123_DONE) return MPG123_ERR;
    }
    return h->length;
}
