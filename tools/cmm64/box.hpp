using namespace NativeBox;
#ifndef NULL
#define NULL 0
#endif
static struct {
    long handle;
    decltype(&NativeBox::edit_box_draw) draw;
    decltype(&NativeBox::edit_box_set_text) set;
    decltype(&NativeBox::edit_box_replace) replace;
    decltype(&NativeBox::edit_box_key) key;
    decltype(&NativeBox::edit_box_mouse) mouse;
    decltype(&NativeBox::progressbar_draw) progress;
    decltype(&NativeBox::progressbar_progress) advance;
} cmm_box;
static void cmm_load_box(int) {
    if (cmm_box.handle) return;
    long h=cmm_call(10,23,(addr)"/LIB/BOXLIB.K64",0,0);
    if (h<0) ExitProcess();
    if (!cmm_import(h,"edit_box",cmm_box.draw) ||
        !cmm_import(h,"edit_box_set_text",cmm_box.set) ||
        !cmm_import(h,"edit_box_replace",cmm_box.replace) ||
        !cmm_import(h,"edit_box_key",cmm_box.key) ||
        !cmm_import(h,"edit_box_mouse",cmm_box.mouse) ||
        !cmm_import(h,"progressbar_draw",cmm_box.progress) ||
        !cmm_import(h,"progressbar_progress",cmm_box.advance)) {
        cmm_call(10,25,h,0,0);
        ExitProcess();
    }
    cmm_box.handle=h;
}
static const BoxCanvas *cmm_canvas() {
    static const BoxCanvas canvas={DrawBar,WriteText};
    cmm_load_box(0);
    return &canvas;
}
static const BoxCanvas *edit_canvas(addr p) {
    const BoxCanvas *c=cmm_canvas();
#ifdef CMM_UTF8_TEXT
    static const BoxCanvas unicode={DrawBar,WriteTextUTF8};
    if (((edit_box *)p)->flags&ed_utf8) return &unicode;
#endif
    return c;
}
#ifdef CMM_UTF8_TEXT
extern "C" long cmm_clip_expand(void *,void *,dword,dword);
#endif
static void edit_box_draw(addr p) {
    const BoxCanvas *c=edit_canvas(p);
    cmm_box.draw((edit_box *)p,c);
}
template<class P> static void edit_box_set_text(addr p,P s) {
    const BoxCanvas *c=edit_canvas(p);
    cmm_box.set((edit_box *)p,c,(const char *)s);
}
static void EditBox_UpdateText(addr p,dword flags) {
    edit_box *e=(edit_box *)p;
    e->flags=flags;
    e->size=0;
    while (e->size<e->max && ((char *)e->text)[e->size]) ++e->size;
    if (e->pos>e->size) e->pos=e->size;
}
static void edit_box_mouse(addr p) {
    const BoxCanvas *c=edit_canvas(p);
    cmm_box.mouse((edit_box *)p,c,mouse.x,mouse.y,mouse.buttons);
}
static void edit_box_key_c(addr p,dword packed) {
    byte scan=(byte)(packed>>16);
    dword text=(byte)(packed>>8);
    // C-- navigation codes overlap printable CP866. Only pass the
    // scan to BoxLib for non-text navigation (especially Up and PgUp).
    if (text && text==cmm_key_character(0,scan)) text=0;
    const BoxCanvas *c=edit_canvas(p);
    edit_box *e=(edit_box *)p;
    byte mods=(byte)(cmm_key>>40);
    bool unicode=false;
#ifdef CMM_UTF8_TEXT
    unicode=(e->flags&ed_utf8)!=0;
    if (unicode && packed==key_editbox && !cmm_scan_mode) {
        dword code=(dword)(cmm_key>>8)&0x1fffff;
        if (code) text=code;
    }
#endif
    if ((mods&12)==4 && e->text && (e->flags&ed_focus) && !(e->flags&ed_disabled)) {
        if (scan==0x2e || scan==0x2d) { // Ctrl+C / Ctrl+X
            if (!(e->flags&ed_select) || e->pos==e->shift || e->size>e->max ||
                e->pos>e->size || e->shift>e->size) return;
            dword a=e->pos,b=e->shift;
            if (a>b) { a=e->shift; b=e->pos; }
            if (!cmm_call(13,131,e->text+a,b-a,unicode ? 0 : 1) && scan==0x2d)
                cmm_box.replace(e,c,nullptr,0);
            return;
        }
        if (scan==0x2f) { // Ctrl+V
            addr slot=cmm_clip_slot(0,true);
            if (!slot) return;
            dword *header=(dword *)slot;
            char *s=(char *)(slot+12);
            dword n=header[0]-12;
            if (n && !s[n-1]) --n;
#ifdef CMM_UTF8_TEXT
            if (unicode && header[2]) {
                if (n && n<=e->max) {
                    char *tmp=(char *)cmm_try_allocate(6UL*n);
                    if (tmp) {
                        for (unsigned i=0;i<n;i++) tmp[i]=s[i];
                        long count=cmm_clip_expand(tmp,tmp+3*n,n,header[2]);
                        if (count>0) cmm_box.replace(e,c,tmp,(dword)count);
                        cmm_release(tmp);
                    }
                }
            } else
#endif
            {
                long count=unicode ? n : cmm_to_oem(s,n,header[2]);
                if (count>0) cmm_box.replace(e,c,s,(dword)count);
            }
            cmm_release(header);
            return;
        }
    }
    cmm_box.key(e,c,text,scan,mods);
}
static void edit_box_key(addr p) { edit_box_key_c(p,key_editbox); }
static void progressbar_draw(addr p) {
    const BoxCanvas *c=cmm_canvas();
    cmm_box.progress((progress_bar *)p,c);
}
static void progressbar_progress(addr p) {
    const BoxCanvas *c=cmm_canvas();
    cmm_box.advance((progress_bar *)p,c);
}

