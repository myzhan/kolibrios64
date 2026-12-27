/* Native C-- bindings, compiled on K64 by TinyCC with each translated unit. */
#ifndef CMM_K64_BINDINGS
#define CMM_K64_BINDINGS
#ifndef NULL
#define NULL ((void *)0)
#endif
extern void exit(int);
extern void *malloc(unsigned long);
extern void free(void *);
extern void *realloc(void *,unsigned long);
extern void *memcpy(void *,const void *,unsigned long);
extern void *memset(void *,int,unsigned long);
extern int strcmp(const char *,const char *);
extern unsigned long strlen(const char *);
extern int k64_write(const char *,unsigned long);

typedef unsigned char byte, bool;
typedef unsigned short word;
typedef unsigned int dword;
typedef unsigned long qword, addr;
/* SPHINX exchange is a statement. Evaluate each address exactly once,
   left to right, including expressions with post-incremented indexes. */
#define CMM_EXCHANGE(left,right) do { \
    typedef char cmm_width_check[sizeof(left)==sizeof(right)?1:-1]; \
    volatile byte *__cmm_l=(volatile byte *)&(left); \
    volatile byte *__cmm_r=(volatile byte *)&(right); \
    for (addr __cmm_i=0; __cmm_i<sizeof(left); ++__cmm_i) { \
        byte __cmm_t=__cmm_l[__cmm_i]; \
        __cmm_l[__cmm_i]=__cmm_r[__cmm_i]; \
        __cmm_r[__cmm_i]=__cmm_t; \
    } \
} while (0)
enum { false=0, true=1 };
typedef struct { dword pid; int left,top,width,height; } proc_info;
typedef struct {
    int left,top,width,height;
    dword background;
    const char *caption;
    int type;
    void (*onbutton)(word);
    void (*onkey)(byte);
    void (*ondraw)(void);
    proc_info Form;
} window;

/* The assembly gateway returns both RAX and RDX unchanged. The second
   register carries the scan code, button state or full uptime counter.
   A two-integer SysV result preserves the pair from a single snapshot. */
typedef struct { long value, extra; } CmmResult;
extern CmmResult k64_call(long,long,long,long,long);
#define CMM_CALL(n,a,b,c,d) k64_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define CMM_SYSTEM(op,b,c,d) (CMM_CALL(13,op,b,c,d).value)

enum {
    EVM_REDRAW=1, EVM_KEY=2, EVM_BUTTON=4, EVM_MOUSE=32,
    evReDraw=1, evKey=2, evButton=3, evMouse=6, SelfInfo=-1,
    WINDOW_NORMAL=0x34, SCAN_CODE_ESC=1, SCAN_CODE_ENTER=28,
    SCAN_CODE_LEFT=75, SCAN_CODE_RIGHT=77, SCAN_CODE_UP=72, SCAN_CODE_DOWN=80,
    MOUSE_LEFT=1, MOUSE_RIGHT=2, MOUSE_MIDDLE=4
};
static dword EAX;
#define AL (*(byte *)&EAX)
#define AH (((byte *)&EAX)[1])
static struct {
    dword frame,grab,work_dark,work_light,grab_text,work;
    union { dword work_button,button; };
    union { dword work_button_text,button_text; };
    dword work_text,work_graph;
} sc;
enum { skin_h=24 }; /* APP_WINDOW_TITLE_H */
static struct { int w,h; } screen;
static void sc_get(void) {
    CMM_SYSTEM(120,&sc,sizeof(sc),0);
    long size=CMM_SYSTEM(9,0,0,0);
    screen.w=(word)size; screen.h=(word)(size>>16);
}
static void ExitProcess(void) { exit(0); }
static int GetScreenWidth(void) { return (word)CMM_SYSTEM(9,0,0,0)-1; }
static int GetScreenHeight(void) { return (word)(CMM_SYSTEM(9,0,0,0)>>16)-1; }
static dword cmm_pair(int lo,int hi) { return (word)lo | ((dword)(word)hi<<16); }
static int cmm_x,cmm_y,cmm_w,cmm_h;

