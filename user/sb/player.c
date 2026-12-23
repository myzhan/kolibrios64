/* WAVE PLAYER, native port of programs/other/outdated/sb/sb.asm.
 * The chunk walker and PCM queue follow user/ac97snd/ac97snd.c. */
typedef unsigned char byte;
typedef unsigned long u64;
extern long native_call(long,long,long,long,long);
extern long key_event(void), click_event(void), clock_ticks(void);
extern long open_file_dialog(void);
extern const char *picked_file(void);
extern const byte *glyphs(void);
extern void present(int,int);
extern long serial_port_open(unsigned,const void *,unsigned *);
extern long serial_port_read(unsigned,byte *,unsigned *);
extern long serial_port_write(unsigned,const void *,unsigned *);
extern long serial_port_close(unsigned);
extern const byte ir_config[];
extern u64 dialog_pid __attribute__((visibility("hidden")));
extern unsigned frame[] __attribute__((visibility("hidden")));
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { WIDTH=320, HEIGHT=116, TARGET=48000, BLOCK=1024, CAP=4096,
       BORDER=0x5577aa, WAVE=0x2255aa, INK=0xffffff };
enum { KEY=1, CLICK=2, SCROLL=8, VOLUME=32, CHILD=256, SERIAL=0x40000 };

static long fd;
static unsigned channels, bits, rate, stride;
static u64 data_start, frames, position; /* position in 1/TARGET source frames */
static byte cache[16384];
static u64 first, cached;
static short pcm[BLOCK*2];
static char path[CAP], edit[CAP], previous[CAP];
static int playing, repeat_one, editing, dirty, nedit;
static const char *status;
static unsigned ir, ir_left, handshake;
static long due;

static unsigned le16(const byte *p) { return p[0] | (unsigned)p[1]<<8; }
static unsigned le32(const byte *p) { return le16(p) | le16(p+2)<<16; }

static int read_at(u64 pos, void *dst, unsigned n) {
    return OS(7,fd,pos,0,0)==(long)pos && OS(5,fd,dst,n,0)==n;
}

static int header(long size) {
    byte head[16];
    if (size<12 || !read_at(0,head,12) || le32(head)!=0x46464952 ||
        le32(head+8)!=0x45564157) return 0;
    u64 end=8UL+le32(head+4);
    if (end>(u64)size) return 0;
    int fmt=0;
    for (u64 off=12; off+8<=end;) {
        if (!read_at(off,head,8)) return 0;
        unsigned id=le32(head);
        u64 size=le32(head+4);
        off+=8;
        if (size>end-off) return 0;
        if (id==0x20746d66) {
            if (size<16 || !read_at(off,head,16) || le16(head)!=1) return 0;
            channels=le16(head+2);
            rate=le32(head+4);
            stride=le16(head+12);
            bits=le16(head+14);
            if ((channels!=1 && channels!=2) || (bits!=8 && bits!=16) ||
                stride!=channels*bits/8 || rate<8000 || rate>96000 ||
                le32(head+8)!=rate*stride) return 0;
            fmt=1;
        } else if (id==0x61746164 && fmt) {
            if (!size || size%stride) return 0;
            data_start=off;
            frames=size/stride;
            return 1;
        }
        off+=size+(size&1); /* skip metadata and RIFF word padding */
    }
    return 0;
}

static void stop(const char *message) {
    if (playing) OS(13,81,0,0,0);
    if (fd>=0) OS(6,fd,0,0,0);
    fd=-1;
    playing=0;
    dirty=1;
    status=message;
}

static void start(void) {
    stop("Stopped");
    position=cached=frames=0;
    if (!*path) { status="F3 opens a WAVE file"; return; }
    fd=OS(4,path,0,0,0);
    if (fd<0) { status="File not found"; return; }
    if (!header(OS(7,fd,0,2,0))) { stop("Invalid PCM WAVE"); return; }
    playing=1;
    status="Playing";
}

static void jump(u64 pos) {
    if (!playing) return;
    OS(13,81,0,0,0);
    position=pos>frames*TARGET ? frames*TARGET : pos;
    dirty=1;
}

static void skip(int forward, unsigned sectors) {
    if (!playing) return;
    u64 delta=(u64)sectors*512/stride*TARGET;
    jump(forward ? position+delta : position<delta ? 0 : position-delta);
}

static int sample(const byte *p) {
    return bits==16 ? (short)le16(p) : (*p-128)*256;
}

/* Interpolate between adjacent samples, keeping the fractional source
 * position across both file reads and PCM writes. No whole-file allocation. */
