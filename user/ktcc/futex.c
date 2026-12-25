/* Adapted from programs/develop/ktcc/libc.obj/samples/futex.c
 * by turbocat (Maxim Logaev), with help from Vitaly Krylov. */
#include <sys/ksys.h>
#include <stdio.h>

#define TH_LOCK 1
#define TH_UNLOCK 0
static volatile int glob_var, th_lock;
static long futex;

static void th_main(void)
{
    _ksys_debug_puts("Child thread start\n");
    if (_ksys_futex_wait(futex, TH_LOCK, 0) == 0 && th_lock == TH_UNLOCK)
        glob_var = 99;
    _ksys_debug_puts("Child thread end\n");
    _ksys_exit();
}

int main(void)
{
    _ksys_debug_puts("Parent thread start\n");
    futex = _ksys_futex_create(&th_lock);
    if (futex <= 0) return 1;
    th_lock = TH_LOCK;
    if (_ksys_futex_wait(futex, TH_UNLOCK, 1) != -2 ||
        _ksys_futex_wait(futex, TH_LOCK, 1) != -1) return 2;
    glob_var = 88;
    long tid = _ksys_create_thread(th_main, NULL);
    if (tid == -1) return 3;
    /* Confirm the worker is actually waiting before releasing the lock. */
    unsigned start = _ksys_get_tick_count();
    ksys_thread_t info;
    for (;;) {
        int slot = _ksys_get_thread_slot(tid);
        if (!slot || _ksys_thread_info(&info, slot) < 0 || info.pid != tid ||
            _ksys_get_tick_count() - start > 300) return 4;
        if (info.slot_state == KSYS_SLOT_STATE_WAIT_EVENT) break;
        _ksys_thread_yield();
    }
    if (glob_var != 88 || _ksys_futex_destroy(futex) != -1) return 5;
    th_lock = TH_UNLOCK;
    if (_ksys_futex_wake(futex, 1) != 1) return 6;
    while (_ksys_get_thread_slot(tid)) _ksys_thread_yield();
    if (glob_var != 99 || _ksys_futex_destroy(futex)) return 7;
    _ksys_debug_puts("Futex test OK :)\n");
    puts("Futex test OK");
    return 0;
}
