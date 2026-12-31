#ifndef QR_KOS32SYS_H
#define QR_KOS32SYS_H
#include <sys/ksys.h>

typedef ksys_pos_t pos_t;
typedef ksys_oskey_t oskey_t;
typedef ksys_colors_table_t kolibri_system_colors;
#define color_work_area work_area
#define color_work_button work_button
#define color_work_button_text work_button_text
#define color_work_text work_text
#define kolibri_get_system_colors _ksys_get_system_colors
#define set_wanted_events_mask _ksys_set_event_mask
#define get_mouse_pos _ksys_get_mouse_pos
#define sys_create_window _ksys_create_window
#define begin_draw _ksys_start_draw
#define end_draw _ksys_end_draw
#define draw_text_sys _ksys_draw_text
#define draw_bar _ksys_draw_bar
#define KOLIBRI_EVENT_NONE KSYS_EVENT_NONE
#define KOLIBRI_EVENT_REDRAW KSYS_EVENT_REDRAW
#define KOLIBRI_EVENT_MOUSE KSYS_EVENT_MOUSE
#define KOLIBRI_EVENT_KEY KSYS_EVENT_KEY
#define KOLIBRI_EVENT_BUTTON KSYS_EVENT_BUTTON

static void define_button(unsigned xw,unsigned yh,unsigned id,unsigned color)
{
    _ksys_define_button(xw>>16,yh>>16,xw&65535,yh&65535,id,color);
}

/* The original strips a two-byte drive prefix before copying argv[0]
   into its fixed directory buffer. Supply the prefix and bound the copy. */
static const char *qr_file;
extern char cur_dir_path[256];
int qr_main(int,char **);
int main(int argc,char **argv)
{
    char path[2+sizeof(cur_dir_path)]="0:";
    const char *exe=argv[0];
    if (!strncmp(exe,"0:",2)) exe+=2;
    strcpy(path+2,strlen(exe)<sizeof(cur_dir_path) ? exe : "/");
    argv[0]=path;
    if (argc>1 && *argv[1]) qr_file=argv[1];
    return qr_main(argc,argv);
}
#define main qr_main

/* Dispatch an optional file argument through the same Open button as the
   picker. Keep the native version's Ctrl+O and Escape shortcuts. */
static unsigned qr_button;
static oskey_t qr_key;
static int get_os_event(void)
{
    static int drawn;
    qr_button=0;
    if (drawn && qr_file) {
        qr_button=10;
        return KSYS_EVENT_BUTTON;
    }
    int e=_ksys_wait_event();
    if (e==KSYS_EVENT_REDRAW) drawn=1;
    if (e==KSYS_EVENT_KEY) {
        qr_key=_ksys_get_key();
        if (!qr_key.state && qr_key.code==KSYS_SCANCODE_ESC) qr_button=1;
        if (!qr_key.state && qr_key.code==KSYS_SCANCODE_O &&
            (_ksys_get_control_key_state()&12)) qr_button=10;
        if (qr_button) return KSYS_EVENT_BUTTON;
    }
    return e;
}
#define get_key() qr_key
#define get_os_button() (qr_button ? qr_button : _ksys_get_button())
#endif
