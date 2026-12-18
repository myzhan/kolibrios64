#include "mutex.h"

extern void peer_entry(void) __attribute__((visibility("hidden")));
static __libc_mutex_t guard;
static volatile int counter;
static int done;
static int results[8];
static long handles[K64_FUTEX_OBJECT_LIMIT];
extern long probe_free_bytes(void);
static volatile int control_word;
static long object;
static unsigned char info[120];

static int compete(void) {
    for (int i = 0; i < 12; ++i) {
        if (__libc_mutex_lock(&guard)) return -1;
        int value = counter;
        if (!i) native_call(10, 4, 1, 0, 0);
        counter = value + 1;
        __libc_mutex_unlock(&guard);
    }
    return 0;
}

void peer(long n) {
    results[n] = n >= 4 ? compete() : _ksys_futex_wait(object, 0, 0);
    __atomic_fetch_add(&done, 1, __ATOMIC_RELEASE);
}

static int wait_done(int n) {
    for (int i = 0; i < 500; ++i) {
        if (__atomic_load_n(&done, __ATOMIC_ACQUIRE) >= n) return 1;
        native_call(10, 4, 1, 0, 0);
    }
    return 0;
}

static int waiting(long slot) {
    if (slot <= 0) return 0;
    for (int i = 0; i < 100; ++i) {
        if (!native_call(13, 88, 0, slot, (long)info) && info[68] == 5) return 1;
        native_call(10, 4, 1, 0, 0);
    }
    return 0;
}

static long launch(long n) {
    return native_call(10, 2, (long)peer_entry, n, 0);
}

/* Mix two user mappings in one slab and completely invalidate the next.
 * The last page remains populated, so lookups must work across holes. */
static int transient(int i) {
    return (i < 128 && (i & 1)) || (i >= 128 && i < 256);
}

static int exercise_slots(void) {
    long block = native_call(10, 48, 4096, 0, 0);
    if (block <= 0) return 11;
    long before = probe_free_bytes();
    for (int i = 0; i < K64_FUTEX_OBJECT_LIMIT; ++i) {
        volatile int *word = transient(i) ? (volatile int *)block : &control_word;
        if (!(handles[i] = _ksys_futex_create(word))) return 12;
        if (i == 127 && before - probe_free_bytes() != 4096) return 13;
    }
    if (_ksys_futex_create(&control_word) || before - probe_free_bytes() != 8*4096) return 14;
    if (native_call(10, 49, block, 0, 0)) return 15;
    for (int i = 0; i < K64_FUTEX_OBJECT_LIMIT; ++i) {
        long old = handles[i];
        if (!transient(i)) {
            if (_ksys_futex_wait(old, 1, 0) != -2) return 16;
            continue;
        }
        if (_ksys_futex_wake(old, 1) != -3) return 17;
        handles[i] = _ksys_futex_create(&control_word);
        if (!handles[i] || _ksys_futex_destroy(old) != -1) return 18;
    }
    if (_ksys_futex_create(&control_word)) return 19;
    long full = probe_free_bytes();
    for (int i = K64_FUTEX_OBJECT_LIMIT; i-- > 0;)
        if (_ksys_futex_destroy(handles[i])) return 20;
    if (probe_free_bytes() - full != 8*4096) return 21;
    return 0;
}

int probe(const char *arg) {
    if (*arg == 'x') {
        long id = 0;
        if (native_call(15, 64, 500, 0, 0) != 64) return 1;
        if (native_call(10, 7, (long)&id, 8, 0) != 8) return 1;
        /* Exit with live handles on several pages. */
        for (int i = 0; i < 385; ++i)
            if (!_ksys_futex_create(&control_word)) return 1;
        return _ksys_futex_destroy(id) == -1 && _ksys_futex_wake(id, 1) == -3 ? 42 : 1;
    }
    if (_ksys_futex_create(0) || _ksys_futex_create((volatile int *)((long)&control_word + 1)) ||
        _ksys_futex_create((volatile int *)0x100400000UL)) return 1;
    int slots = exercise_slots();
    if (slots) return slots;
    object = _ksys_futex_create(&control_word);
    long alias = _ksys_futex_create(&control_word);
    if (!object || !alias || alias == object || _ksys_futex_destroy(handles[0]) != -1 ||
        _ksys_futex_wait(object, 1, 0) != -2 || _ksys_futex_wait(object, 0, 2) != -1) return 3;
    long pid = native_call(10, 0, (long)"/PROGRAMS/RUN.BIN", (long)"x", 0);
    if (pid <= 0 || native_call(10, 6, pid, (long)&object, 8)) return 4;
    extern long wait_child(long);
    if (wait_child(pid) != 42) return 4;
    results[0] = results[1] = 99;
    if (!waiting(launch(0)) || !waiting(launch(1)) || _ksys_futex_destroy(object) != -1 ||
        _ksys_futex_wake(alias, 2) || native_call(10, 13, (long)&control_word, 2, 0)) return 5;
    control_word = 1;
    if (_ksys_futex_wake(object, 1) != 1 || !wait_done(1) || results[0] ||
        _ksys_futex_wake(object, 1) != 1 || !wait_done(2) || results[1] ||
        _ksys_futex_destroy(object) || _ksys_futex_destroy(alias)) return 6;
    long block = native_call(10, 48, 4096, 0, 0);
    if (block <= 0 || !(object = _ksys_futex_create((volatile int *)block))) return 7;
    /* An unchanged control word must put the woken thread back to sleep. */
    long slot = launch(2);
    if (!waiting(slot) || _ksys_futex_wake(object, 1) != 1 || !waiting(slot) ||
        native_call(10, 49, block, 0, 0) || !wait_done(3) || results[2] != -11 ||
        _ksys_futex_wake(object, 1) != -3) return 7;
    if (__libc_mutex_init(&guard) || __libc_mutex_trylock(&guard) ||
        !__libc_mutex_trylock(&guard) || !__libc_mutex_destroy(&guard)) return 8;
    for (int n = 4; n < 8; ++n)
        if (!waiting(launch(n))) return 9;
    __libc_mutex_unlock(&guard);
    if (compete() || !wait_done(7) || counter != 60 || __libc_mutex_destroy(&guard)) return 10;
    return 0;
}
