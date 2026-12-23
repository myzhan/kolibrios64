// Native adaptation of programs/develop/libraries/box_lib/{editbox,progressbar}.asm.
#include "box.h"
#include "../common/utf8-cell.h"

static unsigned limit(const edit_box *e) { return e->max<65535 ? e->max : 65535; }
static unsigned low(unsigned a,unsigned b) { return a<b ? a:b; }
static unsigned high(unsigned a,unsigned b) { return a>b ? a:b; }
// All public offsets and capacities are bytes. Only the viewport, hit
// testing and movement use character boundaries and display columns.
static unsigned advance(const edit_box *e,unsigned at,unsigned *cells) {
    *cells=1;
    if (at>=e->size) return e->size;
    if (!(e->flags&ed_utf8)) return at+1;
    unsigned code;
    unsigned n=utf8_cell((const char *)e->text+at,e->size-at,&code);
    if (!(e->flags&ed_pass)) *cells=utf8_cell_width(code);
    return at+(n?n:1);
}
static unsigned boundary(const edit_box *e,unsigned at) {
    if (e->flags&ed_utf8)
        while (at && at<e->size && (((unsigned char *)e->text)[at]&192)==128) --at;
    return at;
}
static unsigned previous(const edit_box *e,unsigned at) {
    return at ? boundary(e,at-1) : 0;
}
static unsigned encode_key(unsigned value,char *out) {
    if (value<128) { out[0]=value; return 1; }
    if (value>0x10ffff || (value>=0xd800 && value<=0xdfff)) return 0;
    unsigned n=value<0x800 ? 2 : value<0x10000 ? 3 : 4;
    for (unsigned i=n-1;i;i--) {
        out[i]=128|(value&63);
        value>>=6;
    }
    out[0]=(n==2 ? 192 : n==3 ? 224 : 240)|value;
    return n;
}
static void geometry(edit_box *e) {
    unsigned scale=((e->text_color>>24)&7)+1, big=e->text_color&0x10000000;
    e->height=(big?16:9)*scale+4;
    e->char_width=(big?8:6)*scale;
    unsigned visible=e->width>4 ? (e->width-4)/e->char_width : 0;
    e->shift_old=low(visible,65535);
    e->size=low(e->size,limit(e));
    e->pos=boundary(e,low(e->pos,e->size));
    e->shift=boundary(e,low(e->shift,e->size));
    if (!(e->flags&ed_select)) e->shift=e->pos;
    if (e->shift==e->pos) e->flags&=~ed_select;
    e->offset=boundary(e,low(e->offset,e->pos));
    unsigned col=0,width;
    for (unsigned i=e->offset;i<e->pos;) {
        i=advance(e,i,&width);
        col+=width;
    }
    while (col>visible) {
        e->offset=advance(e,e->offset,&width);
        col-=width;
    }
    // When the line shrinks, fill unused space from the left, without
    // moving a partially visible double-width character into the field.
    unsigned used=col;
    for (unsigned i=e->pos;i<e->size && used<visible;) {
        i=advance(e,i,&width);
        used+=width;
    }
    while (e->offset && used<visible) {
        unsigned prev=previous(e,e->offset);
        advance(e,prev,&width);
        if (used+width>visible) break;
        e->offset=prev;
        col+=width;
        used+=width;
    }
    e->cl_curs_x=e->left+1+col*e->char_width;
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
    for (unsigned i=e->offset,col=0;i<e->size;) {
        unsigned width,next=advance(e,i,&width);
        if (col+width>e->shift_old) break;
        unsigned left=x+2+col*e->char_width;
        if (focused && a<=i && i<b) c->fill(left,y+2,width*e->char_width,h-3,e->selec_color);
        char glyph[5];
        if (e->flags&ed_pass) { glyph[0]='*'; glyph[1]=0; }
        else {
            for (unsigned j=i;j<next;j++) glyph[j-i]=s[j];
            glyph[next-i]=0;
        }
        c->glyph(left,y+2,(e->text_color>>24)&0x17,ink,glyph);
        i=next;
        col+=width;
    }
    if (focused && !(e->flags&ed_disabled))
        c->fill(e->cl_curs_x,e->cl_curs_y,1,h-3,ink);
    e->flags|=ed_drawn;
}
void edit_box_set_text(edit_box *e,const BoxCanvas *c,const char *src) {
    if (!src || !e->text) return;
    char *s=(char *)e->text;
    unsigned n=0;
    while (n<limit(e) && src[n]) {
        unsigned code,bytes=1;
        if (e->flags&ed_utf8) {
            bytes=utf8_cell(src+n,limit(e)-n,&code);
            if (bytes==1 && (unsigned char)src[n]>=128) break;
        }
        for (unsigned i=0;i<bytes;i++) s[n+i]=src[n+i];
        n+=bytes;
    }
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
    if (!e->text || (e->flags&ed_disabled)) return;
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
    // POLL_CLIENT can first report button-up after the pointer moved.
    // Only the queued press or positions sampled with button 1 held
    // belong to the selection gesture.
    if ((e->flags&ed_mouse_on) && (buttons&0x101)) {
        unsigned pos=e->offset,px=2;
        if (dx<0) pos=previous(e,pos);
        else while (pos<e->size) {
            unsigned width,next=advance(e,pos,&width);
            width*=e->char_width;
            if ((unsigned)dx<px+width/2) break;
            px+=width;
            pos=next;
            if (px>e->width) break;
        }
        select_to(e,low(pos,e->size),!(buttons&0x100));
    }
    if (!(buttons&1)) e->flags&=~ed_mouse_on;
    edit_box_draw(e,c);
}
// Validate the whole span before modifying the caller's text or selection.
static int replace_span(edit_box *e,const BoxCanvas *c,unsigned a,unsigned b,
                        const char *src,unsigned length) {
    unsigned remaining=e->size-(b-a);
    if (length>limit(e)-remaining || (length && !src)) return 0;
    for (unsigned i=0;i<length;) {
        unsigned ch=(unsigned char)src[i];
        if (e->flags&ed_utf8) {
            unsigned bytes=utf8_cell(src+i,length-i,&ch);
            if (!bytes || (bytes==1 && (unsigned char)src[i]>=128)) return 0;
            i+=bytes;
        } else ++i;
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
    s[e->size]=0;
    e->pos=a+length;
    e->flags&=~ed_select;
    edit_box_draw(e,c);
    return 1;
}
int edit_box_replace(edit_box *e,const BoxCanvas *c,const char *src,unsigned length) {
    if (!e->text || !(e->flags&ed_focus) || (e->flags&ed_disabled)) return 0;
    geometry(e);
    return replace_span(e,c,low(e->shift,e->pos),high(e->shift,e->pos),src,length);
}
void edit_box_key(edit_box *e,const BoxCanvas *c,unsigned key,unsigned scan,unsigned mods) {
    if (!e->text || !(e->flags&ed_focus) || (e->flags&ed_disabled) || (scan&128)) return;
    geometry(e);
    unsigned width;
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
    else if (scan==0x4b) select_to(e,(!extend && a!=b)?a:previous(e,pos),extend);
    else if (scan==0x4d) select_to(e,(!extend && a!=b)?b:advance(e,pos,&width),extend);
    else {
        int erase=scan==0x53 || scan==0x0e;
        char input[4];
        unsigned bytes=0;
        if (!erase) {
            if (!key) return;
            if (e->flags&ed_utf8) {
                bytes=encode_key(key,input);
                if (!bytes) return;
            } else {
                if (key>255) return;
                input[0]=key;
                bytes=1;
            }
        }
        if (a==b) {
            if (scan==0x0e) a=previous(e,a);
            else if (erase || (e->flags&ed_insert)) b=advance(e,b,&width);
        }
        replace_span(e,c,a,b,input,bytes);
        return;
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

// Share geometry and hit testing between axes. All coordinates below are
// relative to the start of the control, along or across the scroll axis.
_Static_assert(sizeof(scroll_bar)==88,"scroll_bar layout");
static unsigned scaled(unsigned n,unsigned extent,unsigned total) {
    return total ? ((unsigned long)n*extent+total/2)/total : 0;
}
static unsigned layout_scroll(scroll_bar *s,int horizontal) {
    unsigned size=horizontal?s->size_x:s->size_y;
    unsigned button=low(s->btn_height,size/2);
    unsigned range=s->max_area> s->cur_area ? s->max_area-s->cur_area : 0;
    s->position=low(s->position,range);
    s->work_size=size-2*button;
    s->run_size=range ? low(s->work_size,high(10,scaled(s->cur_area,s->work_size,s->max_area))) : s->work_size;
    s->position2=scaled(s->position,s->work_size-s->run_size,range);
    if (!range || s->run_size==s->work_size) s->delta2=0;
    s->r_start_x=s->start_x+(horizontal ? button+s->position2 : 0);
    s->r_start_y=s->start_y+(horizontal ? 0 : button+s->position2);
    s->r_size_x=horizontal?s->run_size:s->size_x;
    s->r_size_y=horizontal?s->size_y:s->run_size;
    return button;
}
static void scroll_fill(scroll_bar *s,const BoxCanvas *c,int horizontal,
                        unsigned at,unsigned across,unsigned length,unsigned width,unsigned color) {
    if (!length || !width) return;
    if (horizontal) c->fill(s->start_x+at,s->start_y+across,length,width,color);
    else c->fill(s->start_x+across,s->start_y+at,width,length,color);
}
static void draw_scroll(scroll_bar *s,const BoxCanvas *c,int horizontal) {
    unsigned button=layout_scroll(s,horizontal);
    unsigned width=horizontal?s->size_y:s->size_x;
    unsigned size=horizontal?s->size_x:s->size_y;
    unsigned at=button+s->position2;
    s->all_redraw=0;
    if (!size || !width) return;
    scroll_fill(s,c,horizontal,0,0,size,width,s->bckg_col);
    for (unsigned end=0;button && end<2;end++) {
        unsigned off=end ? size-button : 0;
        scroll_fill(s,c,horizontal,off,0,button,width,s->frnt_col);
        scroll_fill(s,c,horizontal,end ? off : button-1,0,1,width,s->line_col);
        if (button<7 || width<7) continue;
        for (unsigned i=0;i<4;i++) {
            unsigned row=off+button/2+(end ? 2-(int)i : (int)i-2);
            if (s->type==2) {
                scroll_fill(s,c,horizontal,row,width/2-i,1,1,s->line_col);
                scroll_fill(s,c,horizontal,row,width/2+i,1,1,s->line_col);
            } else scroll_fill(s,c,horizontal,row,width/2-i,1,2*i+1,s->line_col);
        }
    }
    if (!s->run_size) return;
    scroll_fill(s,c,horizontal,at,0,s->run_size,width,s->line_col);
    if (width>2 && s->run_size>2) {
        scroll_fill(s,c,horizontal,at+1,1,s->run_size-2,width-2,s->frnt_col);
        if (s->type==1) {
            scroll_fill(s,c,horizontal,at+1,1,1,width-2,s->bckg_col);
            scroll_fill(s,c,horizontal,at+1,1,s->run_size-2,1,s->bckg_col);
        }
        if (s->type!=2 && width>=7 && s->run_size>=10)
            for (int i=-2;i<=2;i+=2)
                scroll_fill(s,c,horizontal,at+s->run_size/2+i,2,1,width-4,s->line_col);
    }
}
static void mouse_scroll(scroll_bar *s,const BoxCanvas *c,int horizontal,int x,int y,unsigned buttons) {
    unsigned button=layout_scroll(s,horizontal);
    unsigned size=horizontal?s->size_x:s->size_y;
    unsigned limit=s->max_area>s->cur_area ? s->max_area-s->cur_area : 0;
    unsigned old=s->position,step=s->ar_offset?s->ar_offset:1;
    long at=horizontal ? (long)x-s->start_x : (long)y-s->start_y;
    s->m_pos_2=s->m_pos;
    s->m_pos=((unsigned)x<<16)|(unsigned short)y;
    s->m_keys=buttons&7;
    if (!(buttons&0x101)) { s->delta2=0; return; }
    if (buttons&0x100) {
        s->delta2=0;
        if ((unsigned)x-s->start_x>=s->size_x || (unsigned)y-s->start_y>=s->size_y) return;
        if (at<button) s->position-=low(step,old);
        else if (at>=size-button) s->position+=low(step,limit-old);
        else if (s->work_size>s->run_size) {
            long offset=at-button-s->position2;
            s->delta2=1;
            if (offset>=0 && offset<s->run_size) {
                s->delta=offset;
                return; // A grab alone must not quantize the logical position.
            }
            s->delta=s->run_size/2;
        }
    }
    if (s->delta2) {
        unsigned travel=s->work_size-s->run_size;
        long pos=at-button-s->delta;
        unsigned next=pos<=0 ? 0 : pos>=travel ? travel : (unsigned)pos;
        if (next!=s->position2) s->position=scaled(next,limit,travel);
    }
    if (old!=s->position) {
        s->redraw=1;
        draw_scroll(s,c,horizontal);
    }
}
void scrollbar_v_draw(scroll_bar *s,const BoxCanvas *c) { draw_scroll(s,c,0); }
void scrollbar_h_draw(scroll_bar *s,const BoxCanvas *c) { draw_scroll(s,c,1); }
void scrollbar_v_mouse(scroll_bar *s,const BoxCanvas *c,int x,int y,unsigned b) { mouse_scroll(s,c,0,x,y,b); }
void scrollbar_h_mouse(scroll_bar *s,const BoxCanvas *c,int x,int y,unsigned b) { mouse_scroll(s,c,1,x,y,b); }

#include "../common/path-show.h"
static unsigned path_cells(const char *s) {
    unsigned code;
    utf8_cell(s,4,&code);
    return utf8_cell_width(code);
}
void PathShow_prepare(PathShow_data *p) {
    char *out=(char *)p->work_area_pointer;
    p->temp_text_length=0;
    if (!out || !p->work_capacity) return;
    if (!p->text_pointer || !p->font_w) { out[0]=0; return; }
    p->temp_text_length=path_show_format(out,p->work_capacity,(const char *)p->text_pointer,
        p->area_size_x/p->font_w,p->area_size_x%p->font_w==0,p->type==PATHSHOW_UTF8 ? path_cells : 0);
}
void PathShow_draw(PathShow_data *p,const BoxCanvas *c) {
    const char *s=(const char *)p->work_area_pointer;
    if (!s || !p->work_capacity || !p->font_w) return;
    unsigned big=p->font_number&1,cell=big ? 8 : 6;
    if (p->type==PATHSHOW_UTF8) {
        unsigned x=0,remaining=p->work_capacity-1;
        while (remaining && *s) {
            unsigned code;
            unsigned bytes=utf8_cell(s,remaining,&code);
            unsigned advance=cell*utf8_cell_width(code);
            if (x+advance>p->area_size_x) break;
            char glyph[5];
            for (unsigned i=0;i<bytes;i++) glyph[i]=s[i];
            glyph[bytes]=0;
            if (p->background_flag&1)
                c->fill(p->start_x+x,p->start_y,advance,big ? 16 : 9,p->background_color&0xffffff);
            c->glyph(p->start_x+x,p->start_y,big<<4,p->font_color&0xffffff,glyph);
            remaining-=bytes;
            s+=bytes;
            x+=advance;
        }
        return;
    }
    unsigned max=low(p->area_size_x/cell,p->work_capacity-1);
    unsigned n=0;
    while (n<max && s[n]) ++n;
    if (n && (p->background_flag&1))
        c->fill(p->start_x,p->start_y,n*cell,big ? 16 : 9,p->background_color&0xffffff);
    for (unsigned i=0;i<n;i++) {
        char glyph[2]={s[i],0};
        c->glyph(p->start_x+i*cell,p->start_y,big<<4,p->font_color&0xffffff,glyph);
    }
}

// Original check_box v2 includes the text margin and label in the hit area.
void init_checkbox2(check_box *b) {
    unsigned width=b->text_margin;
    if (b->text) for (const char *s=b->text;*s;s++) width+=6;
    b->size_of_str=width;
    b->text_color|=0x80000000;
}

void check_box_draw2(check_box *b,const BoxCanvas *c) {
    int w=b->rect[0],x=b->rect[1],h=b->rect[2],y=b->rect[3];
    c->fill(x,y,w,h,b->border_color);
    if (w>2 && h>2) c->fill(x+1,y+1,w-2,h-2,b->color);
    if ((b->flags&ch_flag_en) && w>4 && h>4)
        c->fill(x+2,y+2,w-4,h-4,b->border_color);
    if (!b->text) return;
    if (b->flags&ch_flag_bottom) y+=h-8;
    else if (b->flags&ch_flag_middle) y+=(h-8)/2;
    x+=w+b->text_margin;
    for (const char *s=b->text;*s;s++,x+=6) {
        char ch[2]={*s,0};
        c->glyph(x,y,0,b->text_color&0xffffff,ch);
    }
}

void check_box_mouse2(check_box *b,const BoxCanvas *c,int x,int y,unsigned buttons) {
    if (!(buttons&0x300) || x<b->rect[1] || y<b->rect[3] ||
        (unsigned)(x-b->rect[1])>b->rect[0]+b->size_of_str ||
        y-b->rect[3]>b->rect[2]) return;
    b->flags^=ch_flag_en;
    check_box_draw2(b,c);
}