static void DrawBar(int x,int y,int w,int h,dword color) {
    if (x>=cmm_w || y>=cmm_h || w<=0 || h<=0) return;
    if (x<0) { w+=x; x=0; }
    if (y<0) { h+=y; y=0; }
    if (w>cmm_w-x) w=cmm_w-x;
    if (h>cmm_h-y) h=cmm_h-y;
    if (w>0 && h>0) CMM_SYSTEM(157,cmm_pair(w,x),cmm_pair(h,y),color);
}
static void WriteText(int x,int y,int style,dword ink,const char *text) {
    /* NUL-terminated CP866, font 6x9 or 8x16, scale in bits 24..26. */
    dword flags=0x80000000u|((style&7)<<24)|((style&16)<<24);
    if (text && *text) CMM_SYSTEM(159,cmm_pair(y,x),flags|(ink&0xffffff),text);
}
static void WriteTextWithBg(int x,int y,int style,dword ink,const char *text,dword bg) {
    int scale=(style&7)+1;
    if (!text) return;
    DrawBar(x,y,(style&16?8:6)*scale*strlen(text),(style&16?16:9)*scale,bg);
    WriteText(x,y,style,ink,text);
}
enum { ZPOS_DESKTOP=-2, ZPOS_ALWAYS_BACK=-1, ZPOS_NORMAL=0, ZPOS_ALWAYS_TOP=1 };
static int cmm_layer;
static int SetWindowLayerBehaviour(int pid,int layer) {
    if (layer<ZPOS_DESKTOP || layer>ZPOS_ALWAYS_TOP || pid<-1) return 0;
    int self=pid==-1 || !pid;
    if ((!self || cmm_w) && CMM_SYSTEM(99,1,self ? 0 : pid,layer)) return 0;
    if (self) cmm_layer=layer;
    return 1;
}
static void DefineAndDrawWindow(int x,int y,int w,int h,int style,dword bg,
                                const char *title,int flags) {
    /* Preserve the user's dragged position on ordinary redraws. */
    if (w!=cmm_w || h!=cmm_h || x!=cmm_x || y!=cmm_y) {
        if (w<1 || h<1 || w>65535 || h>65535 ||
            CMM_SYSTEM(31,cmm_pair(w,h),cmm_pair(x,y),cmm_layer)<0) exit(1);
        cmm_x=x; cmm_y=y; cmm_w=w; cmm_h=h;
    }
    if (title) CMM_SYSTEM(35,title,strlen(title),0);
    DrawBar(0,0,w,h,bg);
}
extern CmmResult k64_call6(long,long,long,long,long,long,long);
#define cmm_call(n,a,b,c,d) (CMM_CALL(n,a,b,c,d).value)
/* K64_SCREEN */
static int GetScreenPick(dword *pixels,qword *token,unsigned side) {
    if (!pixels || !token || !(side&1) || side>63) return 0;
    CmmResult r=CMM_CALL(13,33,pixels,*token,side);
    if (r.value!=(long)side*side*4) return 0;
    *token=r.extra;
    return 1;
}
static void PutPixel(int x,int y,dword color) {
    if ((unsigned)x<(unsigned)cmm_w && (unsigned)y<(unsigned)cmm_h)
        CMM_SYSTEM(156,x,y,color);
}
#ifndef CMM_USER_RGB
typedef struct { byte b,g,r; } _rgb;
static _rgb rgb;
static void _rgb_SetRgb(_rgb *c,dword r,dword g,dword b) {
    c->r=r; c->g=g; c->b=b;
}
static void _rgb_DwordToRgb(_rgb *c,dword color) {
    _rgb_SetRgb(c,color>>16,color>>8,color);
}
static dword _rgb_RgbToDword(const _rgb *c) {
    return (c->r<<16)|(c->g<<8)|c->b;
}
static dword MixColors(dword base,dword over,dword a) {
    dword result=0;
    for (int i=0;i<=16;i+=8) {
        dword channel=((base>>i)&255)*a/255+((over>>i)&255)*(255-a)/255;
        result|=(channel&255)<<i;
    }
    return result;
}
#endif
enum { SLOT_DATA_TYPE_TEXT, SLOT_DATA_TYPE_TEXT_BLOCK, SLOT_DATA_TYPE_IMAGE, SLOT_DATA_TYPE_RAW };
typedef struct { dword type,encoding; } CmmClipMeta;
extern long cmm_clip_read(dword,void *,qword,qword,CmmClipMeta *);
static long cmm_clip_count(qword *revision) {
    CmmResult r=CMM_CALL(13,4,0,0,0);
    *revision=r.extra;
    return r.value;
}
#define cmm_length strlen
#define cmm_try_allocate malloc
#define cmm_release free
/* K64_CLIP_SLOTS */
#define streq(a,b) (strcmp((const char *)(a),(const char *)(b))==0)
static int PutPaletteImage(addr src,int w,int h,int x,int y,int bits,addr palette) {
    if (!src || w<1 || h<1 || w>65535 || h>65535) return 0;
    if (bits==1 || bits==2 || bits==4 || bits==8) {
        if (!palette) return 0;
    } else if (bits!=9 && bits!=15 && bits!=16 && bits!=24 && bits!=32) return 0;
    if (x>=cmm_w || y>=cmm_h || x<=-w || y<=-h) return 1;
    int storage=bits==9 ? 8 : bits==15 ? 16 : bits;
    int stride=(w*storage+7)/8;
    if (y<0) { src+=(addr)(-y)*stride; h+=y; y=0; }
    if (h>cmm_h-y) h=cmm_h-y;
    int skip=x<0 ? -x : 0;
    if ((skip*storage)&7) {
        /* The image syscall starts at a byte boundary. Unpack only the
           visible indices when the left edge clips part of a byte. */
        int width=w-skip<cmm_w ? w-skip : cmm_w;
        byte *line=malloc(width);
        if (!line) return 0;
        int ok=1;
        for (int j=0;j<h && ok;j++) {
            const byte *row=(const byte *)(src+(addr)j*stride);
            for (int i=0;i<width;i++) {
                int bit=(skip+i)*storage;
                line[i]=(row[bit>>3]>>(8-storage-(bit&7)))&((1<<storage)-1);
            }
            ok=k64_call6(13,154,(long)line,cmm_pair(1,width),cmm_pair(y+j,0),palette,8).value>=0;
        }
        free(line);
        return ok;
    }
    int offset=skip*storage/8;
    return k64_call6(13,154,src+offset,cmm_pair(h,w-skip),cmm_pair(y,x+skip),
                     palette,((qword)offset<<32)|bits).value>=0;
}
static void PutImage(int x,int y,int w,int h,addr src) {
    PutPaletteImage(src,w,h,x,y,24,0);
}
extern void *memmove(void *,const void *,qword);
#define memmov(d,s,n) memmove((void *)(d),(const void *)(s),n)
/* K64_BACKGROUND */
#undef memmov

static int GetClientTop(void) { return (word)(CMM_CALL(13,161,0,0,0).extra>>16); }
static int GetSkinHeight(void) { return skin_h; }
static int GetClientHeight(void) { return (word)CMM_CALL(13,161,0,0,0).extra; }
static void DefineUnDragableWindow(int x,int y,int w,int h) {
    if (w<127 || w>=65535 || h<0 || h>=65535 || y<skin_h) ExitProcess();
    w++; h++;
    DefineAndDrawWindow(x,y-skin_h,w,h,1,0,"",0);
    byte *mask=malloc((qword)w*(h+skin_h));
    if (!mask) ExitProcess();
    memset(mask,0,w*skin_h);
    memset(mask+w*skin_h,1,(qword)w*h);
    if (CMM_SYSTEM(100,mask,0,0)) ExitProcess();
    free(mask);
}
static void DrawWideRectangle(int x,int y,int w,int h,int t,dword color) {
    if(t<=0 || w<=0 || h<=0) return;
    if(t>=w || t>=h) { DrawBar(x,y,w,h,color); return; }
    DrawBar(x,y,w,t,color);
    DrawBar(x,y+h-t,w,t,color);
    DrawBar(x,y,t,h,color);
    DrawBar(x+w-t,y,t,h,color);
}

