#ifndef GAME_2048_GUI_H
#define GAME_2048_GUI_H
typedef unsigned char __u8;
typedef unsigned short __u16;
typedef unsigned __u32;
struct process_table_entry { int client_width,client_height; };
enum { PID_WHOAMI=-1 };
static void __menuet__get_screen_max(__u16 *,__u16 *);
static void __menuet__get_process_table(struct process_table_entry *,int);
static void __menuet__window_redraw(int);
static void define_window(int,int,int,int,unsigned,const char *);
// The original seventh argument casts a title pointer to __u32. Pass the
// actual array instead, without evaluating the i386-only cast.
#define __menuet__define_window(x,y,w,h,color,grab,name) define_window(x,y,w,h,color,header)
static void __menuet__bar(int,int,int,int,unsigned);
static void __menuet__make_button(int,int,int,int,int,unsigned);
static void __menuet__write_text(int,int,unsigned,const char *,unsigned);
static void __menuet__putimage(int,int,int,int,const char *);
static unsigned __menuet__getsystemclock(void);
static void __menuet__delay100(unsigned);
static int __menuet__wait_for_event(void);
static int __menuet__getkey(void);
static int __menuet__get_button_id(void);
#endif
