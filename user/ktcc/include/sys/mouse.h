#ifndef K64_SYS_MOUSE_H
#define K64_SYS_MOUSE_H
#include <sys/ksys.h>

/* Function 18.19 uses x in the upper half, y in the lower half. */
typedef enum KSYS_MOUSE_SETTINGS {
    KSYS_MOUSE_GET_SPEED=0, KSYS_MOUSE_SET_SPEED=1,
    KSYS_MOUSE_GET_SENS=2, KSYS_MOUSE_SET_SENS=3,
    KSYS_MOUSE_SET_POS=4, KSYS_MOUSE_SIM_STATE=5,
    KSYS_MOUSE_GET_DOUBLE_CLICK_DELAY=6, KSYS_MOUSE_SET_DOUBLE_CLICK_DELAY=7
} ksys_mouse_settings_t;

static inline uint32_t _ksys_set_mouse_settings(ksys_mouse_settings_t settings, uint32_t arg) {
    switch(settings) {
    case KSYS_MOUSE_GET_SPEED: return k64_call(13,49,0,-1,0);
    case KSYS_MOUSE_SET_SPEED: return k64_call(13,49,0,(uint16_t)arg,0);
    case KSYS_MOUSE_GET_SENS: return k64_call(13,49,1,-1,0);
    case KSYS_MOUSE_SET_SENS: return k64_call(13,49,1,(uint8_t)arg,0);
    case KSYS_MOUSE_SET_POS: return k64_call(13,139,8,arg>>16,arg&65535);
    case KSYS_MOUSE_SIM_STATE: return k64_call(13,139,9,arg,0);
    case KSYS_MOUSE_GET_DOUBLE_CLICK_DELAY: return k64_call(13,49,2,-1,0);
    case KSYS_MOUSE_SET_DOUBLE_CLICK_DELAY: return k64_call(13,49,2,(uint8_t)arg,0);
    default: return (uint32_t)-1;
    }
}
#define _ksys_set_mouse_pos(X,Y) _ksys_set_mouse_settings(KSYS_MOUSE_SET_POS, \
    ((uint32_t)(X)<<16)|((uint32_t)(Y)&65535))

enum KSYS_CURSOR_SRC {
    KSYS_CURSOR_FROM_FILE=0, KSYS_CURSOR_FROM_MEM=1, KSYS_CURSOR_INDIRECT=2
};

static inline void *_ksys_load_cursor(void *source,uint32_t flags) {
    if((uintptr_t)source<4096) return 0;
    long option=0;
    if(flags==KSYS_CURSOR_FROM_FILE) option=k64_file_encoding((const char *)source);
    else if(flags==KSYS_CURSOR_FROM_MEM) option=-1;
    long handle=k64_call(13,177,(long)source,flags,option);
    return handle>0?(void *)handle:0;
}
static inline void *_ksys_set_cursor(void *cursor) {
    long previous=k64_call(13,178,(long)cursor,0,0);
    /* Function 37.5 restores the arrow on an unknown handle. */
    if(previous==-3) previous=k64_call(13,178,0,0,0);
    return previous>0?(void *)previous:0;
}
static inline int _ksys_delete_cursor(void *cursor) {
    return k64_call(13,179,(long)cursor,0,0);
}
#endif
