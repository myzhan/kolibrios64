// Port of programs/develop/libraries/msgbox/msgbox.asm.
// Keep the original one-dialog-per-module API. The owner may replace
// the record or callbacks while the dialog thread is waiting for input.
#include "msgbox.h"
#include "../inputbox/system.h"
typedef struct {
    Byte *record;
    const char *caption,*message,*buttons[MB_MAX_BUT];
    unsigned count,focus,top,width,height,group;
} Dialog;
typedef struct {
    void (*run)(void *);
    Dialog view;
    Action callbacks[MB_MAX_BUT];
    unsigned generation;
    long tid;
    int closing,locked;
} Module;
static Module state;
static void acquire(void) {
    while(__atomic_exchange_n(&state.locked,1,__ATOMIC_ACQUIRE)) OS(15,0,1,0,0);
}
static void release(void) { __atomic_store_n(&state.locked,0,__ATOMIC_RELEASE); }
static int live(void) { return state.tid>0 && OS(10,36,state.tid,0,0).value>=0; }
static const char *take(const char **p,unsigned *left) {
    const char *s=*p;
    unsigned n=ft_length(s,*left);
    if(n==*left) return 0;
    *left-=n+1;
    *p+=n+1;
    return s;
}
static int layout(Dialog *d,Byte *data,unsigned size) {
    if(!data || size<=MB_TEXT_OFFSET || size>65536) return 0;
    const char *p=(const char*)data+MB_TEXT_OFFSET;
    size-=MB_TEXT_OFFSET;
    d->record=data;
    d->caption=take(&p,&size);
    d->message=take(&p,&size);
    if(!d->caption || !d->message) return 0;
    d->width=300;
    d->top=20;
    unsigned w=18;
    for(const char *s=d->message;*s;s++) {
        if(*s=='\r') { d->top+=10; w=18; }
        else w+=CHAR_WIDTH;
        if(w>d->width) d->width=w;
    }
    d->height=d->top+MB_BUT_HEIGHT+10;
    d->count=d->group=0;
    while(size && *p) {
        if(d->count==MB_MAX_BUT) return 0;
        const char *button=take(&p,&size);
        if(!button) return 0;
        d->buttons[d->count++]=button;
        d->group+=CHAR_WIDTH*(p-button-1)+15;
    }
    if(!size || !d->count) return 0;
    d->group-=5;
    if(d->group+10>d->width) d->width=d->group+10;
    d->focus=*data<=d->count?*data:0;
    unsigned screen=SYS(9,0,0,0);
    return d->width<=(screen&65535) && d->height+24<=(screen>>16);
}
static void mb_text(unsigned x,unsigned y,const char *s,unsigned color) {
    SYS(159,pack(y,x),0x80000000u|(color&0xffffff),s);
}
static int place(Dialog *d) {
    unsigned screen=SYS(9,0,0,0);
    int left=((int)(screen&65535)-d->width)/2;
    int top=((int)(screen>>16)-d->height-24)/2;
    title(d->caption);
    return SYS(31,pack(d->width,d->height),pack(left,top),0)>=0;
}
static unsigned button_width(Dialog *d,unsigned i) {
    return ft_length(d->buttons[i],65536)*CHAR_WIDTH+10;
}
static void draw(Dialog *d) {
    unsigned sc[10];
    if(SYS(120,sc,sizeof(sc),0)!=sizeof(sc)) return;
    rect(0,0,d->width,d->height,sc[5]);
    unsigned y=5;
    const char *p=d->message;
    while(*p) {
        // Terminated native 6x9 calls draw at most 256 characters each.
        char line[257];
        unsigned x=5,n=0;
        while(*p && *p!='\r') {
            line[n++]=*p++;
            if(n==256) { line[n]=0; mb_text(x,y,line,sc[8]); x+=CHAR_WIDTH*n; n=0; }
        }
        line[n]=0;
        if(n) mb_text(x,y,line,sc[8]);
        if(*p) p++;
        y+=10;
    }
    unsigned x=(d->width-d->group)/2;
    for(unsigned i=0;i<d->count;i++) {
        int active=d->focus==i+1;
        unsigned w=button_width(d,i);
        rect(x,d->top,w,MB_BUT_HEIGHT,sc[active?7:6]);
        mb_text(x+5,d->top+5,d->buttons[i],sc[active?6:7]);
        x+=w+5;
    }
}
static int event(Dialog *d,long ev) {
    if(ev<0 || (ev&16)) return 0;
    int changed=ev&2048;
    if(ev&1) {
        unsigned key=OS(2,0,0,0,0).extra;
        if(key==0x1c || key==0x11c) return d->focus;
        if(key==1) return 0;
        if(key==0x14b) d->focus=d->focus>1?d->focus-1:d->count;
        else if(key==0x14d || key==0xf) d->focus=d->focus%d->count+1;
        changed=1;
    }
    if(ev&2) {
        Reply r=OS(3,0x434c4e54,0,0,0);
        unsigned x=(d->width-d->group)/2;
        for(unsigned i=0;i<d->count;i++) {
            unsigned w=button_width(d,i);
            if(pressed(r,x,d->top,w,MB_BUT_HEIGHT)) return i+1;
            x+=w+5;
        }
    }
    if(changed) draw(d);
    return -1;
}
static void worker(void *unused) {
    int attached=SYS(99,14,0,0)>=0;
    if(attached) SYS(72,1,0,0);
    unsigned generation=0;
    for(;;) {
        acquire();
        int choice=0;
        Dialog *d=&state.view;
        if(attached && generation!=state.generation) {
            generation=state.generation;
            attached=place(d);
            if(attached) draw(d);
        }
        if(attached) {
            release();
            long ev=OS(15,2048|16|2|1,5,0,0).value;
            acquire();
            if(generation!=state.generation && !(ev&16)) { release(); continue; }
            choice=event(d,ev);
        }
        if(choice>=0) {
            *d->record=choice;
            state.closing=1;
            Action action=choice?state.callbacks[choice-1]:0;
            release();
            // In the old kernel a callback drew into its parent's context.
            // Detach first to restore that context on the native worker.
            if(attached) SYS(99,15,0,0);
            if(action) action();
            return;
        }
        release();
    }
}
long mb_create_with_callbacks(Byte *data,Entry entry,unsigned size,
                              const Action *actions,unsigned count) {
    if(!entry || count>MB_MAX_BUT || (!actions && count)) return -1;
    acquire();
    if(live() || !layout(&state.view,data,size)) { release(); return -1; }
    for(unsigned i=0;i<MB_MAX_BUT;i++) state.callbacks[i]=i<count?actions[i]:0;
    state.closing=0;
    state.generation=1;
    state.run=worker;
    long tid=OS(10,55,entry,&state,0).value;
    state.tid=tid;
    release();
    return tid;
}
long mb_create(Byte *data,Entry entry,unsigned size) {
    return mb_create_with_callbacks(data,entry,size,0,0);
}
int mb_setfunctions(const Action *actions,unsigned count) {
    if(count>MB_MAX_BUT || (!actions && count)) return -1;
    acquire();
    if(!live() || state.closing) { release(); return -1; }
    for(unsigned i=0;i<MB_MAX_BUT;i++) state.callbacks[i]=i<count?actions[i]:0;
    release();
    return 0;
}
int mb_reinit(Byte *data,unsigned size) {
    Dialog next;
    if(!layout(&next,data,size)) return -1;
    acquire();
    if(!live() || state.closing) { release(); return -1; }
    state.view=next;
    state.generation++;
    release();
    return 0;
}