// Resolve the extra exports only in programs using scroll bars.
static struct {
    decltype(&NativeBox::scrollbar_v_draw) vertical;
    decltype(&NativeBox::scrollbar_h_draw) horizontal;
    decltype(&NativeBox::scrollbar_v_mouse) v_mouse;
    decltype(&NativeBox::scrollbar_h_mouse) h_mouse;
} cmm_scroll;
static const BoxCanvas *scroll_canvas() {
    const BoxCanvas *c=cmm_canvas();
    long h=cmm_box.handle;
    if (!cmm_scroll.vertical &&
        (!cmm_import(h,"scrollbar_v_draw",cmm_scroll.vertical) ||
         !cmm_import(h,"scrollbar_h_draw",cmm_scroll.horizontal) ||
         !cmm_import(h,"scrollbar_v_mouse",cmm_scroll.v_mouse) ||
         !cmm_import(h,"scrollbar_h_mouse",cmm_scroll.h_mouse))) ExitProcess();
    return c;
}
static void scrollbar_v_draw(addr p) {
    const BoxCanvas *c=scroll_canvas();
    cmm_scroll.vertical((scroll_bar *)p,c);
}
static void scrollbar_h_draw(addr p) {
    const BoxCanvas *c=scroll_canvas();
    cmm_scroll.horizontal((scroll_bar *)p,c);
}
static void scrollbar_v_mouse(addr p) {
    const BoxCanvas *c=scroll_canvas();
    cmm_scroll.v_mouse((scroll_bar *)p,c,mouse.x,mouse.y,mouse.buttons);
}
static void scrollbar_h_mouse(addr p) {
    const BoxCanvas *c=scroll_canvas();
    cmm_scroll.h_mouse((scroll_bar *)p,c,mouse.x,mouse.y,mouse.buttons);
}

template<class T,qword N> constexpr dword cmm_path_capacity(T (&)[N]) {
    static_assert(sizeof(T)==1, "PathShow output requires a byte array");
    return N;
}
static void PathShow_prepare(addr p) {
    static decltype(&NativeBox::PathShow_prepare) prepare;
    cmm_load_box(0);
    if (!prepare && !cmm_import(cmm_box.handle,"PathShow_prepare",prepare)) ExitProcess();
    prepare((PathShow_data *)p);
}
static void PathShow_draw(addr p) {
    static decltype(&NativeBox::PathShow_draw) draw;
    const BoxCanvas *c=cmm_canvas();
    if (!draw && !cmm_import(cmm_box.handle,"PathShow_draw",draw)) ExitProcess();
#ifdef CMM_UTF8_TEXT
    static const BoxCanvas unicode={DrawBar,WriteTextUTF8};
    if (((PathShow_data *)p)->type==PATHSHOW_UTF8) c=&unicode;
#endif
    draw((PathShow_data *)p,c);
}
#ifdef CMM_UTF8_TEXT
static void DrawPathUTF8(int x,int y,int width,int font,dword ink,const char *s,
                         int fill=0,dword background=0) {
    if (!s || width<=0) return;
    char display[4096];
    PathShow_data p={PATHSHOW_UTF8,(word)y,(word)x,(word)(font ? 8:6),(word)width,
                     (dword)font,(dword)fill,ink,background,(addr)s,
                     (addr)display,0,sizeof(display)};
    PathShow_prepare((addr)&p);
    PathShow_draw((addr)&p);
}
#endif
