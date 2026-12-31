#ifndef K64_SYS_GUI_H
#define K64_SYS_GUI_H
/* Source-compatible subset of libc.obj/include/sys/ksys.h. */
typedef unsigned ksys_color_t;
typedef union {
    unsigned val;
    struct { short y,x; };
} ksys_pos_t;
typedef union ksys_oskey_t {
    unsigned val;
    struct { unsigned char state,code,ctrl_key; };
} ksys_oskey_t;
typedef enum KSYS_KEY_INPUT_MODE {
    KSYS_KEY_INPUT_MODE_ASCII=0, KSYS_KEY_INPUT_MODE_SCANC=1
} ksys_key_input_mode_t;
typedef struct {
    ksys_color_t frame_area, grab_bar, grab_bar_button, grab_button_text;
    ksys_color_t grab_text, work_area, work_button, work_button_text, work_text, work_graph;
} ksys_colors_table_t;
enum KSYS_MOUSE_POS { KSYS_MOUSE_SCREEN_POS=0, KSYS_MOUSE_WINDOW_POS=1 };
enum KSYS_MOUSE_BUTTON {
    KSYS_MOUSE_LBUTTON_PRESSED=1, KSYS_MOUSE_RBUTTON_PRESSED=2,
    KSYS_MOUSE_MBUTTON_PRESSED=4, KSYS_MOUSE_4BUTTON_PRESSED=8, KSYS_MOUSE_5BUTTON_PRESSED=16
};
enum KSYS_EVENT_MASK {
    KSYS_EVM_REDRAW=1, KSYS_EVM_KEY=2, KSYS_EVM_BUTTON=4,
    KSYS_EVM_BACKGROUND=16, KSYS_EVM_MOUSE=32, KSYS_EVM_IPC=64,
    KSYS_EVM_MOUSE_FILTER=0x80000000u, KSYS_EVM_CURSOR_FILTER=0x40000000
};
enum KSYS_EVENT {
    KSYS_EVENT_NONE=0, KSYS_EVENT_REDRAW=1, KSYS_EVENT_KEY=2,
    KSYS_EVENT_BUTTON=3, KSYS_EVENT_DESKTOP=5, KSYS_EVENT_MOUSE=6, KSYS_EVENT_IPC=7
};
#define KSYS_EVENTS KSYS_EVENT
/* Function 60. The kernel appends packed TID, length and payload records
 * to the eight-byte queue header. The receive helper copies one record
 * into the caller's storage and supplies the full-width sender TID. */
typedef struct {
    unsigned lock __attribute__((aligned(8)));
    unsigned used;
    unsigned char data[0];
} ksys_ipc_buffer;
typedef struct {
    unsigned long pid, datalen;
    char *data;
} ksys_ipc_msg;
int _ksys_ipc_register(void *area, unsigned long bytes);
int _ksys_ipc_send(long tid, const void *data, unsigned long bytes);
int _ksys_ipc_receive(void *area, unsigned long bytes, ksys_ipc_msg *msg, unsigned long capacity);

#define KSYS_THIS_SLOT (-1)
#define KSYS_THREAD_INFO_SIZE 1024
enum KSYS_SLOT_STATES {
    KSYS_SLOT_STATE_RUNNING=0, KSYS_SLOT_STATE_SUSPENDED=1,
    KSYS_SLOT_STATE_SUSPENDED_WAIT_EVENT=2, KSYS_SLOT_STATE_NORMAL_TERM=3,
    KSYS_SLOT_STATE_EXCEPT_TERM=4, KSYS_SLOT_STATE_WAIT_EVENT=5, KSYS_SLOT_STATE_FREE=9
};
typedef union {
    struct {
        unsigned long cpu_usage;
        unsigned short pos_in_window_stack,slot_num_window_stack,__reserved1;
        char name[12];
        unsigned long memstart,memused;
        long pid;
        int winx_start,winy_start,winx_size,winy_size;
        unsigned short slot_state,__reserved2;
        int clientx,clienty,clientwidth,clientheight;
        unsigned char window_state,event_mask,key_input_mode;
    };
    unsigned char __reserved3[KSYS_THREAD_INFO_SIZE];
} ksys_thread_t;
long _ksys_create_thread(void *entry,void *stack_top);
long _ksys_get_tid(void);
int _ksys_get_thread_slot(long);
void _ksys_thread_yield(void);
void _ksys_exit(void);
void _ksys_debug_puts(const char *);
int _ksys_thread_info(ksys_thread_t *,int);
int _ksys_center_mouse(void);
void _ksys_draw_number(int,int,int,int,unsigned);
void _ksys_draw_number_bg(unsigned,int,int,int,unsigned,unsigned);
void _ksys_start_draw(void);
void _ksys_end_draw(void);
void _ksys_create_window(unsigned,unsigned,unsigned,unsigned,const char *,ksys_color_t,unsigned);
void _ksys_change_window(int,int,int,int);
void _ksys_set_window_title(const char *);
#define _ksys_clear_window_title() _ksys_set_window_title((void *)0)
void _ksys_get_system_colors(ksys_colors_table_t *);
unsigned _ksys_get_skin_height(void);
ksys_pos_t _ksys_screen_size(void);
void _ksys_draw_pixel(unsigned,unsigned,ksys_color_t);
void _ksys_draw_bar(unsigned,unsigned,unsigned,unsigned,ksys_color_t);
void _ksys_draw_line(int,int,int,int,ksys_color_t);
void _ksys_draw_text(const char *,unsigned,unsigned,unsigned,ksys_color_t);
void _ksys_define_button(unsigned,unsigned,unsigned,unsigned,unsigned,ksys_color_t);
void _ksys_delete_button(unsigned);
unsigned _ksys_get_button(void);
unsigned _ksys_set_event_mask(unsigned);
unsigned _ksys_wait_event_timeout(unsigned);
unsigned _ksys_wait_event(void);
#define _ksys_get_event _ksys_wait_event
unsigned _ksys_check_event(void);
ksys_oskey_t _ksys_get_key(void);
void _ksys_set_key_input_mode(ksys_key_input_mode_t);
ksys_key_input_mode_t _ksys_get_key_input_mode(void);
ksys_pos_t _ksys_get_mouse_pos(int);
unsigned _ksys_get_mouse_buttons(void);
unsigned _ksys_get_mouse_eventstate(void);
unsigned _ksys_get_mouse_wheels(void);
void _ksys_delay(unsigned);
#endif
