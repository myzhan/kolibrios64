/* Native Life 18.11.20. The heap base remains stable on resize. */
extern long native_call(long,long,long,long,long);
extern unsigned long clock_ticks(void);
extern int key_event(void),click_event(void),wheel(void);
extern long pick_pending(void),open_file_dialog(void);
extern const char *pick_result(void);
extern const unsigned char *glyphs(void);
extern const unsigned *toolbar_icons(void);
extern void present(int,int);
extern void *memset(void *,int,unsigned long);
extern void *memcpy(void *,const void *,unsigned long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { FIELD_BYTES=8*1024*1024, FILE_LIMIT=16*1024*1024,
       KEY=1, POINTER=2, SCROLL=8, RESIZE=4096, REDRAW=2048 };
unsigned *pixels;
static unsigned colors[10];
static int W,H,running;
static const char *message;

static void rect(int x,int y,int w,int h,unsigned color) {
    for(int j=0;j<h;++j) {
        if((unsigned)(y+j)>=(unsigned)H) continue;
        for(int i=0;i<w;++i)
            if((unsigned)(x+i)<(unsigned)W) pixels[(y+j)*W+x+i]=color;
    }
}
static void text(int x,int y,const char *s,unsigned color) {
    const unsigned char *font=glyphs();
    for(;*s && x<W;++s,x+=6) {
        const unsigned char *glyph=font+9*(unsigned char)*s;
        for(int j=0;j<9;++j)
            for(int i=0;i<6;++i)
                if(glyph[j]&(1<<i)) rect(x+i,y+j,1,1,color);
    }
}
#include "field.h"
#include "draw.h"
#include "rle.h"

static void repaint(void) {
    OS(13,120,colors,sizeof colors,0);
    paint();
    if(message) text(5,40,message,0x990000);
    present(W,H);
}
static long reserve(long bytes) {
    return OS(13,57,FIELD_BYTES+bytes,0,0);
}
static void resize(void) {
    long size=OS(13,99,8,0,0);
    if(size<=0) return;
    int w=size&65535,h=size>>16;
    long bytes=4L*w*h,old_bytes=4L*W*H;
    /* A changed resize request can fail at commit. Keep the old backing
       valid for repaint until the compositor accepts a smaller size. */
    if((bytes>old_bytes && reserve(bytes)<0) || OS(13,99,8,0,size)<0) {
        message="Cannot resize canvas";
        return;
    }
    if(bytes<old_bytes) reserve(bytes);
    int old_w=W,old_h=H;
    W=w; H=h;
    resize_view(old_w,old_h);
}
static void load_pattern(const char *path) {
    running=0;
    message="Cannot read pattern";
    unsigned long info[8];
    if(OS(8,path,info,0,0)<0 || !info[0] || info[0]>FILE_LIMIT) return;
    unsigned size=info[0],pos=0;
    long fd=OS(4,path,0,0,0);
    if(fd<0) return;
    /* Reuse the canvas while loading. The next paint regenerates it. */
    char *buf=(char *)pixels;
    long canvas=4L*W*H;
    if(size+1<=canvas || reserve(size+1)>=0) {
        while(pos<size) {
            unsigned chunk=size-pos;
            long got=OS(5,fd,buf+pos,chunk>32768?32768:chunk,0);
            if(got<=0) break;
            pos+=got;
        }
    }
    OS(6,fd,0,0,0);
    if(pos==size) {
        buf[size]=0;
        message="Invalid or oversized pattern";
        int ok=is_rle(buf,size)?load_rle(buf,size):load_lif(buf,size);
        if(ok) {
            reset_view();
            message=0;
            unsigned n=0;
            while(path[n]) ++n;
            if(n>63) path+=n-63;
            OS(13,35,path,n>63?63:n,0);
        }
    }
    if(size+1>canvas) reserve(canvas);
}
static void advance(void) {
    if(!next_gen()) {
        message="Cell limit reached";
        running=0;
    }
}
static void button(int pos) {
    if(pos<0 || (unsigned)((pos>>16)-5)>=21) return;
    for(int i=0;i<10;++i) {
        if((unsigned)((pos&65535)-icon_x[i])>=21) continue;
        message=0;
        if(i==0) {
            if(open_file_dialog()<0) message="Cannot open file picker";
        } else if(i==1) advance();
        else if(i==2) running=1;
        else if(i==3) running=0;
        else view_action(5+i);
        return;
    }
}
void life3_main(const char *path) {
    W=476; H=387;
    long base=reserve(4L*W*H);
    if(base<0) return;
    pixels=(unsigned *)(base+FIELD_BYTES);
    field_init((void *)base);
    reset_view();
    OS(13,99,7,0,261|(92<<16));
    if(*path) load_pattern(path);
    repaint();
    unsigned long deadline=clock_ticks()+10;
    int mask=KEY|POINTER|SCROLL|RESIZE|REDRAW;
    for(;;) {
        unsigned long now=clock_ticks();
        long pending=pick_pending();
        long timeout=pending?2:!running?-1:deadline>now?(long)(deadline-now):0;
        long ev=OS(15,mask,timeout,0,0);
        if(ev<0) return;
        int changed=ev&(RESIZE|REDRAW);
        if(ev&RESIZE) resize();
        if((ev&KEY) && key_event()>>8==1) return;
        if(pending) {
            const char *picked=pick_result();
            if(picked) { load_pattern(picked); changed=1; }
        } else {
            if(ev&POINTER) {
                int was_running=running;
                button(click_event());
                if(!was_running && running) deadline=clock_ticks()+10;
                changed=1;
            }
            if(ev&SCROLL) {
                int delta=wheel();
                if(delta) { view_action(delta>0?9:10); changed=1; }
            }
        }
        now=clock_ticks();
        if(running && !pending && now>=deadline) {
            advance();
            changed=1;
            deadline=now+10;
        }
        if(changed) repaint();
    }
}
