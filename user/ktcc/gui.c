/* On-demand KTCC window services. One window and event queue per GUI thread. */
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
extern void k64_worker(void);
extern void *memset(void *,int,unsigned long);
extern void *memmove(void *,const void *,unsigned long);
enum { K64_EV_IPC=65536, K64_EV_BACKGROUND=524288, K64_EV_MOVE=1<<26 };
struct Button { unsigned x,y,w,h,id; };
typedef struct {
    long tid;
    unsigned mask,button,mouse_state,pending_events;
    int started,painting,placed,mouse_valid,attached;
    unsigned key_mode,strict_ascii,pending_key,continuation;
    ksys_pos_t pointer;
    unsigned width,height,count,active;
    struct Button buttons[256];
} Window;
static Window windows[16]; /* PROCESS_THREAD_LIMIT */

long _ksys_get_tid(void) { return k64_call(10,33,0,0,0).value; }
int _ksys_get_thread_slot(long tid) { return k64_call(10,69,tid,0,0).value; }
void _ksys_thread_yield(void) { k64_call(10,4,0,0,0); }
void _ksys_debug_puts(const char *s) {
    if(!s) return;
    unsigned long n=strlen(s);
    while(n) {
        long done=SYS(39,s,n>1024?1024:n,0).value;
        if(done<=0) break;
        s+=done; n-=done;
    }
}
long _ksys_create_thread(void *entry,void *stack_top) {
    if((unsigned long)entry<0x1004000e0UL || (unsigned long)entry>=0x100400000UL+*(const unsigned *)0x100400020UL) return -1;
    long tid=k64_call6(10,55,(long)k64_worker,(long)entry,stack_top?-1:0,(long)stack_top,0).value;
    return tid<0?-1:tid;
}
void _ksys_exit(void) {
    Result self=k64_call(10,1,0,0,0);
    if(self.extra) {
        for(;;) { k64_call(10,3,0,0,0); _ksys_thread_yield(); }
    }
    SYS(82,0,0,0);
    while(k64_call(10,37,self.value,-1,0).value>0) k64_call(10,4,2,0,0);
    exit(0);
}
static Window *current_window(void) {
    Result self=k64_call(10,33,0,0,0);
    Window *v=&windows[self.extra];
    if(v->tid!=self.value) {
        /* A new lifetime may reuse a slot after normal return or termination. */
        memset(v,0,sizeof(*v));
        v->tid=self.value;
        v->mask=7;
        v->attached=!self.extra;
    }
    return v;
}

/* Reading thread information or setting a mask must not create a window.
   Console workers cannot own a desktop window. */
static Window *attach_window(void) {
    Window *v=current_window();
    if(!v->attached) {
        if(SYS(99,14,0,0).value<0) _ksys_exit();
        v->attached=1;
    }
    return v;
}

