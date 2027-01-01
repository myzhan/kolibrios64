/* KTCC clayer/boxlib.h by maxcodehack and superturbocat2001.
 * Native controls use the application window as their drawing surface. */
#ifndef KOLIBRI_BOXLIB_H
#define KOLIBRI_BOXLIB_H

#include <sys/ksys.h>
#ifndef K64_BUILD_BOX_LIB
#define K64_BOX_CLAYER
#endif
#include <clayer/box.h>
#undef K64_BOX_CLAYER

typedef unsigned color_t;
typedef scroll_bar scrollbar;
typedef progress_bar progressbar;
typedef PathShow_data pathview;
typedef box_frame frame;

extern const unsigned version_ed, version_ch2, version_op;
extern const unsigned version_scrollbar, version_dbutton, version_PathShow, version_frame;

/* Define K64_BOXLIB_DIRECT before inclusion to import the original
 * entry points from -lbox_lib. The archive owns the module and canvas. */
#ifdef K64_BOXLIB_DIRECT
void edit_box_draw(edit_box *);
void edit_box_set_text(edit_box *, const char *);
void edit_box_key_safe(edit_box *, ksys_oskey_t);
void edit_box_key(edit_box *, unsigned);
void edit_box_mouse(edit_box *);
void progressbar_draw(progressbar *);
void progressbar_progress(progressbar *);
void scrollbar_v_draw(scrollbar *);
void scrollbar_h_draw(scrollbar *);
void scrollbar_v_mouse(scrollbar *);
void scrollbar_h_mouse(scrollbar *);
void PathShow_prepare(pathview *);
void PathShow_draw(pathview *);
void path_show_prepare(pathview *);
void path_show_draw(pathview *);
void init_checkbox2(check_box *);
void check_box_draw2(check_box *);
void check_box_mouse2(check_box *);
void option_box_draw(option_box **);
void option_box_mouse(option_box **);
void dbutton_draw(pict_button *);
void dbutton_mouse(pict_button *);
void dynamic_button_draw(pict_button *);
void dynamic_button_mouse(pict_button *);
void frame_draw(frame *);
#else
static void k64_box_fill(int x, int y, int w, int h, unsigned rgb)
{
    if (w > 0 && h > 0) _ksys_draw_bar(x, y, w, h, rgb);
}

static void k64_box_glyph(int x, int y, int font, unsigned rgb, const char *s)
{
    _ksys_draw_text(s, x, y, 1, rgb | ((unsigned)font << 24));
}

static const BoxCanvas k64_box_canvas = { k64_box_fill, k64_box_glyph };
static ksys_dll_t *k64_box_module;

/* Use the declarations in the native module's own header for every call.
   The first export predates the edit_box_draw name used by C callers. */
#define K64_BOX_EXPORTS(X)                    \
    X(edit_box_draw, "edit_box")              \
    X(edit_box_key, "edit_box_key")           \
    X(edit_box_mouse, "edit_box_mouse")       \
    X(edit_box_set_text, "edit_box_set_text") \
    X(scrollbar_v_draw, "scrollbar_v_draw")   \
    X(scrollbar_v_mouse, "scrollbar_v_mouse") \
    X(scrollbar_h_draw, "scrollbar_h_draw")   \
    X(scrollbar_h_mouse, "scrollbar_h_mouse") \
    X(progressbar_draw, "progressbar_draw")   \
    X(progressbar_progress, "progressbar_progress") \
    X(init_checkbox2, "init_checkbox2")       \
    X(check_box_draw2, "check_box_draw2")     \
    X(check_box_mouse2, "check_box_mouse2")   \
    X(PathShow_prepare, "PathShow_prepare")   \
    X(PathShow_draw, "PathShow_draw")         \
    X(option_box_draw, "option_box_draw")     \
    X(option_box_mouse, "option_box_mouse")   \
    X(dbutton_draw, "dbutton_draw")           \
    X(dbutton_mouse, "dbutton_mouse")         \
    X(frame_draw, "frame_draw")

#define K64_BOX_DECLARE(fn, name) static __typeof__(&fn) k64_##fn;
K64_BOX_EXPORTS(K64_BOX_DECLARE)
#undef K64_BOX_DECLARE

/* The archive registers its own cleanup. Inline users may either check
   initialization explicitly or let the first control load the module. */
static inline void kolibri_boxlib_close(void)
{
    if (k64_box_module) _ksys_dlclose(k64_box_module);
    k64_box_module = NULL;
}

