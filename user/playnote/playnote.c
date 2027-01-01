/* KolibriOS64 support for JohnXenox's PlayNote. The generator includes
 * the adapted upstream main below in this translation unit. */
typedef unsigned char Byte;
typedef unsigned long Size;

extern long native_call(long, long, long, long, long);
extern int decode_kp(Byte *, unsigned, const Byte *, unsigned);
extern unsigned frame[] __attribute__((visibility("hidden")));
extern void draw_text(int, int, unsigned, const char *);
extern void present(int, int);
extern int key_event(void);

#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum {
    SYS_OPEN=4, SYS_READ=5, SYS_CLOSE=6, SYS_STAT=8, SYS_PROCESS=10,
    SYS_SYSTEM=13, SYS_CONSOLE=14, SYS_WAIT=15,
    EXEC_PATH=31, SCREEN_WINDOW=15, WINDOW_PLACE=31, WINDOW_TITLE=35,
    HEAP_RESIZE=57, PCM_WRITE=61, PCM_PENDING=62, CLOSE_EVENTS=72,
    CON_WRITE=1, CON_INFO=2, CON_ATTACHED=1, BUSY=-12,
    EV_KEY=1, EV_CLOSE=16, EV_REDRAW=2048,
    WIDTH=420, MAX_HEIGHT=288, PATH_BYTES=4096, BLOCK=2048,
    PLAY_OK=0, BAD_FILE=2, DEVICE_ERROR=3
};

static Size length(const char *s)
{
    Size n=0;
    while (s[n]) ++n;
    return n;
}

/* The upstream console calls print literals with one compile-time date.
 * Collect them once for both an attached terminal and a desktop launch. */
static char help[1024];
static Size used;
static void con_printf(const char *s)
{
    while (*s && used+1 < sizeof help) help[used++]=*s++;
    help[used]=0;
}

static void report(const char *title, const char *text)
{
    if (OS(SYS_CONSOLE,CON_INFO,0,0,0)==CON_ATTACHED) {
        Size left=length(text);
        while (left) {
            long n=OS(SYS_CONSOLE,CON_WRITE,text,left,0);
            if (n==BUSY) {
                OS(SYS_WAIT,0,1,0,0);
                continue;
            }
            if (n<=0 || (Size)n>left) return;
            text+=n;
            left-=n;
        }
        return;
    }

    int height=text==help ? MAX_HEIGHT : 52;
    OS(SYS_SYSTEM,WINDOW_TITLE,title,length(title),0);
    OS(SYS_SYSTEM,CLOSE_EVENTS,1,0,0);
    if (OS(SYS_SYSTEM,WINDOW_PLACE,WIDTH|(height<<16),195|(210<<16),0)<0) return;
    for (int i=0; i<WIDTH*height; ++i) frame[i]=0xf0f0f0;
    for (int y=12; *text && y+16<=height; y+=16) {
        char line[1+(WIDTH-16)/8];
        Size n=0;
        while (*text && *text!='\n' && n+1<sizeof line) line[n++]=*text++;
        if (*text=='\n') ++text;
        line[n]=0;
        draw_text(8,y,0x202020,line);
    }
    OS(SYS_SYSTEM,SCREEN_WINDOW,0,0,0);
    present(WIDTH,height);
    for (;;) {
        long ev=OS(SYS_WAIT,EV_CLOSE|EV_KEY|EV_REDRAW,-1,0,0);
        if (ev<0 || (ev&EV_CLOSE)) return;
        if (ev&EV_REDRAW) present(WIDTH,height);
        if ((ev&EV_KEY) && ((key_event()>>8)&255)==1) return;
    }
}

static void report_error(int result)
{
    report("PlayNote", result==BAD_FILE ? "Could not read this PCM file.\n"
                                        : "Could not play the sample on the audio device.\n");
}

/* argv[1] is bounded at entry. For a relative path, use the executable's
 * directory as PlayNote_lib1.h does, then allow the inherited working
 * directory when the file was not installed alongside PlayNote. */
static void copy_name(char *dst, const char *src)
{
    do { *dst++=*src; } while (*src++);
}

static void setCurrentPathToARawFile(char *dst, const char *exe, const char *name)
{
    Size n=length(exe);
    while (n && exe[n-1]!='/') --n;
    if (!n || n+length(name)>=PATH_BYTES) return;
    for (Size i=0; i<n; ++i) dst[i]=exe[i];
    copy_name(dst+n,name);
    Size stat[8];
    if (OS(SYS_STAT,dst,stat,0,0)<0) copy_name(dst,name);
}

