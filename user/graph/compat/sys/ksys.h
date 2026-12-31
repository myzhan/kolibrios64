#pragma once
#include <stdint.h>

typedef unsigned ksys_color_t;
typedef struct { unsigned size; } ksys_bdfe_t;
typedef struct { int winx_size,winy_size,window_state; } ksys_thread_t;
typedef struct { unsigned char code,scan; } ksys_oskey_t;
enum { KSYS_EVENT_REDRAW=1, KSYS_EVENT_KEY, KSYS_EVENT_BUTTON };
static int _ksys_file_get_info(const char *,ksys_bdfe_t *);
static int _ksys_file_read_file(const char *,unsigned,unsigned,char *,unsigned *);
static void _ksys_start_draw(void) {}
static void _ksys_end_draw(void) {}
static void _ksys_create_window(int,int,int,int,const char *,unsigned,int);
static void _ksys_thread_info(ksys_thread_t *,unsigned);
static int _ksys_get_skin_height(void) { return 24; }
static void _ksys_draw_line(int,int,int,int,unsigned);
static void _ksys_draw_text(const char *,int,int,unsigned,unsigned);
static void _ksys_draw_bar(int,int,int,int,unsigned);
static void _ksys_define_button(int,int,int,int,int,unsigned);
static void _ksys_debug_puts(const char *s) { (void)s; }
static void _ksys_set_event_mask(unsigned);
static int _ksys_get_event(void);
static int _ksys_get_button(void);
static ksys_oskey_t _ksys_get_key(void);
static void _ksys_exit(void);
static void _ksys_exec(const char *,const char *);
