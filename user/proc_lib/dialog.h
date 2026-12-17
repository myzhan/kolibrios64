// Native counterpart of ktcc/libc.obj/include/clayer/dialog.h.
// Callers zero-initialize each structure, then call init and start.
// Calls are synchronous. Optional callbacks service redraws while waiting.
#pragma once
#include "color-dialog.h"
enum { OPEN, SAVE, SELECT };
enum { NOT_SUCCESS, SUCCESS, UNAVAILABLE };
typedef struct {
    unsigned size; // Bytes in NUL-terminated extension strings, e.g. 8 for "TXT\0BMP\0".
    char data[];
} od_filter;
typedef struct {
    unsigned mode,status;
    char openfile_path[4096],opendir_path[4096],filename_area[1024];
    const char *dir_default_path;
    const od_filter *filter_area;
    void (*draw_window)(void);
} open_dialog;
typedef struct {
    unsigned type,status,color_type,color;
    struct ColorDialogState history;
    void (*draw_window)(void);
} color_dialog;
int lib_init(void);
void OpenDialog_init(open_dialog *);
int OpenDialog_set_file_name(open_dialog *,const char *name);
int OpenDialog_set_file_ext(open_dialog *,const char *extension);
int OpenDialog_start(open_dialog *);
void ColorDialog_init(color_dialog *);
int ColorDialog_start(color_dialog *);
