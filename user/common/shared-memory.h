/* Native version of the KTCC sys/ksys.h named shared memory calls.
 * Each successful open belongs to the calling thread. Repeated opens
 * in the same process use one address. Close once per successful open.
 */
#ifndef K64_SHARED_MEMORY_H
#define K64_SHARED_MEMORY_H

enum KSYS_SHM_MODE {
    KSYS_SHM_OPEN = 0,
    KSYS_SHM_OPEN_ALWAYS = 4,
    KSYS_SHM_CREATE = 8,
    KSYS_SHM_READ = 0,
    KSYS_SHM_WRITE = 1
};

/* As in 68.22, a nonnull result pointer distinguishes success from an
 * error. Return 0 for creation, mapped bytes for an existing area, or
 * original E_NOTFOUND, E_ACCESS, E_NOMEM, E_PARAM on failure. */
static inline int _ksys_shm_open(const char *name, int mode, int size, char **area) {
    if (!area) return 33;
    register long bytes __asm__("r10") = size;
    long result = 10, flags = mode;
    __asm__ volatile("syscall" : "+a"(result), "+d"(flags)
                     : "D"(67L), "S"(name), "r"(bytes)
                     : "rcx", "r11", "memory", "cc");
    if (result < 0) {
        *area = 0;
        if (result == -3) return 5;
        if (result == -4 || result == -5) return 10;
        if (result == -2) return 30;
        return 33;
    }
    *area = (char *)result;
    return (int)((flags + 4095) & ~4095L);
}

static inline void _ksys_shm_close(const char *name) {
    long result = 10;
    __asm__ volatile("syscall" : "+a"(result) : "D"(68L), "S"(name)
                     : "rcx", "r11", "memory", "cc");
}
#endif
