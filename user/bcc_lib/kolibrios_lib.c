// Adapted from programs/bcc32/examples/kolibrios_lib/test.c.
// Keep the original packed results, replacing __stdcall with SysV AMD64.
extern long native_call(long,long,long,long,long);
extern long key_event(void);
extern void present(unsigned,unsigned);
extern void draw_text(unsigned,unsigned,unsigned,const char *);
extern unsigned *frame __attribute__((visibility("hidden")));
extern unsigned frame_w __attribute__((visibility("hidden")));
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

enum { REDRAW_EVENT=1, KEY_EVENT=2, BUTTON_EVENT=3, BUTTON_CLOSE=1, KEY_CODE_ENTER=13 };
struct TSize { unsigned short Height, Width; };
struct TRect { int Left, Top, Right, Bottom; };
struct TKeyboardInput { unsigned char Flag, Code; unsigned short Control; };

static struct TSize GetScreenSize(void) {
    unsigned size=OS(13,9,0,0,0);
    return (struct TSize){size>>16,size&65535};
}

static int WaitEvent(void) {
    long event=OS(15,1|16|2048,-1,0,0);
    if (event<0 || (event&16)) return BUTTON_EVENT;
    return (event&1) ? KEY_EVENT : REDRAW_EVENT;
}

static struct TKeyboardInput GetKey(void) {
    unsigned key=key_event();
    return (struct TKeyboardInput){0,(key&0x8000)?0:key&255,key>>8};
}

static void DrawWindow(struct TRect rect,const char *title,unsigned color) {
    unsigned n=0;
    while (title[n]) n++;
    OS(13,35,title,n,0);
    for (int i=0;i<rect.Right*rect.Bottom;i++) frame[i]=color;
}

static void DrawText(unsigned x,unsigned y,const char *s,unsigned fg,unsigned bg) {
    for (unsigned i=0;s[i];i++)
        for (unsigned row=0;row<16;row++)
            for (unsigned col=0;col<8;col++)
                frame[(y+row)*frame_w+x+8*i+col]=bg;
    draw_text(x,y,fg,s);
}

int example_main(void) {
    struct TSize Screen=GetScreenSize();
    struct TRect Window;
    Window.Right=Screen.Width/3;
    Window.Bottom=Screen.Height/3;
    if (Window.Right<168) Window.Right=168;
    if (Window.Bottom<41) Window.Bottom=41;
    Window.Left=(Screen.Width-Window.Right)/2;
    Window.Top=(Screen.Height-Window.Bottom)/2;
    frame_w=Window.Right;
    long addr=OS(13,57,4L*Window.Right*Window.Bottom,0,0);
    if (addr<=0) return 1;
    frame=(unsigned*)addr;
    if (OS(13,31,Window.Right|(Window.Bottom<<16),Window.Left|(Window.Top<<16),0)<0) return 1;
    OS(13,72,1,0,0);
    for (int event=REDRAW_EVENT;;event=WaitEvent()) {
        switch (event) {
        case BUTTON_EVENT:
            return 0; // Only BUTTON_CLOSE exists in this sample.
        case KEY_EVENT:
            if (GetKey().Code==KEY_CODE_ENTER) return 0;
            break;
        case REDRAW_EVENT:
            DrawWindow(Window,"C with KolibriOS.lib",0x00c0ddee);
            DrawText(8,25,"Press Enter to quit",0,0xffffff);
            present(Window.Right,Window.Bottom);
            break;
        }
    }
}
