#ifndef KOLIBRI_DIALOG_H
#define KOLIBRI_DIALOG_H

#include <sys/dll.h>
#include <clayer/proc_lib.h>

/* The native pickers control their own geometry. The path buffers and
   color history live inside the records, so one free releases each. */
static inline open_dialog *kolibri_new_open_dialog(unsigned mode,
    unsigned short x, unsigned short y, unsigned short width, unsigned short height)
{
    if (mode > SELECT) return NULL;
    open_dialog *d = calloc(1, sizeof(*d));
    if (d) {
        d->mode = mode;
        d->dir_default_path = "/sys";
    }
    return d;
}

static inline color_dialog *kolibri_new_color_dialog(unsigned type,
    unsigned short x, unsigned short y, unsigned short width, unsigned short height)
{
    color_dialog *d = calloc(1, sizeof(*d));
    if (d) d->type = type;
    return d;
}

#ifdef K64_DIALOG_DIRECT
/* Define before including this header and link with -ldialog. proc_lib.h
   declares the six native functions. The two version exports are DWORDs
   in the module's read-only mapping, not pointers or callable stubs. */
extern const unsigned Version_OpenDialog;
extern const unsigned Version_ColorDialog;
#else
/* All calls are synchronous. Hold the module until the picker and any
   redraw callbacks have returned, including when the user cancels. */
static inline ksys_dll_t *k64_dialog_module(void)
{
    ksys_dll_t *lib = _ksys_dlopen("/LIB/PROC_LIB.K64");
    if (!lib) return NULL;
    int (*init)(void) = (int (*)(void))_ksys_dlsym(lib, "lib_init");
    if (init && !init()) return lib;
    _ksys_dlclose(lib);
    return NULL;
}

#define K64_DIALOG_API(prefix, record)                                         \
static inline void k64_##prefix##_init(record *d)                              \
{                                                                              \
    if (!d) return;                                                            \
    d->status = UNAVAILABLE;                                                   \
    ksys_dll_t *lib = k64_dialog_module();                                     \
    if (!lib) return;                                                          \
    typedef void (*init_fn)(record *);                                         \
    init_fn init = (init_fn)_ksys_dlsym(lib, #prefix "_init");                 \
    if (init) init(d);                                                         \
    _ksys_dlclose(lib);                                                        \
}                                                                              \
static inline int k64_##prefix##_start(record *d)                              \
{                                                                              \
    if (!d) return UNAVAILABLE;                                                \
    d->status = UNAVAILABLE;                                                   \
    ksys_dll_t *lib = k64_dialog_module();                                     \
    if (!lib) return UNAVAILABLE;                                              \
    typedef int (*start_fn)(record *);                                         \
    start_fn start = (start_fn)_ksys_dlsym(lib, #prefix "_start");             \
    if (start) d->status = start(d);                                           \
    _ksys_dlclose(lib);                                                        \
    return d->status;                                                          \
}

K64_DIALOG_API(OpenDialog, open_dialog)
K64_DIALOG_API(ColorDialog, color_dialog)
#undef K64_DIALOG_API

static inline int k64_dialog_set(open_dialog *d, const char *value, const char *name)
{
    if (!d || !value) return 0;
    ksys_dll_t *lib = k64_dialog_module();
    if (!lib) return 0;
    typedef int (*set_fn)(open_dialog *, const char *);
    set_fn set = (set_fn)_ksys_dlsym(lib, name);
    int ok = set && set(d, value);
    _ksys_dlclose(lib);
    return ok;
}

#define OpenDialog_init k64_OpenDialog_init
#define OpenDialog_start k64_OpenDialog_start
#define ColorDialog_init k64_ColorDialog_init
#define ColorDialog_start k64_ColorDialog_start
#define OpenDialog_set_file_name(d, name) k64_dialog_set(d, name, "OpenDialog_set_file_name")
#define OpenDialog_set_file_ext(d, ext) k64_dialog_set(d, ext, "OpenDialog_set_file_ext")
#endif /* K64_DIALOG_DIRECT */
#endif