enum { BT_HIDE=0x40000000, BT_NOFRAME=0x20000000, BT_DEL=0x80000000u, CLOSE_BTN=1 };
typedef struct { int x,y,w,h; dword id; } CmmButton;
static CmmButton cmm_buttons[256];
static int cmm_button_count;
static void DeleteButton(dword id) {
    int n=0;
    for (int i=0;i<cmm_button_count;i++) {
        if ((cmm_buttons[i].id&0xffffff)!=(id&0xffffff))
            cmm_buttons[n++]=cmm_buttons[i];
    }
    cmm_button_count=n;
}
static void DefineButton(int x,int y,int w,int h,dword id,dword color) {
    if(id&BT_DEL) { DeleteButton(id); return; }
    if(w<=0 || h<=0) return;
    int i=0;
    while(i<cmm_button_count && cmm_buttons[i].id!=id) i++;
    if(i==256) return;
    if(i==cmm_button_count) cmm_button_count++;
    CmmButton *b=&cmm_buttons[i];
    b->x=x; b->y=y; b->w=w; b->h=h; b->id=id;
    if(id&BT_HIDE) return;
    DrawBar(x,y,w,h,color);
    if(!(id&BT_NOFRAME)) {
        DrawBar(x,y,w,1,0xffffff);
        DrawBar(x,y,1,h,0xffffff);
        DrawBar(x,y+h-1,w,1,0x808080);
        DrawBar(x+w-1,y,1,h,0x808080);
    }
}
static void DefineHiddenButton(int x,int y,int w,int h,dword id) {
    DefineButton(x,y,w,h,id|BT_HIDE,0);
}
static void DrawCaptButton(int x,int y,int w,int h,dword id,dword bg,dword ink,const char *label) {
    DefineButton(x,y,w,h,id,bg);
    if(!label) return;
    x+=(w-(int)strlen(label)*8)/2+1;
    y+=h/2-6;
    dword shadow=0;
    for(int bit=0;bit<24;bit+=8) shadow|=(((bg>>bit)&255)*230/255)<<bit;
    WriteText(x+1,y+1,0x90,shadow,label);
    WriteText(x,y,0x90,ink,label);
}

static int cmm_info(proc_info *out,int slot) {
    if (slot!=SelfInfo || !out) return -1;
    CmmResult geometry=CMM_CALL(13,40,0,0,0);
    if (geometry.value<0) return -1;
    out->pid=CMM_CALL(10,1,0,0,0).value;
    out->left=(short)geometry.value;
    out->top=(short)(geometry.value>>16)-24;
    out->width=(word)geometry.extra;
    out->height=(word)(geometry.extra>>16);
    return 0;
}
#define GetProcessInfo(out,slot) cmm_info((proc_info *)(out),(slot))

static struct {
    int x,y;
    dword buttons;
    int key,lkm,pkm,mkm,down,up,move,drag,click,held,hor,vert;
} mouse;
static int cmm_mouse_pending;
static void mouse_get(void) {
    if (cmm_mouse_pending) { cmm_mouse_pending=0; return; }
    CmmResult sample=CMM_CALL(3,0x434c4e54,0,0,0);
    int x=(short)sample.value, y=(short)(sample.value>>16);
    int pressed=(sample.extra>>8)&7, held=(sample.extra&7)|pressed;
    mouse.move=x!=mouse.x || y!=mouse.y;
    mouse.down=pressed!=0;
    mouse.up=mouse.held && !held;
    mouse.key=mouse.up ? mouse.held : held;
    mouse.lkm=mouse.key&1;
    mouse.pkm=(mouse.key&2)!=0;
    mouse.mkm=(mouse.key&4)!=0;
    if (mouse.down) mouse.drag=0;
    else if (mouse.held && mouse.move) mouse.drag=1;
    mouse.click=mouse.up && !mouse.drag;
    if (mouse.up) mouse.drag=0;
    mouse.buttons=sample.extra;
    mouse.x=x; mouse.y=y; mouse.held=held;
    mouse.hor=mouse.vert=0;
}
static byte key_ascii;
static dword key_scancode,key_editbox;
static dword GetKey(void) {
    CmmResult key=CMM_CALL(2,0,0,0,0);
    key_ascii=(byte)key.value;
    key_scancode=(byte)key.extra;
    key_editbox=(key_scancode<<16)|((dword)key_ascii<<8);
    return EAX=key_editbox;
}
static int GetKeys(void) { GetKey(); return key_ascii; }
static int GetKeyScancode(void) { GetKey(); return EAX=key_scancode; }

static dword cmm_mask=EVM_REDRAW|EVM_KEY|EVM_BUTTON;
static dword SetEventMask(dword mask) {
    dword old=cmm_mask;
    cmm_mask=mask;
    return old;
}
static dword cmm_last_button;
static int cmm_close_pending;
static dword GetButtonID(void) {
    cmm_close_pending=0;
    return cmm_last_button;
}
enum { MENU_TOP_LEFT, MENU_TOP_RIGHT, MENU_BOT_LEFT, MENU_BOT_RIGHT };
static long menu_process_id;
static struct { int result; } cmm_popup;
static int get_menu_click(void) {
    int result=cmm_popup.result;
    cmm_popup.result=0;
    return result;
}
static qword cmm_menu_geometry(void) {
    CmmResult g=CMM_CALL(13,40,0,0,0);
    return g.value<0 ? 0 : (dword)g.value|((qword)g.extra<<32);
}
#define frame_w cmm_w
#define frame_h cmm_h
/* A missing helper cancels the selection. */
#define cmm_open_lmenu(x,y,pos,sel,text) ((void)0)
/* K64_MENU */
#undef frame_w
#undef frame_h
#undef cmm_open_lmenu
#define open_lmenu(x,y,pos,sel,text) cmm_launch_lmenu(x,y,pos,sel,(const char *)(text))

static int WaitEventTimeout(long timeout) {
    static int started;
    long mask=16;
    /* The original template listens for buttons but has no evButton case.
       Let handlers claim ID 1 before applying the default close behavior. */
    if (cmm_close_pending) ExitProcess();
    if (!started) {
        started=1;
        CMM_SYSTEM(72,1,0,0);
        if (cmm_mask&EVM_REDRAW) return evReDraw;
    }
    if (cmm_mask&EVM_KEY) mask|=1;
    if ((cmm_mask&EVM_BUTTON) && cmm_button_count) mask|=2;
    if (cmm_mask&EVM_MOUSE) {
        mask|=2|4|8|512|(1<<26);
        /* A release without motion does not queue a fresh press. */
        if (mouse.held && (timeout<0 || timeout>1)) timeout=1;
    }
    if (cmm_mask&EVM_REDRAW) mask|=2048;
    if(menu_process_id) mask|=256;
    long events=CMM_CALL(15,mask,timeout,0,menu_process_id).value;
    if(menu_process_id && (events==-3 || (events>=0 && (events&256)))) {
        CmmResult child=CMM_CALL(10,5,menu_process_id,0,0);
        cmm_popup.result=(!child.value && (qword)child.extra<=128) ? child.extra : 0;
        menu_process_id=0;
        if(events<0 || !(events&16)) return evReDraw;
    }
    if (events<0) exit(1);
    if (events&16) {
        if (!(cmm_mask&EVM_BUTTON)) ExitProcess();
        cmm_last_button=1;
        cmm_close_pending=1;
        return evButton;
    }
    if (events&2048) return evReDraw;
    if (events&1) return evKey;
    if ((events&(2|4|8|512|(1<<26))) || (mouse.held && (cmm_mask&EVM_MOUSE))) {
        cmm_mouse_pending=0;
        mouse_get();
        if (events&8) mouse.vert=CMM_SYSTEM(50,0,0,0);
        if (events&512) mouse.hor=CMM_SYSTEM(102,0,0,0);
        if ((cmm_mask&EVM_BUTTON) && (mouse.buttons&256)) {
            for(int i=cmm_button_count-1;i>=0;i--) {
                CmmButton *b=&cmm_buttons[i];
                if(mouse.x>=b->x && mouse.y>=b->y && mouse.x-b->x<b->w && mouse.y-b->y<b->h) {
                    cmm_last_button=b->id&0xffffff;
                    return evButton;
                }
            }
        }
        if (!(cmm_mask&EVM_MOUSE)) return 0;
        cmm_mouse_pending=1;
        return evMouse;
    }
    return 0;
}
static int WaitEvent(void) { return WaitEventTimeout(-1); }

