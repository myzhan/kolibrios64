/* KTCC libc.obj/include/clayer/buf2d.h, native BUF2D.K64 bindings. */
#ifndef KOLIBRI_BUF2D_H
#define KOLIBRI_BUF2D_H

#include <sys/ksys.h>

/* The fields retain their C names. Natural alignment gives the same
 * trailing padding as user/buf2d/buf2d.h, needed when a resize replaces
 * the descriptor. The pixel rows are packed independently of that ABI. */
typedef struct {
    unsigned *buf_pointer;
    uint16_t left, top;
    unsigned width, height, bgcolor;
    uint8_t color_bit;
} buf2d_struct;
typedef char k64_buf2d_size[sizeof(buf2d_struct) == 32 ? 1 : -1];

enum BUF2D_ALGORITM_FILTR {
    SIERRA_LITE, FLOYD_STEINBERG, BURKERS, HEAVYIRON_MOD, ATKINSON
};

enum BUF2D_OPT_CROP {
    BUF2D_OPT_CROP_TOP = 1, BUF2D_OPT_CROP_LEFT = 2,
    BUF2D_OPT_CROP_BOTTOM = 4, BUF2D_OPT_CROP_RIGHT = 8
};

static inline void *k64_buf2d_symbol(const char *name)
{
    static ksys_dll_t *volatile cached;
    ksys_dll_t *table = cached;
    if (!table) {
        table = _ksys_dlopen("/LIB/BUF2D.K64");
        if (!table) return NULL;
        /* Keep the winning table mapped for the process lifetime. */
        ksys_dll_t *old = NULL;
        __asm__ volatile("lock cmpxchgq %2,%1"
                         : "+a"(old), "+m"(cached) : "r"(table) : "memory","cc");
        if (old) {
            _ksys_dlclose(table);
            table = old;
        }
    }
    return _ksys_dlsym(table, name);
}

/* Each wrapper calls the native export with its SysV AMD64 prototype.
 * In particular, the alpha plane for conv_24_to_32 is a pointer. */
