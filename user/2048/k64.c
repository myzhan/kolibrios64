/* K64 adapter for programs/games/2048. Build the same original sources
 * under Clang/fasm2 or with the guest command "tcc -I. k64.c -o /game". */
#include <stdlib.h>
#include <string.h>
#include "font.h"

typedef struct { long value,extra; } Result;
extern Result k64_call(long,long,long,long,long);
extern long k64_call6(long,long,long,long,long,long,long);
#define OS(n,a,b,c,d) k64_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define inline static inline
#include "game.h"
#include "config.h"
#undef inline
enum { WIDTH=WND_WIDTH, HEIGHT=WND_HEIGHT-24 };
static unsigned frame[HEIGHT][WIDTH];
static int placed,dirty,pending_key,pending_button,save_failed;
static unsigned random_state;
static config_state previous;
static int have_previous;

static unsigned storage(unsigned,const char *,char *,unsigned);
static void raster_text(char *,const char *,unsigned,unsigned);
static char *decimal(unsigned,char *,int);

// Each inline i386 interrupt has one narrow binding. 66.1 is implicit
// in SYS_READ_KEY; the unused vsync routine needs no separate request.
#define __asm__
#define __volatile__(...) ((void)0)
#define inline static inline
#include "defines.c"
#undef inline
#undef __volatile__
#define __volatile__(...) ret=storage(cfg.func,cfg.name,cfg.data,cfg.size)
#include "config.c"
#undef __volatile__

#define itoa(v,buf,radix) decimal(v,buf,0)
#include "rect.c"
#undef itoa
// paint.c requests only the board and a transient 6x9 glyph mask. Keep
// both buffers alive across animation frames, including repeated restarts.
static unsigned char bitmap[WIDTH*HEIGHT*3];
static unsigned mask[2+10*6*9];
static void *workspace(unsigned n) {
    return n<=sizeof(mask) ? (void *)mask : (void *)bitmap;
}
#define malloc(n) workspace(n)
#define free(p) ((void)0)
#define itoa(v,buf,radix) decimal(v,buf,1)
#define __volatile__(...) raster_text(mem,txt,len,color)
#include "paint.c"
#undef __volatile__
#undef __asm__
#undef malloc
#undef free
#undef itoa
#include "cell.c"

// random_u32 uses RAND_MAX as a divisor. Avoid returning RAND_MAX itself
// so the resulting empty_index subscript can never equal empty_count.
static int next_random(void) {
    random_state=random_state*1664525u+1013904223u;
    return (random_state>>1)%RAND_MAX;
}
#define srand(seed) (random_state=(seed))
#define rand() next_random()
#include "board.c"
#undef rand
#undef srand
#include "game.c"
#define main game_loop
#include "main.c"
#undef main

static unsigned storage(unsigned op,const char *name,char *data,unsigned n) {
    if(n!=72) return 1;
    config_state *st=(config_state *)data;
    if(op==0) {
        long fd=OS(4,name,0,0,0).value;
        if(fd<0) return 1;
        unsigned char file[73];
        long got=OS(5,fd,file,sizeof(file),0).value;
        OS(6,fd,0,0,0);
        if(got!=n) return 1;
        memcpy(st,file,n);
        int any=0;
        for(int i=0;i<16;++i) {
            unsigned v=st->value_map[i];
            if(v && (v<2 || (v&(v-1)))) return 1;
            if(v) any=1;
        }
        previous=*st;
        have_previous=1;
        if(!any) st->score=0;
        if(st->highscore<st->score) st->highscore=st->score;
        return 0;
    }
    if(op!=2) return 1;
    if(have_previous && !memcmp(st,&previous,n)) return 0;
    long status=OS(11,0,name,data,n).value;
    if(status==-3) {
        OS(11,1,"/SYS",0,0);
        OS(11,1,"/SYS/GAMES",0,0);
        status=OS(11,0,name,data,n).value;
    }
    save_failed=status!=0;
    if(!save_failed) { previous=*st; have_previous=1; }
    return save_failed;
}

