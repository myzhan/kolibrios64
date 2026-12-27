/* KTCC box_lib.def entry points backed by BOXLIB.K64. Keep the module's
 * canvas-taking prototypes separate from the original C calling convention.
 * The header still derives every function pointer from clayer/box.h. */
#include <stdlib.h>

#define K64_BUILD_BOX_LIB
#define edit_box_draw native_edit_box_draw
#define edit_box_set_text native_edit_box_set_text
#define edit_box_key native_edit_box_key
#define edit_box_key_safe k64_box_key_safe
#define edit_box_mouse native_edit_box_mouse
#define scrollbar_v_draw native_scrollbar_v_draw
#define scrollbar_h_draw native_scrollbar_h_draw
#define scrollbar_v_mouse native_scrollbar_v_mouse
#define scrollbar_h_mouse native_scrollbar_h_mouse
#define progressbar_draw native_progressbar_draw
#define progressbar_progress native_progressbar_progress
#define check_box_draw2 native_check_box_draw2
#define check_box_mouse2 native_check_box_mouse2
#define PathShow_draw native_PathShow_draw
#define option_box_draw native_option_box_draw
#define option_box_mouse native_option_box_mouse
#define dbutton_draw native_dbutton_draw
#define dbutton_mouse native_dbutton_mouse
#define frame_draw native_frame_draw
#include <clayer/boxlib.h>
#undef edit_box_draw
#undef edit_box_set_text
#undef edit_box_key
#undef edit_box_key_safe
#undef edit_box_mouse
#undef scrollbar_v_draw
#undef scrollbar_h_draw
#undef scrollbar_v_mouse
#undef scrollbar_h_mouse
#undef progressbar_draw
#undef progressbar_progress
#undef check_box_draw2
#undef check_box_mouse2
#undef PathShow_draw
#undef option_box_draw
#undef option_box_mouse
#undef dbutton_draw
#undef dbutton_mouse
#undef frame_draw

/* Original numeric entries from box_lib.asm, exposed as C data symbols. */
const unsigned version_ed = 1, version_ch2 = 2, version_op = 1;
const unsigned version_scrollbar = 0x10001, version_dbutton = 0x10001;
const unsigned version_PathShow = 0x10001, version_frame = 0x10001;

static int box_ready(void)
{
    if (k64_box_module) return 1;
    if (!kolibri_boxlib_init()) return 0;
    atexit(kolibri_boxlib_close);
    return 1;
}

#define BOX_DRAW(fn, type)                                      \
void fn(type *control)                                         \
{                                                              \
    if (control && box_ready()) k64_##fn(control, &k64_box_canvas); \
}

BOX_DRAW(edit_box_draw, edit_box)
BOX_DRAW(scrollbar_v_draw, scrollbar)
BOX_DRAW(scrollbar_h_draw, scrollbar)
BOX_DRAW(progressbar_draw, progressbar)
BOX_DRAW(progressbar_progress, progressbar)
BOX_DRAW(check_box_draw2, check_box)
BOX_DRAW(PathShow_draw, pathview)
BOX_DRAW(option_box_draw, option_box *)
BOX_DRAW(dbutton_draw, pict_button)
BOX_DRAW(frame_draw, frame)

#define BOX_MOUSE(fn, type)                                    \
void fn(type *control)                                         \
{                                                              \
    if (control && box_ready()) k64_call_##fn(control);        \
}

BOX_MOUSE(edit_box_mouse, edit_box)
BOX_MOUSE(scrollbar_v_mouse, scrollbar)
BOX_MOUSE(scrollbar_h_mouse, scrollbar)
BOX_MOUSE(check_box_mouse2, check_box)
BOX_MOUSE(option_box_mouse, option_box *)
BOX_MOUSE(dbutton_mouse, pict_button)

void dynamic_button_draw(pict_button *b) { dbutton_draw(b); }
void dynamic_button_mouse(pict_button *b) { dbutton_mouse(b); }

void edit_box_set_text(edit_box *e, const char *text)
{
    if (e && box_ready()) k64_edit_box_set_text(e, &k64_box_canvas, text);
}

void edit_box_key_safe(edit_box *e, ksys_oskey_t key)
{
    if (e && box_ready()) k64_box_key_safe(e, key);
}

void edit_box_key(edit_box *e, unsigned key)
{
    if (e && box_ready()) k64_box_key_value(e, key);
}

void init_checkbox2(check_box *b)
{
    if (b && box_ready()) k64_init_checkbox2(b);
}

void PathShow_prepare(pathview *p)
{
    if (p && box_ready()) k64_PathShow_prepare(p);
}

/* ktcc's C header spells both PathShow entry points in lower case. */
void path_show_prepare(pathview *p) { PathShow_prepare(p); }
void path_show_draw(pathview *p) { PathShow_draw(p); }
