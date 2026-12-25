/* On-demand KTCC window services. All units share the same event queue. */
typedef struct { long value,extra; } Result;
extern Result k64_call(long,long,long,long,long);
extern Result k64_call6(long,long,long,long,long,long,long);
extern unsigned long strlen(const char *);
extern unsigned long clock(void);
extern void exit(int);
#define SYS(op,a,b,c) k64_call(13,op,(long)(a),(long)(b),(long)(c))
static unsigned pair(unsigned hi,unsigned lo) { return hi<<16 | (lo&65535); }
static ksys_pos_t position(unsigned p) {
    ksys_pos_t xy;
    xy.val=pair(p,p>>16);
    return xy;
}
static unsigned mask=7,button,mouse_state;
static int started,painting,placed,mouse_valid;
static ksys_pos_t pointer;
static unsigned left,top,width,height;
static struct Button { unsigned x,y,w,h,id; } buttons[256];
static unsigned count;

/* Layout from common/thread-info.inc. Native addresses must remain 64-bit. */
typedef struct {
    unsigned long pid,cycles,kib,code;
    char name[32];
    int id,state,window,order,events,x,y,w,h,cx,cy,cw,ch,priority;
} ThreadInfo;
typedef char check_info_size[sizeof(ThreadInfo)==120?1:-1];
extern void *memset(void *,int,unsigned long);
int _ksys_thread_info(ksys_thread_t *p,int slot) {
    ThreadInfo t;
    if(!p) return -1;
    Result r=k64_call(10,70,slot,0,(long)&t);
    if(r.value<0) return r.value;
    memset(p,0,sizeof(*p));
    if(!r.extra) { p->slot_state=KSYS_SLOT_STATE_FREE; return r.value; }
    p->slot_num_window_stack=slot==-1?k64_call(10,69,-1,0,0).value:slot;
    p->pos_in_window_stack=t.order;
    p->pid=r.extra;
    p->memstart=t.code;
    p->memused=t.kib?t.kib*1024-1:0;
    p->cpu_usage=t.cycles;
    for(int i=0;i<12 && t.name[i];i++) p->name[i]=t.name[i];
    p->slot_state=t.state==8?KSYS_SLOT_STATE_SUSPENDED:
        t.state==7?KSYS_SLOT_STATE_NORMAL_TERM:t.state>=2?KSYS_SLOT_STATE_WAIT_EVENT:0;
    p->winx_start=t.x; p->winy_start=t.y; p->winx_size=t.w; p->winy_size=t.h;
    p->clientx=t.cx-t.x; p->clienty=t.cy-t.y;
    p->clientwidth=t.cw; p->clientheight=t.ch;
    p->window_state=t.window==4?4:t.window==3?0:t.window;
    p->event_mask=slot==-1?mask:((t.events&1)<<1)|((t.events&2048)>>11)|
        ((t.events&2)?4:0)|((t.events&(2|4|8|512|(1<<26)))?32:0);
    return r.value;
}
void _ksys_draw_number_bg(unsigned n,int x,int y,int len,unsigned color,unsigned bg) {
    k64_call6(13,160,pair(x,y),color,n,0x80000000u|((unsigned)len<<16),bg);
}
void _ksys_draw_number(int n,int x,int y,int len,unsigned color) {
    _ksys_draw_number_bg(n,x,y,len,color,0);
}
ksys_pos_t _ksys_screen_size(void) {
    ksys_pos_t xy=position(SYS(9,0,0,0).value);
    xy.x--; xy.y--;
    return xy;
}
void _ksys_get_system_colors(ksys_colors_table_t *p) { SYS(120,p,sizeof(*p),0); }
unsigned _ksys_get_skin_height(void) { return 24; }
void _ksys_set_window_title(const char *s) {
    unsigned n=s?strlen(s):0;
    SYS(35,s,n>63?63:n,0);
}
static int place(unsigned x,unsigned y,unsigned w,unsigned h) {
    ksys_pos_t size=_ksys_screen_size();
    unsigned sw=size.x+1,sh=size.y+1;
    if(w<128) w=128;
    if(w>sw || !h || sh<=24 || h>sh-24) return 0;
    if(x>sw-w) x=sw-w;
    if(y>sh-h-24) y=sh-h-24;
    return SYS(31,pair(h,w),pair(y,x),0).value>=0;
}
void _ksys_change_window(int x,int y,int w,int h) {
    Result g=SYS(40,0,0,0);
    if(g.value<0) return;
    if(x==-1) x=(unsigned short)g.value;
    if(y==-1) y=(unsigned short)(g.value>>16)-24;
    if(w==-1) w=(unsigned short)g.extra;
    if(h==-1) h=(unsigned short)(g.extra>>16);
    if(place(x,y,w,h)) { left=x; top=y; width=w; height=h; placed=1; }
}
void _ksys_start_draw(void) { painting=1; }
void _ksys_end_draw(void) { painting=0; }
void _ksys_create_window(unsigned x,unsigned y,unsigned w,unsigned h,const char *s,
                         unsigned bg,unsigned style) {
    /* Repaints with unchanged requested geometry must not undo dragging. */
    if(!placed || x!=left || y!=top || w!=width || h!=height) {
        if(!place(x,y,w,h)) { if(!placed) exit(1); return; }
        left=x; top=y; width=w; height=h; placed=1;
    }
    if(painting) count=0;
    if(s) _ksys_set_window_title(s);
    _ksys_draw_bar(0,0,w<128?128:w,h,bg&0xffffff);
}
void _ksys_draw_pixel(unsigned x,unsigned y,unsigned color) { SYS(156,x,y,color); }
void _ksys_draw_bar(unsigned x,unsigned y,unsigned w,unsigned h,unsigned color) {
    if(w && h) SYS(157,pair(x,w),pair(y,h),color);
}
void _ksys_draw_line(int x,int y,int x2,int y2,unsigned color) {
    SYS(158,pair(x,x2),pair(y,y2),color);
}
void _ksys_draw_text(const char *s,unsigned x,unsigned y,unsigned n,unsigned color) {
    if(s) k64_call6(13,159,pair(x,y),color,(long)s,n,0);
}
void _ksys_delete_button(unsigned id) {
    for(unsigned i=0;i<count;i++) if(buttons[i].id==(id&0xffffff)) {
        for(--count;i<count;i++) buttons[i]=buttons[i+1];
        break;
    }
}
void _ksys_define_button(unsigned x,unsigned y,unsigned w,unsigned h,unsigned id,unsigned color) {
    _ksys_delete_button(id);
    if((id&0x80000000u) || !w || !h || count==256) return;
    struct Button *b=&buttons[count++];
    b->x=x; b->y=y; b->w=w; b->h=h; b->id=id&0xffffff;
    if(id&0x40000000) return;
    _ksys_draw_bar(x,y,w,h,color);
    if(!(id&0x20000000)) {
        _ksys_draw_bar(x,y,w,1,0xffffff);
        _ksys_draw_bar(x,y,1,h,0xffffff);
        _ksys_draw_bar(x+w-1,y,1,h,0x808080);
        _ksys_draw_bar(x,y+h-1,w,1,0x808080);
    }
}
unsigned _ksys_get_button(void) { unsigned id=button; button=0; return id; }
unsigned _ksys_set_event_mask(unsigned m) { unsigned old=mask; mask=m; return old; }
ksys_oskey_t _ksys_get_key(void) {
    Result key=k64_call(2,0,0,0,0);
    ksys_oskey_t k;
    k.val=key.extra ? ((key.value&255)<<8)|((key.extra&255)<<16) : 1;
    return k;
}
ksys_pos_t _ksys_get_mouse_pos(int origin) {
    if(origin==KSYS_MOUSE_WINDOW_POS && mouse_valid) return pointer;
    if(origin==KSYS_MOUSE_WINDOW_POS) {
        ksys_pos_t p;
        p.val=SYS(180,0,0,0).value;
        return p;
    }
    return position(SYS(11,0,0,0).value);
}
int _ksys_center_mouse(void) { mouse_valid=0; return SYS(165,0,0,0).value; }
unsigned _ksys_get_mouse_buttons(void) { return SYS(181,0,0,0).extra; }
unsigned _ksys_get_mouse_eventstate(void) { return mouse_valid?mouse_state:SYS(181,0,0,0).value; }
unsigned _ksys_get_mouse_wheels(void) { return SYS(182,0,0,0).value; }
void _ksys_delay(unsigned ticks) { k64_call(10,4,ticks,0,0); }
static unsigned next_event(long timeout) {
    if(!started) {
        started=1;
        SYS(72,1,0,0);
        if(!placed && (mask&1)) return KSYS_EVENT_REDRAW;
    }
    unsigned bits=16;
    if(mask&1) bits|=2048;
    if(mask&2) bits|=1;
    if((mask&4) && count) bits|=2;
    if(mask&32) bits|=2|4|8|512|(1<<26);
    unsigned long begin=clock();
    mouse_valid=0;
    for(;;) {
        long wait=timeout;
        if(timeout>0) {
            unsigned long elapsed=clock()-begin;
            if(elapsed>=(unsigned long)timeout) return 0;
            wait-=elapsed;
        }
        if((mask&32) && (mouse_state&7) && (wait<0 || wait>1)) wait=1;
        long e=k64_call(15,bits,wait,0,0).value;
        if(e<0) exit(1);
        if(e&16) { if(!(mask&4)) exit(0); button=1; return KSYS_EVENT_BUTTON; }
        if(e&2048) return KSYS_EVENT_REDRAW;
        if(e&1) return KSYS_EVENT_KEY;
        if(!e && !((mask&32) && (mouse_state&7))) return 0;
        Result sample=k64_call(3,0x434c4e54,0,0,0);
        pointer=position(sample.value);
        mouse_valid=1;
        unsigned held=(sample.extra&7)|((sample.extra>>8)&7);
        unsigned released=(mouse_state&7)&~held;
        mouse_state=held|(sample.extra&0x700)|(released<<16);
        mouse_state|=SYS(181,0,0,0).value&0x018080f8;
        if(e&512) SYS(102,0,0,0);
        if(e&8) SYS(50,0,0,0);
        if((mask&4) && (sample.extra&256)) {
            for(unsigned i=count;i;i--) {
                struct Button *b=&buttons[i-1];
                if(pointer.x-b->x<b->w && pointer.y-b->y<b->h) {
                    button=b->id; return KSYS_EVENT_BUTTON;
                }
            }
        }
        if((mask&32) && (e || released)) return KSYS_EVENT_MOUSE;
        if(!timeout) return 0;
    }
}
unsigned _ksys_wait_event_timeout(unsigned ticks) { return next_event(ticks); }
unsigned _ksys_check_event(void) { return next_event(0); }
unsigned _ksys_wait_event(void) { return next_event(-1); }
