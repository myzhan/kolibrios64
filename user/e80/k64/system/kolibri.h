/* E80's 32-bit OS interface on native KTCC. */
#ifndef E80_K64_H
#define E80_K64_H
#include <sys/ksys.h>
#include <z80/z80.h>

typedef struct {
    unsigned p00, p04, p08, p12, p16;
    char p20;
    char *p21;
} kol_struct70;

typedef ksys_dll_t kol_struct_import;
kol_struct_import *kol_cofflib_load(const char *);
void *kol_cofflib_procload(kol_struct_import *, const char *);
int e80_transfer(const kol_struct70 *, Z80Regs *, char *, size_t);
void kol_screen_get_size(unsigned *, unsigned *);
void kol_wnd_define(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, char *);

#define _stdcall
#define kol_time_tick _ksys_get_tick_count
#define kol_paint_start _ksys_start_draw
#define kol_paint_end _ksys_end_draw
#define kol_skin_height _ksys_get_skin_height
#define kol_paint_image(x,y,w,h,p) _ksys_draw_bitmap(p,x,y,w,h)
#define kol_key_mode_set _ksys_set_key_input_mode
#define kol_key_get() (_ksys_get_key().val)
#define kol_btn_get() (_ksys_get_button()<<8)
#define kol_event_wait_time _ksys_wait_event_timeout
/* The original loop already sleeps in kol_event_wait_time. */
#define kol_screen_wait_rr _ksys_thread_yield
#define kol_sleep _ksys_delay
#define kol_exit _ksys_exit
#define KOL_PARAM (*e80_param)
#define time e80_flash_time

/* Each original call knows the full register block and RAM pointers.
   The two SNA functions additionally have a local char buffer[27] which
   shadows this fallback. Pass the live objects to libc, never dereference
   e80.c's explicitly narrowed file.p16. Every caller returns void. */
static char buffer[1];
#define kol_file_70(f) do { \
    if (!e80_transfer((f),regs,buffer,sizeof(buffer))) return; \
} while (0)
#endif
