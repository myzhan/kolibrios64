/* KTCC clayer/libimg.h by turbocat2001 (Logaev Maxim).
 * Native LP64 bindings for grayscale, BGR and BGRA images. The fixed
 * point math follows dunkaist's libs-dev/libimg/{blend_mmx,scale}.asm
 * (2011-2012, LGPL 2.1 or later). */
#ifndef KOLIBRI_LIBIMG_H
#define KOLIBRI_LIBIMG_H

#include <stdbool.h>
#include <stdio.h>
#include <sys/ksys.h>

#define LIBIMG_FORMAT_BMP 1
#define LIBIMG_FORMAT_GIF 4
#define LIBIMG_FORMAT_PNG 5
#define LIBIMG_FORMAT_JPEG 6
#define LIBIMG_FORMAT_PNM 11
#define LIBIMG_ENCODE_STRICT_SPECIFIC 0x01
#define LIBIMG_ENCODE_STRICT_BIT_DEPTH 0x02
#define LIBIMG_ENCODE_DELETE_ALPHA 0x08
#define LIBIMG_ENCODE_FLUSH_ALPHA 0x10
#define FLIP_VERTICAL 1
#define FLIP_HORIZONTAL 2
#define ROTATE_90_CW 1
#define ROTATE_180 2
#define ROTATE_270_CW 3
#define ROTATE_90_CCW ROTATE_270_CW
#define ROTATE_270_CCW ROTATE_90_CW
#define IMAGE_BPP8i 1
#define IMAGE_BPP24 2
#define IMAGE_BPP32 3
#define IMAGE_BPP8g 7
#define IMAGE_IS_ANIMATED 1
#define LIBIMG_SCALE_NONE 0
#define LIBIMG_SCALE_INTEGER 1
#define LIBIMG_SCALE_TILE 2
#define LIBIMG_SCALE_STRETCH 3
#define LIBIMG_SCALE_FIT_BOTH LIBIMG_SCALE_STRETCH
#define LIBIMG_SCALE_FIT_MIN 4
#define LIBIMG_SCALE_FIT_RECT LIBIMG_SCALE_FIT_MIN
#define LIBIMG_SCALE_FIT_WIDTH 5
#define LIBIMG_SCALE_FIT_HEIGHT 6
#define LIBIMG_SCALE_FIT_MAX 7
#define LIBIMG_INTER_NONE 0
#define LIBIMG_INTER_BILINEAR 1
#define LIBIMG_INTER_BICUBIC 2
#define LIBIMG_INTER_LANCZOS 3
#define LIBIMG_INTER_DEFAULT LIBIMG_INTER_BILINEAR

typedef struct Image {
    uint32_t Checksum, Width, Height;
    struct Image *Next, *Previous;
    uint32_t Type;
    uint32_t *Data, *Palette;
    void *Extended;
    uint32_t Flags, Delay;
} Image;

/* The old EAX/ECX pair is one eight-byte SysV return value on LP64. */
typedef struct LibImgSize {
    uint32_t Width, Height;
} LibImgSize;

/* Define K64_LIBIMG_EXTERNAL when linking -limg instead of inlining.
 * The original C API types the raw buffers returned by img_to_rgb,
 * img_encode and img_resize_data as Image *. Only the last is image-owned. */
