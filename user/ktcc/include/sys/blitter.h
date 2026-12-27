#ifndef K64_SYS_BLITTER_H
#define K64_SYS_BLITTER_H
#include <stdint.h>
#include <kolibri.h>

/* Function 73 reads a BGRX source and clips both rectangles without
 * scaling. The i386 KTCC field named depth actually contains the address
 * at offset 32. Widen that field and also expose a typed pointer alias. */
#pragma pack(push, 1)
typedef struct {
    int32_t dst_x, dst_y;
    uint32_t dst_w, dst_h;
    int32_t src_x, src_y;
    uint32_t src_w, src_h;
    union {
        uintptr_t depth;
        const void *bitmap;
    };
    uint32_t pitch;  /* signed row distance in bytes, including padding */
} ksys_blitter_params_t;
#pragma pack(pop)

enum {
    KSYS_BLIT_COPY = 0,
    KSYS_BLIT_CLIENT_RELATIVE = 1u << 29
};

static inline void _ksys_blitter(uint32_t flags, ksys_blitter_params_t *params)
{
    /* K64 SYSTEM_BLIT_BITMAP adds a zero dword after the packed fields.
     * Keep it private so callers assigning the original ten fields need
     * neither a new initializer nor zeroed structure padding. */
    struct {
        ksys_blitter_params_t source;
        uint32_t reserved;
    } request;
    if (!params) return;
    request.source = *params;
    request.reserved = 0;
    /* Original video/blitter.inc only tests bit 29. Other bits, including
     * the documented B/T bits, still produce an ordinary opaque copy. */
    k64_call(13, 155, flags & KSYS_BLIT_CLIENT_RELATIVE, (long)&request, 0);
}
#endif