#define K64_BUF_VALUE(type, fn, symbol, params, args)       \
static inline type fn params                               \
{                                                          \
    typedef type (*proc) params;                           \
    proc call = (proc)k64_buf2d_symbol(#symbol);           \
    return call ? call args : 0;                           \
}
#define K64_BUF_VOID(fn, symbol, params, args)              \
static inline void fn params                               \
{                                                          \
    typedef void (*proc) params;                           \
    proc call = (proc)k64_buf2d_symbol(#symbol);           \
    if (call) call args;                                   \
}
#define K64_BUF_FLAG(fn, params, args) K64_BUF_VALUE(int, fn, fn, params, args)
#define K64_BUF_DRAW(fn, params, args) K64_BUF_VOID(fn, fn, params, args)

K64_BUF_VALUE(int, buf2d_create_asm, buf2d_create, (buf2d_struct *b), (b))
K64_BUF_FLAG(buf2d_create_f_img, (buf2d_struct *b, const void *pixels), (b,pixels))
K64_BUF_FLAG(buf2d_draw, (const buf2d_struct *b), (b))
K64_BUF_FLAG(buf2d_clear, (buf2d_struct *b, unsigned c), (b,c))
K64_BUF_DRAW(buf2d_delete, (buf2d_struct *b), (b))
K64_BUF_FLAG(buf2d_rotate, (buf2d_struct *b, int angle), (b,angle))
K64_BUF_FLAG(buf2d_resize, (buf2d_struct *b, int w, int h, int options), (b,w,h,options))
K64_BUF_DRAW(buf2d_line, (buf2d_struct *b, int x, int y, int u, int v, unsigned c), (b,x,y,u,v,c))
K64_BUF_DRAW(buf2d_line_sm, (buf2d_struct *b, int x, int y, int u, int v, unsigned c), (b,x,y,u,v,c))
K64_BUF_DRAW(buf2d_rect_by_size, (buf2d_struct *b, int x, int y, int w, int h, unsigned c), (b,x,y,w,h,c))
K64_BUF_DRAW(buf2d_filled_rect_by_size, (buf2d_struct *b, int x, int y, int w, int h, unsigned c), (b,x,y,w,h,c))
K64_BUF_DRAW(buf2d_circle, (buf2d_struct *b, int x, int y, int r, unsigned c), (b,x,y,r,c))
K64_BUF_FLAG(buf2d_img_hdiv2, (buf2d_struct *b), (b))
K64_BUF_FLAG(buf2d_img_wdiv2, (buf2d_struct *b), (b))
K64_BUF_FLAG(buf2d_conv_24_to_8, (buf2d_struct *b, unsigned plane), (b,plane))
K64_BUF_FLAG(buf2d_conv_24_to_32, (buf2d_struct *b, const buf2d_struct *alpha), (b,alpha))
K64_BUF_DRAW(buf2d_bit_blt, (buf2d_struct *b, int x, int y, const buf2d_struct *s), (b,x,y,s))
K64_BUF_DRAW(buf2d_bit_blt_transp, (buf2d_struct *b, int x, int y, const buf2d_struct *s), (b,x,y,s))
K64_BUF_DRAW(buf2d_bit_blt_alpha, (buf2d_struct *b, int x, int y, const buf2d_struct *s, unsigned c), (b,x,y,s,c))
K64_BUF_VOID(buf2d_curve_bezier_asm, buf2d_curve_bezier,
             (buf2d_struct *b, unsigned p, unsigned q, unsigned r, unsigned c), (b,p,q,r,c))
K64_BUF_FLAG(buf2d_convert_text_matrix, (buf2d_struct *b), (b))
K64_BUF_DRAW(buf2d_draw_text, (buf2d_struct *b, const buf2d_struct *font, const char *s, int x, int y, unsigned c),
             (b,font,s,x,y,c))
K64_BUF_FLAG(buf2d_crop_color, (buf2d_struct *b, unsigned c, unsigned flags), (b,c,flags))
K64_BUF_FLAG(buf2d_offset_h, (buf2d_struct *b, int delta, int top, int h), (b,delta,top,h))
K64_BUF_FLAG(buf2d_flood_fill, (buf2d_struct *b, int x, int y, int mode, unsigned paint, unsigned edge),
             (b,x,y,mode,paint,edge))
K64_BUF_DRAW(buf2d_set_pixel, (buf2d_struct *b, int x, int y, unsigned c), (b,x,y,c))
K64_BUF_VALUE(unsigned, buf2d_get_pixel, buf2d_get_pixel, (const buf2d_struct *b, int x, int y), (b,x,y))
K64_BUF_DRAW(buf2d_flip_h, (buf2d_struct *b), (b))
K64_BUF_DRAW(buf2d_flip_v, (buf2d_struct *b), (b))
K64_BUF_FLAG(buf2d_filter_dither, (buf2d_struct *b, int mode), (b,mode))

#undef K64_BUF_DRAW
#undef K64_BUF_FLAG
#undef K64_BUF_VOID
#undef K64_BUF_VALUE

static inline buf2d_struct *buf2d_create(uint16_t left, uint16_t top, unsigned w,
                                         unsigned h, unsigned color, uint8_t bits)
{
    buf2d_struct *b = malloc(sizeof(*b));
    if (!b) return NULL;
    *b = (buf2d_struct){NULL, left, top, w, h, color, bits};
    if (buf2d_create_asm(b)) return b;
    free(b);
    return NULL;
}

/* Like the original, buf2d_delete frees only the pixels, so descriptors
 * on the stack are supported. Use destroy for the allocating C helper. */
static inline void buf2d_destroy(buf2d_struct *b)
{
    if (b) {
        buf2d_delete(b);
        free(b);
    }
}

static inline void buf2d_curve_bezier(buf2d_struct *b, unsigned x0, unsigned y0,
                                      unsigned x1, unsigned y1, unsigned x2, unsigned y2, unsigned color)
{
    buf2d_curve_bezier_asm(b, (x0 << 16) | (y0 & 65535),
                             (x1 << 16) | (y1 & 65535),
                             (x2 << 16) | (y2 & 65535), color);
}

/* Four declarations in the old KTCC header omit the trailing color
 * required by buf2d.asm. Accept both the full and short forms, using
 * black for a missing line, tint, text or boundary color. */
#define K64_BUF_SELECT(_1,_2,_3,_4,_5,_6,fn,...) fn
#define K64_BUF_BLACK(...) (__VA_ARGS__,0)
#define K64_BUF_COLOR(...) (__VA_ARGS__)
#define K64_BUF_ARGS(...) K64_BUF_SELECT(__VA_ARGS__,K64_BUF_COLOR,K64_BUF_BLACK,0)(__VA_ARGS__)
#define buf2d_line_sm(...) (buf2d_line_sm) K64_BUF_ARGS(__VA_ARGS__)
#define buf2d_draw_text(...) (buf2d_draw_text) K64_BUF_ARGS(__VA_ARGS__)
#define buf2d_flood_fill(...) (buf2d_flood_fill) K64_BUF_ARGS(__VA_ARGS__)
#define buf2d_bit_blt_alpha(...) (buf2d_bit_blt_alpha) \
    K64_BUF_SELECT(0,__VA_ARGS__,K64_BUF_COLOR,K64_BUF_BLACK,0)(__VA_ARGS__)

#endif
