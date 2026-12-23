// Native x86-64 bindings for the C-- window and timer interfaces.
#ifndef NULL
#define NULL 0
#endif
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
static dword GetStartTime(void) { return (dword)cmm_ticks(); }
// The original interface returns the last valid coordinate.
static int GetScreenWidth(void) { return (word)cmm_call(13,9,0,0,0)-1; }
static int GetScreenHeight(void) { return (word)(cmm_call(13,9,0,0,0)>>16)-1; }
// Use byte copies for odd addresses. Taking both addresses before either
// write preserves post-increment semantics even for an aliased operand.
#define CMM_EXCHANGE(a,b) do { \
    void *cmm_lhs=&(a), *cmm_rhs=&(b); \
    _Static_assert(sizeof(a)==sizeof(b) && sizeof(a)<=8,"exchange width mismatch"); \
    byte cmm_save[sizeof(a)]; \
    __builtin_memcpy(cmm_save,cmm_lhs,sizeof(a)); \
    __builtin_memmove(cmm_lhs,cmm_rhs,sizeof(a)); \
    __builtin_memcpy(cmm_rhs,cmm_save,sizeof(a)); \
} while (0)
extern __attribute__((visibility("hidden"))) const byte cmm_font6[],cmm_font8[];
extern addr cmm_checkbox_image(void);
#ifdef CMM_RESIZE
extern __attribute__((visibility("hidden"))) dword *frame;
extern void cmm_present_buffer(dword *);
#define cmm_present() cmm_present_buffer(frame)
#else
extern void cmm_present(void);
extern __attribute__((visibility("hidden"))) dword frame[];
#endif
extern __attribute__((visibility("hidden"))) dword frame_w;
extern __attribute__((visibility("hidden"))) int frame_h;
#if __STDC_HOSTED__
#define cmm_frame_pixels 480000u
#else
extern __attribute__((visibility("hidden"))) const dword cmm_frame_pixels;
#endif
static int cmm_dirty,cmm_left,cmm_top;
enum { evReDraw=1, evKey=2, evButton=3, WINDOW_NORMAL=0x34 };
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
typedef struct { int x,y,w,h; dword id; } CmmButton;
static CmmButton cmm_buttons[512];
static unsigned cmm_count,cmm_last;
#ifdef CMM_RESIZE
extern qword cmm_workarea(void);
enum { CMM_RESIZE_EVENT=4096 };
static dword cmm_min_size;
static qword cmm_retry_at;

