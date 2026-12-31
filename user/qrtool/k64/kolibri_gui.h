#ifndef QR_KOLIBRI_GUI_H
#define QR_KOLIBRI_GUI_H
#include <clayer/t_edit.h>
typedef tedit editor;
extern editor *tedit1;
void tedit1_print(const char *,int,int);

/* Match C_Layer's editor geometry and default 8x16 insert mode. The
   KTCC TextEditor owns its scrollbars and the growable text buffer. */
static editor *kolibri_new_editor(unsigned xw,unsigned yh,unsigned font,
                                  unsigned chars,void **focus)
{
    editor *ed=calloc(1,sizeof(*ed));
    if (!ed) exit(1);
    ed->wnd_l=xw>>16;
    ed->wnd_t=yh>>16;
    ed->wnd_w=xw&65535;
    ed->wnd_h=yh&65535;
    ed->rec_l=30;
    ed->rec_t=20;
    if (!font) font=0x10;
    ed->font_size=font<<24;
    ed->rec_w=(font&16 ? 8 : 6)*((font&7)+1);
    ed->rec_h=(font&16 ? 16 : 9)*((font&7)+1);
    ed->el_focus=focus;
    ed->max_chars=chars;
    ed->increase_size=chars/2;
    ed->cur_ins=1;
    ed->color_cursor=0x404040;
    ed->color_wnd_work=0xffffff;
    ed->color_wnd_capt=0xd0d0d0;
    ed->color_wnd_bord=0x555555;
    ed->color_select=0x90bbff;
    if (!ted_init(ed)) exit(1);
    ed->scr_w->ar_offset=ed->scr_h->ar_offset=1;
    ed->scr_w->btn_height=ed->scr_h->btn_height=12;
    ed->scr_w->size_x=ed->scr_h->size_y=16;
    ted_init_scroll_bars(ed,7);
    return ed;
}

static void editor_key(editor *ed,oskey_t key)
{
    unsigned char table[128];
    unsigned control=_ksys_get_control_key_state();
    unsigned layout=control&3 ? KSYS_KEYBOARD_LAYOUT_SHIFT :
                    control&48 ? KSYS_KEYBOARD_LAYOUT_ALT : KSYS_KEYBOARD_LAYOUT_NORMAL;
    if (!key.state && key.code<128 && !_ksys_keyboard_layout(layout,table))
        ted_key(ed,table,control,key.val);
}

static void qr_error(const char *message)
{
    ted_clear(tedit1,1);
    tedit1_print(message,-1,1);
}
#endif
