#include "shared-memory.h"

extern long native_call(long, long, long, long, long);
extern long wait_child(long);
extern void peer_entry(void) __attribute__((visibility("hidden")));
static volatile long *control;
static char *common;
static unsigned char info[120];

static long raw(long op, const char *name) {
    return native_call(10, op, (long)name, 0, 0);
}

static int missing(const char *name) {
    char *data;
    return _ksys_shm_open(name, KSYS_SHM_OPEN, 0, &data) == 5 && !data;
}

static int wait_value(long expected) {
    for (int i = 0; i < 300; ++i) {
        if (__atomic_load_n(control, __ATOMIC_ACQUIRE) == expected) return 1;
        native_call(10, 4, 1, 0, 0);
    }
    return 0;
}

void peer(long action) {
    char *a, *b;
    if (action == 1) {
        if (raw(68, "shared") != -3 ||
            _ksys_shm_open("shared", KSYS_SHM_OPEN, 0, &a) != 8192 || a != common ||
            _ksys_shm_open("shared", KSYS_SHM_OPEN_ALWAYS, 1, &b) != 8192 || a != b)
            return;
        _ksys_shm_close("shared");
        a[4096] = 'W';
        __atomic_store_n(control, 1, __ATOMIC_RELEASE);
        if (!wait_value(2) || a[4096] != 'M') return;
        __atomic_store_n(control, 3, __ATOMIC_RELEASE);
        return;  /* last reference released by THREAD_EXIT */
    }
    if (action == 2) {
        if (_ksys_shm_open("owner", KSYS_SHM_CREATE, 1, &a) ||
            _ksys_shm_open("owner", KSYS_SHM_OPEN, 0, &b) != 4096 || a != b)
            return;
        __atomic_store_n(control, 4, __ATOMIC_RELEASE);
        native_call(15, 64, -1, 0, 0);
    }
}

static int child(void) {
    char *a;
    if (_ksys_shm_open("private", KSYS_SHM_WRITE, 0, &a) != 10 || a ||
        _ksys_shm_open("private", KSYS_SHM_READ, 0, &a) != 4096 || *a != 'R' ||
        native_call(10, 63, (long)a, 0, 0)) return 20;
    if (_ksys_shm_open("control", KSYS_SHM_WRITE, 0, &a) != 4096) return 21;
    control = (volatile long *)a;
    long slot = native_call(10, 2, (long)peer_entry, 2, 0);
    if (slot <= 0 || !wait_value(4)) return 22;
    /* Publish the worker's lifetime TID only after its mapping exists. */
    long self = native_call(10, 1, 0, 0, 0);
    control[1] = native_call(10, 37, self, slot, 0);
    __atomic_store_n(control, 5, __ATOMIC_RELEASE);
    if (native_call(15, 64, 600, 0, 0) != 64 || !missing("owner")) return 23;
    return 42;
}

int probe(const char *arg) {
    if (*arg == 'x') return child();
    char *a, *b;
    if (_ksys_shm_open("control", KSYS_SHM_OPEN_ALWAYS | KSYS_SHM_WRITE, 16, &a)) return 1;
    control = (volatile long *)a;
    if (_ksys_shm_open("control", KSYS_SHM_CREATE, 1, &b) != 10 || b ||
        _ksys_shm_open("shared", KSYS_SHM_CREATE, 4097, &common) ||
        raw(42, "shared") != -3 || native_call(10, 28, (long)common, 0, 0) != -3)
        return 2;
    long slot = native_call(10, 2, (long)peer_entry, 1, 0);
    if (slot <= 0 || !wait_value(1) || common[4096] != 'W') return 3;
    _ksys_shm_close("shared");
    if (raw(68, "shared") != -3 || common[4096] != 'W') return 4;
    common[4096] = 'M';
    __atomic_store_n(control, 2, __ATOMIC_RELEASE);
    if (!wait_value(3)) return 5;
    long self = native_call(10, 1, 0, 0, 0);
    for (int i = 0; i < 300 && native_call(10, 37, self, slot, 0) > 0; ++i)
        native_call(10, 4, 1, 0, 0);
    if (!missing("shared")) return 6;

    if (_ksys_shm_open("mixed", KSYS_SHM_CREATE, 100, &a) ||
        raw(41, "mixed") != (long)a || raw(41, "mixed") != (long)a) return 7;
    _ksys_shm_close("mixed");
    *a = 'V';
    if (_ksys_shm_open("mixed", KSYS_SHM_OPEN, 0, &b) != 4096 ||
        b != a || *b != 'V' || raw(42, "mixed") || raw(42, "mixed") != -3) return 8;
    _ksys_shm_close("mixed");
    if (!missing("mixed")) return 9;

    if (_ksys_shm_open("private", KSYS_SHM_CREATE, 1, &a)) return 10;
    *a = 'R';
    long pid = native_call(10, 0, (long)"/PROGRAMS/RUN.BIN", (long)"x", 0);
    if (pid <= 0 || !wait_value(5)) return 11;
    long tid = control[1];
    if (tid <= 0) return 12;
    for (int i = 0; i < 300; ++i) {
        if (!native_call(13, 88, pid, 0, (long)info) && info[68] == 4 &&
            !native_call(13, 88, tid, -1, (long)info) && info[68] == 4) break;
        if (i == 299) return 13;
        native_call(10, 4, 1, 0, 0);
    }
    if (native_call(10, 52, tid, 0, 0) || !missing("owner")) return 14;
    if (native_call(10, 6, pid, (long)"!", 1) || wait_child(pid) != 42) return 15;
    _ksys_shm_close("private");
    _ksys_shm_close("control");
    if (!missing("private") || !missing("control")) return 16;
    return 0;
}