// Call before the first DefineAndDrawWindow. Placement is initial only:
// subsequent redraws must not undo a drag or reset the normal size.
static void EnableWindowResize(unsigned w,unsigned h) {
    if (w>=128 && w<=65535 && h>=10 && h<=65535 && !frame_w)
        cmm_min_size=w|(h<<16);
}
static int cmm_reserve_canvas(long pixels) {
    long block=cmm_call(10,50,(long)frame,pixels*4,0);
    if (block<=0) return 0;
    frame=(dword *)block;
    return 1;
}
static int cmm_resize_canvas(void) {
    long size=cmm_call(13,99,8,0,0);
    cmm_retry_at=0;
    if (size<=0) return 0;
    unsigned w=(word)size,h=(word)(size>>16);
    long before=(long)frame_w*frame_h,after=(long)w*h;
    // Grow first and shrink last. If the target changed while allocating,
    // the old geometry and its contents must still be usable.
    if (after>before && !cmm_reserve_canvas(after)) {
        cmm_retry_at=cmm_ticks()+25;
        return 0;
    }
    if (cmm_call(13,99,8,0,size)!=size) {
        if (after>before) cmm_reserve_canvas(before);
        cmm_retry_at=cmm_ticks()+5;
        return 0;
    }
    frame_w=w;
    frame_h=h;
    if (after<before) cmm_reserve_canvas(after);
    cmm_count=0;
    return 1;
}
static void cmm_draw_grip(void) {
    for (int y=0;y<3;y++) for (int x=0;x<3-y;x++) {
        unsigned i=(frame_h-3-y*3)*frame_w+frame_w-3-x*3;
        frame[i]=0x788690;
        frame[i-1]=0xc0c8cf;
    }
}
#endif
enum { ZPOS_DESKTOP=-2, ZPOS_ALWAYS_BACK=-1, ZPOS_NORMAL=0, ZPOS_ALWAYS_TOP=1 };
static int cmm_layer;
static int SetWindowLayerBehaviour(int pid,int layer) {
    if (layer<ZPOS_DESKTOP || layer>ZPOS_ALWAYS_TOP || pid<-1) return 0;
    int self=pid==-1 || !pid;
    if ((!self || frame_w) && cmm_call(13,99,1,self ? 0 : pid,layer)) return 0;
    if (self) cmm_layer=layer;
    return 1;
}
static void DefineAndDrawWindow(int x,int y,int w,int h,int style,dword bg,
                                const char *title,int flags) {
#ifdef CMM_RESIZE
    if (frame_w) {
        w=(int)frame_w;
        h=frame_h;
    } else {
        if (!cmm_min_size || w<(word)cmm_min_size || h<(int)(cmm_min_size>>16) ||
            w>65535 || h>65535 || !cmm_reserve_canvas((long)w*h)) ExitProcess();
        if (cmm_call(13,31,w|((long)h<<16),(word)x|((long)(word)y<<16),cmm_layer)<0 ||
            cmm_call(13,99,7,0,cmm_min_size)<0) ExitProcess();
        cmm_left=x; cmm_top=y;
        frame_w=w; frame_h=h;
    }
#else
    if (w<1 || h<1 || w>65535 || h>65535 || (long)w*h>480000 || (long)w*h>cmm_frame_pixels) ExitProcess();
    if (frame_w!=(unsigned)w || frame_h!=h || cmm_left!=x || cmm_top!=y) {
        if (cmm_call(13,31,w|((long)h<<16),(word)x|((long)(word)y<<16),cmm_layer)<0) ExitProcess();
        cmm_left=x; cmm_top=y;
        frame_w=w;
        frame_h=h;
    }
#endif
    int n=0;
    while (title[n]) ++n;
    cmm_call(13,35,(addr)title,n,0);
    cmm_count=0;
    DrawBar(0,0,w,h,bg);
}
// gui/font.inc draws triangles along diagonal strokes at integer zoom.
// Match kernel/app/glyph-edges.inc while drawing into the local canvas.
static int cmm_bit(const byte *glyph,int h,int r,int col) {
    return (unsigned)r<(unsigned)h && (unsigned)col<8 && (glyph[r]&(1u<<col));
}
static void cmm_diagonal(const byte *glyph,int h,int r,int c,int x,int y,int scale,dword ink) {
    for (int side=-1;side<=1;side+=2) {
        int near_col=c+side, far_col=c-side;
        if (!cmm_bit(glyph,h,r,near_col)) continue;
        for (int dy=-1;dy<=1;dy+=2) {
            int adj=r+dy,back=r-dy,end=r-2*dy;
            if (!cmm_bit(glyph,h,adj,c)) continue;
            int joint=cmm_bit(glyph,h,adj,near_col);
            int stroke=cmm_bit(glyph,h,back,near_col);
            if (joint && (stroke || cmm_bit(glyph,h,adj,far_col))) continue;
            int tall=stroke && !joint && !cmm_bit(glyph,h,back,c) &&
                     !cmm_bit(glyph,h,end,near_col) && !cmm_bit(glyph,h,end,far_col);
            for (int step=0;step<scale-1;step++) {
                int width=scale-1-step;
                for (int k=0;k<=tall;k++) {
                    int distance=step*(1+tall)+k;
                    int row=dy<0 ? distance : scale-1-distance;
                    if ((unsigned)(r*scale+row)<(unsigned)(h*scale))
                        DrawBar(x+(side<0?0:scale-width),y+row,width,1,ink);
                }
            }
        }
    }
}
static void cmm_write(int x,int y,int style,dword ink,const char *text,int fill,dword bg) {
    if (!text || y>=frame_h || x>=(int)frame_w) return;
    int scale=(style&15)+1, big=style&16;
    int cw=big ? 8 : 6, ch=big ? 16 : 9;
    const byte *font=big ? cmm_font8 : cmm_font6;
    while (*text && x<(int)frame_w) {
        const byte *glyph=font+(byte)*text++*ch;
        if (fill) DrawBar(x,y,cw*scale,ch*scale,bg);
        for (int r=0;r<ch;r++) {
            for (int c=0;c<cw;c++) if (glyph[r]&(1u<<c))
                DrawBar(x+c*scale,y+r*scale,scale,scale,ink);
            else if (scale>1) cmm_diagonal(glyph,ch,r,c,x+c*scale,y+r*scale,scale,ink);
        }
        x+=cw*scale;
    }
}
static void WriteText(int x,int y,int style,dword ink,const char *text) {
    cmm_write(x,y,style,ink,text,0,0);
}
static void WriteTextWithBg(int x,int y,int style,dword ink,const char *text,dword bg) {
    cmm_write(x,y,style,ink,text,1,bg);
}
static void DrawRectangle3D(int x,int y,int w,int h,dword first,dword second) {
    DrawBar(x,y,w+1,1,first);
    DrawBar(x,y+1,1,h-1,first);
    DrawBar(x+w,y+1,1,h,second);
    DrawBar(x,y+h,w,1,second);
}
static void DrawRectangle(int x,int y,int w,int h,dword color) {
    DrawRectangle3D(x,y,w,h,color,color);
}

