/* Native bindings for the unmodified programs/games/foxhunt/foxhunt.c.
 * Both KTCC and the packaged fasm2 entry return RAX and RDX as one pair. */
#ifndef FOXHUNT_ALL_H
#define FOXHUNT_ALL_H
#include "globals.h"

typedef struct { long value, extra; } NativeResult;
extern NativeResult k64_call(long,long,long,long,long);
extern NativeResult k64_call6(long,long,long,long,long,long,long);
enum {
    EXIT=0, BLIT=1, READ_KEY=2, POLL=3, SYSTEM=13, WAIT=15,
    PLACE=31, TITLE=35, CLOSE_EVENTS=72, DRAW_TEXT=159,
    CLIENT_X=192, CLIENT_Y=224, /* K64 fixed BLIT origin */
    CLIENT=0x434c4e54, LEFT_PRESS=0x100, RIGHT_PRESS=0x200,
    KEY_EVENT=1, CLICK_EVENT=2, AUX_EVENT=4, CLOSE_EVENT=16
};

static unsigned key_code, button_id, mouse_pos, mouse_buttons, event_bits;
static unsigned button_x, button_y, button_w, button_h, new_id;
static struct {
    unsigned width, height;
    unsigned pixels[179*218];
} canvas;

void kol_main(void);
void grid_to_pos(unsigned gx, unsigned gy, unsigned *x, unsigned *y);
int main(void) {
    kol_main();
    return 0;
}

static void kol_exit(void) { k64_call(EXIT,0,0,0,0); }
static unsigned kol_skin_height(void) { return 24; }
static unsigned kol_system_time_get(void) {
    return (unsigned)k64_call(WAIT,0,0,0,0).extra;
}

/* Original system/stdlib.c recurrence, without its int 40h heap calls. */
static unsigned seed_o;
static void srand(unsigned seed) { seed_o=seed; }
static int rand(void) {
    seed_o=seed_o*0x15a4e35u+1;
    return (int)(seed_o>>16);
}

static void strcpy(char *out, const char *s) {
    while ((*out++=*s++)!=0) {}
}
static void strcat(char *out, const char *s) {
    while (*out) out++;
    strcpy(out,s);
}
static void itoa(unsigned n, char *s) {
    char digits[10];
    unsigned i=0;
    do { digits[i++]='0'+n%10; n/=10; } while (n);
    while (i) *s++=digits[--i];
    *s=0;
}

static void kol_paint_start(void) {}
static void kol_wnd_define(unsigned x, unsigned y, unsigned w, unsigned h,
                           unsigned style, unsigned border, const char *title) {
    unsigned i;
    (void)border;
    h-=kol_skin_height();
    if (!w || !h || w>sizeof canvas.pixels/sizeof *canvas.pixels/h) kol_exit();
    if (!canvas.width) {
        if (k64_call(SYSTEM,PLACE,w|(h<<16),x|(y<<16),0).value<0) kol_exit();
        for (i=0;title[i];i++) {}
        k64_call(SYSTEM,TITLE,(long)title,i,0);
        canvas.width=w;
        canvas.height=h;
    }
    for (i=0;i<w*h;i++) canvas.pixels[i]=style&0xffffff;
}
static void kol_btn_define(unsigned x, unsigned y, unsigned w, unsigned h,
                           unsigned id, unsigned color) {
    unsigned i,j;
    button_x=x; button_y=y; button_w=w; button_h=h; new_id=id;
    for (j=y;j<y+h;j++)
        for (i=x;i<x+w;i++) canvas.pixels[j*canvas.width+i]=color;
}
/* The original board uses only horizontal and vertical inclusive lines. */
static void kol_paint_line(unsigned x, unsigned y, unsigned end_x, unsigned end_y,
                           unsigned color) {
    for (;y<=end_y;y++) {
        unsigned i;
        for (i=x;i<=end_x;i++) canvas.pixels[y*canvas.width+i]=color;
    }
}
static void kol_paint_string(unsigned x, unsigned y, const char *s, unsigned color) {
    /* Terminated CP866, original 6x9 glyphs, redirected to the client buffer. */
    k64_call6(SYSTEM,DRAW_TEXT,(x<<16)|y,0x88000000u|(color&0xffffff),
              (long)s,0,(long)&canvas);
}
static void kol_paint_end(void) {
    if (k64_call6(BLIT,(long)canvas.pixels,CLIENT_X,CLIENT_Y,
                  canvas.width,canvas.height,0).value<0) kol_exit();
}

static void kol_event_mask(unsigned mask) {
    event_bits=CLOSE_EVENT;
    if (mask&2) event_bits|=KEY_EVENT;
    if (mask&32) event_bits|=CLICK_EVENT|AUX_EVENT;
    k64_call(SYSTEM,CLOSE_EVENTS,1,0,0);
}
static unsigned kol_key_get(void) { return key_code; }
static unsigned kol_btn_get(void) { return button_id<<8; }
static unsigned kol_mouse_posw(void) { return mouse_pos; }
static unsigned kol_mouse_btn(void) { return mouse_buttons; }

static unsigned kol_event_wait(void) {
    for (;;) {
        long events=k64_call(WAIT,event_bits,-1,0,0).value;
        if (events<0 || (events&CLOSE_EVENT)) { button_id=1; return 3; }
        if (events&KEY_EVENT) {
            NativeResult key=k64_call(READ_KEY,0,0,0,0);
            /* Keep the native keyboard shortcuts as equivalent button events. */
            if (key.extra==1 || key.extra==0x3c) {
                button_id=key.extra==1 ? 1 : new_id;
                return 3;
            }
            key_code=((unsigned)key.value&255)<<8;
            return 2;
        }
        if (events&(CLICK_EVENT|AUX_EVENT)) {
            NativeResult p=k64_call(POLL,CLIENT,0,0,0);
            unsigned bits=(unsigned)p.extra&(LEFT_PRESS|RIGHT_PRESS);
            unsigned x=(unsigned)p.value&65535, y=(unsigned)p.value>>16;
            if (bits!=LEFT_PRESS && bits!=RIGHT_PRESS) continue;
            if (bits==LEFT_PRESS && x-button_x<button_w && y-button_y<button_h) {
                button_id=new_id;
                return 3;
            }
            mouse_pos=(x<<16)|y;
            mouse_buttons=bits>>8;
            return 6;
        }
    }
}
#endif
