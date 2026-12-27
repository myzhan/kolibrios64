#ifndef K64_SYS_DRAWLIMITS_H
#define K64_SYS_DRAWLIMITS_H
#include <kolibri.h>

/* 18.24 leaves the physical display mode and pitch unchanged. */
static inline void _ksys_set_draw_limits(unsigned int x, unsigned int y)
{
    if (x <= 65535 && y <= 65535)
        k64_call(13, 94, 9, (long)y << 16 | x, 0);
}
#endif
