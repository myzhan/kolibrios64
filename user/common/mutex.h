/* Native version of programs/develop/ktcc/libc.obj/source/sys/mutex.h.
 * Use with native-calls.inc. The lock and handle live in the owning
 * process. Initialize once before sharing with threads. Never copy a
 * live mutex, and destroy only when callers have finished using it.
 */
#ifndef K64_MUTEX_H
#define K64_MUTEX_H

extern long native_call(long, long, long, long, long);
#define K64_FUTEX_CALL native_call
#include "../ktcc/include/sys/futex.h"

#define MUTEX_FREE 1
#define MUTEX_LOCKED 0

typedef struct {
    volatile int lock_state;
    long id;
} __libc_mutex_t;

static inline int __libc_mutex_init(__libc_mutex_t *m) {
    m->lock_state = MUTEX_FREE;
    m->id = _ksys_futex_create(&m->lock_state);
    return m->id > 0 ? 0 : -1;
}

static inline int __libc_mutex_trylock(__libc_mutex_t *m) {
    int expected = MUTEX_FREE;
    return __atomic_compare_exchange_n(&m->lock_state, &expected, MUTEX_LOCKED,
                                       0, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED) ? 0 : -1;
}

static inline int __libc_mutex_lock(__libc_mutex_t *m) {
    while (__libc_mutex_trylock(m)) {
        int result = _ksys_futex_wait(m->id, MUTEX_LOCKED, 0);
        if (result && result != -2) return result;
    }
    return 0;
}

static inline void __libc_mutex_unlock(__libc_mutex_t *m) {
    __atomic_store_n(&m->lock_state, MUTEX_FREE, __ATOMIC_RELEASE);
    _ksys_futex_wake(m->id, 1);
}

static inline int __libc_mutex_destroy(__libc_mutex_t *m) {
    if (__atomic_load_n(&m->lock_state, __ATOMIC_RELAXED) != MUTEX_FREE ||
        _ksys_futex_destroy(m->id)) return -1;
    m->id = 0;
    return 0;
}
#endif