static const char *itoa(int value) {
    static char text[12];
    char *p=text+11;
    unsigned n=value<0 ? 0u-(unsigned)value : (unsigned)value;
    do { *--p='0'+n%10; n/=10; } while (n);
    if (value<0) *--p='-';
    return p;
}
static qword cmm_ticks(void) { return CMM_CALL(13,164,0,0,0).extra; }
static dword GetStartTime(void) { return (dword)cmm_ticks(); }
typedef void (*CmmCallback)(void);
typedef struct { CmmCallback fn; qword due; dword period; } CmmTimer;
static CmmTimer cmm_timers[1000];
static dword cmm_set_timer(CmmCallback fn,dword ticks,int repeat) {
    unsigned i;
    if (!fn) return 0;
    if (!ticks) ticks=1;
    for (i=0;i<1000;++i) {
        CmmTimer *timer=cmm_timers+i;
        if (timer->fn) continue;
        timer->fn=fn;
        timer->due=cmm_ticks()+ticks;
        timer->period=repeat ? ticks : 0;
        return i+1;
    }
    return 0;
}
#define setInterval(fn,ticks) cmm_set_timer((CmmCallback)(fn),(ticks),1)
#define setTimeout(fn,ticks) cmm_set_timer((CmmCallback)(fn),(ticks),0)
static dword clearInterval(dword id) {
    if (!id || id>1000 || !cmm_timers[id-1].fn) return 0;
    cmm_timers[id-1].fn=0;
    return id;
}
#define clearTimeout clearInterval
static void Timer_revise(void) {
    qword now=cmm_ticks();
    unsigned i;
    for (i=0;i<1000;++i) {
        CmmTimer *timer=cmm_timers+i;
        if (timer->fn && timer->due<=now) {
            CmmCallback fn=timer->fn;
            if (timer->period) timer->due=now+timer->period;
            else timer->fn=0;
            fn();
        }
    }
}

/* The console is linked into the executable. A terminal child writes to its
   channel; a desktop process owns a scrollable VGA text buffer. */
