/* Native window, clock and signed PCM adapters for Heliothryx. */
extern long helio_call(long,long,long,long,long,long);
extern unsigned long wait_input(unsigned);
extern unsigned long sample_pointer(void);
extern int sample_key(void);
#define OS(n,a,b,c,d,e) helio_call(n,(long)(a),(long)(b),(long)(c),(long)(d),(long)(e))

void rskos_exit(void) { OS(0,0,0,0,0,0); }
static unsigned ticks;
unsigned rskos_get_time(void) { return ticks*10; }

#include "rs-heap.inc.c"

/* The original settings menu uses a single decimal digit and subtracts
   20 pixels for decorations. Account for the native 24 pixel title bar. */
void rskos_get_screen_size(unsigned *w,unsigned *h) {
    unsigned size=OS(13,9,0,0,0,0);
    unsigned width=size&65535,height=size>>16;
    if (width>9*GAME_WIDTH+20) width=9*GAME_WIDTH+20;
    *w=width<GAME_WIDTH+20?GAME_WIDTH+20:width;
    *h=height<GAME_HEIGHT+24?GAME_HEIGHT+20:height-4;
}

void rskos_resize_window(int w,int h) {
    unsigned size=OS(13,9,0,0,0,0);
    int left=(size&65535)-w,top=(int)(size>>16)-h-24;
    left=left<0?0:left>100?100:left;
    top=top<0?0:top>100?100:top;
    if (OS(13,31,w|(h<<16),left|(top<<16),0,0)<0) rskos_exit();
}

/* The generator reserves four bytes per scaled pixel for SYS_BLIT. */
void rskos_draw_area(int x,int y,int w,int h,int scale,unsigned char *data,
                     unsigned char *scratch) {
    unsigned *src=(unsigned *)data,*out=(unsigned *)scratch;
    int stride=w*scale;
    if (scale==1) out=src;
    else if (((Block *)scratch)[-1].size<stride*h*scale*sizeof *out) rskos_exit();
    else for (int row=0;row<h;row++) {
        unsigned *line=out+row*scale*stride;
        for (int col=0;col<w;col++) {
            unsigned pixel=*src++;
            for (int i=0;i<scale;i++) line[col*scale+i]=pixel;
        }
        for (int i=1;i<scale;i++) memcpy(line+i*stride,line,stride*4);
    }
    OS(1,out,192+x,224+y,stride,h*scale);
}

/* Eight explosions plus player, turret, two menu notes, hit, boss and
   music. Keep the source rate for the mixer and output 48 kHz mono. */
typedef struct { short *data; unsigned count,pos,loop; } Voice;
static Voice voices[SOUND_EXPLOSIONS_COUNT+7];
static unsigned voice_count;
void rskos_snd_update_buffer(SNDBUF *id,short *data,unsigned count) {
    voices[*id]=(Voice){data,count,count,0};
}
void rskos_snd_create_buffer(SNDBUF *id,short *data,unsigned count) {
    if (voice_count>=sizeof voices/sizeof voices[0]) rskos_exit();
    *id=voice_count++;
    rskos_snd_update_buffer(id,data,count);
}
void rskos_snd_play(SNDBUF *id,unsigned mode) {
    voices[*id].pos=0;
    voices[*id].loop=mode&SND_MODE_LOOP;
}
void rskos_snd_stop(SNDBUF *id) {
    voices[*id].loop=0;
    voices[*id].pos=voices[*id].count;
}
void rskos_snd_check_loop(SNDBUF *id) {
    if (voices[*id].pos==voices[*id].count) rskos_snd_play(id,SND_MODE_LOOP);
}

static void mix(void) {
    short out[960];
    /* Two 20 ms blocks per game tick at 25 fps. */
    for (int half=0;half<2;half++) {
        unsigned size=0;
        for (unsigned i=0;i<960;i+=3) {
            int v=0;
            for (Voice *p=voices;p<voices+voice_count;p++) {
                if (p->pos>=p->count) continue;
                v+=p->data[p->pos++];
                if (p->loop && p->pos==p->count) p->pos=0;
                size=i+3;
            }
            out[i]=out[i+1]=out[i+2]=v>32767?32767:v<-32768?-32768:v;
        }
        if (!size) break;
        OS(13,61,out,size*2,1,0);
    }
}

static void show_fps(unsigned fps) {
    char title[]="Fps:000 | Heliothryx ";
    title[4]+=(fps/100)%10;
    title[5]+=(fps/10)%10;
    title[6]+=fps%10;
    OS(13,35,title,sizeof title-1,0,0);
}

void helio_main(void) {
    enum { capacity=32*1024*1024 };
    long base=OS(13,57,capacity,0,0,0);
    if (base<=0) return;
    heap=(Block *)base;
    *heap=(Block){NULL,capacity-sizeof(Block),0};
    ticks=wait_input(0)>>32;
    GameInit();
    ticks=wait_input(0)>>32;
    unsigned start=ticks,frames=0;
    show_fps(0);
    for (;;) {
        unsigned deadline=ticks+4;
        GameProcess();
        mix();
        ticks=wait_input(0)>>32;
        frames++;
        if (ticks-start>=100) {
            show_fps(frames*100/(ticks-start));
            frames=0;
            start=ticks;
        }
        do {
            int remain=deadline-ticks;
            unsigned long event=wait_input(remain>0?remain:0);
            ticks=event>>32;
            if (event&1) {
                int key=sample_key();
                if (key&128) GameKeyUp(key&127);
                else GameKeyDown(key);
            }
            /* The stock game is keyboard-only. Consume pending clicks so
               the shared event mask can sleep until the next frame. */
            if (event&2) sample_pointer();
        } while ((int)(deadline-ticks)>0);
    }
}