#if defined(K64_LIBIMG_EXTERNAL) && !defined(K64_LIBIMG_IMPLEMENTATION)
Image *img_create(unsigned, unsigned, unsigned);
Image *img_resize_data(Image *, unsigned, unsigned);
int32_t img_count(Image *);
bool img_destroy_layer(Image *);
bool img_destroy(Image *);
int img_is_img(void *, int);
void *img_crop(Image *, unsigned, unsigned, unsigned, unsigned);
LibImgSize img_get_scaled_size(unsigned, unsigned, unsigned, unsigned, unsigned);
Image *img_from_file(const char *);
Image *img_decode(void *, uint32_t, uint32_t);
Image *img_encode(Image *, unsigned, unsigned);
void img_to_rgb2(Image *, void *);
Image *img_to_rgb(Image *);
bool img_flip_layer(Image *, unsigned);
bool img_flip(Image *, unsigned);
bool img_rotate_layer(Image *, unsigned);
bool img_rotate(Image *, unsigned);
Image *img_convert(Image *, Image *, unsigned, unsigned, unsigned);
void img_fill_color(Image *, unsigned, unsigned, unsigned);
Image *img_blend(Image *, Image *, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
Image *img_scale(Image *, unsigned, unsigned, unsigned, unsigned, Image *, unsigned, unsigned, unsigned, unsigned);
void img_draw(Image *, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
#else
#ifdef K64_LIBIMG_IMPLEMENTATION
#define K64_IMG_API
#else
#define K64_IMG_API static inline
#endif

static inline unsigned k64_img_channels(unsigned type)
{
    return type == IMAGE_BPP32 ? 4 : type == IMAGE_BPP24 ? 3 : type == IMAGE_BPP8g ? 1 : 0;
}

static inline size_t k64_img_size(unsigned w, unsigned h, unsigned type)
{
    if (!w || !h || w > 65535 || h > 65535) return 0;
    size_t size = (size_t)w * h * k64_img_channels(type);
    return size > UINT32_MAX ? 0 : size;
}

K64_IMG_API Image *img_resize_data(Image *img, unsigned w, unsigned h)
{
    if (!img) return NULL;
    size_t size = k64_img_size(w, h, img->Type);
    if (!size) return NULL;
    void *pixels = img->Data ? realloc(img->Data, size) : calloc(1, size);
    if (!pixels) return NULL;
    img->Width = w;
    img->Height = h;
    img->Data = pixels;
    return pixels;
}

K64_IMG_API Image *img_create(unsigned w, unsigned h, unsigned type)
{
    Image *img = calloc(1, sizeof(Image));
    if (!img) return NULL;
    img->Type = type;
    if (!img_resize_data(img, w, h)) {
        free(img);
        return NULL;
    }
    return img;
}

static inline Image *k64_img_first(Image *img)
{
    while (img && img->Previous) img = img->Previous;
    return img;
}

K64_IMG_API int32_t img_count(Image *img)
{
    if (!img) return -1;
    int count = 0;
    for (img = k64_img_first(img); img; img = img->Next) count++;
    return count;
}

K64_IMG_API bool img_destroy_layer(Image *img)
{
    if (!img) return false;
    if (img->Next) img->Next->Previous = img->Previous;
    if (img->Previous) img->Previous->Next = img->Next;
    free(img->Data);
    free(img);
    return true;
}

K64_IMG_API bool img_destroy(Image *img)
{
    if (!img) return false;
    img = k64_img_first(img);
    while (img) {
        Image *next = img->Next;
        img_destroy_layer(img);
        img = next;
    }
    return true;
}

/* Match the file signatures understood by the LibImg converter family.
 * Recognition is independent of the availability of a decoder module. */
static inline unsigned k64_img_format(void *file, int size)
{
    unsigned char *p = file;
    if (!p || size < 2) return 0;
    if (size >= 8 && p[0] == 137 && p[1] == 'P' && p[2] == 'N' && p[3] == 'G' &&
        p[4] == 13 && p[5] == 10 && p[6] == 26 && p[7] == 10) return LIBIMG_FORMAT_PNG;
    if (p[0] == 'B' && p[1] == 'M') return LIBIMG_FORMAT_BMP;
    if (p[0] == 'P' && p[1] >= '1' && p[1] <= '6') return LIBIMG_FORMAT_PNM;
    if (size >= 6 && p[0] == 'G' && p[1] == 'I' && p[2] == 'F' && p[3] == '8' &&
        (p[4] == '7' || p[4] == '9') && p[5] == 'a') return LIBIMG_FORMAT_GIF;
    if (size >= 3 && p[0] == 255 && p[1] == 216 && p[2] == 255) return LIBIMG_FORMAT_JPEG;
    return 0;
}

K64_IMG_API int img_is_img(void *file, int size)
{
    return k64_img_format(file, size) != 0;
}

/* The converters return a process block with a 44-byte RAW header followed
 * by an optional palette and tightly packed, top-to-bottom samples. */
K64_IMG_API Image *img_decode(void *file_data, uint32_t size, uint32_t b_color)
{
    typedef struct {
        void *input;
        uint32_t *raw;
        unsigned status, bytes;
    } Request;
    typedef int (*decode_fn)(Request *);
    if (!file_data || size < 33) return NULL;
    unsigned char *p = file_data;
    const char *path;
    if (p[0] == 0x89 && p[1] == 'P') path = "/LIB/CNV_PNG.K64";
    else if (p[0] == 'B' && p[1] == 'M') path = "/LIB/CNV_BMP.K64";
    else if (p[0] == 0xff && p[1] == 0xd8) path = "/LIB/CNV_JPEG.K64";
    else return NULL;
    ksys_dll_t *lib = _ksys_dlopen(path);
    if (!lib) return NULL;
    Request req = { file_data, NULL, 1, size };
    decode_fn decode = (decode_fn)_ksys_dlsym(lib, "START");
    if (decode) decode(&req);
    _ksys_dlclose(lib);
    uint32_t *r = req.raw;
    Image *img = NULL;
    if (r && !req.status && r[0] == 0x20574152 && (r[4] & 65535) == 8 &&
        (r[3] == 24 || r[3] == 32) && r[7] == 44 &&
        (size_t)r[1] * r[2] * (r[3] / 8) == r[8]) {
        img = img_create(r[1], r[2], r[3] == 32 ? IMAGE_BPP32 : IMAGE_BPP24);
        if (img) memcpy(img->Data, r + 11, r[8]);
    }
    free(r);
    return img;
}

K64_IMG_API Image *img_from_file(const char *filename)
{
    FILE *f = filename ? fopen(filename, "rb") : NULL;
    if (!f) return NULL;
    Image *img = NULL;
    long size = fseek(f, 0, SEEK_END) ? -1 : ftell(f);
    if (size > 0 && size <= UINT32_MAX && !fseek(f, 0, SEEK_SET)) {
        void *data = malloc(size);
        if (data && fread(data, 1, size, f) == (size_t)size && !ferror(f))
            img = img_decode(data, size, 0);
        free(data);
    }
    fclose(f);
    return img;
}

static inline int k64_img_step(Image *img)
{
    if (!img || !img->Data || !k64_img_size(img->Width, img->Height, img->Type)) return 0;
    return k64_img_channels(img->Type);
}

K64_IMG_API void img_to_rgb2(Image *img, void *out)
{
    unsigned step = k64_img_step(img);
    if (!step || !out) return;
    unsigned char *src = (unsigned char *)img->Data, *dst = out;
    for (size_t n = (size_t)img->Width * img->Height; n; n--, src += step) {
        *dst++ = src[0];
        *dst++ = src[step == 1 ? 0 : 1];
        *dst++ = src[step == 1 ? 0 : 2];
    }
}

K64_IMG_API Image *img_to_rgb(Image *img)
{
    if (!k64_img_step(img)) return NULL;
    uint32_t *raw = malloc(8 + (size_t)img->Width * img->Height * 3);
    if (!raw) return NULL;
    raw[0] = img->Width;
    raw[1] = img->Height;
    img_to_rgb2(img, raw + 2);
    return (Image *)raw;
}

K64_IMG_API bool img_flip_layer(Image *img, unsigned flip)
{
    unsigned step = k64_img_step(img);
    if (!step || (flip & ~(FLIP_HORIZONTAL | FLIP_VERTICAL))) return false;
    unsigned char *p = (unsigned char *)img->Data;
    unsigned w = img->Width, h = img->Height;
    for (unsigned y = 0; y < h; y++) {
        unsigned dy = flip & FLIP_VERTICAL ? h - y - 1 : y;
        for (unsigned x = 0; x < w; x++) {
            unsigned dx = flip & FLIP_HORIZONTAL ? w - x - 1 : x;
            unsigned a = (y * w + x) * step, b = (dy * w + dx) * step;
            if (a >= b) continue;
            for (unsigned c = 0; c < step; c++) {
                unsigned char t = p[a + c];
                p[a + c] = p[b + c];
                p[b + c] = t;
            }
        }
    }
    return true;
}

K64_IMG_API bool img_flip(Image *img, unsigned flip)
{
    if (!img) return false;
    bool ok = true;
    for (img = k64_img_first(img); img; img = img->Next)
        if (!img_flip_layer(img, flip)) ok = false;
    return ok;
}

K64_IMG_API bool img_rotate_layer(Image *img, unsigned rotate)
{
    if (rotate == ROTATE_180) return img_flip_layer(img, FLIP_HORIZONTAL | FLIP_VERTICAL);
    unsigned step = k64_img_step(img);
    if (!step || (rotate != ROTATE_90_CW && rotate != ROTATE_90_CCW)) return false;
    unsigned w = img->Width, h = img->Height;
    unsigned char *src = (unsigned char *)img->Data, *dst = malloc((size_t)w * h * step);
    if (!dst) return false;
    for (unsigned y = 0; y < h; y++) {
        for (unsigned x = 0; x < w; x++, src += step) {
            unsigned to = rotate == ROTATE_90_CW ? x * h + h - 1 - y : (w - 1 - x) * h + y;
            for (unsigned c = 0; c < step; c++) dst[to * step + c] = src[c];
        }
    }
    free(img->Data);
    img->Data = (uint32_t *)dst;
    img->Width = h;
    img->Height = w;
    return true;
}

K64_IMG_API bool img_rotate(Image *img, unsigned rotate)
{
    if (!img) return false;
    bool ok = true;
    for (img = k64_img_first(img); img; img = img->Next)
        if (!img_rotate_layer(img, rotate)) ok = false;
    return ok;
}

static inline void k64_img_be32(unsigned char *p, unsigned value)
{
    p[0] = value >> 24;
    p[1] = value >> 16;
    p[2] = value >> 8;
    p[3] = value;
}

static inline void k64_img_chunk(unsigned char *p, const char *name, unsigned size)
{
    k64_img_be32(p, size);
    memcpy(p + 4, name, 4);
    unsigned crc = UINT32_MAX;
    for (unsigned i = 4; i < 8 + size; i++) {
        crc ^= p[i];
        for (unsigned j = 0; j < 8; j++)
            crc = (crc >> 1) ^ (crc & 1 ? 0xedb88320u : 0);
    }
    k64_img_be32(p + 8 + size, ~crc);
}

/* One IDAT containing zlib stored blocks. Write filter bytes, RGB(A)
 * samples and the Adler checksum in one pass without a second raster. */
static inline Image *k64_img_png(Image *img, unsigned src_step, unsigned step, int flush)
{
    size_t row = 1 + img->Width * step;
    size_t bytes = row * img->Height;
    size_t zsize = 6 + bytes + 5 * ((bytes + 65534) / 65535);
    if (zsize > UINT32_MAX - 57) return NULL;
    unsigned char *out = malloc(57 + zsize);
    if (!out) return NULL;
    memcpy(out, "\x89PNG\r\n\x1a\n", 8);
    k64_img_be32(out + 16, img->Width);
    k64_img_be32(out + 20, img->Height);
    out[24] = 8;
    out[25] = step == 4 ? 6 : 2;
    out[26] = out[27] = out[28] = 0;
    k64_img_chunk(out + 8, "IHDR", 13);
    unsigned char *dst = out + 41, *src = (unsigned char *)img->Data;
    *dst++ = 0x78;
    *dst++ = 1;
    unsigned a = 1, b = 0, col = 0, c = 0;
    while (bytes) {
        unsigned n = bytes > 65535 ? 65535 : bytes;
        bytes -= n;
        *dst++ = !bytes;
        *dst++ = n;
        *dst++ = n >> 8;
        *dst++ = ~n;
        *dst++ = ~n >> 8;
        for (unsigned i = 0; i < n; i++) {
            unsigned sample = 0;
            if (col) {
                sample = c < 3 ? src[src_step == 1 ? 0 : 2 - c] : (flush ? 255 : src[3]);
                if (++c == step) {
                    c = 0;
                    src += src_step;
                }
            }
            if (++col == row) col = 0;
            *dst++ = sample;
            a += sample;
            if (a >= 65521) a -= 65521;
            b += a;
            if (b >= 65521) b -= 65521;
        }
    }
    k64_img_be32(dst, (b << 16) | a);
    k64_img_chunk(out + 33, "IDAT", zsize);
    k64_img_chunk(dst + 8, "IEND", 0);
    return (Image *)out;
}

static inline Image *k64_img_bmp(Image *img, unsigned src_step, unsigned step, int flush)
{
    unsigned offset = step == 4 ? 138 : 122;
    unsigned stride = (img->Width * step + 3) & ~3u;
    size_t size = offset + (size_t)stride * img->Height;
    if (size > UINT32_MAX) return NULL;
    unsigned char *out = calloc(1, size);
    if (!out) return NULL;
    /* BITMAPV4HEADER for BGR, BITMAPV5HEADER with explicit RGBA masks for BGRA. */
    unsigned fields[34] = {0};
    fields[0] = size;
    fields[2] = offset;
    fields[3] = offset - 14;
    fields[4] = img->Width;
    fields[5] = img->Height;
    fields[6] = 1 | (step * 8 << 16);
    fields[8] = size - offset;
    fields[9] = fields[10] = 2835;
    if (step == 4) {
        fields[7] = 3;
        fields[13] = 0xff0000;
        fields[14] = 0xff00;
        fields[15] = 0xff;
        fields[16] = 0xff000000;
        fields[30] = 2;
    }
    fields[17] = 0x73524742;
    memcpy(out, "BM", 2);
    memcpy(out + 2, fields, offset - 2);
    unsigned char *src = (unsigned char *)img->Data;
    for (unsigned y = img->Height; y; y--) {
        unsigned char *dst = out + offset + (y - 1) * stride;
        for (unsigned x = 0; x < img->Width; x++, src += src_step) {
            *dst++ = src[0];
            *dst++ = src[src_step == 1 ? 0 : 1];
            *dst++ = src[src_step == 1 ? 0 : 2];
            if (step == 4) *dst++ = flush ? 255 : src[3];
        }
    }
    return (Image *)out;
}

K64_IMG_API Image *img_encode(Image *img, unsigned common, unsigned specific)
{
    unsigned src_step = k64_img_step(img);
    unsigned format = common & 255, flags = common >> 16;
    if (!src_step || (specific && (flags & LIBIMG_ENCODE_STRICT_SPECIFIC))) return NULL;
    int flush = flags & LIBIMG_ENCODE_FLUSH_ALPHA;
    unsigned step = src_step == 1 && format != LIBIMG_FORMAT_PNM ? 3 : src_step;
    if (flush) step = 4;
    if (flags & LIBIMG_ENCODE_DELETE_ALPHA) step = 3;
    if (format == LIBIMG_FORMAT_PNM) step = src_step == 1 ? 1 : 3;
    if ((flags & LIBIMG_ENCODE_STRICT_BIT_DEPTH) && src_step != step) return NULL;
    if (format == LIBIMG_FORMAT_PNG) return k64_img_png(img, src_step, step, flush);
    if (format == LIBIMG_FORMAT_BMP) return k64_img_bmp(img, src_step, step, flush);
    if (format != LIBIMG_FORMAT_PNM) return NULL;
    char header[32];
    int length = snprintf(header, sizeof(header), step == 1 ? "P5\n%u %u\n255\n" :
                          "P6\n%u %u\n255\n", img->Width, img->Height);
    if (length <= 0 || length >= (int)sizeof(header)) return NULL;
    size_t pixels = (size_t)img->Width * img->Height;
    if (length + pixels * step > UINT32_MAX) return NULL;
    unsigned char *out = malloc(length + pixels * step);
    if (!out) return NULL;
    memcpy(out, header, length);
    unsigned char *dst = out + length, *src = (unsigned char *)img->Data;
    if (step == 1) {
        memcpy(dst, src, pixels);
        return (Image *)out;
    }
    for (; pixels; pixels--, src += src_step) {
        *dst++ = src[2];
        *dst++ = src[1];
        *dst++ = src[0];
    }
    return (Image *)out;
}

K64_IMG_API Image *img_convert(Image *src, Image *dst, unsigned type,
                                 unsigned options, unsigned param)
{
    unsigned step = k64_img_step(src);
    if (!step || !k64_img_size(src->Width, src->Height, type)) return NULL;
    if (dst && (dst->Type != type || dst->Width != src->Width ||
                dst->Height != src->Height || !dst->Data)) return NULL;
    if (!dst) dst = img_create(src->Width, src->Height, type);
    if (!dst || src == dst) return dst;
    unsigned char *p = (unsigned char *)src->Data, *q = (unsigned char *)dst->Data;
    for (size_t n = (size_t)src->Width * src->Height; n; n--, p += step) {
        if (type == IMAGE_BPP8g) {
            *q++ = step == 1 ? p[0] : (p[0] + p[1] + p[2]) / 3;
            continue;
        }
        *q++ = p[0];
        *q++ = p[step == 1 ? 0 : 1];
        *q++ = p[step == 1 ? 0 : 2];
        if (type == IMAGE_BPP32) *q++ = step == 4 ? p[3] : 255;
    }
    return dst;
}

static inline bool k64_img_rect(Image *p, unsigned x, unsigned y, unsigned w, unsigned h)
{
    return p && p->Data && w && h && x < p->Width && y < p->Height &&
           w <= p->Width - x && h <= p->Height - y;
}

/* img.crop replaces one layer's storage and returns the new owned pixels.
 * The XD Pascal indexed layout places its palette in the same block. */
K64_IMG_API void *img_crop(Image *img, unsigned x, unsigned y, unsigned w, unsigned h)
{
    if (!k64_img_rect(img, x, y, w, h)) return NULL;
    int indexed = img->Type == IMAGE_BPP8i;
    unsigned step = indexed ? 1 : k64_img_step(img);
    if (!step || (indexed && (!img->Palette || !k64_img_size(img->Width, img->Height, IMAGE_BPP8g))))
        return NULL;
    size_t pitch = (size_t)img->Width * step, line = (size_t)w * step;
    size_t bytes = line * h, palette = (bytes + 3) & ~(size_t)3;
    unsigned char *dst = malloc(indexed ? palette + 256 * sizeof(uint32_t) : bytes);
    if (!dst) return NULL;
    unsigned char *src = (unsigned char *)img->Data + y * pitch + x * step;
    if (pitch == line) memcpy(dst, src, bytes);
    else for (unsigned row = 0; row < h; row++)
        memcpy(dst + row * line, src + row * pitch, line);
    if (indexed) {
        memcpy(dst + palette, img->Palette, 256 * sizeof(uint32_t));
        img->Palette = (uint32_t *)(dst + palette);
    }
    free(img->Data);
    img->Data = (uint32_t *)dst;
    img->Width = w;
    img->Height = h;
    return dst;
}

K64_IMG_API void img_fill_color(Image *img, unsigned w, unsigned h, unsigned color)
{
    if (!k64_img_rect(img, 0, 0, w, h) || img->Type != IMAGE_BPP32) return;
    for (unsigned y = 0; y < h; y++)
        for (unsigned x = 0; x < w; x++) img->Data[y * img->Width + x] = color;
}

K64_IMG_API Image *img_blend(Image *dst, Image *src, unsigned dx, unsigned dy,
                               unsigned sx, unsigned sy, unsigned w, unsigned h)
{
    if (!k64_img_rect(dst, dx, dy, w, h) || !k64_img_rect(src, sx, sy, w, h) ||
        dst->Type != IMAGE_BPP32 || src->Type != IMAGE_BPP32) return NULL;
    for (unsigned y = 0; y < h; y++) {
        unsigned *d = dst->Data + (dy + y) * dst->Width + dx;
        unsigned *s = src->Data + (sy + y) * src->Width + sx;
        for (unsigned x = 0; x < w; x++) {
            unsigned top = s[x], bottom = d[x], a = top >> 24;
            unsigned alpha = 255 - (((255 - a) * (255 - (bottom >> 24))) >> 8);
            unsigned weight = a == alpha ? 255 : (a << 8) / alpha;
            unsigned result = alpha << 24;
            for (unsigned shift = 0; shift < 24; shift += 8) {
                unsigned t = (top >> shift) & 255, b = (bottom >> shift) & 255;
                result |= ((t * weight + b * (256 - weight)) >> 8) << shift;
            }
            d[x] = result;
        }
    }
    return dst;
}

/* The original computes the high word of a reciprocal multiply twice.
 * Replacing either pass with ordinary division changes exact multiples. */
static inline unsigned k64_img_interp(unsigned a, unsigned b, unsigned rem,
                                      unsigned span, unsigned inverse)
{
    return ((uint64_t)(a * (span - rem) + b * rem) * inverse) >> 32;
}

static inline void k64_img_scale_pixels(Image *src, unsigned sx, unsigned sy, unsigned sw,
                                        unsigned sh, Image *dst, unsigned mode, unsigned inter)
{
    unsigned w = dst->Width, h = dst->Height;
    dst->Flags = src->Flags;
    dst->Delay = src->Delay;
    unsigned step = k64_img_channels(src->Type);
    unsigned char *out = (unsigned char *)dst->Data;
    unsigned char *base = (unsigned char *)src->Data + ((size_t)sy * src->Width + sx) * step;
    size_t pitch = (size_t)src->Width * step, line = (size_t)w * step;
    if (mode == LIBIMG_SCALE_TILE) {
        for (unsigned y = 0; y < h; y++, out += line) {
            if (y >= sh) {
                memcpy(out, out - sh * line, line);
                continue;
            }
            for (unsigned x = 0; x < w; x += sw)
                memcpy(out + x * step, base + y * pitch, (w - x < sw ? w - x : sw) * step);
        }
        return;
    }
    unsigned ix = UINT32_MAX / w, iy = UINT32_MAX / h;
    /* Increment the exact quotient and remainder of x * span / w.
     * Avoid division in the inner loop and preserve both truncations in
     * the original bilinear path, even when either axis has one sample. */
    unsigned span = inter ? sw - 1 : sw;
    unsigned advance = (span / w) * step, remainder = span % w;
    unsigned right = sw > 1 ? step : 0;
    for (unsigned y = 0; y < h; y++) {
        unsigned fy = y * (inter ? sh - 1 : sh);
        unsigned row = fy / h, ry = fy % h;
        if (!inter && y && ry >= sh) {
            memcpy(out, out - line, line);
            out += line;
            continue;
        }
        unsigned char *a = base + row * pitch;
        if (!inter && w == sw) {
            memcpy(out, a, line);
            out += line;
            continue;
        }
        unsigned rx = 0;
        for (unsigned x = 0; x < w; x++) {
            unsigned char *b = a + (sh > 1 && inter ? pitch : 0);
            for (unsigned c = 0; c < step; c++) {
                if (!inter) *out++ = a[c];
                else {
                    unsigned u = k64_img_interp(a[c], a[c + right], rx, w, ix);
                    unsigned v = k64_img_interp(b[c], b[c + right], rx, w, ix);
                    *out++ = k64_img_interp(u, v, ry, h, iy);
                }
            }
            a += advance;
            rx += remainder;
            if (rx >= w) {
                rx -= w;
                a += step;
            }
        }
    }
}

/* KIV queries FIT_MIN before centering the picture on its canvas. Share
 * the calculation with img_scale so the allocation matches the preview.
 * Cross products and rounding use the LP64 width, without 16.16 overflow. */
K64_IMG_API LibImgSize img_get_scaled_size(unsigned sw, unsigned sh, unsigned mode,
                                          unsigned w, unsigned h)
{
    LibImgSize result = {0, 0};
    if (!sw || !sh || sw > 65535 || sh > 65535 || w > 65535 || h > 65535 ||
        !mode || mode > LIBIMG_SCALE_FIT_MAX) return result;
    if (mode == LIBIMG_SCALE_INTEGER) {
        if (!w || w > 65535/sw || w > 65535/sh) return result;
        h = w * sh;
        w *= sw;
    } else if (mode >= LIBIMG_SCALE_FIT_MIN) {
        if ((!w && mode != LIBIMG_SCALE_FIT_HEIGHT) || (!h && mode != LIBIMG_SCALE_FIT_WIDTH))
            return result;
        uint64_t a = (uint64_t)w * sh, b = (uint64_t)h * sw;
        if (mode == LIBIMG_SCALE_FIT_WIDTH ||
            (mode != LIBIMG_SCALE_FIT_HEIGHT && ((a <= b) == (mode == LIBIMG_SCALE_FIT_MIN)))) {
            h = (a + sw/2) / sw;
            if (!h) h = 1;
        } else {
            w = (b + sh/2) / sh;
            if (!w) w = 1;
        }
    }
    if (!w || !h || w > 65535 || h > 65535) return result;
    result.Width = w;
    result.Height = h;
    return result;
}

/* Refuse cycles and broken links before writing or allocating a result. */
static inline Image *k64_img_chain(Image *node)
{
    Image *slow = node, *fast = node;
    while (fast && fast->Previous) {
        fast = fast->Previous->Previous;
        slow = slow->Previous;
        if (slow == fast) return NULL;
    }
    while (node && node->Previous) {
        if (node->Previous->Next != node) return NULL;
        node = node->Previous;
    }
    for (Image *p = node; p && p->Next; p = p->Next)
        if (p->Next->Previous != p) return NULL;
    return node;
}

/* Distinct descriptors can still refer to overlapping pixel buffers. */
static inline bool k64_img_overlap(Image *a, Image *b)
{
    size_t x = (size_t)a->Data, y = (size_t)b->Data;
    if (x <= y) return y - x < k64_img_size(a->Width, a->Height, a->Type);
    return x - y < k64_img_size(b->Width, b->Height, b->Type);
}

K64_IMG_API Image *img_scale(Image *src, unsigned sx, unsigned sy, unsigned sw,
                             unsigned sh, Image *dst, unsigned mode, unsigned inter,
                             unsigned w, unsigned h)
{
    if (!src || inter > LIBIMG_INTER_BILINEAR) return NULL;
    LibImgSize size = img_get_scaled_size(sw, sh, mode, w, h);
    if (!size.Width) return NULL;
    w = size.Width;
    h = size.Height;
    if (mode == LIBIMG_SCALE_TILE || mode == LIBIMG_SCALE_INTEGER) inter = LIBIMG_INTER_NONE;
    /* Validate a supplied target chain before touching its first pixel.
     * A new chain owns only its own allocations, even on partial failure. */
    src = k64_img_chain(src);
    Image *out = k64_img_chain(dst);
    if (!src || (dst && !out) || src == out) return NULL;
    Image *target = out;
    for (Image *p = src; p; p = p->Next) {
        if (!k64_img_step(p) || !k64_img_rect(p, sx, sy, sw, sh) ||
            !k64_img_size(w, h, p->Type)) return NULL;
        if (out) {
            if (!target || !target->Data || target->Type != p->Type ||
                target->Width != w || target->Height != h) return NULL;
            target = target->Next;
        }
    }
    if (target) return NULL;
    for (target = out; target; target = target->Next) {
        for (Image *q = src; q; q = q->Next)
            if (k64_img_overlap(target, q)) return NULL;
        for (Image *q = out; q != target; q = q->Next)
            if (k64_img_overlap(target, q)) return NULL;
    }
    target = out;
    Image *prev = NULL;
    for (Image *p = src; p; p = p->Next) {
        if (!dst) {
            target = img_create(w, h, p->Type);
            if (!target) {
                img_destroy(out);
                return NULL;
            }
            target->Previous = prev;
            if (prev) prev->Next = target;
            else out = target;
        }
        k64_img_scale_pixels(p, sx, sy, sw, sh, target, mode, inter);
        prev = target;
        target = target->Next;
    }
    return out;
}

K64_IMG_API void img_draw(Image *img, unsigned x, unsigned y, unsigned w,
                            unsigned h, unsigned sx, unsigned sy)
{
    unsigned step = k64_img_step(img);
    if (!step || sx >= img->Width || sy >= img->Height) return;
    if (w > img->Width - sx) w = img->Width - sx;
    if (h > img->Height - sy) h = img->Height - sy;
    unsigned char *p = (unsigned char *)img->Data + ((size_t)sy * img->Width + sx) * step;
    if (step == 1) {
        uint32_t palette[256];
        for (unsigned i = 0; i < 256; i++) palette[i] = i * 0x010101;
        ksys_draw_bitmap_palette(p, x, y, w, h, 8, palette, img->Width - w);
    } else {
        ksys_draw_bitmap_palette(p, x, y, w, h, step * 8, NULL, (img->Width - w) * step);
    }
}
#undef K64_IMG_API
#endif
#endif