/* PCM is signed 48 kHz little-endian 16-bit mono. The kernel copies
 * accepted bytes into the device queue before PCM_WRITE returns. */
static int submit_pcm(const Byte *data, Size size)
{
    while (size) {
        Size count=size<BLOCK ? size : BLOCK;
        long n=OS(SYS_SYSTEM,PCM_WRITE,data,count,1);
        if (n==BUSY) {
            OS(SYS_WAIT,0,1,0,0);
            continue;
        }
        if (n<=0 || (n&1) || (Size)n>count) return DEVICE_ERROR;
        data+=n;
        size-=n;
    }
    return PLAY_OK;
}

static int wait_for_pcm(void)
{
    for (;;) {
        long pending=OS(SYS_SYSTEM,PCM_PENDING,0,0,0);
        /* BUSY here means another process already owns the queue. */
        if (!pending || pending==BUSY) return PLAY_OK;
        if (pending<0) return DEVICE_ERROR;
        OS(SYS_WAIT,0,1,0,0);
    }
}

static int read_all(long fd, Byte *p, Size size)
{
    while (size) {
        long n=OS(SYS_READ,fd,p,size,0);
        if (n<=0 || (Size)n>size) return 0;
        p+=n;
        size-=n;
    }
    return 1;
}

static unsigned u32(const Byte *p)
{
    return p[0]|(p[1]<<8)|(p[2]<<16)|((unsigned)p[3]<<24);
}

static int play_packed(long fd, const Byte *first, Size count, Size size)
{
    const Size limit=64UL*1024*1024;
    if (count<16 || u32(first+8)!=1) return BAD_FILE;
    unsigned out=u32(first+4);
    if (!out || (out&1) || out>limit || size>limit-out) return BAD_FILE;
    long addr=OS(SYS_SYSTEM,HEAP_RESIZE,size+out,0,0);
    if (addr<0) return BAD_FILE;
    Byte *p=(Byte *)addr;
    int result=BAD_FILE;
    for (Size i=0; i<count; ++i) p[i]=first[i];
    if (read_all(fd,p+count,size-count)) {
        /* KPCK stores the range coder's initial word in reverse byte order. */
        Byte t=p[12]; p[12]=p[15]; p[15]=t;
        t=p[13]; p[13]=p[14]; p[14]=t;
        if (decode_kp(p+size,out,p+11,(unsigned)size-11))
            result=submit_pcm(p+size,out);
    }
    OS(SYS_SYSTEM,HEAP_RESIZE,0,0,0);
    return result;
}

int play_sample(const char *path)
{
    Size stat[8];
    if (OS(SYS_STAT,path,stat,0,0)<0 || (stat[1]&16) || !stat[0]) return BAD_FILE;
    long fd=OS(SYS_OPEN,path,0,0,0);
    if (fd<0) return BAD_FILE;
    Size size=stat[0], left=size;
    Byte buf[BLOCK];
    int result=BAD_FILE;
    while (left) {
        Size count=left<sizeof buf ? left : sizeof buf;
        if (!read_all(fd,buf,count)) {
            result=BAD_FILE;
            break;
        }
        if (left==size && count>=4 && u32(buf)==0x4b43504b) {
            result=play_packed(fd,buf,count,size);
            break;
        }
        if (size&1) break;
        result=submit_pcm(buf,count);
        if (result!=PLAY_OK) break;
        left-=count;
    }
    OS(SYS_CLOSE,fd,0,0,0);
    return result;
}

/* The patched copy retains the upstream argc/argv branch, usage text and
 * main entry. Its i386 driver calls are replaced by the streaming path. */
__attribute__((noinline)) int main(int, char **);
#include "main.inc"

int playnote_entry(const char *args)
{
    static char exe[PATH_BYTES], name[PATH_BYTES];
    char *argv[]={exe,name,0};
    if (OS(SYS_PROCESS,EXEC_PATH,exe,sizeof exe,0)<0) exe[0]=0;
    if (!args) args="";
    while (*args==' ' || *args=='\t') ++args;
    Size n=length(args);
    /* A bare path can contain spaces. Accept quotes from shell launchers too. */
    if (n>=2 && args[0]=='"' && args[n-1]=='"') {
        ++args;
        n-=2;
    }
    if (n>=sizeof name) {
        report_error(BAD_FILE);
        return BAD_FILE;
    }
    for (Size i=0; i<n; ++i) name[i]=args[i];
    name[n]=0;
    if (!n) argv[1]=0;
    return main(n ? 2 : 1,argv);
}
