/* Freestanding environment for the existing XD Pascal and KTCC LibImg
 * adapters. All buffers are process blocks, also understood by FreeMem. */
extern long k64_call(long, long, long, long, long);
extern void *malloc(unsigned long);
extern void free(void *);
extern void *memset(void *, int, unsigned long);
#include "image.h"

_Static_assert(sizeof(Image) == 72, "Pascal TImage size");
_Static_assert(__builtin_offsetof(Image, Next) == 16, "Pascal TImage.Next");
_Static_assert(__builtin_offsetof(Image, Data) == 40, "Pascal TImage.Data");

void *malloc(size_t size)
{
    long block = k64_call(10, 48, size, 0, 0);
    return block > 0 ? (void *)block : NULL;
}

void free(void *block)
{
    if (block) k64_call(10, 49, (long)block, 0, 0);
}

void *calloc(size_t count, size_t size)
{
    if (size && count > (size_t)-1 / size) return NULL;
    void *block = malloc(count * size);
    if (block) memset(block, 0, count * size);
    return block;
}

void *realloc(void *block, size_t size)
{
    long result = k64_call(10, 50, (long)block, size, 0);
    return result > 0 ? (void *)result : NULL;
}

/* LibImg uses only decimal unsigned fields in its P6 header. */
int snprintf(char *out, size_t capacity, const char *format, ...)
{
    __builtin_va_list args;
    __builtin_va_start(args, format);
    size_t used = 0;
    while (*format) {
        if (*format != '%') {
            if (used < capacity) out[used] = *format;
            used++;
        } else {
            if (*++format != 'u') {
                __builtin_va_end(args);
                return -1;
            }
            unsigned n = __builtin_va_arg(args, unsigned);
            char digits[10];
            unsigned length = 0;
            do {
                digits[length++] = '0' + n % 10;
                n /= 10;
            } while (n);
            while (length) {
                --length;
                if (used < capacity) out[used] = digits[length];
                used++;
            }
        }
        format++;
    }
    __builtin_va_end(args);
    if (capacity) out[used < capacity ? used : capacity - 1] = 0;
    return used;
}

int bridge_is_img(void *data, int len) { return xp_img_is_img(data, len); }
int bridge_count(Image *img) { return xp_img_count(img); }
Image *bridge_decode(void *data, int len, xp_timagedecodeoptions *options)
{
    return xp_img_decode(data, len, options);
}
void *bridge_encode(Image *img, int common, void *specific)
{
    return xp_img_encode(img, common, specific);
}
void bridge_draw(Image *img, int x, int y, int w, int h, int sx, int sy)
{
    xp_img_draw(img, x, y, w, h, sx, sy);
}
Image *bridge_create(int w, int h, int type) { return xp_img_create(w, h, type); }
int bridge_destroy(Image *img) { return xp_img_destroy(img); }
void bridge_to_rgb2(Image *img, void *out) { xp_img_to_rgb2(img, out); }
int bridge_flip(Image *img, int kind) { return img_flip(img, kind); }
int bridge_rotate(Image *img, int kind) { return img_rotate(img, kind); }
Image *bridge_convert(Image *src, Image *dst, int type, int flags, int param)
{
    return xp_img_convert(src, dst, type, flags, param);
}
Image *bridge_scale(Image *src, int x, int y, int w, int h,
                    Image *dst, int mode, int inter, int p1, int p2)
{
    return xp_img_scale(src, x, y, w, h, dst, mode, inter, p1, p2);
}
void *bridge_crop(Image *img, unsigned x, unsigned y, unsigned w, unsigned h)
{
    return img_crop(img, x, y, w, h);
}
LibImgSize bridge_get_scaled_size(unsigned sw, unsigned sh, unsigned mode, unsigned w, unsigned h)
{
    return img_get_scaled_size(sw, sh, mode, w, h);
}
