/* Native adapter for QR Tool 0.2b by Rustem Gimadutdinov (GPLv2).
 * The quirc implementation and its licence come from programs/media/qr_tool/lib. */
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
#define abs __builtin_abs
#define fabs __builtin_fabs
#define memcpy __builtin_memcpy
#define memmove __builtin_memmove
#define memset __builtin_memset
extern double qr_rint(double);
#define rint qr_rint

#include "stock.inc"

_Static_assert(QUIRC_PIXEL_ALIAS_IMAGE, "quirc must use the grayscale buffer in place");

static int append(char *text, int pos, const void *source, int length) {
    const unsigned char *s = source;
    for (int i = 0; pos < 2047 && (length < 0 ? s[i] != 0 : i < length); ++i)
        text[pos++] = s[i] ? s[i] : '?';
    text[pos] = 0;
    return pos;
}

long qr_decode_body(const unsigned *pixels, int width, int height, char *text, void *gray) {
    struct quirc q = { .image = gray, .w = width, .h = height };
    unsigned char *dest = quirc_begin(&q, NULL, NULL);
    for (int i = 0; i < width*height; ++i) {
        unsigned rgb = pixels[i];
        dest[i] = (77*((rgb>>16)&255) + 150*((rgb>>8)&255) + 29*(rgb&255) + 128)>>8;
    }
    quirc_end(&q);
    if (!quirc_count(&q))
        return append(text, 0, "DECODE FAILED: NO CODES FOUND\n", -1);

    int n = 0;
    for (int i = 0; i < quirc_count(&q) && n < 2047; ++i) {
        struct quirc_code code;
        struct quirc_data data;
        quirc_extract(&q, i, &code);
        quirc_decode_error_t err = quirc_decode(&code, &data);
        if (err) {
            n = append(text, n, "DECODE FAILED: ", -1);
            n = append(text, n, quirc_strerror(err), -1);
        } else {
            n = append(text, n, "RECOGNIZED: ", -1);
            n = append(text, n, data.payload, data.payload_len);
        }
        n = append(text, n, "\n", 1);
    }
    return n;
}
