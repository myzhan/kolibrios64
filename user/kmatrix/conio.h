// SPDX-License-Identifier: GPL-3.0-or-later
// KMatrix's console.obj calls and the one-argument putc from its original CRT.
#ifndef KMATRIX_CONIO_H
#define KMATRIX_CONIO_H
#include <stdint.h>
#include <time.h>
#include "font.h"

typedef struct { long value, extra; } NativeResult;
extern NativeResult k64_call(long,long,long,long,long);
extern long k64_call6(long,long,long,long,long,long,long);
#define SYS(n,a,b,c,d) k64_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { WINDOW=31, CAPTION=35, FULLSCREEN=28, ACQUIRE_NATIVE=6,
       CLOSE_EVENTS=72, BLIT_X=192, BLIT_Y=224 };
static unsigned width, height, *frame;
static const char *caption;
static int shell, attached, argc_saved;
static char **argv_saved;
static unsigned cursor_x, cursor_y, ink, paper;
int getColorByID(int);

static void allocate_frame(unsigned w, unsigned h) {
    if (w<16 || h<14) exit(1);
    width=w;
    height=h;
    frame=malloc((size_t)w*h*sizeof *frame);
    if (!frame) exit(1);
    SYS(13,CLOSE_EVENTS,1,0,0);
}

// Keep 8x14 graphics and 8x16 console glyphs on the same native backing.
static void glyph(unsigned x, unsigned y, unsigned ch, unsigned color, unsigned rows) {
    if (x>width-8 || y>height-rows || ch<32 || ch>126) return;
    unsigned *p=frame+(size_t)y*width+x;
    const unsigned char *font=video_font[ch-32];
    for (unsigned i=0;i<rows;i++) {
        unsigned bits=font[i];
        for (unsigned j=0;j<8;j++)
            if (bits&(1<<j)) p[j]=color;
            else if (shell) p[j]=paper;
        p+=width;
    }
}

static int con_init(void) {
    attached=SYS(14,2,0,0,0).value==1;
    return 0;
}
static void con_set_title(const char *title) { caption=title; }
static int con_get_cursor_height(void) { return 0; }
static void con_set_cursor_height(int h) { (void)h; }
static void con_set_cursor_pos(unsigned x, unsigned y) {
    cursor_x=x;
    cursor_y=y;
}
static void console_char(unsigned ch) {
    if (cursor_y<25 && cursor_x<80) glyph(cursor_x*8,cursor_y*16,ch,ink,16);
    if (++cursor_x==80) { cursor_x=0; cursor_y++; }
}

static void write_bytes(const char *p, size_t n) {
    if (!attached) return;
    while (n) {
        long written=SYS(14,1,p,n>512?512:n,0).value;
        if (written<=0) exit(1);
        p+=written;
        n-=written;
    }
}
static void write_text(const char *s) { write_bytes(s,strlen(s)); }

// Help and diagnostics run under TERM even if started from Run. Resolve
// the current image at runtime so a freshly compiled copy can do the same.
static void con_exit(int ignored) {
    (void)ignored;
    if (attached || shell) return;
    static char command[4096];
    memcpy(command,"--exec",6);
    unsigned used=6;
    for (int i=0;i<argc_saved;i++) {
        const char *s=argv_saved[i];
        size_t n=strlen(s);
        if (used+n+3>=sizeof command) exit(1);
        command[used++]=' ';
        command[used++]='"';
        memcpy(command+used,s,n);
        used+=n;
        command[used++]='"';
    }
    command[used]=0;
    if (SYS(10,26,"/PROGRAMS/TERM.BIN",command,0).value<0) exit(1);
}

// The two SGR sequences emitted by the shell loop select the palette
// and change the next glyph. Ordinary messages use %s substitutions.
static void console_print(const char *format, long a, long b) {
    if (format[0]==27) {
        if (!strcmp(format,"\033[%d;%dm")) {
            shell=1;
            allocate_frame(640,400);
            if (SYS(13,WINDOW,width|(height<<16),192|(180<<16),0).value) exit(1);
            SYS(13,CAPTION,caption,strlen(caption),0);
            ink=getColorByID(a-30);
            paper=getColorByID(b-40);
        } else if (!strcmp(format,"\033[%dm%c")) {
            ink=getColorByID(a-30);
            console_char(b);
        }
        return;
    }
    const char *begin=format;
    while (*format) {
        if (format[0]=='%' && format[1]=='s') {
            write_bytes(begin,format-begin);
            write_text((const char *)a);
            a=b;
            format+=2;
            begin=format;
        } else format++;
    }
    write_bytes(begin,format-begin);
}
#define KM_PRINT0(f) console_print(f,0,0)
#define KM_PRINT1(f,a) console_print(f,(long)(a),0)
#define KM_PRINT2(f,a,b) console_print(f,(long)(a),(long)(b))
#define KM_PICK(f,a,b,name,...) name
#define printf(...) KM_PICK(__VA_ARGS__,KM_PRINT2,KM_PRINT1,KM_PRINT0)(__VA_ARGS__)
#undef putc
#define putc(c) console_char(c)
#define puts(s) write_text(s)
#endif
