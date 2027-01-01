/* KolibriOS64 support for JohnXenox's PlayNote. The generator includes
 * the adapted upstream main below in this translation unit. */
#include "sample.c"

extern unsigned frame[] __attribute__((visibility("hidden")));
extern void draw_text(int, int, unsigned, const char *);
extern void present(int, int);
extern int key_event(void);

enum {
    SYS_PROCESS=10, SYS_CONSOLE=14, EXEC_PATH=31, SCREEN_WINDOW=15,
    WINDOW_PLACE=31, WINDOW_TITLE=35, PCM_PENDING=62, CLOSE_EVENTS=72,
    CON_WRITE=1, CON_INFO=2, CON_ATTACHED=1,
    EV_KEY=1, EV_CLOSE=16, EV_REDRAW=2048,
    WIDTH=420, MAX_HEIGHT=288, PATH_BYTES=4096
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
