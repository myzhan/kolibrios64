/* The console client runs an independent foreground application, then
 * verifies the image after that application's snapshot has been dropped. */
#include <sys/ksys.h>
#include <string.h>
#include <stdio.h>

#define CHECK(test) do { if (!(test)) return __LINE__; } while (0)
#define WH(w,h) ((unsigned)(w)|((unsigned)(h)<<16))
#define WIDTH 3840
#define HEIGHT 2160
#define BYTES (28+3*WIDTH*HEIGHT)

static unsigned row[4096];

static int child(const char *arg)
{
    long pid = _ksys_exec("/frame.bin", (char *)arg);
    if (pid<=0) return -1;
    k64_file_reply done=k64_file_transfer(10,11,pid,0,0,0,0);
    return done.result ? -2 : done.count;
}

static int compare(int id,unsigned x,unsigned y,unsigned w,unsigned h)
{
    unsigned char *slot=(unsigned char *)_ksys_clip_get(id);
    CHECK((uintptr_t)slot>1 && (long)slot!=-1);
    unsigned header[7]={28+3*w*h,1,w,h,24,0,0};
    CHECK(!memcmp(header,slot,28) && !slot[header[0]]);
    for (unsigned j=0;j<h;++j) {
        CHECK(k64_call(13,13,(long)row,WH(x,y+j),WH(w,1))==4*w);
        unsigned char *p=slot+28+3*j*w;
        for (unsigned i=0;i<w;i++,p+=3)
            CHECK((row[i]&0xffffff)==(unsigned)(p[0]|(p[1]<<8)|(p[2]<<16)));
    }
    CHECK(_ksys_free(slot));
    return 0;
}

static int capture(void)
{
    CHECK(k64_clip_capture(0,0,0,0)==-3);
    CHECK(!k64_call(13,94,6,WH(WIDTH,HEIGHT),0));
    _ksys_delay(10);
    CHECK(k64_call(13,9,0,0,0)==WH(WIDTH,HEIGHT));
    CHECK(!k64_call(13,12,0,0,0));
    CHECK(!child("foreign"));
    unsigned long rev,after;
    CHECK(!k64_clip_count(&rev));
    CHECK(k64_clip_capture(WIDTH,0,1,1)==-1);
    CHECK(k64_clip_capture(0,0,1,0)==-1);
    CHECK(k64_clip_capture(1,0,0,0)==-1);
    CHECK(k64_clip_capture(0,HEIGHT-1,2,2)==-1);
    CHECK(k64_clip_capture(65536,0,1,1)==-1);
    CHECK(k64_call(13,223,1UL<<32,WH(1,1),0)==-1);
    CHECK(k64_call(13,223,0,1UL<<32,0)==-1);
    CHECK(!k64_clip_count(&after) && rev==after);
    CHECK(!k64_clip_capture(WIDTH-1,HEIGHT-1,1,1));
    CHECK(!compare(0,WIDTH-1,HEIGHT-1,1,1));
    CHECK(!k64_clip_capture(37,29,3701,13));
    CHECK(!compare(1,37,29,3701,13));
    /* Leave fewer pages than a full capture requires. A partial chain
       must be released, and both previously published crops must survive. */
    unsigned long before=_ksys_get_ram_size();
    CHECK(before>32768);
    void *pressure=k64_region_create(0x526f770000000001UL,(before-12288)*1024);
    CHECK(pressure);
    unsigned long remaining=_ksys_get_ram_size();
    CHECK(remaining>0 && remaining<BYTES/1024);
    CHECK(k64_clip_capture(0,0,0,0)==-2);
    CHECK(_ksys_get_ram_size()==remaining);
    CHECK(k64_clip_count(&after)==2 && after==rev+2);
    CHECK(!k64_region_close(pressure));
    CHECK(!compare(1,37,29,3701,13));
    CHECK(!k64_clip_capture(0,0,0,0));
    CHECK(k64_clip_count(&after)==3 && after==rev+3);
    int result=compare(2,0,0,WIDTH,HEIGHT);
    if (result) return result;
    CHECK(!k64_call(13,14,0,0,0));
    CHECK(k64_clip_capture(0,0,0,0)==-3);
    return 0;
}

int main(int argc,char **argv)
{
    if (argc==2 && !strcmp(argv[1],"foreign")) {
        CHECK(k64_clip_capture(0,0,0,0)==-3);
        return 0;
    }
    if (argc==2 && !strcmp(argv[1],"capture")) return capture();
    int status=child("capture");
    if (status) { printf("capture child %d\n",status); return 1; }
    CHECK(_ksys_clip_num()==3);
    char *img=_ksys_clip_get(2);
    CHECK((uintptr_t)img>1 && (long)img!=-1 && *(unsigned *)img==BYTES);
    CHECK(!_ksys_clip_pop());
    CHECK(!_ksys_clip_set(BYTES,img));
    char *copy=_ksys_clip_get(2);
    CHECK((uintptr_t)copy>1 && (long)copy!=-1 && !memcmp(copy,img,BYTES));
    CHECK(_ksys_free(copy) && _ksys_free(img));
    CHECK(!_ksys_clip_pop() && !_ksys_clip_pop() && !_ksys_clip_pop());
    CHECK(!_ksys_clip_num());
    puts("4K clipboard OK");
    return 0;
}
