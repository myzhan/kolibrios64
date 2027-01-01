#pragma once
using __u8 = unsigned char;
using __u16 = unsigned short;
using __u32 = unsigned int;
using process_table_entry = struct process_table_entry_;

static void __menuet__get_process_table(process_table_entry *, int);
static void __menuet__window_redraw(int);
static void __menuet__define_window(int, int, int, int, unsigned, int, int);
static void __menuet__write_text(int, int, unsigned, const char *, int);
static int __menuet__check_for_event();
static int __menuet__getkey();
