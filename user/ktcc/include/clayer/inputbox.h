/* InputBox wrapper for KTCC. Original dynamic API by Magomed Kostoev, 2020. */
#ifndef KOLIBRI_INPUTBOX_H
#define KOLIBRI_INPUTBOX_H

#include <stdint.h>
#include <sys/dll.h>
#include <clayer/inputbox_native.h>

/* The kernel requires a thread entry in the application image. The first
   word of the invocation points to the worker in INPUTBOX.K64. */
static void k64_inputbox_entry(void *state)
{
    __asm__ volatile("cld; andq $-16, %%rsp; call *(%%rdi); mov $3, %%edi;"
                     "mov $10, %%eax; syscall; ud2" : : "D"(state) : "memory");
}

/* Keep the seven-argument KTCC API. InputBox is synchronous and waits for
   the worker before returning, including when the user cancels. */
static inline unsigned InputBox(void *buffer, char *caption, char *prompt, char *initial,
                                unsigned long flags, unsigned long capacity, void *redraw)
{
    if (!buffer || !caption || !prompt || !initial || flags > UINT32_MAX)
        return IBE_UNAVAILABLE;
    if (!capacity || capacity > UINT32_MAX) return IBE_RESULT_TOO_LONG;
    ksys_dll_t *module = _ksys_dlopen("/LIB/INPUTBOX.K64");
    if (!module) return IBE_UNAVAILABLE;
    InputBoxProc show = (InputBoxProc)_ksys_dlsym(module, "InputBox");
    unsigned status = IBE_UNAVAILABLE;
    if (show) status = show(buffer, caption, prompt, initial, (unsigned)flags,
                            (unsigned)capacity, (RedrawProc)redraw, k64_inputbox_entry);
    _ksys_dlclose(module);
    return status;
}

#endif
