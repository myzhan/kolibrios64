/* Native GUI client for @clip, based on programs/other/outdated/clip/test2.asm. */
#include "protocol.h"
#include "clip.h"
extern unsigned frame[] __attribute__((visibility("hidden")));
extern const Byte *glyphs(void);
extern void present(int,int);
extern long key_event(void),click_event(void);

static unsigned storage[3+256/4];
static Byte value[256];
static unsigned fmt_id,n,cursor,scroll;
static const char *message;

static void box(int x,int y,int w,int h,unsigned color) {
    for (int i=y;i<y+h;i++)
        for (int j=x;j<x+w;j++) frame[i*400+j]=color;
}

static void text(int x,int y,const char *s,int limit) {
    const Byte *font=glyphs();
    while (*s && limit--) {
        const Byte *g=font+(Byte)*s++*9;
        for (int j=0;j<9;j++)
            for (int i=0;i<6;i++)
                if (g[j]&(1<<i)) frame[(y+j)*400+x+i]=0;
        x+=6;
    }
}

static void redraw(void) {
    box(0,0,400,226,0xffffff);
    text(10,10,"Press 0-9 to change the clipboard format ID",44);
    text(10,20,"Current clipboard format ID:",30);
    char id[]={'0',(char)('0'+fmt_id),0};
    text(200,20,id,2);
    box(10,40,60,15,0xd72189);
    box(80,40,60,15,0xd72189);
    text(12,42,"Copy",4);
    text(82,42,"Paste",5);
    box(10,70,100,18,0xaaaaaa);
    box(11,71,98,16,0xffffff);
    if (cursor<scroll) scroll=cursor;
    if (cursor>scroll+15) scroll=cursor-15;
    if (scroll && n-scroll<15) scroll=n>15?n-15:0;
    text(13,74,(char*)value+scroll,15);
    box(13+6*(cursor-scroll),73,1,11,0);
    text(10,100,message,61);
    present(400,226);
}

static void transfer(int write) {
    ClipBuffer *buf=(ClipBuffer*)storage;
    unsigned size;
    if (!clip_init()) { message="@clip not running"; return; }
    if (write) {
        buf->size=n;
        bytes_copy(buf->data,value,n);
        message=clip_write(fmt_id,buf)?"Copied":"Write failed";
        return;
    }
    buf->size=256;
    int result=clip_read(fmt_id,buf,&size);
    if (result<0) { message="Buffer too small"; return; }
    if (!result) { message="Empty or unavailable"; return; }
    n=0;
    while (n<size && n<255 && buf->data[n]) { value[n]=buf->data[n]; n++; }
    value[n]=0;
    cursor=n;
    message="Pasted";
}

static int key(unsigned k) {
    unsigned ch=k&255,scan=(k>>8)&255;
    if (scan&128) return 1;
    if (scan==1) return 0;
    if (ch>='0' && ch<='9') { fmt_id=ch-'0'; message=""; }
    else if (scan==75 && cursor) cursor--;
    else if (scan==77 && cursor<n) cursor++;
    else if (scan==71) cursor=0;
    else if (scan==79) cursor=n;
    else if ((scan==14 && cursor) || (scan==83 && cursor<n)) {
        if (scan==14) cursor--;
        for (unsigned i=cursor;i<n;i++) value[i]=value[i+1];
        n--;
    } else if (ch>=32 && ch!=127 && n<255) {
        for (unsigned i=n;i>cursor;i--) value[i]=value[i-1];
        value[cursor++]=ch;
        value[++n]=0;
    }
    return 1;
}

int clip_main(void) {
    fmt_id=1;
    message=clip_init()?"@clip ready":"@clip not running";
    for (;;) {
        redraw();
        long events=OS(15,3,-1,0,0);
        if (events<0) break;
        if ((events&1) && !key(key_event())) break;
        if (events&2) {
            unsigned xy=click_event(), x=xy&65535, y=xy>>16;
            if (y>=40 && y<55) {
                if (x>=10 && x<70) transfer(1);
                if (x>=80 && x<140) transfer(0);
            } else if (x>=10 && x<110 && y>=70 && y<88) {
                cursor=scroll+(x-10)/6;
                if (cursor>n) cursor=n;
            }
        }
    }
    return 0;
}
