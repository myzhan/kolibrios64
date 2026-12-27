#ifndef K64_SYS_TERMINATE_H
#define K64_SYS_TERMINATE_H
#include <sys/window.h>

/* Original 18.18 accepts both process and thread identifiers. Keep the
 * full native width of ksys_thread_t.pid: bit 62 tags a lifetime TID.
 * A process close is asynchronous. Both services protect our own main
 * thread, and a worker that terminates itself never returns. */
static inline int _ksys_kill_by_pid(long pid)
{
    if (pid <= 0) return -1;
    long status = (pid & (1L << 62)) ? k64_call(10, 52, pid, 0, 0)
                                     : k64_call(13, 2, pid, 0, 0);
    return status == 0 ? 0 : -1;
}

/* Original 18.2 has no return value. Resolve a global slot exactly once
 * so its next occupant cannot become the target after a context switch. */
static inline void _ksys_kill_by_slot(int slot)
{
    long tid = k64_window_slot_tid(slot);
    if (tid > 0) _ksys_kill_by_pid(tid);
}
#endif
