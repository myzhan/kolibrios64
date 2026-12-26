#ifndef K64_SYS_DLL_H
#define K64_SYS_DLL_H
#include <kolibri.h>
#include <stdlib.h>
#include <string.h>

/* KTCC libc.obj/sys/ksys.h export pairs backed by a native module.
   Keep the original ordinal order, skipping anonymous entries. */
typedef struct {
    char *func_name;
    void *func_ptr;
} ksys_dll_t;

typedef struct {
    ksys_dll_t table[257];
    long handle;
    char names[256][64];
} k64_module;

static inline int _ksys_dlclose(ksys_dll_t *table)
{
    if (!table) return -1;
    k64_module *module = (k64_module *)table;
    long rc = k64_call(10, 25, module->handle, 0, 0);
    free(module);
    return rc < 0 ? -1 : 0;
}

static inline ksys_dll_t *_ksys_dlopen(const char *path)
{
    if (!path || !*path) return NULL;
    k64_module *module = malloc(sizeof(*module));
    if (!module) return NULL;
    long handle = k64_call(10, 23, (long)path, 0, 0);
    if (handle < 0) {
        free(module);
        return NULL;
    }
    module->handle = handle;
    unsigned used = 0;
    for (unsigned i = 0; i < 256; i++) {
        char *name = module->names[used];
        long n = k64_call6(10, 32, handle, i, (long)name, 64, 0);
        if (n == -3) break;
        if (!n) continue;
        if (n < 0 || n >= 64) goto failed;
        long address = k64_call(10, 24, handle, i, 0);
        if (address <= 0) goto failed;
        module->table[used].func_name = name;
        module->table[used++].func_ptr = (void *)address;
    }
    module->table[used].func_name = NULL;
    module->table[used].func_ptr = NULL;
    return module->table;
failed:
    _ksys_dlclose(module->table);
    return NULL;
}

static inline void *_ksys_dlsym(ksys_dll_t *table, const char *fun_name)
{
    if (!table || !fun_name) return NULL;
    for (unsigned i = 0; table[i].func_name; i++)
        if (!strcmp(fun_name, table[i].func_name)) return table[i].func_ptr;
    return NULL;
}
#endif
