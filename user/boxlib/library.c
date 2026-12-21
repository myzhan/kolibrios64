// Native adaptation of programs/develop/libraries/box_lib/{editbox,progressbar}.asm.
#include "box.h"

static unsigned limit(const edit_box *e) { return e->max<65535 ? e->max : 65535; }
static unsigned low(unsigned a,unsigned b) { return a<b ? a:b; }
static unsigned high(unsigned a,unsigned b) { return a>b ? a:b; }
static void geometry(edit_box *e) {
    unsigned scale=((e->text_color>>24)&7)+1, big=e->text_color&0x10000000;
    e->height=(big?16:9)*scale+4;
    e->char_width=(big?8:6)*scale;
    unsigned visible=e->width>4 ? (e->width-4)/e->char_width : 0;
    e->shift_old=low(visible,65535);
    e->size=low(e->size,limit(e));
    e->pos=low(e->pos,e->size);
    e->shift=low(e->shift,e->size);
    if (!(e->flags&ed_select)) e->shift=e->pos;
    if (e->shift==e->pos) e->flags&=~ed_select;
    e->offset=low(e->offset,low(e->pos,e->size>visible ? e->size-visible : 0));
    if (e->pos-e->offset>visible) e->offset=e->pos-visible;
    e->cl_curs_x=e->left+1+(e->pos-e->offset)*e->char_width;
    e->cl_curs_y=e->top+2;
}
void edit_box_draw(edit_box *e,const BoxCanvas *c) {
    if (!e->text || e->width>65535 || e->width<4) return;
    geometry(e);
    char *s=(char *)e->text;
    s[e->size]=0;
    unsigned focused=e->flags&ed_focus, ink=e->text_color&0xffffff;
    unsigned x=e->left,y=e->top,w=e->width,h=e->height;
    c->fill(x,y,w+1,h+1,focused ? e->focus_border_color:e->border_color);
    c->fill(x+1,y+1,w-1,h-1,e->bg_color);
    unsigned a=low(e->shift,e->pos),b=high(e->shift,e->pos);
    for (unsigned i=e->offset;i<e->size && i-e->offset<e->shift_old;i++) {
        unsigned left=x+2+(i-e->offset)*e->char_width;
        if (focused && a<=i && i<b) c->fill(left,y+2,e->char_width,h-3,e->selec_color);
        char glyph[2]={(e->flags&ed_pass) ? '*':s[i],0};
        c->glyph(left,y+2,(e->text_color>>24)&0x17,ink,glyph);
    }
    if (focused && !(e->flags&ed_disabled))
        c->fill(e->cl_curs_x,e->cl_curs_y,1,h-3,ink);
    e->flags|=ed_drawn;
}
void edit_box_set_text(edit_box *e,const BoxCanvas *c,const char *src) {
    if (!src || !e->text) return;
    char *s=(char *)e->text;
    unsigned n=0;
    while (n<limit(e) && src[n]) { s[n]=src[n]; n++; }
    s[n]=0;
    e->pos=e->size=n;
    e->flags&=~(ed_select|ed_mouse_on);
    edit_box_draw(e,c);
}
static void select_to(edit_box *e,unsigned next,int extend) {
    if (!(e->flags&ed_select)) e->shift=e->pos;
    e->pos=next;
    if (extend && e->shift!=next) e->flags|=ed_select;
    else e->flags&=~ed_select;
}
void edit_box_mouse(edit_box *e,const BoxCanvas *c,int x,int y,unsigned buttons) {
    if (e->flags&ed_disabled) return;
    geometry(e);
    int dx=x-(int)e->left,dy=y-(int)e->top;
    if (buttons&0x100) {
        if ((unsigned)dx>e->width || (unsigned)dy>e->height) {
            if (!(e->flags&ed_always_focus)) e->flags&=~(ed_focus|ed_select|ed_mouse_on);
        } else {
            e->flags|=ed_focus|ed_mouse_on;
            e->flags&=~ed_select;
        }
    }
    if (e->flags&ed_mouse_on) {
        unsigned col=dx<=1 ? 0 : (dx-2+e->char_width/2)/e->char_width;
        unsigned pos=e->offset+col;
        if (dx<0 && pos) pos--;
        select_to(e,low(pos,e->size),!(buttons&0x100));
    }
    if (!(buttons&1)) e->flags&=~ed_mouse_on;
    edit_box_draw(e,c);
}
// Replace a selection atomically. src is a separate CP866 byte span.
// Empty replacement is used for cut after the clipboard accepted the text.
int edit_box_replace(edit_box *e,const BoxCanvas *c,const char *src,unsigned length) {
    if (!e->text || !(e->flags&ed_focus) || (e->flags&ed_disabled)) return 0;
    geometry(e);
    unsigned a=low(e->shift,e->pos),b=high(e->shift,e->pos);
    unsigned remaining=e->size-(b-a);
    if (length>limit(e)-remaining || (length && !src)) return 0;
    for (unsigned i=0;i<length;i++) {
        unsigned char ch=src[i];
        if (ch<32 || ch==127) return 0;
        if ((e->flags&ed_figure_only) && (ch<'0' || ch>'9')) return 0;
    }
    char *s=(char *)e->text;
    if (a+length>b) {
        for (unsigned i=e->size;i>b;--i) s[a+length+(i-1-b)]=s[i-1];
    } else if (a+length<b) {
        for (unsigned i=b;i<e->size;i++) s[a+length+i-b]=s[i];
    }
    for (unsigned i=0;i<length;i++) s[a+i]=src[i];
    e->size=remaining+length;
    e->pos=a+length;
    e->flags&=~ed_select;
    edit_box_draw(e,c);
    return 1;
}
void edit_box_key(edit_box *e,const BoxCanvas *c,unsigned key,unsigned scan,unsigned mods) {
    if (!e->text || !(e->flags&ed_focus) || (e->flags&ed_disabled) || (scan&128)) return;
    geometry(e);
    char *s=(char *)e->text;
    unsigned pos=e->pos,n=e->size,a=low(e->shift,pos),b=high(e->shift,pos);
    int extend=mods&3;
    if ((mods&4) && scan==0x1e) {
        e->flags&=~ed_select;
        e->pos=0;
        select_to(e,n,1);
    } else if (mods&12) return;
    else if (scan==0x52) e->flags^=ed_insert;
    else if (scan==0x47) select_to(e,0,extend);
    else if (scan==0x4f) select_to(e,n,extend);
    else if (scan==0x4b) select_to(e,(!extend && a!=b)?a:(pos?pos-1:0),extend);
    else if (scan==0x4d) select_to(e,(!extend && a!=b)?b:low(pos+1,n),extend);
    else {
        int erase=scan==0x53 || scan==0x0e;
        if (!erase) {
            if (key<32 || key==127 || key>255) return;
            if ((e->flags&ed_figure_only) && (key<'0' || key>'9')) return;
        }
        if (a==b) {
            if (scan==0x0e && a) --a;
            else if (scan!=0x0e && (erase || (e->flags&ed_insert)) && b<n) ++b;
        }
        if (a!=b) {
            for (unsigned i=b;i<=n;i++) s[i-b+a]=s[i];
            n-=b-a;
        }
        if (!erase && n<limit(e)) {
            for (unsigned i=n;i>a;i--) s[i]=s[i-1];
            s[a++]=(char)key;
            n++;
        }
        e->flags&=~ed_select;
        e->size=n;
        e->pos=a;
    }
    edit_box_draw(e,c);
}
void progressbar_draw(progress_bar *p,const BoxCanvas *c) {
    unsigned x=p->left,y=p->top,w=p->width,h=p->height;
    if (w<2 || h<2 || w>65535 || h>65535) return;
    c->fill(x,y,w,h,p->frame_color);
    w-=2; h-=2;
    unsigned fill=0;
    if (p->max>p->min && p->value>p->min)
        fill=(unsigned long)w*(low(p->value,p->max)-p->min)/(p->max-p->min);
    c->fill(x+1,y+1,fill,h,p->progress_color);
    c->fill(x+1+fill,y+1,w-fill,h,p->back_color);
}
void progressbar_progress(progress_bar *p,const BoxCanvas *c) {
    if (p->value<p->max) ++p->value;
    progressbar_draw(p,c);
}
