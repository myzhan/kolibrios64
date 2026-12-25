/* Native backend for TinyPy's SDL 1.2 pygame subset. The original init.c
 * supplies the public module tree and the list of exported constants. */
enum {
    SDL_KEYDOWN=2, SDL_KEYUP, SDL_MOUSEMOTION, SDL_MOUSEBUTTONDOWN,
    SDL_MOUSEBUTTONUP, SDL_QUIT=12, SDLK_UP=273, SDLK_DOWN, SDLK_RIGHT,
    SDLK_LEFT, SDLK_ESCAPE=27, SDLK_SPACE=32, SDLK_RETURN=13, SDL_INIT_VIDEO=32
};
extern long py_blit(const unsigned *,int,int,int,int);
extern PyPair py_key(void);
static unsigned *pixels;
static int pw,ph,mx,my,held;
static unsigned start_ticks;
static int SDL_Init(int flags) {
    start_ticks=call(13,164,0,0,0)/1000000;
    return 0;
}
static tp_obj pygame_time_get_ticks(TP) {
    return tp_number((unsigned)(call(13,164,0,0,0)/1000000)-start_ticks);
}
static int component(TP,tp_obj list,int index) {
    double n=tp_type(tp,TP_NUMBER,tp_get(tp,list,tp_number(index))).number.val;
    if (!(n>=-2147483648.0 && n<=2147483647.0))
        tp_raise(0,tp_string("pygame: invalid component"));
    return (int)n;
}
static tp_obj pygame_surface_set_at(TP) {
    TP_TYPE(TP_DICT);
    tp_obj pos=TP_TYPE(TP_LIST),rgb=TP_TYPE(TP_LIST);
    int x=component(tp,pos,0),y=component(tp,pos,1);
    if ((unsigned)x<(unsigned)pw && (unsigned)y<(unsigned)ph) {
        unsigned r=component(tp,rgb,0),g=component(tp,rgb,1),b=component(tp,rgb,2);
        pixels[y*pw+x]=((r&255)<<16)|((g&255)<<8)|(b&255);
    }
    return tp_None;
}
static tp_obj pygame_display_set_mode(TP) {
    tp_obj size=TP_TYPE(TP_LIST);
    int w=component(tp,size,0),h=component(tp,size,1);
    if(w<=0 || h<=0 || w>65535 || h>65535)
        tp_raise(tp_None,tp_string("pygame: invalid size"));
    unsigned screen=call(13,9,0,0,0);
    int width=_tp_max(w,128);
    int x=_tp_max(0,((int)(screen&65535)-width)/2);
    int y=_tp_max(0,((int)(screen>>16)-h-24)/2);
    /* Like SDL's display, all Python references share one current surface.
     * Reinitializing Vines at the same size needs no new allocation. */
    if(w!=pw || h!=ph || gui_size!=packed_xy(width,h)) {
        unsigned *next=malloc((size_t)w*h*4);
        if(!next) tp_raise(tp_None,tp_string("pygame: surface allocation failed"));
        if(call(13,31,packed_xy(width,h),packed_xy(x,y),0)<0) {
            free(next);
            tp_raise(tp_None,tp_string("pygame: check --gui and window bounds"));
        }
        gui_size=packed_xy(width,h);
        gui_pos=packed_xy(x,y);
        free(pixels);
        pixels=next;
        pw=w; ph=h;
        call(13,35,"TinyPy",6,0);
        call(13,72,1,0,0);
    }
    memset(pixels,0,(size_t)w*h*4);
    py_rect(0,0,width,h,0);
    tp_obj self=tp_dict(tp);
    tp_set(tp,self,tp_string("set_at"),tp_method(tp,self,pygame_surface_set_at));
    return self;
}
static tp_obj pygame_display_flip(TP) {
    if(!pixels || py_blit(pixels,0,0,pw,ph)<0)
        tp_raise(tp_None,tp_string("pygame: flip failed"));
    return tp_None;
}
static tp_obj pygame_display_update(TP) {
    tp_obj r=TP_TYPE(TP_LIST);
    long x=component(tp,r,0),y=component(tp,r,1);
    long right=x+component(tp,r,2);
    long bottom=y+component(tp,r,3);
    if(right>pw) right=pw;
    if(bottom>ph) bottom=ph;
    if(!pixels) tp_raise(tp_None,tp_string("pygame: set_mode required"));
    x=_tp_max(x,0); y=_tp_max(y,0);
    if(right<=x || bottom<=y) return tp_None;
    /* BLIT expects packed rows, without a pitch argument. */
    int rows=right-x==pw ? bottom-y : 1;
    for(;y<bottom;y+=rows)
        if(py_blit(pixels+y*pw+x,x,y,right-x,rows)<0)
            tp_raise(tp_None,tp_string("pygame: update failed"));
    return tp_None;
}
static tp_obj point(TP,int x,int y) {
    return tp_list_n(tp,2,(tp_obj[]){tp_number(x),tp_number(y)});
}
static tp_obj pygame_mouse_get_pos(TP) {
    long p=call(13,180,0,0,0);
    return p<0 ? point(tp,mx,my) : point(tp,(short)(p>>16),(short)p);
}
static tp_obj event_dict(TP,tp_obj events,int type) {
    tp_obj d=tp_dict(tp);
    tp_set(tp,d,tp_string("type"),tp_number(type));
    tp_set(tp,events,tp_None,d);
    return d;
}
static int mouse_bits(int b) {
    return (b&1)|((b&2)<<1)|((b&4)>>1);
}
static void mouse_buttons(TP,tp_obj events,int state) {
    for(int i=0;i<3;i++) {
        int bit=1<<i;
        if(!((state^held)&bit)) continue;
        tp_obj d=event_dict(tp,events,state&bit ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP);
        tp_set(tp,d,tp_string("button"),tp_number(i+1));
        tp_set(tp,d,tp_string("pos"),point(tp,mx,my));
    }
    held=state;
}
static tp_obj pygame_event_get(TP) {
    static int keys[512];
    tp_obj events=tp_list(tp);
    long mask=call(15,1|2|4|16,0,0,0);
    if(mask<0) tp_raise(tp_None,tp_string("pygame: poll failed"));
    if(mask&16) {
        event_dict(tp,events,SDL_QUIT);
        return events;
    }
    for(int i=0;(mask&1) && i<64;i++) {
        PyPair k=py_key();
        if(!k.value && !(k.extra&65535)) break;
        int sc=k.extra&511,mods=(k.extra>>16)&255,sym=k.value;
        switch(sc&127) {
            case 72:sym=SDLK_UP;break;
            case 80:sym=SDLK_DOWN;break;
            case 75:sym=SDLK_LEFT;break;
            case 77:sym=SDLK_RIGHT;break;
            case 1:sym=SDLK_ESCAPE;break;
            case 28:sym=SDLK_RETURN;break;
        }
        if(sym>='A' && sym<='Z') sym+=32;
        if(sc&128) sym=keys[sc^128];
        else keys[sc]=sym;
        int mod=(mods&3)|((mods&4)<<4)|((mods&8)<<5)|((mods&16)<<9)|((mods&32)<<7);
        tp_obj d=event_dict(tp,events,sc&128 ? SDL_KEYUP : SDL_KEYDOWN);
        tp_set(tp,d,tp_string("key"),tp_number(sym));
        tp_set(tp,d,tp_string("mod"),tp_number(mod));
    }
    PyPair m=py_pair(3,0x434c4e54,0,0,0);
    if(m.value>=0) {
        int x=(short)m.value,y=(short)(m.value>>16);
        if(x!=mx || y!=my) {
            tp_obj d=event_dict(tp,events,SDL_MOUSEMOTION);
            tp_set(tp,d,tp_string("pos"),point(tp,x,y));
            tp_set(tp,d,tp_string("rel"),point(tp,x-mx,y-my));
            tp_set(tp,d,tp_string("state"),tp_number(held));
            mx=x; my=y;
        }
        int press=mouse_bits(m.extra>>8);
        if(press) mouse_buttons(tp,events,held|press);
    }
    mouse_buttons(tp,events,mouse_bits(m.extra));
    return events;
}
