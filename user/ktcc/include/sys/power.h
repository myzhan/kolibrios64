#ifndef K64_SYS_POWER_H
#define K64_SYS_POWER_H
#include <kolibri.h>
#include <stdint.h>

/* Original 18.9. K64 requires foreground ownership and checks for open
 * writers. It cannot reload an i386 kernel.mnt from a RAM disk. */
enum KSYS_SHD_PARAM {
    KSYS_SHD_POWEROFF = 2,
    KSYS_SHD_REBOOT = 3,
    KSYS_SHD_RESTART_KRN = 4
};

static inline void _ksys_shutdown(uint32_t mode)
{
    if (mode == KSYS_SHD_POWEROFF || mode == KSYS_SHD_REBOOT)
        k64_call(13, 43, mode, 0, 0);
}
#endif
