// Native adaptation of libGUI by andrew_programmer (2009).
#include "gui.h"
extern long native_call(long,long,long,long,long);
extern unsigned long pointer_event(void);
extern void blit(void *,int,int);
extern void text_to(void *,unsigned,unsigned,const char *);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
typedef struct { int w,h; unsigned pixels[]; } Surface;
enum { WINDOW, BUTTON, LABEL, BAR, HORIZ, VERT, PANEL, BITMAP };
struct Hook {
    Hook *next;
    int type,blocked,period;
    long due;
    Callback callback;
    Idle timer;
    Event event;
    void *data;
};
struct Control {
    Control *parent,*next,*first,*focus,*hover,*pressed;
    Rect r;
    int kind,background,quit,dirty;
    unsigned fg,bg;
    const char *text;
    unsigned char *font;
    Hook *hooks;
    Idle idle;
    void *data;
    float value,size,step;
    int pulse,offset,bpp;
    long due;
    Surface *screen;
    unsigned char pixels[];
};
static void *alloc(long n) {
    long p=OS(10,48,n,0,0);
    if(p<=0) return 0;
    for(long i=0;i<n;i++) ((unsigned char *)p)[i]=0;
    return (void *)p;
}
static void release(void *p) { if(p) OS(10,49,p,0,0); }
static long ticks(void) { return OS(13,164,0,0,0)/10000000; }
static int valid(int n) { return n>0 && n<=4096; }
static int length(const char *s) { int n=0; if(s) while(n<512 && s[n]) n++; return n; }
static float unit(float f) { return f>0 ? (f<1 ? f : 1) : 0; }
static Control *root(Control *c) { while(c && c->parent) c=c->parent; return c; }
static Control *make(int kind,const Rect *r,int bytes) {
    if(!r || !valid(r->w) || !valid(r->h)) return 0;
    Control *c=alloc(sizeof(Control)+(long)bytes*r->w*r->h);
    if(c) { c->kind=kind; c->r=*r; c->bpp=bytes; c->fg=0x172838; c->dirty=1; }
    return c;
}
unsigned LibGUIversion(void) { return 91025; }
int InitLibGUI(void) { return OS(13,72,1,0,0)<0; }
Control *CreateWindow(void) { return make(WINDOW,&(Rect){0,0,320,200},0); }
Control *CreateButtonWithText(const Rect *r,const char *s) {
    Control *c=make(BUTTON,r,0);
    if(c) c->text=s;
    return c;
}
Control *CreateButton(const Rect *r) { return CreateButtonWithText(r,0); }
Control *CreateText(const Text *t) {
    if(!t || !t->text) return 0;
    int w=length(t->text)*8;
    Control *c=make(LABEL,&(Rect){t->x,t->y,w?w:1,16},0);
    if(c) {
        c->text=t->text; c->font=t->font; c->fg=t->fg;
        c->bg=t->bg; c->background=t->background;
    }
    return c;
}
void TextBackgroundOn(Control *c) { if(c) c->background=1; }
void TextBackgroundOff(Control *c) { if(c) c->background=0; }
Control *CreateImage(const Image *i) {
    if(!i || (i->bits!=24 && i->bits!=32)) return 0;
    return make(BITMAP,&i->rect,i->bits/8);
}
Control *CreateProgressBar(const Progress *p) {
    Control *c=p?make(BAR,&p->rect,0):0;
    if(c) c->value=unit(p->progress);
    return c;
}
void SetProgressBarPulse(Control *c,int n) { if(c) { c->pulse=n>0?n:0; c->due=ticks()+c->pulse; } }
void ProgressBarSetText(Control *c,const char *s) { if(c) c->text=s; }
const char *ProgressBarGetText(Control *c) { return c?c->text:0; }
static Control *scroll(const Scroll *s,int kind) {
    Control *c=s?make(kind,&s->rect,0):0;
    if(c) { c->value=unit(s->pos); c->size=unit(s->size); c->step=unit(s->step); }
    return c;
}
Control *CreateHorizontalScrollBar(const Scroll *s) { return scroll(s,HORIZ); }
Control *CreateVerticalScrollBar(const Scroll *s) { return scroll(s,VERT); }
Control *CreateScrolledWindow(const Rect *r) { return make(PANEL,r,0); }
void PackControls(Control *p,Control *c) {
    if(!p || !c || c->parent || c->kind==WINDOW || root(p)==c) return;
    Control **link=&p->first;
    while(*link) link=&(*link)->next;
    *link=c; c->parent=p; root(p)->dirty=1;
}
void ScrolledWindowPackControls(Control *p,Control *c) { if(p && p->kind==PANEL) PackControls(p,c); }
void SetControlSizeRequest(Control *c,int x,int y) {
    if(c && valid(x) && valid(y) && c->kind!=BITMAP && !c->screen) {
        c->r.w=x; c->r.h=y; root(c)->dirty=1;
    }
}
void SetWindowSizeRequest(Control *c,int x,int y) { SetControlSizeRequest(c,x,y); }
int GetControlSizeX(Control *c) { return c?c->r.w:0; }
int GetControlSizeY(Control *c) { return c?c->r.h:0; }
int GetControlPositionX(Control *c) { return c?c->r.x:0; }
int GetControlPositionY(Control *c) { return c?c->r.y:0; }
void SetControlNewPosition(Control *c,int x,int y) { if(c) { c->r.x=x; c->r.y=y; root(c)->dirty=1; } }
Control *SetFocuse(Control *c) {
    Control *w=root(c);
    if(!w) return 0;
    Control *old=w->focus; w->focus=c; w->dirty=1; return old;
}
void DestroyControl(Control *c) {
    if(!c) return;
    if(c->screen && !c->parent) { c->quit=1; return; }
    while(c->first) DestroyControl(c->first);
    if(c->parent) {
        Control *w=root(c),**link=&c->parent->first;
        if(w->focus==c) w->focus=0;
        if(w->hover==c) w->hover=0;
        if(w->pressed==c) w->pressed=0;
        while(*link!=c) link=&(*link)->next;
        *link=c->next; w->dirty=1;
    }
    while(c->hooks) { Hook *h=c->hooks; c->hooks=h->next; release(h); }
    release(c);
}
void QuitLibGUI(Control *w) { if(w) w->quit=1; }
static Hook *hook_add(Control *c,int type,void *data) {
    if(!c) return 0;
    Hook *h=alloc(sizeof(Hook));
    if(h) { h->type=type; h->data=data; h->next=c->hooks; c->hooks=h; }
    return h;
}
Hook *SetCallbackFunction(Control *c,int type,Callback fn,void *data) {
    Hook *h=fn?hook_add(c,type,data):0;
    if(h) h->callback=fn;
    return h;
}
void BlockCallbackFunction(Control *c,Hook *h) { if(c && h) h->blocked=1; }
void UnblockCallbackFunction(Control *c,Hook *h) { if(c && h) h->blocked=0; }
void SetIDL_Function(Control *c,Idle fn,void *data) { if(c) { c->idle=fn; c->data=data; } }
void DestroyIDL_Function(Control *c) { SetIDL_Function(c,0,0); }
Hook *SetTimerCallbackForFunction(Control *c,int period,Idle fn,void *data) {
    Hook *h=fn && period>0?hook_add(c,9,data):0;
    if(h) { h->timer=fn; h->period=period; h->due=ticks()+period; }
    return h;
}
void DestroyTimerCallbackForFunction(Hook *h) { if(h) h->timer=0; }
Hook *SetCallbackFunctionForEvent(Control *c,int type,Event fn,void *data) {
    Hook *h=fn?hook_add(c,type,data):0;
    if(h) h->event=fn;
    return h;
}
void DestroyCallbackFunctionForEvent(Hook *h) { if(h) h->event=0; }
static void gui_emit(Control *c,int type) {
    if(c) for(Hook *h=c->hooks;h;h=h->next)
        if(h->callback && !h->blocked && h->type==type) { h->callback(c,h->data); return; }
}
unsigned char *LoadFont(const char *name) {
    if(!name) return 0;
    if(name[0]=='C' && name[1]=='H' && name[2]=='A' && name[3]=='R' &&
       name[4]=='.' && name[5]=='M' && name[6]=='T' && !name[7]) name="/SYS/FONTS/FONT01.KSF";
    long fd=OS(4,name,0,0,0);
    if(fd<0) return 0;
    unsigned header[4];
    unsigned char *p=0;
    if(OS(5,fd,header,16,0)==16 && header[0]==0x3130666b && header[1]==0x80010 &&
       header[2]>=16 && OS(7,fd,header[2],0,0)==header[2]) {
        p=alloc(4096);
        if(p && OS(5,fd,p,4096,0)!=4096) { release(p); p=0; }
    }
    OS(6,fd,0,0,0);
    return p;
}
void FreeFont(unsigned char *p) { release(p); }
static void box(Surface *s,int x,int y,int w,int h,unsigned color) {
    for(int j=0;j<h && y+j<s->h;j++) if(y+j>=0)
        for(int i=0;i<w && x+i<s->w;i++) if(x+i>=0)
            s->pixels[(y+j)*s->w+x+i]=color;
}
static void draw(Control *win,Control *c,int left,int top) {
    Surface *s=win->screen;
    int x=left+c->r.x,y=top+c->r.y,w=c->r.w,h=c->r.h;
    if(x>=s->w || y>=s->h || x<=-w || y<=-h) return;
    if(c->kind==BUTTON) {
        box(s,x,y,w,h,win->focus==c?0x0055aa:0x78899a);
        box(s,x+1,y+1,w-2,h-2,win->pressed==c?0x88badb:win->hover==c?0xd1edff:0xffffff);
    } else if(c->kind==BAR || c->kind==HORIZ || c->kind==VERT) {
        box(s,x,y,w,h,0xc9d4db);
        if(c->kind==BAR) box(s,x,y,w*c->value,h,0x46acc9);
        else if(c->kind==HORIZ) box(s,x+w*(1-c->size)*c->value,y,w*c->size,h,0x597d99);
        else box(s,x,y+h*(1-c->size)*c->value,w,h*c->size,0x597d99);
    } else if(c->kind==PANEL || c->background) box(s,x,y,w,h,c->bg);
    else if(c->kind==BITMAP) {
        for(int j=0;j<h;j++) for(int i=0;i<w;i++) {
            unsigned char *p=c->pixels+(j*w+i)*c->bpp;
            box(s,x+i,y+j,1,1,p[0]|p[1]<<8|p[2]<<16);
        }
    }
    if(c->text) {
        int a=x,b=y;
        if(c->kind!=LABEL) { a+=(w-8*length(c->text))/2; b+=(h-16)/2; }
        if(c->font) {
            for(int i=0;i<length(c->text);i++) for(int j=0;j<16;j++)
                for(int k=0;k<8;k++) if(c->font[16*(unsigned char)c->text[i]+j]&(128>>k))
                    box(s,a+8*i+k,b+j,1,1,c->fg);
        } else if(a>=0 && b>=0) text_to(s,(unsigned)a<<16|b,c->fg|0x88000000u,c->text);
    }
    for(Control *child=c->first;child;child=child->next) draw(win,child,x,y-c->offset);
}
void RedrawControl(Control *c) {
    Control *w=root(c);
    if(!w) return;
    w->dirty=1;
    Surface *s=w->screen;
    if(!s) return;
    box(s,0,0,s->w,s->h,0xeaf0f4);
    for(Control *p=w->first;p;p=p->next) draw(w,p,0,0);
    blit(s->pixels,s->w,s->h);
    w->dirty=0;
}
void SpecialRedrawControl(Control *c) { RedrawControl(c); }
static Control *hit(Control *c,int x,int y,int *pos) {
    Control *found=0;
    for(Control *p=c->first;p;p=p->next) {
        int a=x-p->r.x,b=y-p->r.y;
        if((unsigned)a>=(unsigned)p->r.w || (unsigned)b>=(unsigned)p->r.h) continue;
        Control *child=hit(p,a,b+p->offset,pos);
        if(child) found=child;
        else if(p->kind==BUTTON || p->kind==HORIZ || p->kind==VERT) {
            found=p; *pos=p->kind==VERT?b:a;
        }
    }
    return found;
}
static void mouse(Control *w,Message *m) {
    int pos=0;
    Control *c=hit(w,m->x,m->y,&pos);
    if(c!=w->hover) {
        Control *old=w->hover; w->hover=c; w->dirty=1;
        gui_emit(old,LEAVE); gui_emit(w->hover,ENTER);
    }
    c=w->hover;
    if((m->buttons&256) && c) {
        SetFocuse(c);
        if(c->kind==BUTTON) { w->pressed=c; gui_emit(c,PRESSED); }
        else {
            c->value=unit((float)pos/(c->kind==VERT?c->r.h:c->r.w));
            gui_emit(c,CHANGED);
        }
    }
    if(w->pressed && !(m->buttons&1)) {
        Control *pressed=w->pressed; w->pressed=0; w->dirty=1;
        if(pressed==w->hover) gui_emit(pressed,RELEASED);
    }
}
static int pulse(Control *c,long now) {
    int active=0;
    if(c->pulse) {
        active=1;
        if(now>=c->due) {
            c->due=now+c->pulse; c->value+=0.05f;
            if(c->value>1) c->value=0;
            root(c)->dirty=1;
        }
    }
    for(Control *p=c->first;p;p=p->next) active|=pulse(p,now);
    return active;
}
void LibGUImain(Control *w) {
    if(!w || w->kind!=WINDOW || w->screen) return;
    int x=w->r.w,y=w->r.h;
    if(OS(13,31,x|(y<<16),(unsigned short)w->r.x|((unsigned)w->r.y<<16),0)<0) return;
    Surface *s=alloc(sizeof(Surface)+4*x*y);
    if(!s) return;
    w->screen=s; s->w=x; s->h=y;
    OS(13,35,"libGUI",6,0);
    RedrawControl(w);
    while(!w->quit) {
        long now=ticks();
        int active=pulse(w,now) || w->idle || w->pressed;
        for(Hook *h=w->hooks;h;h=h->next) if(h->timer) {
            active=1;
            if(now>=h->due) { h->due=now+h->period; h->timer(h->data); }
        }
        if(w->idle) w->idle(w->data);
        if(w->dirty) RedrawControl(w);
        if(w->quit) break;
        long ev=OS(15,1|2|4|16|2048|(1<<26),active?1:-1,0,0);
        if(ev<0) break;
        Message m={0};
        if(ev&2048) { m.type=1; w->dirty=1; }
        if(ev&1) {
            m.type=2; m.key=OS(13,204,0,0,0);
            if(m.key==27) ev|=16;
            else if(m.key==13 || m.key==32) { gui_emit(w->focus,PRESSED); gui_emit(w->focus,RELEASED); }
        }
        if((ev&(2|4|(1<<26))) || w->pressed) {
            unsigned long p=pointer_event();
            m.type=6; m.x=(short)p; m.y=(short)(p>>16); m.buttons=p>>32;
            mouse(w,&m);
        }
        if(ev&16) { gui_emit(w,DELETE_EVENT); break; }
        if(m.type) for(Hook *h=w->hooks;h;h=h->next)
            if(h->event && h->type==m.type) h->event(&m,h->data);
    }
    w->screen=0;
    release(s);
}
