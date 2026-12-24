/* Native implementation of TinyPy std_modules/ksys (Logaev Maxim, GPLv3).
 * The native gateway preserves both result registers for keys and clicks. */
typedef struct { long value, extra; } PyPair;
extern PyPair py_pair(long,long,long,long,long);
typedef struct { int x,y,w,h; unsigned id; } PyButton;
static PyButton targets[256];
static int target_count, last_button, gui_started;
static unsigned key_value, gui_size, gui_pos;

static unsigned packed_xy(int lo,int hi) {
    return (lo&65535u) | ((unsigned)hi<<16);
}
static long gui_integer(TP) {
    double v=TP_NUM();
    if (!(v>=-2147483648.0 && v<=4294967295.0))
        tp_raise(0,tp_string("ksys: integer out of range"));
    return (long)v;
}
static tp_obj py_debug_print(TP) {
    tp_obj s=TP_STR();
    for(int i=0;i<s.string.len;) {
        int n=_tp_min(1024,s.string.len-i);
        long written=call(13,39,s.string.val+i,n,0);
        if(written<=0 || written>n) tp_raise(tp_None,tp_string("ksys: board write failed"));
        i+=written;
    }
    return tp_None;
}
static tp_obj py_start_draw(TP) {
    target_count=0;
    return tp_None;
}
static tp_obj py_end_draw(TP) {
    /* Native primitives already mark damaged rectangles for composition. */
    call(13,72,1,0,0);
    return tp_None;
}
static void py_rect(int x,int y,int w,int h,unsigned color) {
    if(w>0 && h>0) call(13,157,packed_xy(w,x),packed_xy(h,y),color&0xffffff);
}
static tp_obj py_create_window(TP) {
    long x=gui_integer(tp), y=gui_integer(tp);
    long w=gui_integer(tp), h=gui_integer(tp);
    tp_obj title=TP_STR();
    unsigned bg=gui_integer(tp);
    gui_integer(tp); /* Native decorations are chosen by the desktop. */
    if((unsigned long)x>65535 || (unsigned long)y>65535 || w<128 || w>65535 ||
       h<1 || h>65535 || title.string.len>63)
        tp_raise(tp_None,tp_string("ksys: invalid window geometry or title"));
    unsigned size=packed_xy(w,h), pos=packed_xy(x,y);
    if(size!=gui_size || pos!=gui_pos) {
        if(call(13,31,size,pos,0)<0)
            tp_raise(tp_None,tp_string("ksys: use tinypy --gui from Run and check window bounds"));
        gui_size=size;
        gui_pos=pos;
    }
    call(13,35,title.string.val,title.string.len,0);
    py_rect(0,0,w,h,bg);
    return tp_None;
}
static tp_obj py_create_button(TP) {
    long x=gui_integer(tp), y=gui_integer(tp);
    /* The upstream Python interface takes height before width. */
    long h=gui_integer(tp), w=gui_integer(tp);
    unsigned flags=gui_integer(tp), color=gui_integer(tp), id=flags&0xffffff;
    int i=0;
    while(i<target_count && targets[i].id!=id) i++;
    if(flags&0x80000000u) {
        if(i<target_count) {
            --target_count;
            for(;i<target_count;i++) targets[i]=targets[i+1];
        }
        return tp_None;
    }
    if(i==256 || x<0 || y<0 || w<1 || h<1 ||
       x+w>(gui_size&65535) || y+h>(gui_size>>16))
        tp_raise(tp_None,tp_string("ksys: invalid button or too many buttons"));
    if(i==target_count) target_count++;
    targets[i]=(PyButton){x,y,w,h,id};
    if(!(flags&0x40000000)) {
        py_rect(x,y,w,h,color);
        if(!(flags&0x20000000)) {
            py_rect(x,y,w,1,0xffffff);
            py_rect(x,y,1,h,0xffffff);
            py_rect(x,y+h-1,w,1,0x808080);
            py_rect(x+w-1,y,1,h,0x808080);
        }
    }
    return tp_None;
}
static tp_obj py_draw_text(TP) {
    tp_obj text=TP_STR();
    long x=gui_integer(tp), y=gui_integer(tp), n=gui_integer(tp);
    unsigned color=gui_integer(tp);
    /* VM slices can point inside a longer string, with no trailing NUL. */
    char buf[1028];
    if(color&0x80000000u) n=text.string.len;
    if(n<0 || n>text.string.len || n>1024 || x<0 || y<0 || x>65535 || y>65535)
        tp_raise(tp_None,tp_string("ksys: invalid text range"));
    memcpy(buf,text.string.val,n);
    memset(buf+n,0,4);
    call(13,159,packed_xy(y,x),(color&0xf7ffffffu)|0x80000000u,buf);
    return tp_None;
}
static tp_obj py_get_event(TP) {
    if(!gui_started) {
        gui_started=1;
        call(13,72,1,0,0);
        return tp_number(1);
    }
    for(;;) {
        long ev=call(15,1|2|16|2048,-1,0,0);
        if(ev<0) tp_raise(tp_None,tp_string("ksys: event wait failed"));
        if(ev&16) { last_button=1; return tp_number(3); }
        if(ev&2048) return tp_number(1);
        if(ev&1) {
            PyPair key=py_pair(2,0,0,0,0);
            key_value=((key.value&255)<<8)|((key.extra&65535)<<16);
            return tp_number(2);
        }
        if(ev&2) {
            PyPair m=py_pair(3,0x434c4e54,0,0,0);
            if(!(m.extra&256)) continue;
            int x=(short)m.value,y=(short)(m.value>>16);
            for(int i=target_count-1;i>=0;i--) {
                PyButton *b=targets+i;
                if(x>=b->x && x<b->x+b->w && y>=b->y && y<b->y+b->h) {
                    last_button=b->id;
                    return tp_number(3);
                }
            }
        }
    }
}
static tp_obj py_get_button(TP) {
    int id=last_button;
    last_button=0;
    return tp_number(id);
}
static tp_obj py_get_key(TP) {
    tp_obj obj=tp_dict(tp);
    tp_set(tp,obj,tp_string("code"),tp_number((key_value>>8)&255));
    tp_set(tp,obj,tp_string("ctrl_key"),tp_number(key_value>>16));
    tp_set(tp,obj,tp_string("state"),tp_number(key_value&255));
    tp_set(tp,obj,tp_string("val"),tp_number(key_value));
    key_value=1;
    return obj;
}
static tp_obj py_get_sys_colors(TP) {
    static const char *names[]={"frame_area","grab_bar","grab_bar_button","grab_button_text",
        "grab_text","work_area","work_button","work_button_text","work_text","work_graph"};
    unsigned colors[10];
    if(call(13,120,colors,sizeof colors,0)!=sizeof colors)
        tp_raise(tp_None,tp_string("ksys: cannot read theme"));
    tp_obj obj=tp_dict(tp);
    for(int i=0;i<10;i++) tp_set(tp,obj,tp_string(names[i]),tp_number(colors[i]));
    tp_set(tp,obj,tp_string("grab_bar_button)"),tp_number(colors[2]));
    tp_set(tp,obj,tp_string("grab_button_text)"),tp_number(colors[3]));
    return obj;
}
static void ksys_init(TP) {
    tp_obj mod=tp_dict(tp);
    tp_set(tp,tp->modules,tp_string("ksys"),mod);
    tp_set(tp,mod,tp_string("__name__"),tp_string("kolibri"));
    tp_set(tp,mod,tp_string("__doc__"),tp_string("KolibriOS system specific functions."));
    tp_set(tp,mod,tp_string("__file__"),tp_string("ksys.c"));
#define PY_SYS(name) tp_set(tp,mod,tp_string(#name),tp_fnc(tp,py_##name))
    PY_SYS(debug_print);
    PY_SYS(start_draw);
    PY_SYS(end_draw);
    PY_SYS(create_window);
    PY_SYS(create_button);
    PY_SYS(draw_text);
    PY_SYS(get_event);
    PY_SYS(get_key);
    PY_SYS(get_button);
    PY_SYS(get_sys_colors);
#undef PY_SYS
}
