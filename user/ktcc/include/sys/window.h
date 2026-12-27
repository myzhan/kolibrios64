#ifndef K64_SYS_WINDOW_H
#define K64_SYS_WINDOW_H
#include <kolibri.h>
#include <sys/gui.h>

/* Function 18 window services, implemented by SYSTEM_WINDOW_CONTROL.
 * Native GET_LAYER and MINIMIZE_ALL return their result in RDX. */
typedef struct { long status, value; } k64_window_result_t;
extern k64_window_result_t k64_window_query(long, long, long, long, long)
    __asm__("k64_call");

/* A slot can be reused after a thread exits. Address the specific lifetime
 * returned by function 9, including the tag of an attached worker window.
 * Zero is reserved by the native service for the caller's own window. */
static inline long k64_window_slot_tid(long slot)
{
    ksys_thread_t info;
    if (slot <= 0 || slot > 0x7fffffffL ||
        _ksys_thread_info(&info, (int)slot) < 0 || info.slot_state == KSYS_SLOT_STATE_FREE)
        return 0;
    return info.pid;
}

static inline void _ksys_unfocus_window(int slot)
{
    long tid = k64_window_slot_tid(slot);
    if (tid > 0) k64_call(13, 99, 9, tid, 0);
}

static inline void _ksys_focus_window(int slot)
{
    long tid = k64_window_slot_tid(slot);
    if (tid > 0) k64_call(13, 99, 4, tid, 0);
}

/* Original 18.10 minimizes the active window, even for background callers. */
static inline void _ksys_minimize_current_window(void)
{
    k64_call(13, 99, 11, 0, 0);
}

typedef enum KSYS_WIN_REMOTE_CONTROL {
    WIN_MINIMIZE_BY_SLOT = 0,
    WIN_MINIMIZE_BY_PID = 1,
    WIN_RESTORE_BY_SLOT = 2,
    WIN_RESTORE_BY_PID = 3
} ksys_win_remote_control_t;

/* Keep the full native PID/TID width used by ksys_thread_t.pid. Restoring
 * alone preserves keyboard focus. _ksys_focus_window restores and raises. */
static inline int _ksys_window_remote_control(ksys_win_remote_control_t type, long param)
{
    if ((unsigned)type > WIN_RESTORE_BY_PID) return -1;
    long id = (type & 1) ? param : k64_window_slot_tid(param);
    if (id <= 0) return -1;
    return k64_call(13, 99, (type & 2) ? 3 : 2, id, 0) ? -1 : 0;
}

static inline int _ksys_minimize_all_windows(void)
{
    k64_window_result_t r = k64_window_query(13, 99, 12, 0, 0);
    return r.status ? 0 : (int)r.value;
}

typedef enum KSYS_ZPOS {
    KSYS_ZPOS_DESKTOP = -2,
    KSYS_ZPOS_ALWAYS_BACK = -1,
    KSYS_ZPOS_NORMAL = 0,
    KSYS_ZPOS_ALWAYS_TOP = 1
} ksys_zpos_t;

/* Original 18.25 uses -1 for self. Failure returns zero for both calls. */
static inline ksys_zpos_t _ksys_get_window_zposition(long pid)
{
    if (pid != -1 && pid <= 0) return KSYS_ZPOS_NORMAL;
    k64_window_result_t r = k64_window_query(13, 99, 0, pid == -1 ? 0 : pid, 0);
    return r.status ? KSYS_ZPOS_NORMAL : (ksys_zpos_t)r.value;
}

static inline int _ksys_set_window_zposition(long pid, ksys_zpos_t position)
{
    if (pid != -1 && pid <= 0) return 0;
    return k64_call(13, 99, 1, pid == -1 ? 0 : pid, (long)position) == 0;
}
#endif
