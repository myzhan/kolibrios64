#ifndef K64_SYS_ACCESS_H
#define K64_SYS_ACCESS_H
#include <kolibri.h>

/* Original 21.11/12 and 26.11/12. SETUP_APPLY takes one byte per
 * setting. Use a field mask so concurrent changes to other fields survive.
 * The i386 kernel retained the LBA flag after removing direct LBA reads. */
static inline int _ksys_allow_HD(int param)
{
    return k64_call(13, 115, 1, (long)(param & 1) << 32, 16) < 0 ? -1 : 0;
}

static inline int _ksys_get_HD(void)
{
    long state = k64_call(13, 115, 0, 0, 0);
    return state < 0 ? -1 : (state >> 32) & 1;
}

static inline int _ksys_allow_PCI(int param)
{
    return k64_call(13, 115, 1, (long)(param & 1) << 40, 32) < 0 ? -1 : 0;
}

static inline int _ksys_get_PCI(void)
{
    long state = k64_call(13, 115, 0, 0, 0);
    return state < 0 ? -1 : (state >> 40) & 1;
}
#endif