enum { BT_HIDE=0x40000000, BT_NOFRAME=0x20000000, BT_DEL=0x80000000u, CLOSE_BTN=1 };
static int GetFreeButtonId(void) {
    for (unsigned id=2;;id++) {
        unsigned i=0;
        while (i<cmm_count && (cmm_buttons[i].id&0xffffff)!=id) i++;
        if (i==cmm_count) return (int)id;
    }
}
static void DeleteButton(dword id) {
    unsigned out=0;
    for (unsigned i=0;i<cmm_count;i++) {
        if ((cmm_buttons[i].id&0xffffff)!=(id&0xffffff))
            cmm_buttons[out++]=cmm_buttons[i];
    }
    cmm_count=out;
}
static void DefineButton(int x,int y,int w,int h,dword id,dword color) {
    if (id&BT_DEL) { DeleteButton(id); return; }
    if (w<=0 || h<=0) return;
    // A checkbox registers both a hidden label and a visible square.
    unsigned i=0;
    while (i<cmm_count && cmm_buttons[i].id!=id) ++i;
    if (i==512) return;
    if (i==cmm_count) ++cmm_count;
    cmm_buttons[i]=(CmmButton){x,y,w,h,id};
    if (id&BT_HIDE) return;
    DrawBar(x,y,w,h,color);
    if (!(id&BT_NOFRAME)) DrawRectangle3D(x,y,w-1,h-1,0xffffff,0x808080);
}
#define UnsafeDefineButton DefineButton
static void DefineHiddenButton(int x,int y,int w,int h,dword id) {
    DefineButton(x,y,w,h,id|BT_HIDE,0);
}
static dword cmm_length(const char *s) {
    dword n=0;
    if (s) while (s[n]) ++n;
    return n;
}
static void DrawCaptButton(int x,int y,int w,int h,dword id,dword bg,dword ink,const char *label) {
    DefineButton(x,y,w,h,id,bg);
    x+=(w-(int)cmm_length(label)*8)/2+1;
    y+=h/2-6;
    dword shadow=0;
    for (int bit=0;bit<24;bit+=8) shadow|=(((bg>>bit)&255)*230/255)<<bit;
    WriteText(x+1,y+1,0x90,shadow,label);
    WriteText(x,y,0x90,ink,label);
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
#ifdef CMM_RESIZE
    long origin=cmm_call(13,40,0,0,0);
    if (origin>=0) {
        cmm_left=(short)origin;
        cmm_top=(short)(origin>>16)-(int)(cmm_workarea()>>32);
    }
#endif
    p->left=cmm_left;
    p->top=cmm_top;
    p->width=(int)frame_w;
    p->height=frame_h;
    return 0;
}
extern qword cmm_read_input(dword syscall_id);
enum { CMM_FOCUS_LOST=1<<25, CMM_POINTER_MOVE=1<<26 };
#ifdef CMM_MOUSE
enum { MOUSE_LEFT=1, MOUSE_RIGHT=2, MOUSE_LR=3, MOUSE_MIDDLE=4 };
#endif
static struct {
    int x,y;
    dword buttons;
#ifdef CMM_MOUSE
    int key,lkm,pkm,mkm,down,up,move,drag,click,dblclick,hor;
    int held,last_click,click_x,click_y;
    qword click_tick;
#endif
#ifdef CMM_VERTICAL_SCROLL
    int vert;
#endif
} mouse;
static int cmm_pending_mouse;
static void cmm_mouse_get(void) {
    if (cmm_pending_mouse) { cmm_pending_mouse=0; return; }
#ifdef CMM_VERTICAL_SCROLL
    mouse.vert=0;
#endif
    qword event=cmm_read_input(3);
#ifdef CMM_MOUSE
    int x=(short)event,y=(short)(event>>16);
    int pressed=(int)(event>>40)&7;
    int held=((int)(event>>32)&7)|pressed;
    mouse.hor=0;
    mouse.move=x!=mouse.x || y!=mouse.y;
    mouse.down=pressed!=0;
    mouse.up=mouse.held && !held;
    mouse.key=mouse.up ? mouse.held : held;
    mouse.lkm=mouse.key&MOUSE_LEFT;
    mouse.pkm=(mouse.key&MOUSE_RIGHT)!=0;
    mouse.mkm=(mouse.key&MOUSE_MIDDLE)!=0;
    if (mouse.down) mouse.drag=0;
    else if (mouse.held && mouse.move) mouse.drag=1;
    mouse.click=mouse.up && !mouse.drag;
    mouse.dblclick=0;
    if (mouse.click) {
        qword now=cmm_ticks();
        long delay=cmm_call(13,49,2,-1,0);
        if (mouse.last_click==mouse.key && x==mouse.click_x && y==mouse.click_y &&
            delay>0 && now-mouse.click_tick<=(qword)delay) {
            mouse.dblclick=1;
            mouse.click=0;
        }
        mouse.click_tick=now;
        mouse.click_x=x;
        mouse.click_y=y;
        mouse.last_click=mouse.dblclick ? 0 : mouse.key;
    }
    if (mouse.up) mouse.drag=0;
    mouse.held=held;
#endif
    mouse.x=(short)event;
    mouse.y=(short)(event>>16);
    mouse.buttons=(dword)(event>>32);
}
// lib/keyboard.h uses decimal literals even with leading zeroes.
enum {
    ASCII_KEY_BS=8, ASCII_KEY_TAB=9, ASCII_KEY_ENTER=13,
    ASCII_KEY_ESC=27, ASCII_KEY_DEL=182, ASCII_KEY_INS=185,
    ASCII_KEY_SPACE=32, ASCII_KEY_PLUS=43, ASCII_KEY_MINUS=45,
    ASCII_KEY_EQU=61, ASCII_KEY_LEFT=176, ASCII_KEY_RIGHT=179,
    ASCII_KEY_DOWN=177, ASCII_KEY_UP=178, ASCII_KEY_HOME=180,
    ASCII_KEY_END=181, ASCII_KEY_PGDN=183, ASCII_KEY_PGUP=184,
    SCAN_CODE_BS=14, SCAN_CODE_TAB=15, SCAN_CODE_ENTER=28,
    SCAN_CODE_ESC=1, SCAN_CODE_DEL=83, SCAN_CODE_INS=82,
    SCAN_CODE_SPACE=57, SCAN_CODE_MENU=93, SCAN_CODE_LEFT=75,
    SCAN_CODE_RIGHT=77, SCAN_CODE_DOWN=80, SCAN_CODE_UP=72,
    SCAN_CODE_HOME=71, SCAN_CODE_END=79, SCAN_CODE_PGDN=81,
    SCAN_CODE_PGUP=73, SCAN_CODE_MINUS=12, SCAN_CODE_PLUS=13,
    SCAN_CODE_F1=59, SCAN_CODE_F2=60, SCAN_CODE_F3=61,
    SCAN_CODE_F4=62, SCAN_CODE_F5=63, SCAN_CODE_F6=64,
    SCAN_CODE_F7=65, SCAN_CODE_F8=66, SCAN_CODE_F9=67,
    SCAN_CODE_F10=68, SCAN_CODE_F11=87, SCAN_CODE_F12=88,
    SCAN_CODE_1=2, SCAN_CODE_2=3, SCAN_CODE_3=4,
    SCAN_CODE_4=5, SCAN_CODE_5=6, SCAN_CODE_6=7,
    SCAN_CODE_7=8, SCAN_CODE_8=9, SCAN_CODE_9=10,
    SCAN_CODE_10=11, SCAN_CODE_KEY_K=37, SCAN_CODE_KEY_A=30, SCAN_CODE_KEY_B=48,
    SCAN_CODE_KEY_C=46, SCAN_CODE_KEY_D=32, SCAN_CODE_KEY_E=18,
    SCAN_CODE_KEY_F=33, SCAN_CODE_KEY_G=34, SCAN_CODE_KEY_J=36,
    SCAN_CODE_KEY_H=35, SCAN_CODE_KEY_I=23, SCAN_CODE_KEY_L=38,
    SCAN_CODE_KEY_M=50, SCAN_CODE_KEY_N=49, SCAN_CODE_KEY_O=24,
    SCAN_CODE_KEY_P=25, SCAN_CODE_KEY_Q=16, SCAN_CODE_KEY_R=19,
    SCAN_CODE_KEY_S=31, SCAN_CODE_KEY_T=20, SCAN_CODE_KEY_U=22,
    SCAN_CODE_KEY_V=47, SCAN_CODE_KEY_W=17, SCAN_CODE_KEY_X=45,
    SCAN_CODE_KEY_Y=21, SCAN_CODE_KEY_Z=44,
};
// C-- lib/keyboard.h, syscall 66.3. Query held modifiers independently
// of keyboard events (e.g. when starting a mouse drag).
enum { KEY_LSHIFT=1, KEY_RSHIFT=2, KEY_LCTRL=4, KEY_RCTRL=8,
       KEY_LALT=16, KEY_RALT=32, KEY_MODIFIERS=63,
       KEY_CAPSLOCK=64, KEY_NUMLOCK=128, KEY_SCROLLLOCK=256,
       KEY_LWIN=512, KEY_RWIN=1024 };
