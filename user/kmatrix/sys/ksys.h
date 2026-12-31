// SPDX-License-Identifier: GPL-3.0-or-later
// KMatrix-specific bindings for the i386 interface in programs/demos/kmatrix.
#ifndef KMATRIX_KSYS_H
#define KMATRIX_KSYS_H
#include <conio.h>
typedef struct { int x,y; } ksys_pos_t;
typedef struct { unsigned code; } ksys_oskey_t;
enum { KSYS_EVENT_NONE, KSYS_EVENT_REDRAW, KSYS_EVENT_KEY,
       KSYS_EVENT_BUTTON, KSYS_EVENT_MOUSE=6 };
enum { KEY=1, MOUSE=2|4|8|(1<<26), CLOSE=16 };
static unsigned mask, pending, scan, redraw, saver;
static long pointer;
static int cursor_hidden;

static void _ksys_debug_puts(const char *s) { SYS(13,39,s,strlen(s),0); }
static void _ksys_exec(const char *path, const char *params) {
    // K64 runs the @SS idle monitor in the desktop.
    if (!strcmp(path,"/sys/@ss") && !*params) SYS(13,125,0,0,0);
}
static ksys_pos_t _ksys_screen_size(void) {
    NativeResult r=SYS(13,FULLSCREEN,ACQUIRE_NATIVE,0,0);
    if (r.value==-2) {
        r=SYS(13,FULLSCREEN,0,0,0);
        r.extra=1024|(768<<16);
    }
    if (r.value) exit(1);
    allocate_frame(r.extra&65535,(r.extra>>16)&65535);
    redraw=1;
    mask=KEY|CLOSE;
    ksys_pos_t size={(int)width-1,(int)height-1};
    return size;
}
static void _ksys_set_event_mask(unsigned events) {
    if ((saver=(events&32)!=0)) {
        mask|=MOUSE;
        // First pointer wait reports the launcher's cursor even at rest.
        SYS(15,1<<26,0,0,0);
        pointer=SYS(13,11,0,0,0).value;
    }
}
// SYS_READ_KEY already returns the make code in RDX. Replace only
// the inline interrupt inside the original _ksys_set_input_mode.
#define asm_inline(...) ((void)mode)
static unsigned _ksys_load_cursor(const char *data, int kind) {
    return data && kind==2;
}
static void _ksys_set_cursor(unsigned id) { cursor_hidden=id!=0; }
static void _ksys_create_window(int x,int y,int w,int h,const char *title,unsigned color,int style) {
    (void)x; (void)y; (void)w; (void)h; (void)color; (void)style;
    SYS(13,CAPTION,title,strlen(title),0);
}
static void _ksys_draw_bar(unsigned x,unsigned y,unsigned w,unsigned h,unsigned color) {
    if (x>=width || y>=height || w>width-x || h>height-y) return;
    unsigned *row=frame+(size_t)y*width+x;
    for (unsigned i=0;i<h;i++) {
        for (unsigned j=0;j<w;j++) row[j]=color;
        row+=width;
    }
}
static void _ksys_draw_text(const char *s,unsigned x,unsigned y,int length,unsigned color) {
    (void)length;
    glyph(x,y,(unsigned char)*s,color&0xffffff,14);
}
static unsigned _ksys_get_button(void) { return 1; }
static ksys_oskey_t _ksys_get_key(void) { ksys_oskey_t key={scan}; return key; }
static int _ksys_check_event(void) {
    if (redraw) { redraw=0; return KSYS_EVENT_REDRAW; }
    for (;;) {
        long events=pending;
        pending=0;
        if (!events) events=SYS(15,mask,0,0,0).value;
        if (events<0 || (events&CLOSE)) return KSYS_EVENT_BUTTON;
        if (saver && ((events&MOUSE) || SYS(13,11,0,0,0).value!=pointer))
            return KSYS_EVENT_MOUSE;
        if (!(events&KEY)) return KSYS_EVENT_NONE;
        scan=SYS(2,0,0,0,0).extra;
        if (scan && !(scan&128)) return KSYS_EVENT_KEY;
    }
}
static void _ksys_delay(unsigned ticks) {
    if (shell) {
        if (k64_call6(1,(long)frame,BLIT_X,BLIT_Y,width,height,0)<0) exit(1);
        mask=KEY|CLOSE;
    } else {
        // Upload complete scanlines, including the final partial stripe.
        for (unsigned y=0;y<height;y+=64) {
            unsigned rows=height-y<64 ? height-y : 64;
            if (k64_call6(13,FULLSCREEN,1,(long)(frame+(size_t)y*width),y,rows,0)) exit(1);
        }
        if (SYS(13,FULLSCREEN,2,!cursor_hidden,0).value) exit(1);
    }
    long events=SYS(15,mask,ticks,0,0).value;
    if (events<0) exit(1);
    pending=events;
    if (shell) {
        int event=_ksys_check_event();
        if (event==KSYS_EVENT_BUTTON || (event==KSYS_EVENT_KEY && scan==1)) exit(0);
    }
}

// Reserve queue storage lazily. Upstream allocates 32 KiB for each
// column but typically touches only the first few pointers in a queue.
static void *km_alloc(size_t bytes) {
    if (bytes<32768) return malloc(bytes);
    long p=SYS(10,92,bytes,0,0).value;
    return p>0 ? (void *)p : 0;
}
#define malloc(n) km_alloc(n)

// Preserve strict validation of the complete numeric options in the K64 port.
static int read_numbers(const char *s,const char *format,void *a,void *b,void *c) {
    unsigned values[3];
    int n=format[2] ? 3 : 1;
    for (int i=0;i<n;i++) {
        unsigned value=0;
        if (*s<'0' || *s>'9') return 0;
        do {
            unsigned digit=*s++-'0';
            if (value>(2147483647u-digit)/10) return 0;
            value=value*10+digit;
        } while (*s>='0' && *s<='9');
        if (i+1<n && *s++!=',') return 0;
        values[i]=value;
    }
    if (*s) return 0;
    if (n==1) *(int *)a=values[0];
    else { *(unsigned *)a=values[0]; *(unsigned *)b=values[1]; *(unsigned *)c=values[2]; }
    return n;
}
#define KM_NUM1(s,f,a) read_numbers(s,f,a,NULL,NULL)
#define KM_NUM3(s,f,a,b,c) read_numbers(s,f,a,b,c)
#define KM_SCAN(s,f,a,b,c,name,...) name
#define sscanf(...) KM_SCAN(__VA_ARGS__,KM_NUM3,invalid,KM_NUM1)(__VA_ARGS__)

int km_source_main(int,char **);
int main(int argc,char **argv) {
    argc_saved=argc;
    argv_saved=argv;
    for (int i=1;i<argc;i++)
        if (!strcmp(argv[i],"turquoise")) argv[i]="turqoise";
    return km_source_main(argc,argv);
}
#define main km_source_main
#endif
