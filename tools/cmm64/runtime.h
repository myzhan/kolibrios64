// Native x86-64 bindings for the C-- window and timer interfaces.
typedef unsigned char byte;
typedef unsigned short word;
typedef unsigned int dword;
typedef unsigned long qword, addr;
#ifndef __cplusplus
typedef struct { int left,top,width,height; dword background; const char *caption; void (*ondraw)(void); } window;
#endif
_Static_assert(sizeof(addr)==sizeof(void*) && sizeof(dword)==4,"K64 data model");
extern long cmm_call(long,long,long,long,long);
extern unsigned long cmm_ticks(void);
extern void cmm_text(int,int,dword,const char *);
extern void cmm_present(void);
extern __attribute__((visibility("hidden"))) dword frame[],frame_w;
extern __attribute__((visibility("hidden"))) int frame_h;
static int cmm_dirty,cmm_left,cmm_top;
enum { evReDraw=1, evKey=2, evButton=3, WINDOW_NORMAL=0x34, SCAN_CODE_ESC=1 };
static _Noreturn void ExitProcess(void) {
    cmm_call(0,0,0,0,0);
    __builtin_unreachable();
}
static void DrawBar(int x,int y,int w,int h,dword color) {
    if (w<=0 || h<=0) return;
    long right=(long)x+w, bottom=(long)y+h;
    if (x<0) x=0;
    if (y<0) y=0;
    for (int j=y;j<bottom && j<frame_h;j++)
        for (int i=x;i<right && i<(int)frame_w;i++) frame[j*frame_w+i]=color;
    cmm_dirty=1;
}
static void DefineAndDrawWindow(int x,int y,int w,int h,int style,dword bg,
                                const char *title,int flags) {
    if (w<1 || h<1 || w>65535 || h>65535 || (long)w*h>480000) ExitProcess();
    if (frame_w!=(unsigned)w || frame_h!=h || cmm_left!=x || cmm_top!=y) {
        if (cmm_call(13,31,w|((long)h<<16),(word)x|((long)(word)y<<16),0)<0) ExitProcess();
        cmm_left=x; cmm_top=y;
        frame_w=w;
        frame_h=h;
    }
    int n=0;
    while (title[n]) ++n;
    cmm_call(13,35,(addr)title,n,0);
    DrawBar(0,0,w,h,bg);
}
static void WriteText(int x,int y,int style,dword ink,const char *text) {
    if (x<0 || x>=(int)frame_w || y<0 || y>frame_h-16) return;
    cmm_text(x,y,ink,text);
    cmm_dirty=1;
}
static const char *itoa(int value) {
    static char buf[12];
    char *p=buf+11;
    unsigned n=value<0 ? 0u-(unsigned)value : (unsigned)value;
    do { *--p='0'+n%10; n/=10; } while (n);
    if (value<0) *--p='-';
    return p;
}
enum { EVM_REDRAW=1, EVM_KEY=2, EVM_BUTTON=4, EVM_MOUSE=32, evMouse=6, SelfInfo=-1 };
static dword cmm_mask=EVM_REDRAW|EVM_KEY|EVM_BUTTON;
static dword SetEventMask(dword mask) {
    dword old=cmm_mask;
    cmm_mask=mask;
    return old;
}
static struct {
    dword frame,grab,work_dark,work_light,grab_text,work,work_button,work_button_text,work_text,work_graph;
} sc;
static void cmm_sc_get(void) { cmm_call(13,120,(addr)&sc,sizeof sc,0); }
typedef struct { dword pid; int left,top,width,height; } proc_info;
static int GetProcessInfo(addr out,int slot) {
    if (slot!=SelfInfo) return -1;
    proc_info *p=(proc_info *)out;
    p->pid=(dword)cmm_call(10,1,0,0,0);
    p->left=cmm_left;
    p->top=cmm_top;
    p->width=(int)frame_w;
    p->height=frame_h;
    return 0;
}
extern qword cmm_read_input(dword syscall_id);
static struct { int x,y; dword buttons; } mouse;
static void cmm_mouse_get(void) {
    qword event=cmm_read_input(3);
    mouse.x=(short)event;
    mouse.y=(short)(event>>16);
    mouse.buttons=(dword)(event>>32);
}
static byte AL,key_scancode;
static int GetKeyScancode(void) {
    AL=key_scancode=(byte)(cmm_read_input(2)>>32);
    return AL;
}
static int WaitEventTimeout(long timeout) {
    static int started;
    if (!started) {
        started=1;
        cmm_call(13,72,1,0,0);
        return evReDraw;
    }
    if (cmm_dirty) {
        cmm_present();
        cmm_dirty=0;
    }
    int mask=16;
    if (cmm_mask&EVM_KEY) mask|=1;
    if (cmm_mask&EVM_MOUSE) mask|=2;
    if (cmm_mask&EVM_REDRAW) mask|=2048;
    long events=cmm_call(15,mask,timeout,0,0);
    if (events<0) ExitProcess();
    if (events&16) return evButton;
    if (events&2048) return evReDraw;
    if (events&2) return evMouse;
    return events&1 ? evKey : 0;
}
static int WaitEvent(void) { return WaitEventTimeout(-1); }
static int GetButtonID(void) { return 1; } // only close is registered
static int GetKeys(void) { return GetKeyScancode(); }

// Timer IDs stay 32 bit. Never put a callback address in a dword.
typedef void (*Callback)(void);
typedef struct { Callback fn; qword due; dword period; } CmmTimer;
static CmmTimer cmm_timers[1000];
static dword cmm_set(Callback fn,dword ticks,int repeat) {
    for (unsigned i=0;i<1000;i++) if (!cmm_timers[i].fn) {
        if (!ticks) ticks=1;
        cmm_timers[i]=(CmmTimer){fn,cmm_ticks()+ticks,repeat ? ticks : 0};
        return i+1;
    }
    return 0;
}
static dword setInterval(addr fn,dword ticks) { return cmm_set((Callback)fn,ticks,1); }
static dword setTimeout(addr fn,dword ticks) { return cmm_set((Callback)fn,ticks,0); }
static dword clearInterval(dword id) {
    if (!id || id>1000 || !cmm_timers[id-1].fn) return 0;
    cmm_timers[id-1].fn=0;
    return id;
}
#define clearTimeout clearInterval
static void cmm_revise(void) {
    qword now=cmm_ticks();
    for (unsigned i=0;i<1000;i++) {
        CmmTimer *timer=&cmm_timers[i];
        if (!timer->fn || timer->due>now) continue;
        Callback fn=timer->fn;
        if (timer->period) timer->due=now+timer->period;
        else timer->fn=0;
        fn();
    }
}
