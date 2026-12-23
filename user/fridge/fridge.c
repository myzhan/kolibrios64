// Native frontend for programs/games/fridge/fridge.c.
// gen-fridge.py inserts the original C rules and CP866 victory labels.
extern long native_call(long,long,long,long,long),clock_ticks(void);
extern int key_event(void),decode_png(int,long,unsigned *,int,int);
extern unsigned long pointer_state(void);
extern void show_canvas(unsigned *,int,int);
extern const unsigned char *glyphs(void);
static unsigned rng;
static int rand(void) {
    rng=1103515245u*rng+12345;
    return (rng>>16)&32767;
}
#include "rules.h"

enum { W=220,H=220,LEFT=15,TOP=5,SIDE=field_size*button_size,RESTART=99 };
static unsigned tiles[2][button_size*button_size];
static unsigned canvas[W*H];
static int victory;

static int load_tile(const char *path,int id) {
    long fd=native_call(4,(long)path,0,0,0);
    if(fd<0) return 0;
    long length=native_call(7,fd,0,2,0);
    int ok=length>0 && !decode_png(fd,length,tiles[id],button_size,button_size);
    native_call(6,fd,0,0,0);
    return ok;
}

static void rectangle(int x,int y,int w,int h,unsigned color) {
    for(int j=y;j<y+h;j++)
        for(int i=x;i<x+w;i++) canvas[j*W+i]=color;
}
static void text(int x,int y,const char *s) {
    const unsigned char *font=glyphs();
    for(;*s && x+16<=W;s++,x+=16) {
        const unsigned char *p=font+(unsigned char)*s*16;
        for(int j=0;j<16;j++)
            for(int i=0;i<8;i++) if(p[j]&(0x80>>i)) rectangle(x+2*i,y+2*j,2,2,0);
    }
}
static void border(int x,int y,int w,int h,int pressed) {
    unsigned a=pressed?0x555555:0xffffff,b=pressed?0xffffff:0x555555;
    rectangle(x,y,w,1,a);
    rectangle(x,y,1,h,a);
    rectangle(x,y+h-1,w,1,b);
    rectangle(x+w-1,y,1,h,b);
}
static void draw(int pressed) {
    rectangle(0,0,W,H,button_color);
    if(victory) {
        rectangle(60,140,140,37,0x9a9a9a);
        border(60,140,140,37,pressed==RESTART);
#include "labels.h"
    } else {
        for(int row=0;row<field_size;row++) for(int col=0;col<field_size;col++) {
            int x=LEFT+col*button_size,y=TOP+row*button_size;
            const unsigned *p=tiles[field[row][col]];
            for(int j=0;j<button_size;j++)
                for(int i=0;i<button_size;i++) canvas[(y+j)*W+x+i]=*p++;
            if(pressed==(col+1)*10+row+1) border(x,y,button_size,button_size,1);
        }
    }
    show_canvas(canvas,W,H);
}
static int hit(int x,int y) {
    if(victory) return x>=60 && x<200 && y>=140 && y<177 ? RESTART : 0;
    x-=LEFT; y-=TOP;
    if((unsigned)x>=SIDE || (unsigned)y>=SIDE) return 0;
    return (1+x/button_size)*10+1+y/button_size;
}
void fridge_main(void) {
    if(!load_tile("/KOLIBRIOS/GAMES/FRIDGE/H.PNG",0) ||
       !load_tile("/KOLIBRIOS/GAMES/FRIDGE/V.PNG",1)) return;
    rng=(unsigned)clock_ticks()^(unsigned)native_call(13,3,0,0,0);
    int held=0,shown=0;
    draw(0);
    for(;;) {
        long ev=native_call(15,3,held?2:-1,0,0);
        if(ev<0 || ((ev&1) && key_event()>>8==1)) return;
        if(!(ev&2) && !held) continue;
        unsigned long state=pointer_state();
        int id=hit((short)state,(short)(state>>16));
        if(state&(1ul<<40)) held=id;
        if(!(state&(1ul<<32)) && held) {
            if(id==held) {
                if(id==RESTART) {
                    do { SetUp(); } while(FridgeOpened());
                } else rotate(id);
                victory=FridgeOpened();
            }
            held=shown=0;
            draw(0);
        } else if(shown!=(held==id ? held : 0)) {
            shown=held==id ? held : 0;
            draw(shown);
        }
    }
}
