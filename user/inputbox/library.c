// Native port of programs/develop/libraries/InputBox/InputBox.asm.
// A modal invocation shares memory with its caller but owns its thread,
// window, event queue and edit field. Cancel returns the default value.
#include "inputbox.h"
#include "system.h"
enum { HEIGHT=90, TITLE=24, MARGIN=8 };
static char prompt[1000];
static unsigned cells;
#define NAME_CELLS cells
#include "edit-line.h"
extern Word text_key_event(void);
static int busy;
typedef struct Dialog {
    void (*worker)(struct Dialog *);
    const char *caption,*message,*initial;
    int x,y,w;
    volatile int accepted;
} Dialog;

static int fit(int v,int limit) { return v<0?0:v>limit?limit:v; }
static void position(Dialog *d,unsigned flags) {
    unsigned size=SYS(9,0,0,0);
    int width=size&65535, height=size>>16;
    d->w=width/4;
    if(d->w<256) d->w=256;
    d->x=width/2; d->y=height/2;
    if(flags&IBF_PARENT_REL) {
        Reply p=OS(13,40,0,0,0);
        if(p.value>=0) {
            d->x=(p.value&65535)+(p.extra&65535)/2;
            d->y=(p.value>>16)+((int)(p.extra>>16)-TITLE)/2;
        }
    } else if(!(flags&IBF_SCREEN_REL)) {
        unsigned point=SYS(11,0,0,0);
        d->x=point&65535; d->y=point>>16;
    }
    d->x=fit(d->x-d->w/2,width-d->w);
    d->y=fit(d->y-(HEIGHT+TITLE)/2,height-HEIGHT-TITLE);
}
static void field(Dialog *d) {
    unsigned col=caret_column(),left;
    unsigned n=selection_columns(&left);
    char visible[1001];
    clipped(visible,prompt+view_start,NAME_CELLS);
    rect(8,31,d->w-16,24,edit_error?0xc03030:0x466681);
    rect(9,32,d->w-18,22,0xffffff);
    if(n) rect(12+8*left,35,8*n,16,0xaccfea);
    text(12,35,visible,0);
    rect(12+8*col,34,1,18,0x202020);
}
static void draw(Dialog *d) {
    rect(0,0,d->w,HEIGHT,0xe8edf1);
    text(MARGIN,MARGIN,d->message,0);
    rect(d->w-144,60,64,24,0x9fbad2);
    rect(d->w-72,60,64,24,0xb9c9d8);
    text(d->w-120,64,"OK",0);
    text(d->w-64,64,"Cancel",0);
    field(d);
}
static void input_worker(Dialog *d) {
    if(SYS(99,14,0,0)<0) return; // WINDOW_ATTACH
    SYS(72,1,0,0);
    title(d->caption);
    if(SYS(31,pack(d->w,HEIGHT),pack(d->x,d->y),0)<0) return;
    cells=(d->w-32)/8;
    if(cells>255) cells=255;
    begin_edit(d->initial,0);
    draw(d);
    for(;;) {
        long ev=OS(15,2048|16|2|1,-1,0,0).value;
        if(ev<0 || (ev&16)) break;
        if(ev&2048) draw(d);
        if(ev&2) {
            Reply r=OS(3,0x434c4e54,0,0,0);
            if(pressed(r,d->w-144,60,64,24)) { d->accepted=1; return; }
            if(pressed(r,d->w-72,60,64,24)) break;
            if(pressed(r,8,31,d->w-16,24)) {
                place_caret(((r.value&65535)-8)/8);
                field(d);
            }
        }
        if(ev&1) {
            Word k=text_key_event();
            unsigned raw=k>>32;
            if(raw==0x1c || raw==0x11c) { d->accepted=1; return; }
            if(raw==1) break;
            unsigned mods=OS(13,41,0,0,0).extra;
            if(!((mods&4) && name_shortcut(raw)) && !((mods&3) && move_editor(raw,1)))
                edit_name(raw,(unsigned)k);
            field(d);
        }
    }
    d->accepted=0;
}

// a2i from InputBox.asm, using a native 64-bit accumulator. Preserve the
// low bytes for short numeric destinations and report the original errors.
static unsigned result(void *dest,unsigned capacity,const char *s,unsigned flags) {
    unsigned char *out=dest;
    if(flags&IBF_NUMBER) {
        Word n=0;
        int negative=*s=='-';
        s+=negative;
        while(*s>='0' && *s<='9') {
            unsigned digit=*s++-'0';
            if(n>(~0ul-digit)/10) return IBE_NUMBER_OVERFLOW;
            n=n*10+digit;
        }
        if(negative) n=0-n;
        for(unsigned i=0;i<capacity && i<8;i++) { out[i]=n; n>>=8; }
        return n?IBE_RESULT_TOO_LONG:IBE_NO_ERROR;
    }
    unsigned n=ft_length(s,1000),end=n;
    if(n>=capacity) {
        end=capacity-1;
        while(end && ((unsigned char)s[end]&192)==128) end--;
    }
    for(unsigned i=0;i<end;i++) out[i]=s[i];
    out[end]=0;
    return end<n?IBE_RESULT_TOO_LONG:IBE_NO_ERROR;
}
unsigned InputBox(void *buffer,const char *caption,const char *message,const char *initial,
                  unsigned flags,unsigned capacity,RedrawProc redraw,ThreadEntry entry) {
    if(!entry || !buffer || !caption || !message || !initial) return IBE_UNAVAILABLE;
    if(!capacity || ft_length(initial,1000)==1000) return IBE_RESULT_TOO_LONG;
    if(__atomic_exchange_n(&busy,1,__ATOMIC_ACQUIRE)) return IBE_UNAVAILABLE;
    Dialog d;
    d.worker=input_worker;
    d.caption=caption; d.message=message; d.initial=initial; d.accepted=-1;
    position(&d,flags);
    long tid=OS(10,55,entry,&d,0).value;
    unsigned status=IBE_UNAVAILABLE;
    if(tid>0) {
        // Retain the invocation and its module until the worker has exited.
        while(OS(10,36,tid,0,0).value>=0) {
            long ev=OS(15,2048|2|1,3,0,0).value;
            if(ev&2048 && redraw) redraw();
            if(ev&2) OS(3,0x434c4e54,0,0,0);
            if(ev&1) OS(2,0,0,0,0);
            if(ev&3) SYS(99,4,tid,0);
        }
        SYS(99,4,0,0);
        if(d.accepted>=0) status=result(buffer,capacity,d.accepted?prompt:initial,flags);
    }
    __atomic_store_n(&busy,0,__ATOMIC_RELEASE);
    return status;
}
