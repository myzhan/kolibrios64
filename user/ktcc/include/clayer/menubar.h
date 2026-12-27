/* KTCC BoxLib MenuBar. Include this header and link with -lbox_lib.
 * Text is the title followed by NUL-terminated items. text_end points
 * immediately after the last item's NUL. A selected string borrows storage
 * from text_pointer. The C_Layer constructors allocate that storage once.
 */
#ifndef K64_MENUBAR_H
#define K64_MENUBAR_H
#include <sys/ksys.h>

typedef struct {
    uint32_t type;                       /* 1 for a direct command */
    uint32_t x_w, y_h;                   /* x << 16 | width, y << 16 | height */
    char *text_pointer, *pos_pointer, *text_end;
    union { uint32_t mouse_pos, ret_key; }; /* 1 left, 2 right */
    uint32_t mouse_keys;
    uint32_t x_w1, y_h1;
    ksys_color_t bckg_col, frnt_col, menu_col;
    uint32_t select;
    char *out_select;
    char *buf_adress;
    char *procinfo;
    uint32_t click, cursor, cursor_old, interval, cursor_max, extended_key;
    ksys_color_t menu_sel_col, bckg_text_col, frnt_text_col;
    uint32_t mouse_keys_old, font_height;
    uint32_t cursor_out;                 /* 1-based item or zero for cancellation */
    uint32_t get_mouse_flag;
} menubar;

extern const unsigned version_menu_bar;
void menu_bar_draw(menubar *);
void menu_bar_mouse(menubar *);
void menu_bar_activate(menubar *);

/* Free text_pointer when done. Also free the result of kolibri_new_*.
 * items is a NULL-terminated array of title and item strings. */
menubar *kolibri_menubar(menubar *, unsigned x_w, unsigned y_h,
                         unsigned short sub_w, unsigned short sub_h, char **items,
                         unsigned sel_font, unsigned unsel_font, unsigned top_bg,
                         unsigned top_select, unsigned sub_bg, unsigned sub_select);
menubar *kolibri_new_menubar(unsigned x_w, unsigned y_h,
                             unsigned short sub_w, unsigned short sub_h, char **items,
                             unsigned sel_font, unsigned unsel_font, unsigned top_bg,
                             unsigned top_select, unsigned sub_bg, unsigned sub_select);
menubar *kolibri_menubar_def(menubar *, unsigned x_w, unsigned y_h,
                             unsigned short sub_w, unsigned short sub_h, char **items);
menubar *kolibri_new_menubar_def(unsigned x_w, unsigned y_h,
                                 unsigned short sub_w, unsigned short sub_h, char **items);
#endif