static inline int kolibri_boxlib_init(void)
{
    if (k64_box_module) return 1;
    ksys_dll_t *lib = _ksys_dlopen("/LIB/BOXLIB.K64");
    if (!lib) return 0;
#define K64_BOX_BIND(fn, name) \
    k64_##fn = (__typeof__(&fn))_ksys_dlsym(lib, name); \
    if (!k64_##fn) goto missing;
    K64_BOX_EXPORTS(K64_BOX_BIND)
#undef K64_BOX_BIND
#ifndef K64_BUILD_BOX_LIB
    static int registered;
    if (!registered && atexit(kolibri_boxlib_close)) goto missing;
    registered=1;
#endif
    k64_box_module = lib;
    return 1;
missing:
    _ksys_dlclose(lib);
    return 0;
}
#undef K64_BOX_EXPORTS

#ifdef K64_BUILD_BOX_LIB
#define K64_BOX_ENSURE(control)
#else
#define K64_BOX_ENSURE(control) if (!(control) || !kolibri_boxlib_init()) return
#endif

static inline void edit_box_key_safe(edit_box *e, ksys_oskey_t key)
{
    if (key.state) return;
    K64_BOX_ENSURE(e);
    unsigned m = _ksys_get_control_key_state();
    unsigned mods = (m & 3) | ((m & 12) ? 4 : 0) | ((m & 48) ? 8 : 0);
    k64_edit_box_key(e, &k64_box_canvas, key.code, key.ctrl_key, mods);
}

static inline void k64_box_key_value(edit_box *e, unsigned value)
{
    ksys_oskey_t key;
    key.val = value;
    edit_box_key_safe(e, key);
}

/* Both queries read the same queued pointer sample for this event. */
#define K64_BOX_MOUSE(fn, type)                                      \
static inline void k64_call_##fn(type *control)                      \
{                                                                    \
    K64_BOX_ENSURE(control);                                          \
    ksys_pos_t p = _ksys_get_mouse_pos(KSYS_MOUSE_WINDOW_POS);        \
    k64_##fn(control, &k64_box_canvas, p.x, p.y,                     \
             _ksys_get_mouse_eventstate());                          \
}
K64_BOX_MOUSE(edit_box_mouse, edit_box)
K64_BOX_MOUSE(scrollbar_v_mouse, scrollbar)
K64_BOX_MOUSE(scrollbar_h_mouse, scrollbar)
K64_BOX_MOUSE(check_box_mouse2, check_box)
K64_BOX_MOUSE(option_box_mouse, option_box *)
#undef K64_BOX_MOUSE

static inline void k64_call_dbutton_mouse(pict_button *b)
{
    K64_BOX_ENSURE(b);
    ksys_pos_t p = _ksys_get_mouse_pos(KSYS_MOUSE_WINDOW_POS);
    k64_dbutton_mouse(b, &k64_box_canvas, p.x, p.y,
                      _ksys_get_mouse_eventstate(), _ksys_delay);
}

#ifndef K64_BUILD_BOX_LIB
#define K64_BOX_DRAW(fn, type)                                  \
static inline void k64_call_##fn(type *control)                 \
{                                                              \
    K64_BOX_ENSURE(control);                                    \
    k64_##fn(control, &k64_box_canvas);                         \
}
K64_BOX_DRAW(edit_box_draw, edit_box)
K64_BOX_DRAW(scrollbar_v_draw, scrollbar)
K64_BOX_DRAW(scrollbar_h_draw, scrollbar)
K64_BOX_DRAW(progressbar_draw, progressbar)
K64_BOX_DRAW(progressbar_progress, progressbar)
K64_BOX_DRAW(check_box_draw2, check_box)
K64_BOX_DRAW(PathShow_draw, pathview)
K64_BOX_DRAW(option_box_draw, option_box *)
K64_BOX_DRAW(dbutton_draw, pict_button)
K64_BOX_DRAW(frame_draw, frame)
#undef K64_BOX_DRAW

static inline void k64_call_edit_box_set_text(edit_box *e, const char *text)
{
    K64_BOX_ENSURE(e);
    k64_edit_box_set_text(e,&k64_box_canvas,text);
}

static inline void k64_call_init_checkbox2(check_box *b)
{
    K64_BOX_ENSURE(b);
    k64_init_checkbox2(b);
}

static inline void k64_call_PathShow_prepare(pathview *p)
{
    K64_BOX_ENSURE(p);
    k64_PathShow_prepare(p);
}

#define edit_box_draw k64_call_edit_box_draw
#define edit_box_set_text k64_call_edit_box_set_text
#define edit_box_key k64_box_key_value
#define edit_box_mouse k64_call_edit_box_mouse
#define scrollbar_v_draw k64_call_scrollbar_v_draw
#define scrollbar_h_draw k64_call_scrollbar_h_draw
#define scrollbar_v_mouse k64_call_scrollbar_v_mouse
#define scrollbar_h_mouse k64_call_scrollbar_h_mouse
#define progressbar_draw k64_call_progressbar_draw
#define progressbar_progress k64_call_progressbar_progress
#define init_checkbox2 k64_call_init_checkbox2
#define check_box_draw2 k64_call_check_box_draw2
#define check_box_mouse2 k64_call_check_box_mouse2
#define path_show_prepare k64_call_PathShow_prepare
#define path_show_draw k64_call_PathShow_draw
#define option_box_draw k64_call_option_box_draw
#define option_box_mouse k64_call_option_box_mouse
#define dbutton_draw k64_call_dbutton_draw
#define dbutton_mouse k64_call_dbutton_mouse
#define dynamic_button_draw dbutton_draw
#define dynamic_button_mouse dbutton_mouse
#define frame_draw k64_call_frame_draw
#endif
#undef K64_BOX_ENSURE
#endif /* K64_BOXLIB_DIRECT */
#include <clayer/tree_list.h>
#endif