static char *decimal(unsigned value,char *out,int tile_label) {
    char *p=out;
    // Values beyond 65536 exceed the stock tile's 66-pixel text area.
    if(tile_label && value>99999) {
        unsigned exp=0;
        while(value>1) {++exp;value>>=1;}
        *p++='2'; *p++='^'; value=exp;
    }
    char *first=p;
    do { *p++='0'+value%10;value/=10; } while(value);
    *p=0;
    for(char *end=p-1;first<end;first++,end--) {
        char c=*first;*first=*end;*end=c;
    }
    return out;
}
static void raster_text(char *mem,const char *s,unsigned len,unsigned color) {
    unsigned *dest=(unsigned *)(mem+8);
    for(unsigned i=0;i<len;i++) for(unsigned y=0;y<9;y++) {
        unsigned row=game_font[(unsigned char)s[i]-32][y];
        for(unsigned x=0;x<6;x++) if(row&(1u<<x))
            dest[(y*len+i)*6+x]=0xff000000u|color;
    }
}
static void __menuet__write_text(int x,int y,unsigned color,const char *s,unsigned len) {
    for(unsigned i=0;i<len;i++) for(int j=0;j<9;j++) {
        unsigned row=game_font[(unsigned char)s[i]-32][j];
        for(int k=0;k<6;k++) {
            int dx=x+i*6+k;
            if((row&(1u<<k)) && (unsigned)dx<WIDTH && (unsigned)(y+j)<HEIGHT)
                frame[y+j][dx]=color;
        }
    }
    dirty=1;
}
static void __menuet__bar(int x,int y,int w,int h,unsigned color) {
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) frame[j][i]=color;
    dirty=1;
}
static void __menuet__make_button(int x,int y,int w,int h,int id,unsigned color) {
    __menuet__bar(x,y,w,h,color);
}
static void __menuet__putimage(int x,int y,int w,int h,const char *src) {
    const unsigned char *p=(const unsigned char *)src;
    for(int j=y;j<y+h;++j) for(int i=x;i<x+w;++i,p+=3)
        frame[j][i]=p[0]|(p[1]<<8)|(p[2]<<16);
    dirty=1;
}
static void present(void) {
    k64_call6(1,(long)frame,192,224,WIDTH,HEIGHT,0);
    dirty=0;
}
static void __menuet__get_screen_max(__u16 *w,__u16 *h) {
    long size=OS(13,9,0,0,0).value;
    *w=size; *h=size>>16;
}
static void __menuet__get_process_table(struct process_table_entry *p,int who) {
    p->client_width=WIDTH; p->client_height=HEIGHT;
}
static void define_window(int x,int y,int w,int h,unsigned color,const char *title) {
    if(!placed) {
        OS(13,35,title,strlen(title),0);
        OS(13,31,WIDTH|(HEIGHT<<16),x|(y<<16),0);
        OS(13,72,1,0,0);
        placed=1;
    }
    __menuet__bar(0,0,WIDTH,HEIGHT,color&0xffffff);
}
static void __menuet__window_redraw(int phase) {
    // The stable frame is presented at wait_for_event after game_draw_ui.
}
static unsigned __menuet__getsystemclock(void) { return OS(13,164,0,0,0).value; }
static void __menuet__delay100(unsigned ticks) {
    present();
    OS(15,0,ticks,0,0);
}
static int __menuet__get_button_id(void) { return pending_button; }
static int __menuet__getkey(void) {
    // Dispatch one queued transition. Do not flush later moves which
    // arrived while the preceding slide animation was being painted.
    int scan=pending_key; pending_key=0; return scan;
}
static void finish_move(void) {
    if(!board_has_moves()) { game.over=true; game_draw_ui(); }
    config_state state;
    state.score=board.score;
    state.highscore=board.highscore;
    for(int i=0;i<16;i++) state.value_map[i]=board.tile_map[i].value;
    config_save(&state);
    __menuet__bar(0,348,WIDTH,HEIGHT-348,GAME_BG_COLOR);
    if(save_failed) {
        const char *error="Could not save /SYS/GAMES/2048.DAT";
        __menuet__write_text(65,352,0x776e65,error,strlen(error));
    }
    present();
}
static int __menuet__wait_for_event(void) {
    if(dirty) finish_move();
    for(;;) {
        long e=OS(15,1|2|16|2048,-1,0,0).value;
        pending_button=1;
        if(e<0 || (e&16)) return 3;
        if(e&1) {
            int scan=OS(2,0,0,0,0).extra&255;
            if(scan==1) return 3;
            if(scan==19) { pending_button=NEW_GAME_BUTTON; return 3; }
            if(!game.over && (scan&128)) { pending_key=scan; return 2; }
        }
        if(e&2) {
            Result click=OS(3,0x434c4e54,0,0,0);
            int x=click.value&65535,y=(click.value>>16)&65535;
            rect r=game.reset_button;
            if((click.extra&256) && x>=r.x && x<r.x+r.width && y>=r.y && y<r.y+r.height) {
                pending_button=NEW_GAME_BUTTON;
                return 3;
            }
        }
        if(e&2048) return 1;
    }
}
int main(void) { game_loop(); return 0; }
