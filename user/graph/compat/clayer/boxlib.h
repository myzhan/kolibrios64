#pragma once
#include <sys/ksys.h>
typedef struct {
    int width,left,top;
    unsigned background,selection,focus,edge,ink,max;
    char *text;
    unsigned flags,size,pos,offset;
} edit_box;
static void edit_box_mouse(edit_box *);
static void edit_box_draw(edit_box *);
static void edit_box_key_safe(edit_box *,ksys_oskey_t);