static void pump(void) {
    long queued=OS(13,62,0,0,0);
    if (queued<0) { stop(queued==-12 ? "PCM busy" : "No PCM device"); return; }
    if (queued>=2) return;
    if (position>=frames*TARGET) {
        if (repeat_one) position=0;
        else { if (!queued) stop("Finished"); return; }
    }
    u64 pos=position;
    unsigned n=0;
    while (n<BLOCK && pos<frames*TARGET) {
        u64 index=pos/TARGET, next=index+1<frames ? index+1 : index;
        if (index<first || next>=first+cached) {
            first=index;
            cached=frames-index;
            if (cached>sizeof(cache)/stride) cached=sizeof(cache)/stride;
            if (!read_at(data_start+index*stride,cache,cached*stride)) {
                stop("Read error");
                return;
            }
        }
        for (unsigned c=0; c<channels; c++) {
            unsigned off=c*(bits/8);
            int a=sample(cache+(index-first)*stride+off);
            int b=sample(cache+(next-first)*stride+off);
            pcm[n*channels+c]=a+(long)(b-a)*(long)(pos%TARGET)/TARGET;
        }
        n++;
        pos+=rate;
    }
    long bytes=n*channels*2;
    long sent=OS(13,61,pcm,bytes,channels);
    if (sent<0 || sent!=bytes) { stop(sent==-12 ? "PCM busy" : "PCM write error"); return; }
    position=pos;
    dirty=1;
}

static void copy(char *dst, const char *src) {
    int i=0;
    while (*src && i<CAP-1) dst[i++]=*src++;
    dst[i]=0;
}

static void select_file(const char *s) {
    if (*path) copy(previous,path);
    copy(path,s);
    editing=0;
    start();
}

static void browse(void);

static void toggle(void) {
    if (playing) { stop("Stopped"); position=0; }
    else if (*path) start();
    else browse();
}

static void remote(void) {
    if (ir) {
        serial_port_close(ir);
        ir=handshake=ir_left=0;
    } else if (serial_port_open(2,ir_config,&ir)<0) {
        ir=0;
        status="COM2 unavailable";
    } else {
        /* Same 9600 8N1 handshake as user/ir, without blocking playback. */
        handshake=1;
        due=clock_ticks()+100;
    }
    dirty=1;
}

static void receive(void) {
    byte packet[256];
    unsigned n=sizeof(packet);
    if (serial_port_read(ir,packet,&n)<0) return;
    for (unsigned i=0; i<n; i++) {
        if (packet[i]==140) ir_left=3;
        else if (ir_left && !--ir_left && !editing && !dialog_pid) {
            if (packet[i]==215) toggle();
            if (packet[i]==127) skip(1,1280);
            if (packet[i]==191) skip(0,1280);
        }
    }
}

static void box(unsigned x,unsigned y,unsigned w,unsigned h,unsigned color) {
    for (unsigned j=y; j<y+h; j++)
        for (unsigned i=x; i<x+w; i++) frame[j*WIDTH+i]=color;
}

static void text(int x,int y,const char *s,int cells) {
    const byte *font=glyphs();
    while (*s && cells--) {
        const byte *glyph=font+(byte)*s++*9;
        for (int j=0;j<9;j++)
            for (int i=0;i<6;i++)
                if (glyph[j]&(1<<i)) frame[(y+j)*WIDTH+x+i]=INK;
        x+=6;
    }
}

static void number(int x,int y,unsigned n) {
    char buf[12];
    int i=11;
    buf[i]=0;
    do { buf[--i]='0'+n%10; n/=10; } while (n);
    text(x,y,buf+i,11);
}

static void draw(void) {
    box(0,0,WIDTH,HEIGHT,0);
    text(25,11,status,37);
    if (frames) {
        number(25,21,rate);
        text(61,21,"Hz",2);
        text(83,21,bits==8?"8-bit":"16-bit",6);
        text(128,21,channels==1?"Mono":"Stereo",6);
        number(177,21,position/TARGET/rate);
        text(220,21,"sec",3);
    } else text(25,21,"F3 Browse   Enter Edit   Space Play",36);
    box(25,37,215,8,BORDER);
    if (frames) {
        unsigned width=position*215/(frames*TARGET);
        if (width>215) width=215;
        for (unsigned y=0;y<8;y++)
            box(25,37+y,width,1,0x8011aa+(y<=4?y:8-y)*0x101010);
    }
    box(260,18,43,32,BORDER);
    if (playing) {
        for (int i=0;i<41;i++) {
            int v=pcm[i*channels];
            if (channels==2) v=(v+pcm[i*2+1])/2;
            frame[(18+((v+32768)>>11))*WIDTH+261+i]=WAVE;
        }
    }
    long gain=OS(13,80,0,0,0);
    unsigned level=(gain>>32)?0:(unsigned)gain;
    for (unsigned i=0;i<10;i++) box(261+i*4,54,3,5,i<level?0x96df9a:BORDER);
    box(24,56,77,16,BORDER);
    box(110,56,20,16,BORDER);
    box(134,56,20,16,BORDER);
    box(163,56,74,16,BORDER);
    text(31,61,"START/STOP",10);
    text(115,61,"<<",2);
    text(139,61,">>",2);
    text(169,61,repeat_one?"REPEAT:ON":"REPEAT:OFF",10);
    box(261,66,41,26,ir?0x328653:BORDER);
    text(264,70,"IRMAN",5);
    text(264,81,"INFRAR",6);
    box(25,91,9,9,BORDER);
    text(27,91,"+",1);
    const char *name=editing?edit:path;
    if (!*name && !editing) name="Open WAVE file...";
    int n=0;
    while (name[n]) n++;
    int cells=editing?39:40;
    if (n>cells) name+=n-cells;
    text(42,93,name,cells);
    if (editing) text(42+6*(n>cells?cells:n),93,"_",1);
    present(WIDTH,HEIGHT);
    dirty=0;
}

