/* K64 streaming subset of the KolibriOS libmpg123 API. */
#include <stddef.h>
#include <string.h>
#include "../ac97snd/minimp3.h"
#ifdef __K64__
#define MPG123_NO_CONFIGURE
typedef long off_t, ssize_t;
#endif
#include "mpg123.h"

struct mpg123_handle_struct {
    mp3dec_t decoder;
    unsigned char input[16384];
    short pcm[MINIMP3_MAX_SAMPLES_PER_FRAME];
    size_t start, end, offset, size;
    long frame, rate;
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
        if (error) *error = MPG123_OK;
        return h;
    }
    if (error) *error = MPG123_OUT_OF_MEM;
    return NULL;
}

void mpg123_delete(mpg123_handle *h)
{
    if (h) __atomic_store_n(&h->used, 0, __ATOMIC_RELEASE);
}

int mpg123_close(mpg123_handle *h)
{
    if (!h) return MPG123_ERR;
    h->open = 0;
    return MPG123_OK;
}

int mpg123_open_feed(mpg123_handle *h)
{
    if (!h) return MPG123_ERR;
    memset(h, 0, offsetof(mpg123_handle, used));
    mp3dec_init(&h->decoder);
    h->open = 1;
    return MPG123_OK;
}

static int fail(mpg123_handle *h, int code)
{
    if (h) h->error = code;
    return MPG123_ERR;
}

int mpg123_feed(mpg123_handle *h, const unsigned char *data, size_t n)
{
    if (!h || !h->open) return fail(h, MPG123_BAD_HANDLE);
    size_t left = h->end - h->start;
    if ((!data && n) || n > sizeof h->input - left) return fail(h, MPG123_BAD_BUFFER);
    if (n > sizeof h->input - h->end) {
        for (size_t i=0; i<left; i++) h->input[i] = h->input[h->start+i];
        h->start = 0;
        h->end = left;
    }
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
        h->size = count*info.channels*sizeof(short);
        h->offset = 0;
        if (info.hz != h->rate || info.channels != h->channels) {
            h->rate = info.hz;
            h->channels = info.channels;
            return MPG123_NEW_FORMAT;
        }
        return MPG123_OK;
    }
    return MPG123_NEED_MORE;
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