enum {
    libConsole=1, CON_COLOR_BLUE=1, CON_COLOR_GREEN=2, CON_COLOR_RED=4,
    CON_COLOR_BRIGHT=8, CON_BGR_BLUE=16, CON_BGR_GREEN=32, CON_BGR_RED=64,
    CON_BGR_BRIGHT=128, CON_IGNORE_SPECIALS=256, CON_WINDOW_CLOSED=512
};
static const dword cmm_palette[16]={
    0,0x80,0x8000,0x8080,0x800000,0x800080,0x808000,0xc0c0c0,
    0x808080,0xff,0xff00,0xffff,0xff0000,0xff00ff,0xffff00,0xffffff
};
static struct {
    word *cells;
    int attached,width,height,cols,rows,x,y,left,top,head;
    dword flags;
    int pending;
    unsigned remaining,scalar,lead;
} cmm_con;
static int cmm_load_console(int library) {
    if (library!=libConsole) return -1;
    cmm_con.attached=CMM_CALL(14,2,0,0,0).value==1;
    return 0;
}
#define load_dll(lib,first,last) cmm_load_console(lib)
static void cmm_send(const char *s,dword n) {
    if (k64_write(s,n)<0) cmm_con.flags|=CON_WINDOW_CLOSED;
}
static dword con_get_flags(void) { return cmm_con.flags; }
static dword con_set_flags(dword flags) {
    dword old=cmm_con.flags;
    cmm_con.flags=(flags&~CON_WINDOW_CLOSED)|(old&CON_WINDOW_CLOSED);
    if (cmm_con.attached) {
        char seq[]="\033[38;2;000;000;000;48;2;000;000;000m";
        int i,j;
        for (i=0;i<2;++i) {
            dword color=cmm_palette[(flags>>(4*i))&15];
            for (j=0;j<3;++j) {
                unsigned v=(color>>(16-8*j))&255;
                char *out=seq+7+17*i+4*j;
                out[0]='0'+v/100; out[1]='0'+v/10%10; out[2]='0'+v%10;
            }
        }
        cmm_send(seq,sizeof(seq)-1);
    }
    return old;
}
static word *cmm_row(int y) {
    return cmm_con.cells+((y+cmm_con.head)%cmm_con.rows)*cmm_con.cols;
}
static void cmm_row_clear(int y) {
    word *row=cmm_row(y);
    int x;
    for (x=0;x<cmm_con.cols;++x) row[x]=(cmm_con.flags<<8)|32;
}
static void con_cls(void) {
    int y;
    cmm_con.x=cmm_con.y=cmm_con.top=cmm_con.left=cmm_con.head=0;
    if (cmm_con.attached) cmm_send("\f",1);
    else if (cmm_con.cells) for (y=0;y<cmm_con.rows;++y) cmm_row_clear(y);
}
static void con_init(int width,int height,int cols,int rows,const char *title) {
    free(cmm_con.cells);
    cmm_con.cells=0;
    cmm_con.flags=7;
    cmm_con.pending=-1;
    cmm_con.remaining=0;
    cmm_load_console(libConsole);
    if (cmm_con.attached) return;
    cmm_con.width=width<1 ? 80 : width>100 ? 100 : width;
    cmm_con.height=height<1 ? 25 : height>37 ? 37 : height;
    cmm_con.cols=cols<1 ? 80 : cols>512 ? 512 : cols;
    cmm_con.rows=rows<1 ? 300 : rows>4096 ? 4096 : rows;
    if (cmm_con.cols<cmm_con.width) cmm_con.cols=cmm_con.width;
    if (cmm_con.rows<cmm_con.height) cmm_con.rows=cmm_con.height;
    cmm_con.cells=malloc(cmm_con.cols*cmm_con.rows*sizeof(word));
    if (!cmm_con.cells) exit(1);
    DefineAndDrawWindow(200,50,cmm_con.width*8,cmm_con.height*16,
                        WINDOW_NORMAL,0,title?title:"Console",0);
    con_cls();
}
static void cmm_con_paint(void) {
    int x,y;
    if (!cmm_con.cells) return;
    /* Paint each run with equal attributes using the kernel's CP866 font. */
    for (y=0;y<cmm_con.height;++y) {
        word *row=cmm_row(y+cmm_con.top)+cmm_con.left;
        x=0;
        while (x<cmm_con.width) {
            char text[101];
            int start=x,attr=row[x]>>8,blank=1;
            do {
                char ch=(char)row[x];
                text[x-start]=ch?ch:' ';
                if (ch && ch!=' ') blank=0;
                ++x;
            } while (x<cmm_con.width && (row[x]>>8)==attr);
            text[x-start]=0;
            DrawBar(start*8,y*16,(x-start)*8,16,cmm_palette[attr>>4]);
            if (!blank) WriteText(start*8,y*16,0x90,cmm_palette[attr&15],text);
        }
    }
}
static void cmm_follow(void) {
    if (cmm_con.y>=cmm_con.rows) {
        cmm_con.head=(cmm_con.head+1)%cmm_con.rows;
        cmm_con.y=cmm_con.rows-1;
        cmm_row_clear(cmm_con.y);
    }
    if (cmm_con.y>=cmm_con.top+cmm_con.height) cmm_con.top=cmm_con.y-cmm_con.height+1;
    if (cmm_con.x>=cmm_con.left+cmm_con.width) cmm_con.left=cmm_con.x-cmm_con.width+1;
    if (cmm_con.x<cmm_con.left) cmm_con.left=cmm_con.x;
    if (cmm_con.y<cmm_con.top) cmm_con.top=cmm_con.y;
}
static void cmm_con_put(byte ch) {
    cmm_row(cmm_con.y)[cmm_con.x]=(cmm_con.flags<<8)|ch;
    if (++cmm_con.x==cmm_con.cols) { cmm_con.x=0; ++cmm_con.y; }
    cmm_follow();
}
static const word cmm_cp866[128]={
    0x0410,0x0411,0x0412,0x0413,0x0414,0x0415,0x0416,0x0417,
    0x0418,0x0419,0x041a,0x041b,0x041c,0x041d,0x041e,0x041f,
    0x0420,0x0421,0x0422,0x0423,0x0424,0x0425,0x0426,0x0427,
    0x0428,0x0429,0x042a,0x042b,0x042c,0x042d,0x042e,0x042f,
    0x0430,0x0431,0x0432,0x0433,0x0434,0x0435,0x0436,0x0437,
    0x0438,0x0439,0x043a,0x043b,0x043c,0x043d,0x043e,0x043f,
    0x2591,0x2592,0x2593,0x2502,0x2524,0x2561,0x2562,0x2556,
    0x2555,0x2563,0x2551,0x2557,0x255d,0x255c,0x255b,0x2510,
    0x2514,0x2534,0x252c,0x251c,0x2500,0x253c,0x255e,0x255f,
    0x255a,0x2554,0x2569,0x2566,0x2560,0x2550,0x256c,0x2567,
    0x2568,0x2564,0x2565,0x2559,0x2558,0x2552,0x2553,0x256b,
    0x256a,0x2518,0x250c,0x2588,0x2584,0x258c,0x2590,0x2580,
    0x0440,0x0441,0x0442,0x0443,0x0444,0x0445,0x0446,0x0447,
    0x0448,0x0449,0x044a,0x044b,0x044c,0x044d,0x044e,0x044f,
    0x0401,0x0451,0x0404,0x0454,0x0407,0x0457,0x040e,0x045e,
    0x00b0,0x2219,0x00b7,0x221a,0x2116,0x00a4,0x25a0,0x00a0,
};
static void con_write_string(const char *text,dword n) {
    dword i;
    if (!text) return;
    if (cmm_con.attached) {
        char output[256];
        unsigned used=0;
        for (i=0;i<n;++i) {
            byte ch=text[i];
            if (ch<128) output[used++]=ch;
            else {
                unsigned cp=cmm_cp866[ch-128];
                if (cp>=2048) output[used++]=224|(cp>>12);
                output[used++]=(cp>=2048?128:192)|((cp>>6)&63);
                output[used++]=128|(cp&63);
            }
            if (used>sizeof(output)-3) { cmm_send(output,used); used=0; }
        }
        if (used) cmm_send(output,used);
        return;
    }
    if (!cmm_con.cells) return;
    for (i=0;i<n;++i) {
        byte ch=text[i];
        if (!(cmm_con.flags&CON_IGNORE_SPECIALS)) {
            if (ch==13 || ch==10) {
                cmm_con.x=0;
                if (ch==10) ++cmm_con.y;
                cmm_follow();
                continue;
            }
            if (ch==8) {
                if (cmm_con.x) --cmm_con.x;
                else if (cmm_con.y) { --cmm_con.y; cmm_con.x=cmm_con.cols-1; }
                cmm_row(cmm_con.y)[cmm_con.x]=(cmm_con.flags<<8)|32;
                cmm_follow();
                continue;
            }
            if (ch==9) {
                int count=8-(cmm_con.x&7);
                while (count--) cmm_con_put(' ');
                continue;
            }
        }
        cmm_con_put(ch);
    }
    cmm_con_paint();
}
static void con_write_asciiz(const char *text) {
    if (text) con_write_string(text,strlen(text));
}
static void con_exit(int close_now) {
    if (cmm_con.attached) { cmm_send("\033[0m",4); return; }
    if (!close_now && cmm_con.cells && !(cmm_con.flags&CON_WINDOW_CLOSED)) {
        SetEventMask(EVM_REDRAW|EVM_KEY|EVM_BUTTON);
        for (;;) {
            int event=WaitEvent();
            if (event==evButton && GetButtonID()==1) break;
            if (event==evReDraw) cmm_con_paint();
            if (event==evKey) {
                int code=GetKeyScancode();
                if (code==SCAN_CODE_ESC || code==SCAN_CODE_ENTER) break;
            }
        }
    }
    free(cmm_con.cells);
    cmm_con.cells=0;
}

