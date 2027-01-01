#ifndef RW_STDLIB_H
#define RW_STDLIB_H

// Private freestanding environment for this sample. The upstream program
// uses the result of malloc immediately, so fail before returning a null.
extern long native_call(long, long, long, long, long);
extern _Noreturn void native_exit(int status);
#define PROC(op,a,b) native_call(10, op, (long)(a), (long)(b), 0)

static long rw_handle;
static void unload_rasterworks(void) {
    if (rw_handle > 0) PROC(25, rw_handle, 0);
    rw_handle = 0;
}

_Noreturn void exit(int status) {
    unload_rasterworks();
    native_exit(status);
}

void *malloc(unsigned long size) {
    long block = PROC(48, size, 0);
    if (block <= 0) exit(1);
    return (void *)block;
}
#endif
