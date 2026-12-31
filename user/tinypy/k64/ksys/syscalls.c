/* Native bindings for TinyPy std_modules/ksys/syscalls.c.
 * Copyright (C) 2019-2021 Logaev Maxim (turbocat2001), GPLv3.
 * Use KTCC's window API. TinyPy strings may be slices without a trailing NUL. */
#include <sys/ksys.h>

static unsigned gui_arg(TP)
{
    double v = TP_NUM();
    if (!(v >= -2147483648.0 && v <= 4294967295.0))
        tp_raise(0, tp_string("ksys: integer out of range"));
    return (unsigned)(long)v;
}

static tp_obj _debug_print(TP)
{
    tp_obj text = TP_STR();
    for (int pos=0; pos<text.string.len;) {
        int n = _tp_min(1024, text.string.len-pos);
        long wrote = k64_call(13,39,(long)(text.string.val+pos),n,0);
        if (wrote<=0 || wrote>n) tp_raise(tp_None,tp_string("ksys: debug output failed"));
        pos += wrote;
    }
    return tp_None;
}

static tp_obj _start_draw(TP) { _ksys_start_draw(); return tp_None; }
static tp_obj _end_draw(TP) { _ksys_end_draw(); return tp_None; }

static tp_obj _create_window(TP)
{
    unsigned x=gui_arg(tp), y=gui_arg(tp), w=gui_arg(tp), h=gui_arg(tp);
    char title[256];
    tp_cstr(tp,TP_STR(),title,sizeof(title));
    unsigned color=gui_arg(tp), style=gui_arg(tp);
    _ksys_create_window(x,y,w,h,title,color,style);
    return tp_None;
}

static tp_obj _create_button(TP)
{
    /* TinyPy specifies height before width. */
    unsigned x=gui_arg(tp), y=gui_arg(tp), h=gui_arg(tp), w=gui_arg(tp);
    unsigned id=gui_arg(tp), color=gui_arg(tp);
    _ksys_define_button(x,y,w,h,id,color);
    return tp_None;
}

static tp_obj _draw_text(TP)
{
    tp_obj text=TP_STR();
    unsigned x=gui_arg(tp), y=gui_arg(tp), n=gui_arg(tp), color=gui_arg(tp);
    char buf[1025];
    if (color & 0x80000000u) n=text.string.len;
    if (n > text.string.len || n >= sizeof(buf))
        tp_raise(tp_None,tp_string("ksys: invalid text length"));
    memcpy(buf,text.string.val,n);
    buf[n]=0;
    _ksys_draw_text(buf,x,y,n,color);
    return tp_None;
}

/* KTCC keeps reporting a pending key until it is read. Scripts such
 * as Clicker may ignore keyboard events. Consume the record at dispatch
 * and expose the last key to get_key, as in the installed interpreter. */
static ksys_oskey_t last_key = {1};
static tp_obj _get_event(TP)
{
    unsigned event = _ksys_get_event();
    if (event == KSYS_EVENT_KEY) last_key = _ksys_get_key();
    return tp_number(event);
}
static tp_obj _get_button(TP) { return tp_number(_ksys_get_button()); }

#define GUI_FIELD(v,f) tp_set(tp,obj,tp_string(#f),tp_number(v.f))
static tp_obj _get_key(TP)
{
    tp_obj obj=tp_dict(tp);
    ksys_oskey_t k=last_key;
    last_key.val=1;
    GUI_FIELD(k,code);
    GUI_FIELD(k,ctrl_key);
    GUI_FIELD(k,state);
    GUI_FIELD(k,val);
    return obj;
}

static tp_obj _get_sys_colors(TP)
{
    tp_obj obj=tp_dict(tp);
    ksys_colors_table_t c;
    _ksys_get_system_colors(&c);
    GUI_FIELD(c,frame_area);
    GUI_FIELD(c,grab_bar);
    GUI_FIELD(c,grab_bar_button);
    GUI_FIELD(c,grab_button_text);
    GUI_FIELD(c,grab_text);
    GUI_FIELD(c,work_area);
    GUI_FIELD(c,work_button);
    GUI_FIELD(c,work_button_text);
    GUI_FIELD(c,work_graph);
    GUI_FIELD(c,work_text);
    /* Retain the two historical spellings used by 32-bit scripts. */
    tp_set(tp,obj,tp_string("grab_bar_button)"),tp_number(c.grab_bar_button));
    tp_set(tp,obj,tp_string("grab_button_text)"),tp_number(c.grab_button_text));
    return obj;
}
#undef GUI_FIELD