static char param[4096];
#define I_Param ((addr)param)
static void cmm_args(int argc,char **argv) {
    unsigned n=0;
    int i;
    for (i=1;i<argc && n<sizeof(param)-1;i++) {
        const char *p=argv[i];
        if (i>1) param[n++]=' ';
        while (*p && n<sizeof(param)-1) param[n++]=*p++;
    }
    param[n]=0;
    sc_get();
}

/* io.dir keeps the original header and 304-byte CP866 records. */
enum { DIR_ALL, DIR_NOROOT, DIR_ONLYREAL };
static byte *cmm_dir_buffer;
static int cmm_dir_count;
static const char *cmm_dir_position(unsigned i) {
    return i<(unsigned)cmm_dir_count ? (char *)cmm_dir_buffer+72+304*i : NULL;
}
static addr cmm_dir_load(const char *name,int flags) {
    char path[4096];
    if(!name || (*name!='/' && !(name[0]=='.' && name[1]=='/'))) {
        long n=CMM_CALL(10,31,path,sizeof(path),0).value;
        if(n<1 || n>=sizeof(path)) return 0;
        while(n && path[n-1]!='/') n--;
        if(!n) return 0;
        if(name) {
            if(!*name || strlen(name)>=sizeof(path)-n) return 0;
            memcpy(path+n,name,strlen(name)+1);
        } else path[n>1?n-1:n]=0;
        name=path;
    }
    dword header[8];
    const qword format=1UL<<32;
    if(CMM_CALL(11,41,name,header,format).value<0) return 0;
    unsigned total=header[2];
    if(total>(32*1024*1024-32)/304) return 0;
    byte *data=malloc(32+304*total);
    if(!data) return 0;
    dword *info=(dword *)data;
    if(CMM_CALL(11,41,name,data,format|total).value<0 || info[1]>total || info[2]!=info[1]) {
        free(data);
        return 0;
    }
    unsigned out=0;
    for(unsigned i=0;i<info[1];i++) {
        byte *entry=data+32+i*304;
        const char *leaf=(char *)entry+40;
        if(flags!=DIR_ALL && !strcmp(leaf,".")) continue;
        if(flags==DIR_ONLYREAL && !strcmp(leaf,"..")) continue;
        if(i!=out) memcpy(data+32+out*304,entry,304);
        out++;
    }
    info[1]=info[2]=out;
    free(cmm_dir_buffer);
    cmm_dir_buffer=data;
    cmm_dir_count=out;
    return (addr)data;
}

static addr io_read_path(const char *name) {
    if (!name || !*name) return 0;
    CmmResult file=CMM_CALL(10,51,name,0,0);
    if (file.value<=0) return 0;
    /* Whole-file load can return exactly a page. Reserve a separate byte
       for C-- text parsing without touching any adjacent user mapping. */
    if (file.extra<0 || file.extra>0xffffffffu) { free((void *)file.value); return 0; }
    char *data=realloc((void *)file.value,file.extra+1);
    if (!data) { free((void *)file.value); return 0; }
    data[file.extra]=0;
    return (addr)data;
}
static long io_run(const char *name,const char *args) {
    if (!name || !*name) return -1;
    return CMM_CALL(10,26,name,args,0).value;
}
/* lib/fs.h passes byte addresses and uses R9 for the file offset. */
#define CreateDir(path) cmm_call(11,1,path,0,0)
#define DeleteFile(path) cmm_call(11,2,path,0,0)
#define CreateFile(n,p,path) cmm_call(11,36,path,p,n)
#define ReadFile(off,n,p,path) (k64_call6(11,31,(long)(path),(long)(p),n,0,off).value)
#define WriteFile(off,n,p,path) (k64_call6(11,18,(long)(path),(long)(p),n,0,off).value)
#define ReadDir(n,p,path) cmm_call(11,41,path,p,n)
#define GetFileInfo(path,p) cmm_call(11,34,path,p,40)
#define RunProgram(path,args) io_run((const char *)(path),(const char *)(args))
#define notify(args) RunProgram("/SYS/@NOTIFY",args)
static long WaitProcess(long pid) {
    CmmResult r=CMM_CALL(10,11,pid,0,0);
    return r.value?r.value:r.extra;
}
typedef struct {
    dword attributes,encoding;
    qword created,accessed,modified,size;
} CmmFileInfo;
static void cmm_file_load(const char *path,addr *out,dword *size) {
    CmmFileInfo info;
    *out=0;
    *size=0;
    if (GetFileInfo(path,&info) || (info.attributes&0x18) || info.size>=0xffffffffUL) return;
    byte *data=malloc(info.size+1);
    if (!data) return;
    if (info.size && ReadFile(0,info.size,data,path)) { free(data); return; }
    data[info.size]=0;
    *size=info.size;
    *out=(addr)data;
}
#define cmm_read_file(path,out,size) cmm_file_load((const char *)(path),&(out),&(size))
static bool file_exists(const char *path) {
    dword info[10];
    return GetFileInfo(path,info)==0;
}
static bool dir_exists(const char *path) {
    dword header[8];
    return ReadDir(0,header,path)==0;
}
static int cmm_strncmp(const byte *a,const byte *b,qword n) {
    for(qword i=0;i<n;i++) {
        if(a[i]!=b[i]) return (int)a[i]-b[i];
        if(!a[i]) break;
    }
    return 0;
}
#define strncmp(a,b,n) cmm_strncmp((const byte *)(a),(const byte *)(b),n)
static void debugln(const char *text) {
    if (!text) text="0";
    while (*text) {
        unsigned n=0;
        while (n<1024 && text[n]) ++n;
        long wrote=CMM_SYSTEM(39,text,n,0);
        if (wrote<=0 || wrote>n) break;
        text+=wrote;
    }
    CMM_SYSTEM(39,"\n",1,0);
}

static void window_create(window *w) {
    if (!w->caption) w->caption="Window";
    if (!w->width) w->width=350;
    if (!w->height) w->height=300;
    if (!w->type) w->type=WINDOW_NORMAL;
    if (!w->background) w->background=0xded7ce;
    for (;;) {
        int event=WaitEvent();
        if (event==evButton) {
            word id=GetButtonID();
            if (w->onbutton) w->onbutton(id);
            if (id==1) ExitProcess();
        } else if (event==evKey) {
            GetKeys();
            if (w->onkey) w->onkey(key_scancode);
        } else if (event==evReDraw) {
            DefineAndDrawWindow(w->left,w->top,w->width,w->height,w->type,
                                w->background,w->caption,0);
            GetProcessInfo(&w->Form,SelfInfo);
            if (w->ondraw) w->ondraw();
        }
    }
}

