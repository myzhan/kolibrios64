/* Compare the streaming API with an independent pass over whole frames. */
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "mpg123.h"
#define MINIMP3_ONLY_MP3
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION
#include "../ac97snd/minimp3.h"

static unsigned char source[65536], expected[1024*1024], actual[sizeof expected];

static void check(const char *path, mpg123_handle *h)
{
    FILE *f=fopen(path,"rb");
    assert(f);
    size_t size=fread(source,1,sizeof source,f);
    assert(size && feof(f));
    fclose(f);
    mp3dec_t ref={0};
    size_t total=0;
    int rate=0, channels=0;
    for (size_t pos=0; pos<size;) {
        short pcm[2304];
        mp3dec_frame_info_t info={0};
        int n=mp3dec_decode_frame(&ref,source+pos,size-pos,pcm,&info);
        assert(info.frame_bytes>0);
        pos+=info.frame_bytes;
        if (!n) continue;
        rate=info.hz;
        channels=info.channels;
        size_t bytes=n*channels*2;
        assert(total+bytes<=sizeof expected);
        memcpy(expected+total,pcm,bytes);
        total+=bytes;
    }
    assert(total && mpg123_open_feed(h)==0);
    assert(mpg123_feed(h,source,16385)==MPG123_ERR);
    assert(mpg123_errcode(h)==MPG123_BAD_BUFFER);
    size_t received=0;
    int formats=0;
    for (size_t pos=0; pos<size;) {
        unsigned char buf[73];
        size_t n=size-pos>sizeof buf ? sizeof buf : size-pos;
        memcpy(buf,source+pos,n);
        pos+=n;
        assert(mpg123_feed(h,buf,n)==0);
        memset(buf,0,n);
        for (;;) {
            size_t done;
            assert(received+127<=sizeof actual);
            int rc=mpg123_read(h,actual+received,127,&done);
            received+=done;
            if (rc==MPG123_NEED_MORE) break;
            if (rc==MPG123_NEW_FORMAT) {
                long hz;
                int ch,enc;
                assert(!mpg123_getformat(h,&hz,&ch,&enc));
                assert(hz==rate && ch==channels && enc==MPG123_ENC_SIGNED_16);
                formats++;
            } else assert(rc==0 && done==127);
        }
    }
    assert(formats==1 && received==total && !memcmp(actual,expected,total));
    assert(!mpg123_open_feed(h));
    assert(mpg123_decode(h,source,4096,NULL,0,NULL)==MPG123_NEW_FORMAT);
    off_t number;
    unsigned char *audio;
    size_t bytes;
    assert(!mpg123_decode_frame(h,&number,&audio,&bytes));
    assert(number==0 && bytes && bytes<=total && !memcmp(audio,expected,bytes));
    assert(!mpg123_close(h) && mpg123_feed(h,NULL,0)==MPG123_ERR);
    assert(mpg123_open(h,"user/minimp3/not-present.mp3")==MPG123_ERR);
    assert(mpg123_errcode(h)==MPG123_BAD_FILE);
    assert(!mpg123_open(h,path));
    size_t stride=channels*2, done;
    off_t samples=total/stride;
    assert(mpg123_read(h,actual,17,&done)==MPG123_NEW_FORMAT && !done);
    assert(!mpg123_read(h,actual,17,&done) && done==17);
    assert(mpg123_tell(h)==(off_t)(17/stride));
    assert(mpg123_length(h)==samples);
    assert(!mpg123_read(h,actual+17,101,&done) && done==101);
    assert(!memcmp(expected,actual,118));
    assert(mpg123_seek(h,-99,SEEK_END)==samples-99);
    assert(mpg123_read(h,actual,512,&done)==MPG123_DONE);
    assert(done==99*stride && !memcmp(actual,expected+total-done,done));
    assert(mpg123_seek(h,73,SEEK_SET)==73);
    assert(mpg123_seek(h,33,SEEK_CUR)==106);
    assert(!mpg123_read(h,actual,8192,&done) && done==8192);
    assert(!memcmp(actual,expected+106*stride,done));
    assert(mpg123_seek(h,-1,SEEK_SET)==MPG123_ERR);
    assert(mpg123_seek(h,0,SEEK_SET)==0);
    long hz;
    assert(!mpg123_getformat(h,&hz,NULL,NULL) && hz==rate);
    assert(mpg123_read(h,actual,sizeof actual,&done)==MPG123_DONE);
    assert(done==total && !memcmp(actual,expected,total));
    assert(!mpg123_close(h));
    printf("%s %d Hz, %d channels, %zu PCM bytes matched\n",path,rate,channels,total);
}

int main(void)
{
    assert(!mpg123_init());
    int error;
    mpg123_handle *a=mpg123_new(NULL,&error), *b=mpg123_new(NULL,NULL);
    assert(a && b && a!=b && !error);
    assert(!mpg123_new(NULL,&error) && error==MPG123_OUT_OF_MEM);
    check("user/minimp3/mono.mp3",a);
    check("user/minimp3/stereo.mp3",b);
    mpg123_delete(a);
    mpg123_delete(b);
    mpg123_exit();
}
