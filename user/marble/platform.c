/* Native window, clock, FAT32 and signed PCM adapters for Marble Match 3. */
extern long marble_call(long,long,long,long,long,long);
extern long load_bounded(const char *,void *,unsigned long);
extern unsigned long wait_input(unsigned);
extern unsigned long sample_pointer(void);
extern int sample_key(void);
#define OS(n,a,b,c,d,e) marble_call(n,(long)(a),(long)(b),(long)(c),(long)(d),(long)(e))

void rskos_exit(void) { OS(0,0,0,0,0,0); }
static unsigned ticks;
unsigned get_time(void) { return ticks*10; }

/* The procedural texture and audio builders release their scratch planes
   between stages. Keep allocations aligned and coalesce adjacent holes. */
typedef struct Block { struct Block *next; unsigned size, used; } Block;
static Block *heap;
void *malloc(unsigned n) {
    n=(n+15)&~15u;
    for (Block *b=heap;b;b=b->next) {
        if (b->used) continue;
        while (b->next && !b->next->used) {
            b->size+=sizeof(Block)+b->next->size;
            b->next=b->next->next;
        }
        if (b->size<n) continue;
        if (b->size>n+sizeof(Block)) {
            Block *tail=(Block *)((char *)(b+1)+n);
            *tail=(Block){b->next,b->size-n-sizeof(Block),0};
            b->next=tail;
            b->size=n;
        }
        b->used=1;
        return memset(b+1,0,b->size);
    }
    rskos_exit();
    return NULL;
}
void free(void *p) { if (p) ((Block *)p)[-1].used=0; }

int rskos_file_load(char *path,unsigned char *data,int length) {
    path="/MARBLE.DAT";
    int score;
    if (load_bounded(path,&score,4)!=4 || score<0) return -1;
    memcpy(data,&score,4);
    return 0;
}
int rskos_file_save(char *path,unsigned char *data,int length) {
    path="/MARBLE.DAT";
    if (OS(11,6,path,0,0,0)<0) return -1;
    if (OS(11,7,data,length,0,0)>=0 && OS(11,8,0,0,0,0)>=0) return 0;
    OS(11,9,0,0,0,0);
    return -1;
}

static unsigned pixels[512*512];
void rskos_draw_area(int x,int y,int w,int h,int scale,unsigned char *data,
                     unsigned char *scratch,int format) {
    memcpy(pixels,data,sizeof pixels);
    OS(1,pixels,192,224,512,512);
}

/* Stock sounds are mono 16 kHz. Mix overlapping effects, expanding each
   sample to three 48 kHz frames. One video frame spans 1920 PCM frames. */
typedef struct { short *data; unsigned count,pos; } Voice;
static Voice voices[SOUND_EXPLOSION_COUNT+3];
static unsigned voice_count;
void rskos_snd_update_buffer(SNDBUF *id,short *data,unsigned count) {
    voices[*id]=(Voice){data,count,count*3};
}
void rskos_snd_create_buffer(SNDBUF *id,short *data,unsigned count) {
    *id=voice_count++;
    rskos_snd_update_buffer(id,data,count);
}
void rskos_snd_play(SNDBUF *id,unsigned mode) { voices[*id].pos=0; }
void rskos_snd_stop(SNDBUF *id) { voices[*id].pos=voices[*id].count*3; }
static void mix(void) {
    short out[960];
    for (int half=0;half<2;half++) {
        unsigned size=0;
        for (unsigned i=0;i<960;i++) {
            int v=0;
            for (Voice *p=voices;p<voices+voice_count;p++)
                if (p->pos+i<p->count*3) {
                    v+=p->data[(p->pos+i)/3];
                    size=i+1;
                }
            out[i]=v>32767?32767:v<-32768?-32768:v;
        }
        if (!size) break;
        OS(13,61,out,size*2,1,0);
        for (Voice *p=voices;p<voices+voice_count;p++)
            if (p->pos<p->count*3) p->pos+=size;
    }
}
void marble_main(void) {
    enum { capacity=24*1024*1024 };
    long base=OS(13,57,capacity,0,0,0);
    if (base<=0) return;
    heap=(Block *)base;
    *heap=(Block){NULL,capacity-sizeof(Block),0};
    GameInit();
    ticks=wait_input(0)>>32;
    for (;;) {
        unsigned deadline=ticks+4;
        GameProcess();
        mix();
        ticks=wait_input(0)>>32;
        do {
            int remain=deadline-ticks;
            unsigned long event=wait_input(remain>0?remain:0);
            ticks=event>>32;
            if (event&1) {
                int key=sample_key();
                if (key==1 && game.status==STATUS_MENU) return;
                if (key&128) GameKeyUp(key&127);
                else GameKeyDown(key,1);
            }
            if (event&2) {
                unsigned long p=sample_pointer();
                if ((p>>32)&256) GameMouseDown(p&65535,(p>>16)&65535);
            }
        } while ((int)(deadline-ticks)>0);
    }
}
