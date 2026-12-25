#ifndef K64_SYS_FUTEX_H
#define K64_SYS_FUTEX_H
#ifndef K64_FUTEX_CALL
#include <kolibri.h>
#define K64_FUTEX_CALL k64_call
#endif
#define K64_FUTEX_OBJECT_LIMIT 1024

static inline long _ksys_futex_create(volatile int *word) {
    return K64_FUTEX_CALL(10, 63, (long)word, 0, 0);
}
static inline int _ksys_futex_destroy(long id) {
    return (int)K64_FUTEX_CALL(10, 64, id, 0, 0);
}
static inline int _ksys_futex_wait(long id, unsigned expected, unsigned timeout) {
    return (int)K64_FUTEX_CALL(10, 65, id, expected, timeout);
}
static inline int _ksys_futex_wake(long id, unsigned maximum) {
    return (int)K64_FUTEX_CALL(10, 66, id, maximum, 0);
}

#undef K64_FUTEX_CALL
#endif