/* Integer collections grow through zero-filled gaps. String collections
   own each entry so pop/drop can release just the values being removed. */
static void *cmm_storage(void *old,qword bytes) {
    void *data=realloc(old,bytes);
    if (!data) exit(1);
    return data;
}
static dword cmm_capacity(dword current,dword minimum) {
    if (!current) current=16;
    while (current<minimum) {
        if (current>0x3fffffffu) exit(1);
        current*=2;
    }
    return current;
}
typedef struct { dword *items; dword count,capacity; } collection_int;
static dword collection_int_get(collection_int *a,dword pos) {
    return pos<a->count ? a->items[pos] : 0;
}
static dword collection_int_get_last(collection_int *a) {
    return collection_int_get(a,a->count-1);
}
static dword collection_int_set(collection_int *a,dword pos,dword value) {
    if (pos==0xffffffffu) exit(1);
    if (pos>=a->capacity) {
        a->capacity=cmm_capacity(a->capacity,pos+1);
        a->items=cmm_storage(a->items,a->capacity*sizeof(dword));
    }
    while (a->count<=pos) a->items[a->count++]=0;
    return a->items[pos]=value;
}
static dword collection_int_add(collection_int *a,dword v) {
    return collection_int_set(a,a->count,v);
}
static void collection_int_pop(collection_int *a) {
    if (a->count) --a->count;
}
static void collection_int_swap(collection_int *a,dword i,dword j) {
    dword v=collection_int_get(a,i);
    collection_int_set(a,i,collection_int_get(a,j));
    collection_int_set(a,j,v);
}
static dword collection_int_len(collection_int *a,dword i) {
    return i<a->count && i+1<a->count ? a->items[i+1]-a->items[i] : 0;
}
static void collection_int_drop(collection_int *a) {
    free(a->items);
    memset(a,0,sizeof(*a));
}

typedef struct { char **items; dword count,capacity; } collection;
static char *collection_get(collection *a,dword pos) {
    return pos<a->count ? a->items[pos] : NULL;
}
static char *collection_get_last(collection *a) {
    return collection_get(a,a->count-1);
}
static char *collection_add(collection *a,const char *s) {
    if (!s) return NULL;
    if (a->count==a->capacity) {
        a->capacity=cmm_capacity(a->capacity,a->count+1);
        a->items=cmm_storage(a->items,a->capacity*sizeof(char *));
    }
    qword n=strlen(s)+1;
    char *copy=cmm_storage(0,n);
    memcpy(copy,s,n);
    a->items[a->count++]=copy;
    return copy;
}
static int collection_get_pos_by_name(collection *a,const char *name) {
    dword i;
    for (i=0;i<a->count;i++) if (!strcmp(a->items[i],name)) return i;
    return -1;
}
static int collection_pop(collection *a) {
    if (!a->count) return 0;
    free(a->items[--a->count]);
    return 1;
}
static void collection_truncate(collection *a,dword n) {
    while (a->count>n) collection_pop(a);
}
static void collection_swap(collection *a,dword i,dword j) {
    if (i<a->count && j<a->count) {
        char *s=a->items[i];
        a->items[i]=a->items[j];
        a->items[j]=s;
    }
}
static void collection_drop(collection *a) {
    collection_truncate(a,0);
    free(a->items);
    memset(a,0,sizeof(*a));
}

/* The array and dictionary have separate key domains. A dictionary entry
   stores a key offset so growing the string pool never invalidates it.
   Copy keys immediately: itoa() overwrites its scratch area on each call. */
typedef struct { dword hash,key; addr value; } CmmSlot;
typedef struct {
    CmmSlot *slots;
    dword capacity,count;
    char *strings;
    dword used,bytes;
} Array, Dictionary;

static CmmSlot *cmm_find(Array *a,dword hash,dword key,const char *name) {
    dword pos=hash&(a->capacity-1);
    for (;;) {
        CmmSlot *s=&a->slots[pos];
        if (!s->hash) return s;
        if (s->hash==hash && (name ? !strcmp(a->strings+s->key,name) : s->key==key)) return s;
        pos=(pos+1)&(a->capacity-1);
    }
}
static byte Array_init(Array *a,dword n) {
    if (a->capacity && n<=a->capacity) return 0;
    dword old=a->capacity,i;
    CmmSlot *prev=a->slots;
    a->capacity=cmm_capacity(256,n);
    qword size=a->capacity*sizeof(CmmSlot);
    a->slots=cmm_storage(0,size);
    memset(a->slots,0,size);
    for (i=0;i<old;++i) {
        CmmSlot *s=&prev[i];
        if (s->hash) {
            dword pos=s->hash&(a->capacity-1);
            while (a->slots[pos].hash) pos=(pos+1)&(a->capacity-1);
            a->slots[pos]=*s;
        }
    }
    free(prev);
    return 255;
}
#define Dictionary_init Array_init
static dword cmm_map_hash(dword key,const char *name) {
    dword hash;
    if (name) {
        hash=2166136261u;
        while (*name) hash=(hash^(byte)*name++)*16777619u;
    } else hash=key*2654435761u;
    return hash?hash:1;
}
static byte cmm_store(Array *a,dword key,const char *name,addr value) {
    if (a->count>=a->capacity/2) Array_init(a,a->capacity*2);
    dword hash=cmm_map_hash(key,name);
    CmmSlot *s=cmm_find(a,hash,key,name);
    if (!s->hash) {
        if (name) {
            qword length=strlen(name)+1;
            if (length>0xffffffffu-a->used) exit(1);
            if (a->used+length>a->bytes) {
                a->bytes=cmm_capacity(a->bytes,a->used+length);
                a->strings=cmm_storage(a->strings,a->bytes);
            }
            key=a->used;
            memcpy(a->strings+key,name,length);
            a->used+=length;
        }
        s->hash=hash;
        s->key=key;
        ++a->count;
    }
    s->value=value;
    return 255;
}
#define Array_set(a,key,v) cmm_store((a),(key),NULL,(dword)(v))
#define Dictionary_set(a,key,v) cmm_store((a),0,(const char *)(key),(addr)(v))
static dword Array_get(Array *a,dword key) {
    if (!a->count) return 0;
    return cmm_find(a,cmm_map_hash(key,NULL),key,NULL)->value;
}
static addr Dictionary_get(Dictionary *a,const char *name) {
    if (!a->count || !name) return 0;
    return cmm_find(a,cmm_map_hash(0,name),0,name)->value;
}
static void Array_drop(Array *a) {
    free(a->slots);
    free(a->strings);
    memset(a,0,sizeof(*a));
}
#define Dictionary_drop Array_drop