/* Layout from common/thread-info.inc. Native addresses must remain 64-bit. */
typedef struct {
    unsigned long pid,cycles,kib,code;
    char name[32];
    int id,state,window,order,events,x,y,w,h,cx,cy,cw,ch,priority;
} ThreadInfo;
typedef char check_info_size[sizeof(ThreadInfo)==120?1:-1];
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
    p->event_mask=slot==-1?current_window()->mask:((t.events&1)<<1)|((t.events&2048)>>11)|
        ((t.events&2)?4:0)|((t.events&(2|4|8|512|(1<<26)))?32:0);
    if(t.events&K64_EV_BACKGROUND) p->event_mask|=KSYS_EVM_BACKGROUND;
    if(t.events&K64_EV_IPC) p->event_mask|=KSYS_EVM_IPC;
    for(unsigned i=0;i<16;i++) if(windows[i].tid==r.extra) {
        p->key_input_mode=windows[i].key_mode;
        p->event_mask=windows[i].mask;
    }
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
unsigned _ksys_get_skin_height(void) {
    unsigned x,y,caption;
    /* Original 48.4. The native work area snapshot returns height in R8. */
    __asm__ volatile("mov $13, %%eax; mov $161, %%edi; syscall; .byte 0x44,0x89,0xc1"
                     : "=a"(x), "=d"(y), "=c"(caption) : : "edi","memory");
    return caption;
}
void _ksys_set_window_title(const char *s) {
    unsigned n=s?strlen(s):0;
    SYS(35,s,n>63?63:n,0);
}
static int place(unsigned x,unsigned y,unsigned w,unsigned h) {
    ksys_pos_t size=_ksys_screen_size();
    unsigned sw=size.x+1,sh=size.y+1,caption=_ksys_get_skin_height();
    if(w<128) w=128;
    if(w>sw || !h || sh<=caption || h>sh-caption) return 0;
    if(x>sw-w) x=sw-w;
    if(y>sh-h-caption) y=sh-h-caption;
    return SYS(31,pair(h,w),pair(y,x),0).value>=0;
}
void _ksys_change_window(int x,int y,int w,int h) {
    Window *v=attach_window();
    Result g=SYS(40,0,0,0);
    if(g.value<0) return;
    if(x==-1) x=(unsigned short)g.value;
    if(y==-1) y=(unsigned short)(g.value>>16)-_ksys_get_skin_height();
    if(w==-1) w=(unsigned short)g.extra;
    if(h==-1) h=(unsigned short)(g.extra>>16);
    if(place(x,y,w,h)) { v->width=w<128?128:w; v->height=h; v->placed=1; }
}
static void button_cancel(Window *v);
void _ksys_start_draw(void) {
    current_window()->painting=1;
}
void _ksys_end_draw(void) {
    current_window()->painting=0;
}
void _ksys_create_window(unsigned x,unsigned y,unsigned w,unsigned h,const char *s,
                         unsigned bg,unsigned style) {
    unsigned kind=style&15;
    if(kind>4) return;
    Window *v=attach_window();
    /* Function 0 establishes geometry only once. Repaints after a move or
       function 67 must use the existing client instead of moving it back. */
    if(!v->placed) {
        if(!place(x,y,w,h)) { _ksys_exit(); return; }
        v->width=w<128?128:w; v->height=h; v->placed=1;
    }
    if(v->painting) { button_cancel(v); v->count=0; }
    if(s && (style&0x10)) _ksys_set_window_title(s);
    if(kind!=1 && !(style&0x40))
        _ksys_draw_bar(0,0,v->width,v->height,(bg&0xffffff)|((style&0x80)<<24));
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
/* gui/button.inc draws inclusive endpoints, while the mouse hit rectangle
 * excludes its last row and column. Keep original flag bits until delivery. */
static unsigned button_hit(Window *v) {
    for(unsigned i=v->count;i;i--) {
        struct Button *b=&v->buttons[i-1];
        if(v->pointer.x-b->x<b->w && v->pointer.y-b->y<b->h) return i;
    }
    return 0;
}
static void button_frame(struct Button *b) {
    if(b->id&0x20000000) return;
    int inset=!(b->id&0x40000000);
    int x=b->x+inset, y=b->y+inset;
    int r=b->x+b->w-inset, d=b->y+b->h-inset;
    if(r<=x || d<=y) return;
    _ksys_draw_line(x,y,r,y,0x01000000);
    _ksys_draw_line(x,d,r,d,0x01000000);
    if(d>y+1) {
        _ksys_draw_line(x,y+1,x,d-1,0x01000000);
        _ksys_draw_line(r,y+1,r,d-1,0x01000000);
    }
}
static void button_cancel(Window *v) {
    if(v->active) button_frame(&v->buttons[v->active-1]);
    v->active=0;
}
void _ksys_delete_button(unsigned id) {
    Window *v=current_window();
    unsigned kept=0;
    for(unsigned i=0;i<v->count;i++) {
        struct Button *b=&v->buttons[i];
        if(!((b->id^id)&0xffffff)) {
            if(v->active==i+1) button_cancel(v);
            continue;
        }
        if(kept!=i) v->buttons[kept]=*b;
        if(v->active==i+1) v->active=kept+1;
        ++kept;
    }
    v->count=kept;
}

/* The 3D style limits each channel's slope near black and white.
 * A constant body needs just one rectangle, regardless of its height. */
static unsigned button_slope(unsigned c,unsigned divisor) {
    c&=255;
    unsigned span=2*(c<128?c:256-c);
    return (span>64?64:span)/divisor;
}
static void button_draw(unsigned x,unsigned y,unsigned w,unsigned h,unsigned bg) {
    bg&=0xffffff;
    if(w<3 || h<4) {
        _ksys_draw_bar(x,y,w,h,bg);
        return;
    }
    unsigned style=SYS(123,0,0,0).value;
    unsigned step=0;
    if(style==1 && h<=66) {
        step=(button_slope(bg>>16,h-2)<<16)|(button_slope(bg>>8,h-2)<<8)|button_slope(bg,h-2);
    }
    unsigned color=bg+step*((h-3)/2);
    unsigned half=(color>>1)&0x7f7f7f;
    _ksys_draw_bar(x+1,y,w-1,1,half);
    _ksys_draw_bar(x+1,y+1,w-1,1,half|0x808080);
    if(!step) _ksys_draw_bar(x+1,y+2,w-1,h-3,color);
    else for(unsigned row=2;row<h-1;row++,color-=step)
        _ksys_draw_bar(x+1,y+row,w-1,1,color);
    unsigned quarter=(color>>2)&0x3f3f3f;
    _ksys_draw_bar(x+1,y+h-1,w-1,1,quarter*3);
    _ksys_draw_bar(x+1,y+h,w-1,1,quarter*2);
    half=(bg>>1)&0x7f7f7f;
    _ksys_draw_bar(x,y+1,1,h-1,half);
    _ksys_draw_bar(x+w,y+1,1,h-1,half);
    if(!style) {
        _ksys_draw_bar(x+1,y+1,1,h-2,half|0x808080);
        _ksys_draw_bar(x+w-1,y+2,1,h-3,half+((half>>1)&0x7f7f7f));
    }
}
void _ksys_define_button(unsigned x,unsigned y,unsigned w,unsigned h,unsigned id,unsigned color) {
    if(id&0x80000000u) { _ksys_delete_button(id); return; }
    if(x>=32768 || y>=32768 || !w || !h || w>=32768 || h>=32768) return;
    Window *v=current_window();
    if(v->count==256) return;
    struct Button *b=&v->buttons[v->count++];
    b->x=x; b->y=y; b->w=w; b->h=h; b->id=id;
    if(!(id&0x40000000)) button_draw(x,y,w,h,color);
}
unsigned _ksys_get_button(void) {
    Window *v=current_window();
    unsigned id=v->button; v->button=0; return id; }
unsigned _ksys_set_event_mask(unsigned m) {
    Window *v=current_window();
    unsigned old=v->mask;
    if(!(m&KSYS_EVM_BUTTON)) button_cancel(v);
    v->mask=m; return old; }
void _ksys_set_key_input_mode(ksys_key_input_mode_t mode) {
    Window *v=current_window();
    if(mode!=KSYS_KEY_INPUT_MODE_ASCII && mode!=KSYS_KEY_INPUT_MODE_SCANC) return;
    v->key_mode=mode;
    /* Existing K64 clients (including XD Pascal) use the high byte of
       ordinary events for raw key releases until they select a mode. */
    v->strict_ascii=mode==KSYS_KEY_INPUT_MODE_ASCII;
}
ksys_key_input_mode_t _ksys_get_key_input_mode(void) { return current_window()->key_mode; }

static unsigned read_key(Window *v) {
    long code,scan;
    unsigned mods;
    for(;;) {
        /* SYS_READ_KEY writes R8 only for a hotkey. A sentinel distinguishes
           a normal table entry of 2, even for unmodified hotkeys. KTCC's
           inline assembler needs explicit encodings for mov $-1,%r8d and
           mov %r8d,%ecx (as in the SDL input bridge). */
        __asm__ volatile("mov $2, %%eax; .byte 0x41,0xb8,255,255,255,255; syscall; .byte 0x44,0x89,0xc1"
                         : "=a"(code), "=d"(scan), "=c"(mods) : : "memory");
        if(code==2 && mods!=~0u) return 2|((scan&255)<<8)|((mods&65535)<<16);
        if(!scan) return 1;
        if(v->key_mode==KSYS_KEY_INPUT_MODE_SCANC) {
            /* Native input packs the Set 1 E0 prefix into bit 8. */
            if(scan&256) { v->pending_key=(scan&255)<<8; return 0xe0<<8; }
            return (scan&255)<<8;
        }
        if(!v->strict_ascii || code) return ((code&255)<<8)|((scan&255)<<16);
    }
}
ksys_oskey_t _ksys_get_key(void) {
    Window *v=current_window();
    ksys_oskey_t k;
    if(v->pending_key) {
        k.val=v->pending_key;
        v->pending_key=v->continuation;
        v->continuation=0;
    }
    else k.val=read_key(v);
    return k;
}
ksys_pos_t _ksys_get_mouse_pos(int origin) {
    Window *v=current_window();
    if(origin==KSYS_MOUSE_WINDOW_POS && v->mouse_valid) return v->pointer;
    if(origin==KSYS_MOUSE_WINDOW_POS) {
        ksys_pos_t p;
        p.val=SYS(180,0,0,0).value;
        return p;
    }
    return position(SYS(11,0,0,0).value);
}
int _ksys_center_mouse(void) {
    Window *v=current_window();
    v->mouse_valid=0; return SYS(165,0,0,0).value; }
unsigned _ksys_get_mouse_buttons(void) { return SYS(181,0,0,0).extra; }
unsigned _ksys_get_mouse_eventstate(void) {
    Window *v=current_window();
    return v->mouse_valid?v->mouse_state:SYS(181,0,0,0).value; }
unsigned _ksys_get_mouse_wheels(void) { return SYS(182,0,0,0).value; }
void _ksys_delay(unsigned ticks) { k64_call(10,4,ticks,0,0); }
/* Native queued IPC uses the owning thread's private registration. The
 * runtime keeps no borrowed queue address after the call returns. */
int _ksys_ipc_register(void *area,unsigned long bytes) {
    return k64_call(10,43,(long)area,bytes,0).value;
}
int _ksys_ipc_send(long tid,const void *data,unsigned long bytes) {
    return k64_call(10,44,tid,(long)data,bytes).value;
}
static int ipc_overlap(void *a,unsigned long n,void *b,unsigned long m) {
    unsigned long x=(unsigned long)a, y=(unsigned long)b;
    return n && m && (x<=y ? y-x<n : x-y<m);
}
int _ksys_ipc_receive(void *area,unsigned long bytes,ksys_ipc_msg *msg,unsigned long capacity) {
    typedef struct __attribute__((packed)) { unsigned long tid,length; } Record;
    ksys_ipc_buffer *q=area;
    if(!q || ((unsigned long)q&7) || bytes<25 || bytes>65536 || !msg ||
       ipc_overlap(q,bytes,msg,sizeof(*msg)) || (!msg->data && capacity) ||
       ipc_overlap(q,bytes,msg->data,capacity) ||
       ipc_overlap(msg,sizeof(*msg),msg->data,capacity)) return -1;
    unsigned expected=0;
    if(!__atomic_compare_exchange_n(&q->lock,&expected,1,0,__ATOMIC_ACQUIRE,__ATOMIC_RELAXED))
        return -12;
    unsigned used=q->used;
    int rc=-1;
    if(used==sizeof(*q)) rc=0;
    else if(used<=bytes && used>sizeof(*q)+sizeof(Record)) {
        Record *r=(Record *)q->data;
        unsigned long n=r->length;
        unsigned available=used-sizeof(*q)-sizeof(*r);
        if(n && n<=available) {
            msg->pid=r->tid;
            msg->datalen=n;
            rc=-10;
            if(n<=capacity) {
                unsigned char *data=(unsigned char *)(r+1);
                memmove(msg->data,data,n);
                memmove(q->data,data+n,available-n);
                q->used=sizeof(*q)+available-n;
                rc=n;
            }
        }
    }
    __atomic_store_n(&q->lock,0,__ATOMIC_RELEASE);
    return rc;
}

static unsigned next_event(long timeout) {
    Window *v=current_window();
    /* A worker can receive IPC and desktop updates without a GUI window. */
    if(v->mask&(KSYS_EVM_REDRAW|KSYS_EVM_KEY|KSYS_EVM_BUTTON|KSYS_EVM_MOUSE))
        v=attach_window();
    if(v->attached && !v->started) {
        v->started=1;
        SYS(72,1,0,0);
        if(!v->placed && (v->mask&1)) return KSYS_EVENT_REDRAW;
    }
    unsigned bits=v->attached?16:0;
    if(v->mask&KSYS_EVM_BACKGROUND) bits|=K64_EV_BACKGROUND;
    if(v->mask&KSYS_EVM_IPC) bits|=K64_EV_IPC;
    if(v->mask&1) bits|=2048;
    if(v->mask&2) bits|=1;
    if((v->mask&4) && v->count) bits|=2|4;
    if(v->mask&32) bits|=2|4|8|512|K64_EV_MOVE;
    unsigned long begin=clock();
    v->mouse_valid=0;
    for(;;) {
        /* CheckEvent must keep a key until GetKey consumes it. Clients
           that ignore keys must still be able to close their windows.
           Poll only the close bit here to avoid consuming other events. */
        if(v->pending_key && (v->mask&2)) {
            long event=k64_call(15,16,0,0,0).value;
            if(event<0) _ksys_exit();
            if(!(event&16)) return KSYS_EVENT_KEY;
            if(!(v->mask&4)) _ksys_exit();
            v->button=1;
            return KSYS_EVENT_BUTTON;
        }
        long wait=timeout;
        if(timeout>0) {
            unsigned long elapsed=clock()-begin;
            if(elapsed>=(unsigned long)timeout) return 0;
            wait-=elapsed;
        }
        if((v->active || ((v->mask&32) && (v->mouse_state&7))) && (wait<0 || wait>1)) wait=1;
        int sliced=wait>0x7fffffffL;
        if(sliced) wait=0x7fffffffL;
        if(bits&v->pending_events) wait=0;
        long e=k64_call(15,bits,wait,0,0).value;
        /* No registered queue, including one detached during a wait.
         * Keep the user's mask and continue watching the other events. */
        if(e==-7 && (bits&K64_EV_IPC)) {
            bits&=~K64_EV_IPC;
            continue;
        }
        if(e<0) _ksys_exit();
        /* SYS_WAIT_EVENT may consume several edge notifications at once.
         * Return one original event number per call. IPC stays ready until
         * the receiver drains it, so never latch a stale IPC notification. */
        v->pending_events|=e&(K64_EV_BACKGROUND|K64_EV_MOVE);
        e|=bits&v->pending_events;
        if(!e && sliced) continue;
        if(e&16) { if(!(v->mask&4)) _ksys_exit(); v->button=1; return KSYS_EVENT_BUTTON; }
        if(e&2048) return KSYS_EVENT_REDRAW;
        if(e&1) {
            /* A focus change wakes readers even without a key to release.
               Peek before reporting a key and retain both bytes of E0
               scans for repeated CheckEvent calls until GetKey. */
            unsigned key=read_key(v);
            if(key!=1) {
                v->continuation=v->pending_key;
                v->pending_key=key;
                return KSYS_EVENT_KEY;
            }
            e&=~1;
            if(!e) continue;
        }
        if(e&K64_EV_BACKGROUND) {
            v->pending_events&=~K64_EV_BACKGROUND;
            return KSYS_EVENT_DESKTOP;
        }
        /* Pending IPC must not starve pointer or button input. */
        int ipc=(e&K64_EV_IPC)!=0;
        e&=~K64_EV_IPC;
        if(ipc && !e && !v->active) return KSYS_EVENT_IPC;
        if(!e && !v->active && !((v->mask&32) && (v->mouse_state&7))) return 0;
        if(e&K64_EV_MOVE) v->pending_events&=~K64_EV_MOVE;
        Result sample=k64_call(3,0x434c4e54,0,0,0);
        v->pointer=position(sample.value);
        v->mouse_valid=1;
        unsigned held=(sample.extra&7)|((sample.extra>>8)&7);
        unsigned released=(v->mouse_state&7)&~held;
        v->mouse_state=held|(sample.extra&0x700)|(released<<16);
        Result buttons=SYS(181,0,0,0);
        v->mouse_state|=buttons.value&0x018080f8;
        if(e&512) SYS(102,0,0,0);
        if(e&8) SYS(50,0,0,0);
        /* Like gui/mouse.inc, dispatch on release over the pressed
           rectangle. Keep auxiliary presses as mouse input for clients
           that request it, including XD Pascal's button adapter. */
        unsigned presses=(v->mask&KSYS_EVM_MOUSE)?0x100:0x700;
        if(!v->active && (v->mask&KSYS_EVM_BUTTON) && (sample.extra&presses)) {
            v->active=button_hit(v);
            if(v->active) button_frame(&v->buttons[v->active-1]);
        } else if(v->active && !(buttons.extra&7)) {
            unsigned active=v->active;
            button_cancel(v);
            if(active==button_hit(v)) {
                unsigned id=v->buttons[active-1].id&0xffffff;
                if(id==0xffff) SYS(15,1,0,0);
                else { v->button=id; return KSYS_EVENT_BUTTON; }
            }
        }
        /* Presses owned by a system button are consumed by the button
           handler. A second mouse event can cause the client to redraw
           and discard the pressed button before the pointer is released. */
        if(!v->active && (v->mask&32) && (e || released)) return KSYS_EVENT_MOUSE;
        if(ipc) return KSYS_EVENT_IPC;
        if(!timeout) return 0;
    }
}
unsigned _ksys_wait_event_timeout(unsigned ticks) { return next_event(ticks); }
unsigned _ksys_check_event(void) { return next_event(0); }
unsigned _ksys_wait_event(void) { return next_event(-1); }