extern dword cmm_key_modifiers(void);
static dword key_modifier;
static dword GetKeyModifier(void) { return key_modifier=cmm_key_modifiers(); }
static byte key_ascii;
static dword key_scancode,key_editbox,EAX;
#define AL (*(byte *)&EAX)
#define AH (((byte *)&EAX)[1])
extern qword cmm_box_event(void);
static qword cmm_key;
static byte cmm_scan_mode,cmm_scan_tail;
static void SetKeyboardMode(dword mode) {
    // Switching back to text must not turn a pending E0 tail into text.
    cmm_scan_mode=mode!=0;
    if (!cmm_scan_mode) cmm_scan_tail=0;
}
static int GetKeyboardMode(void) { return cmm_scan_mode; }

// Physical sides come from the enqueue-time snapshot. The on-screen
// keyboard can add a modifier without holding either physical key.
static dword cmm_event_modifiers(word flags) {
    dword mods=((flags>>8)&KEY_MODIFIERS) | ((flags&0x70)<<2);
    mods |= (flags&0xc000)>>5;
    mods |= flags&3;
    if ((flags&4) && !(mods&(KEY_LCTRL|KEY_RCTRL))) mods |= KEY_LCTRL;
    if ((flags&8) && !(mods&(KEY_LALT|KEY_RALT))) mods |= KEY_LALT;
    return mods;
}
static byte cmm_key_character(byte text,byte scan) {
    if (text) return text;
    switch (scan) {
    case SCAN_CODE_LEFT: return ASCII_KEY_LEFT;
    case SCAN_CODE_RIGHT: return ASCII_KEY_RIGHT;
    case SCAN_CODE_UP: return ASCII_KEY_UP;
    case SCAN_CODE_DOWN: return ASCII_KEY_DOWN;
    case SCAN_CODE_HOME: return ASCII_KEY_HOME;
    case SCAN_CODE_END: return ASCII_KEY_END;
    case SCAN_CODE_PGUP: return ASCII_KEY_PGUP;
    case SCAN_CODE_PGDN: return ASCII_KEY_PGDN;
    case SCAN_CODE_DEL: return ASCII_KEY_DEL;
    case SCAN_CODE_INS: return ASCII_KEY_INS;
    default: return 0;
    }
}
static dword GetKey(void) {
    // In scan mode the original kernel puts a Set 1 byte in AH and
    // clears the high word. Both bytes of an E0 key share one snapshot.
    if (!cmm_scan_tail) cmm_key=cmm_box_event();
    byte scan=(byte)(cmm_key>>32);
    int extended=(cmm_key>>56)&1;
    key_modifier=cmm_event_modifiers((word)(cmm_key>>40));
    if (cmm_scan_mode) {
        cmm_scan_tail=extended && !cmm_scan_tail;
        key_ascii=cmm_scan_tail ? 0xe0 : scan;
        key_scancode=0;
    } else {
        key_scancode=scan;
        key_ascii=cmm_key_character((byte)cmm_key,scan);
        if (extended && scan==SCAN_CODE_ENTER) key_ascii=ASCII_KEY_ENTER;
        if (extended && scan==0x35) key_ascii='/';
    }
    key_editbox=(key_scancode<<16)|((dword)key_ascii<<8);
    return EAX=key_editbox;
}
static int GetKeys(void) { GetKey(); return key_ascii; }
static int GetKeyScancode(void) {
    GetKey();
    return EAX=cmm_scan_mode ? key_ascii : key_scancode;
}
// DS and ES take byte offsets, including unaligned fields outside IPC.
typedef word cmm_packed_word __attribute__((aligned(1),may_alias));
typedef dword cmm_packed_dword __attribute__((aligned(1),may_alias));
typedef qword cmm_packed_qword __attribute__((aligned(1),may_alias));
#ifdef CMM_IPC
// Original C-- lib/ipc.h records begin at 8 with u32 PID and byte count.
enum { EVM_IPC=64, evIPC=7 };
static addr cmm_ipc_area;
static int cmm_ipc_register(addr p,dword size) {
    long rc=cmm_call(10,87,p,size,0);
    if (!rc) cmm_ipc_area=p;
    return (int)rc;
}
#define IpcSetArea(p,n) cmm_ipc_register((addr)(p),(n))
static int cmm_ipc_send(qword pid,addr p,dword size) {
    // Resolve the main thread once. Never retry against a recycled PID.
    long tid=cmm_call(10,37,pid,0,0);
    if (tid<0) return 4;
    long rc=cmm_call(10,44,tid,p,size);
    if (rc==-7) return 1;
    if (rc==-12) return 2;
    if (rc==-10) return 3;
    if (rc==-3) return 4;
    return (int)rc;
}
#define SendIpcMessage(pid,p,n) cmm_ipc_send((pid),(addr)(p),(n))
#endif
// CMM_MENU_BINDING
static int WaitEventTimeout(long timeout) {
    static int started;
    if (!started) {
        started=1;
        cmm_call(13,72,1,0,0);
#ifndef CMM_IPC
        return evReDraw;
#endif
    }
#ifdef CMM_IPC
    // A document consumer can wait for its data before creating a window.
    static int initial_redraw;
    if (!initial_redraw && (cmm_mask&EVM_REDRAW)) {
        initial_redraw=1;
        return evReDraw;
    }
#endif
    if (cmm_dirty) {
#ifdef CMM_MENU
        if (cmm_popup.count) cmm_menu_draw();
#endif
#ifdef CMM_RESIZE
        if (frame_w) cmm_draw_grip();
#endif
        cmm_present();
        cmm_dirty=0;
    }
    // The second byte has already left the kernel queue. Deliver it
    // before sleeping, but still honor the application's event mask.
    if (cmm_scan_tail && (cmm_mask&EVM_KEY)) return evKey;
    int mask=16;
#ifdef CMM_RESIZE
    if (frame_w) {
        qword now=cmm_ticks();
        if (now>=cmm_retry_at) mask|=CMM_RESIZE_EVENT;
        else if (timeout<0 || timeout>(long)(cmm_retry_at-now)) timeout=(long)(cmm_retry_at-now);
    }
#endif
    long child=0;
#ifdef CMM_MENU
    if (cmm_popup.count) mask|=1|2|4|8|CMM_POINTER_MOVE;
    child=menu_process_id;
    if (child) mask|=256;
#endif
#if defined(CMM_MENU) || defined(CMM_MOUSE)
    mask|=CMM_FOCUS_LOST;
    if (cmm_mask&EVM_MOUSE) mask|=4;
#endif
#ifdef CMM_MOUSE_MOVE
    if (cmm_mask&EVM_MOUSE) mask|=CMM_POINTER_MOVE;
#endif
#ifdef CMM_MOUSE
    if (cmm_mask&EVM_MOUSE) mask|=512;
#endif
#ifdef CMM_IPC
    if ((cmm_mask&EVM_IPC) && cmm_ipc_area) mask|=65536;
#endif
    if (cmm_mask&EVM_KEY) mask|=1;
    if ((cmm_mask&EVM_MOUSE) || ((cmm_mask&EVM_BUTTON) && cmm_count)) mask|=2;
    if (cmm_mask&EVM_REDRAW) mask|=2048;
#ifdef CMM_VERTICAL_SCROLL
    if (cmm_mask&EVM_MOUSE) mask|=8;
#endif
    // EVENT_POINTER wakes on presses. While a button is held, sample
    // client coordinates until motion or release, keeping timed waits finite.
    cmm_pending_mouse=0;
    long events;
#ifdef CMM_MOUSE
    int dragging=(cmm_mask&EVM_MOUSE) && mouse.held;
#else
    int dragging=(cmm_mask&EVM_MOUSE) && (mouse.buttons&7);
#endif
    for (;;) {
        events=cmm_call(15,mask,dragging && timeout ? 1 : timeout,0,child);
        if (!dragging || events) break;
        int x=mouse.x,y=mouse.y;
#ifdef CMM_MOUSE
        dword held=mouse.held;
#else
        dword held=mouse.buttons&7;
#endif
        cmm_pending_mouse=0;
        cmm_mouse_get();
        if (x!=mouse.x || y!=mouse.y || held!=(mouse.buttons&7) || (mouse.buttons&0x700)) {
            cmm_pending_mouse=1;
            events=2;
            break;
        }
        if (timeout>=0 && timeout--<=1) return 0;
    }
#ifdef CMM_IPC
    if (events==-7 && (mask&65536)) { cmm_ipc_area=0; return 0; }
#endif
#ifdef CMM_MENU
    if (child && (events==-3 || (events>=0 && (events&256)))) {
        cmm_popup.result=events<0 ? 0 : cmm_menu_result(child);
        menu_process_id=0;
        if (!(events&16) || events<0) return evReDraw;
    }
#endif
    if (events<0) ExitProcess();
    if (events&16) { cmm_last=1; return evButton; }
#if defined(CMM_MENU) || defined(CMM_MOUSE)
    if (events&CMM_FOCUS_LOST) {
        mouse.buttons=0;
#ifdef CMM_MOUSE
        mouse.held=mouse.last_click=mouse.drag=0;
#endif
#ifdef CMM_MENU
        if (cmm_popup.count) {
            cmm_menu_event(CMM_FOCUS_LOST);
            return evReDraw;
        }
#endif
    }
#endif
#ifdef CMM_IPC
    if (events&65536) return evIPC;
#endif
#ifdef CMM_MENU
    if (cmm_popup.count && (events&(15|CMM_POINTER_MOVE))) {
        cmm_menu_event(events);
        return evReDraw;
    }
#endif
#if defined(CMM_MENU) || defined(CMM_MOUSE)
    if (events&(4|CMM_POINTER_MOVE)) events|=2;
#endif
#ifdef CMM_MOUSE
    if ((events&512) && !(events&2)) {
        cmm_mouse_get();
        mouse.hor=(int)cmm_call(13,102,0,0,0);
        cmm_pending_mouse=1;
        return evMouse;
    }
#endif
#ifdef CMM_RESIZE
    if ((events&CMM_RESIZE_EVENT) && cmm_resize_canvas()) return evReDraw;
#endif
    if (events&2048) return evReDraw;
    if (events&2) {
        cmm_mouse_get();
        if ((mouse.buttons&0x100) && (cmm_mask&EVM_BUTTON)) {
            for (unsigned i=cmm_count;i;i--) {
                CmmButton *b=&cmm_buttons[i-1];
                if ((unsigned)(mouse.x-b->x)<(unsigned)b->w &&
                    (unsigned)(mouse.y-b->y)<(unsigned)b->h) {
                    cmm_last=b->id&0xffffff;
                    return evButton;
                }
            }
        }
        if (cmm_mask&EVM_MOUSE) { cmm_pending_mouse=1; return evMouse; }
    }
#ifdef CMM_VERTICAL_SCROLL
    if (events&8) {
        cmm_mouse_get();
        mouse.vert=(int)cmm_call(13,50,0,0,0);
        cmm_pending_mouse=1;
        return evMouse;
    }
#endif
    return events&1 ? evKey : 0;
}
static int WaitEvent(void) { return WaitEventTimeout(-1); }
static word GetButtonID(void) { return (word)cmm_last; }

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
