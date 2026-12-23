extern "C" {
#include "../boxlib/box.h"
}
static void glyph(int x,int y,int mode,unsigned color,const char *s) {
    Kolibri::DrawText(x,y,color|((unsigned)mode<<24),s);
}
static constexpr BoxCanvas canvas={Kolibri::DrawRect,glyph};
static void edit_box_draw(edit_box *e) { edit_box_draw(e,&canvas); }
static void edit_box_key(edit_box *e) {
    edit_box_key(e,&canvas,Kolibri::key,Kolibri::scan,Kolibri::mods);
}
static void edit_box_mouse(edit_box *e) {
    edit_box_mouse(e,&canvas,Kolibri::mx,Kolibri::my,Kolibri::mb);
}
static void check_box_mouse(check_box *b) {
    check_box_mouse2(b,&canvas,Kolibri::mx,Kolibri::my,Kolibri::mb);
}
static void check_box_draw(check_box *b) { check_box_draw2(b,&canvas); }
static void check_box_init(check_box *b) { init_checkbox2(b); }