static void edit_name(void) {
    stop("Enter path or Esc to cancel");
    nedit=0;
    edit[0]=0;
    editing=1;
}

static void browse(void) {
    if (dialog_pid) return;
    editing=0;
    if (open_file_dialog()<0) status="Cannot open Files";
}

static void volume(int up) {
    OS(13,80,up?2:3,0,0);
}

static void click(unsigned x,unsigned y) {
    if (y>=91 && y<104) {
        if (x>=25 && x<35) browse();
        else if (x>=42 && x<288) edit_name();
    } else if (!editing) {
        if (x>=261 && x<302 && y>=66 && y<92) remote();
        if (x>=25 && x<240 && y>=37 && y<45)
            jump(frames*(x-25)/215*TARGET);
        if (x>=261 && x<301 && y>=52 && y<62) OS(13,80,1,(x-261)/4+1,0);
        if (y>=56 && y<72) {
            if (x>=24 && x<101) toggle();
            if (x>=110 && x<130) skip(0,2000);
            if (x>=134 && x<154) skip(1,2000);
            if (x>=163 && x<237) repeat_one=!repeat_one;
        }
    }
}

static int keyboard(unsigned key) {
    unsigned ch=key&255, scan=(key>>8)&255;
    if (scan&128) return 1;
    if (editing) {
        if (scan==1) { editing=0; status="Stopped"; }
        else if (scan==28 && nedit) select_file(edit);
        else if (scan==14 && nedit) edit[--nedit]=0;
        else if (ch>=32 && ch<=126 && nedit<CAP-1) {
            edit[nedit++]=ch;
            edit[nedit]=0;
        }
        return 1;
    }
    switch (scan) {
        case 1: return 0;
        case 28: edit_name(); break;
        case 57: toggle(); break;
        case 61: browse(); break;
        case 19: repeat_one=!repeat_one; break;
        case 23: remote(); break;
        case 75: skip(0,2000); break;
        case 77: skip(1,2000); break;
        case 72: volume(1); break;
        case 80: volume(0); break;
        case 73: case 81: /* switch between the last two files */
            if (*previous) { copy(edit,previous); select_file(edit); }
            break;
    }
    return 1;
}

void sb_main(const char *arg) {
    fd=-1;
    status="WAVE PLAYER";
    dirty=1;
    if (arg && *arg) {
        int quoted=*arg=='"';
        if (quoted) arg++;
        int n=0;
        while (*arg && (!quoted || *arg!='"') && n<CAP-1) edit[n++]=*arg++;
        edit[n]=0;
        select_file(edit);
    }
    for (;;) {
        if (dialog_pid) {
            const char *s=picked_file();
            if (s) select_file(s);
        }
        if (handshake && clock_ticks()>=due) {
            unsigned n=1;
            if (serial_port_write(ir,handshake==1?"I":"R",&n)<0) remote();
            else if (++handshake>2) handshake=0;
            due=clock_ticks()+10;
        }
        if (playing) pump();
        if (dirty) draw();
        unsigned mask=KEY|CLICK|SCROLL|VOLUME|(dialog_pid?CHILD:0)|(ir?SERIAL:0);
        long event=OS(15,mask,playing||handshake?1:-1,0,dialog_pid);
        if (event<0) break;
        if (!event) continue;
        dirty=1;
        if ((event&KEY) && !keyboard(key_event())) break;
        if (event&CLICK) {
            unsigned xy=click_event();
            click(xy&65535,xy>>16);
        }
        if (event&SCROLL) volume(OS(13,50,0,0,0)<0);
        if (event&SERIAL) receive();
    }
    stop("Stopped");
    if (ir) serial_port_close(ir);
}