/* These helpers are provided by the TinyCC runtime linked into this image.
   SysV passes printf integers and full-width addresses in eight-byte slots. */
extern void __va_start(void *,void *);
extern void *__va_arg(void *,int,int,int);
static void con_printf(const char *fmt,...) {
    qword ap[3];
    __va_start(ap,__builtin_frame_address(0));
    while (fmt && *fmt) {
        const char *begin=fmt;
        while (*fmt && *fmt!='%') ++fmt;
        if (fmt!=begin) con_write_string(begin,fmt-begin);
        if (!*fmt) break;
        ++fmt;
        if (*fmt=='%') { ++fmt; con_write_asciiz("%"); continue; }
        char pad=*fmt=='0' ? '0' : ' ';
        unsigned width=0;
        while (*fmt>='0' && *fmt<='9') {
            if (width<256) width=width*10+*fmt-'0';
            ++fmt;
        }
        if (width>256) width=256;
        if (!*fmt) break;
        char spec=*fmt++,digits[34],*end=digits+sizeof(digits),*p=end;
        const char *out;
        unsigned size,negative=0;
        addr arg=*(addr *)__va_arg(ap,0,8,8);
        if (spec=='s') {
            out=arg ? (const char *)arg : "(null)";
            size=strlen(out);
            pad=' ';
        } else {
            if (spec=='c') *--p=arg;
            else if (spec=='i'||spec=='d'||spec=='u'||spec=='x'||spec=='X') {
                unsigned base=(spec=='x'||spec=='X')?16:10;
                dword value=arg;
                negative=(spec=='d'||spec=='i') && (int)value<0;
                if (negative) value=0-value;
                do {
                    unsigned digit=value%base;
                    *--p=digit<10 ? '0'+digit : (spec=='X'?'A':'a')+digit-10;
                    value/=base;
                } while (value);
            } else { *--p=spec; *--p='%'; }
            out=p;
            size=end-p;
        }
        if (negative && pad=='0') con_write_asciiz("-");
        if (width>size+negative) {
            char padding[256];
            unsigned count=width-size-negative;
            memset(padding,pad,count);
            con_write_string(padding,count);
        }
        if (negative && pad!='0') con_write_asciiz("-");
        con_write_string(out,size);
    }
}

static int con_read(bool block) {
    if (cmm_con.pending>=0) return cmm_con.pending;
    if (cmm_con.flags&CON_WINDOW_CLOSED) return -1;
    if (cmm_con.attached) {
        // TERM delivers UTF-8. Keep an incomplete scalar over nonblocking polls.
        for (;;) {
            byte ch;
            long n=cmm_call(14,0,(addr)&ch,1,!block);
            if (n==-12) return -1;
            if (n!=1) { cmm_con.flags|=CON_WINDOW_CLOSED; return -1; }
            if (cmm_con.remaining && (ch&192)==128) {
                cmm_con.scalar=(cmm_con.scalar<<6)|(ch&63);
                if (--cmm_con.remaining) continue;
                if ((cmm_con.lead==3 && cmm_con.scalar<2048) || cmm_con.lead==4) return cmm_con.pending='?';
                for (int i=0;i<128;i++) if (cmm_cp866[i]==cmm_con.scalar) return cmm_con.pending=128+i;
                return cmm_con.pending='?';
            }
            cmm_con.remaining=0;
            if (ch<128) return cmm_con.pending=ch==10 ? 13 : ch;
            if (ch<194 || ch>244) return cmm_con.pending='?';
            cmm_con.lead=ch<224 ? 2 : ch<240 ? 3 : 4;
            cmm_con.remaining=cmm_con.lead-1;
            cmm_con.scalar=ch&(63>>cmm_con.remaining);
        }
    }
    for (;;) {
        int event=WaitEventTimeout(block ? -1 : 0);
        if (!event && !block) return -1;
        if (event==evButton && GetButtonID()==1) {
            cmm_con.flags|=CON_WINDOW_CLOSED;
            return -1;
        }
        if (event==evReDraw) cmm_con_paint();
        if (event==evKey) {
            int ch=GetKeys(), scan=key_scancode;
            if (!scan || scan>=128) continue;
            if (scan==1) ch=27;
            if (scan==28) ch=13;
            if (scan==14) ch=8;
            return cmm_con.pending=(scan<<8)|ch;
        }
    }
}
static int con_kbhit() { return con_read(false)>=0; }
static int con_getch2() {
    int key=con_read(true);
    cmm_con.pending=-1;
    return key<0 ? 0 : key;
}
static int con_getch() {
    int key=con_getch2();
    if (key && !(key&255)) cmm_con.pending=key>>8;
    return key&255;
}
static addr cmm_gets(char *buf,dword size) {
    if (!buf || size<2) return 0;
    dword used=0;
    buf[0]=0;
    for (;;) {
        int key=con_getch2();
        if (!key) return 0;
        char ch=(char)key;
        if (ch==13) {
            if (used+1<size) buf[used++]=10;
            buf[used]=0;
            con_write_asciiz("\r\n");
            return (addr)buf;
        }
        if (ch==8 || ch==27) {
            while (used) {
                buf[--used]=0;
                con_write_asciiz("\b");
                if (ch==8) break;
            }
        } else if (((byte)ch>=32 || ch==9) && used+1<size) {
            buf[used++]=ch;
            buf[used]=0;
            con_write_string(&ch,1);
        }
    }
}
#define con_gets(dst,n) cmm_gets((char *)(dst),(n))
/* C-- permits both numeric addresses and pointers at these call sites. */
#define WriteText(x,y,style,ink,text) WriteText(x,y,style,ink,(const char *)(text))
static addr cmm_append(char *dst,const char *src,int append) {
    if(!dst || !src) return 0;
    memmove(dst+(append?strlen(dst):0),src,strlen(src)+1);
    return (addr)dst;
}
static addr cmm_append_char(char *dst,char ch) {
    char text[2]={ch,0};
    return cmm_append(dst,text,1);
}
#define strcpy(d,s) cmm_append((char *)(d),(const char *)(s),0)
#define strcat(d,s) cmm_append((char *)(d),(const char *)(s),1)
#define chrcat(d,s) cmm_append_char((char *)(d),s)
#define strlen(s) strlen((const char *)(s))
#define malloc(n) ((addr)malloc(n))
#define free(p) free((void *)(p))
#endif
