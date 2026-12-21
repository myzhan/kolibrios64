using namespace NativeBox;
#ifndef NULL
#define NULL 0
#endif
enum { SCAN_CODE_ENTER=28 };
static struct {
    long handle;
    decltype(&NativeBox::edit_box_draw) draw;
    decltype(&NativeBox::edit_box_set_text) set;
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
static void edit_box_draw(addr p) {
    const BoxCanvas *c=cmm_canvas();
    cmm_box.draw((edit_box *)p,c);
}
template<class P> static void edit_box_set_text(addr p,P s) {
    const BoxCanvas *c=cmm_canvas();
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
    const BoxCanvas *c=cmm_canvas();
    cmm_box.mouse((edit_box *)p,c,mouse.x,mouse.y,mouse.buttons);
}
extern "C" qword cmm_box_event();
static qword cmm_key;
static dword GetKey() {
    cmm_key=cmm_box_event();
    key_scancode=(byte)(cmm_key>>32);
    EAX=((dword)key_scancode<<16)|(((dword)cmm_key&255)<<8);
    return EAX;
}
static void edit_box_key(addr p) {
    const BoxCanvas *c=cmm_canvas();
    cmm_box.key((edit_box *)p,c,(dword)cmm_key,key_scancode,(byte)(cmm_key>>40));
}
static void progressbar_draw(addr p) {
    const BoxCanvas *c=cmm_canvas();
    cmm_box.progress((progress_bar *)p,c);
}
static void progressbar_progress(addr p) {
    const BoxCanvas *c=cmm_canvas();
    cmm_box.advance((progress_bar *)p,c);
}
