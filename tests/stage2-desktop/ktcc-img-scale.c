#include <clayer/libimg.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

static int geometry(void)
{
    /* KIV's canvas calculation uses FIT_MIN before it centers the view. */
    LibImgSize s = img_get_scaled_size(6000, 4000, LIBIMG_SCALE_FIT_MIN, 3840, 2160);
    CHECK(s.Width == 3240 && s.Height == 2160 && (3840 - s.Width)/2 == 300);
    s = img_get_scaled_size(65535, 1, LIBIMG_SCALE_FIT_MIN, 1, 1);
    CHECK(s.Width == 1 && s.Height == 1);
    s = img_get_scaled_size(65535, 65535, LIBIMG_SCALE_FIT_MAX, 65535, 1);
    CHECK(s.Width == 65535 && s.Height == 65535);
    static const unsigned invalid[][5] = {
        {65536, 1, LIBIMG_SCALE_STRETCH, 1, 1},
        {1, 1, LIBIMG_SCALE_NONE, 1, 1},
        {0, 1, LIBIMG_SCALE_INTEGER, 1, 0},
        {2, 1, LIBIMG_SCALE_INTEGER, 32768, 0},
        {65535, 1, LIBIMG_SCALE_FIT_HEIGHT, 0, 2},
        {1, 65535, LIBIMG_SCALE_FIT_WIDTH, 2, 0},
        {1, 1, LIBIMG_SCALE_TILE, 1, 0},
        {1, 1, LIBIMG_SCALE_FIT_MIN, 0, 2},
        {1, 1, 999, 1, 2}
    };
    for (unsigned i = 0; i < sizeof(invalid)/sizeof(invalid[0]); i++) {
        const unsigned *t = invalid[i];
        s = img_get_scaled_size(t[0], t[1], t[2], t[3], t[4]);
        CHECK(!s.Width && !s.Height);
    }
    return 0;
}

static int formats(void)
{
    CHECK(!img_is_img(NULL, 10) && !img_is_img("BM", -1));
    CHECK(!img_is_img("BM", 1) && img_is_img("BM", 2));
    CHECK(!img_is_img("P7", 2) && img_is_img("P5", 2));
    CHECK(!img_is_img("GIF89a", 5) && img_is_img("GIF87a", 6));
    CHECK(!img_is_img("\xff\xd8\xff", 2) && img_is_img("\xff\xd8\xff", 3));
    CHECK(!img_is_img("\x89PNG\r\n\x1a\n", 7) && img_is_img("\x89PNG\r\n\x1a\n", 8));
    return 0;
}

static int indexed(void)
{
    /* Indexed XD Pascal images store their palette after the pixel array. */
    Image img = {0};
    img.Type = IMAGE_BPP8i;
    img.Width = 5;
    img.Height = 4;
    img.Data = malloc(20 + 256 * sizeof(uint32_t));
    CHECK(img.Data);
    img.Palette = img.Data + 5;
    for (unsigned i = 0; i < 256; i++) img.Palette[i] = i*0x010203;
    memcpy(img.Data, "abcdefghijklmnopqrst", 20);
    void *pixels = img_crop(&img, 2, 1, 3, 1);
    CHECK(pixels && pixels == img.Data);
    CHECK(img.Width == 3 && img.Height == 1 && !memcmp(img.Data, "hij", 3));
    CHECK(img.Palette == img.Data + 1);
    for (unsigned i = 0; i < 256; i++) CHECK(img.Palette[i] == i*0x010203);
    free(img.Data);
    return 0;
}

static int pixels(unsigned type, unsigned channels)
{
    /* The crop is 3x2 inside a non-square 5x4 source. Even alpha varies. */
    Image *src = img_create(5, 4, type);
    CHECK(src);
    unsigned char *in = (unsigned char *)src->Data;
    for (unsigned i = 0; i < 20 * channels; i++) in[i] = 3*i + 1;
    static const unsigned cases[][5] = {
        /* mode, parameter 1, parameter 2, expected width, expected height */
        {LIBIMG_SCALE_INTEGER, 2, 0, 6, 4},
        {LIBIMG_SCALE_TILE, 8, 5, 8, 5},
        {LIBIMG_SCALE_FIT_BOTH, 4, 5, 4, 5},
        {LIBIMG_SCALE_FIT_RECT, 6, 9, 6, 4},
        {LIBIMG_SCALE_FIT_MIN, 9, 3, 5, 3},
        {LIBIMG_SCALE_FIT_WIDTH, 5, 0, 5, 3},
        {LIBIMG_SCALE_FIT_HEIGHT, 0, 6, 9, 6},
        {LIBIMG_SCALE_FIT_MAX, 6, 9, 14, 9},
        {LIBIMG_SCALE_FIT_MAX, 9, 3, 9, 6},
    };
    for (unsigned n = 0; n < sizeof(cases)/sizeof(cases[0]); n++) {
        const unsigned *t = cases[n];
        unsigned w = t[3], h = t[4];
        unsigned inter = n < 2 ? LIBIMG_INTER_DEFAULT : LIBIMG_INTER_NONE;
        LibImgSize size = img_get_scaled_size(3, 2, t[0], t[1], t[2]);
        CHECK(size.Width == w && size.Height == h);
        Image *dst = img_scale(src, 1, 1, 3, 2, NULL, t[0], inter, t[1], t[2]);
        CHECK(dst && dst->Width == w && dst->Height == h && dst->Type == type);
        unsigned char *out = (unsigned char *)dst->Data;
        for (unsigned y = 0; y < h; y++) {
            unsigned row = 1 + (n == 1 ? y % 2 : (y * 2) / h);
            for (unsigned x = 0; x < w; x++) {
                unsigned col = 1 + (n == 1 ? x % 3 : (x * 3) / w);
                CHECK(!memcmp(out, in + channels*(5*row + col), channels));
                out += channels;
            }
        }
        CHECK(img_destroy(dst));
    }
    CHECK(!img_scale(src, 3, 1, 3, 2, NULL, LIBIMG_SCALE_TILE, 0, 8, 8));
    CHECK(!img_scale(src, 0, 0, 3, 2, NULL, LIBIMG_SCALE_TILE, 0, 0, 1));
    CHECK(!img_scale(src, 0, 0, 3, 2, NULL, LIBIMG_SCALE_INTEGER, 0, 0, 0));
    CHECK(!img_scale(src, 0, 0, 3, 2, NULL, LIBIMG_SCALE_INTEGER, 0, 21846, 0));
    CHECK(!img_scale(src, 0, 0, 3, 2, NULL, LIBIMG_SCALE_FIT_HEIGHT, 0, 0, 65535));
    CHECK(!img_scale(src, 0, 0, 3, 2, NULL, LIBIMG_SCALE_FIT_WIDTH, 0, 65536, 0));
    CHECK(!img_scale(src, 0, 0, 3, 2, NULL, LIBIMG_SCALE_STRETCH, LIBIMG_INTER_BICUBIC, 3, 2));
    CHECK(!img_scale(src, 0, 0, 3, 2, NULL, LIBIMG_SCALE_STRETCH, LIBIMG_INTER_LANCZOS, 3, 2));
    CHECK(!img_scale(src, 0, 0, 3, 2, NULL, LIBIMG_SCALE_NONE, 0, 3, 2));
    CHECK(!img_scale(src, 0, 0, 3, 2, src, LIBIMG_SCALE_TILE, 0, 5, 4));
    CHECK(!img_crop(src, UINT32_MAX, 1, 3, 2) && !img_crop(src, 0, 0, 0, 2));
    CHECK(!img_crop(src, 3, 1, 3, 2) && !img_crop(src, 1, 3, 3, 2));
    CHECK(src->Data == (uint32_t *)in && src->Width == 5 && src->Height == 4);
    void *pixels = img_crop(src, 1, 1, 3, 2);
    CHECK(pixels && pixels == src->Data && src->Width == 3 && src->Height == 2);
    for (unsigned i = 0; i < 6 * channels; i++) {
        unsigned off = (i < 3 * channels ? 6 : 8) * channels;
        CHECK(((unsigned char *)pixels)[i] == 3*(i + off) + 1);
    }
    pixels = img_crop(src, 0, 1, 3, 1);
    CHECK(pixels && pixels == src->Data && src->Height == 1);
    CHECK(((unsigned char *)pixels)[0] == 3*11*channels + 1);
    CHECK(img_destroy(src));
    return 0;
}

static int frames(void)
{
    Image *a = img_create(2, 1, IMAGE_BPP8g), *b = img_create(2, 1, IMAGE_BPP8g);
    CHECK(a && b);
    a->Next = b;
    b->Previous = a;
    a->Flags = b->Flags = IMAGE_IS_ANIMATED;
    a->Delay = 3;
    b->Delay = 37;
    memcpy(a->Data, "AZ", 2);
    memcpy(b->Data, "hi", 2);
    Image *d = img_scale(b, 0, 0, 2, 1, NULL, LIBIMG_SCALE_INTEGER, 0, 2, 0);
    CHECK(d && img_count(d) == 2 && !d->Previous && d->Next->Previous == d);
    CHECK(d->Delay == 3 && d->Next->Delay == 37 && d->Next->Flags == IMAGE_IS_ANIMATED);
    CHECK(!memcmp(d->Data, "AAZZAAZZ", 8) && !memcmp(d->Next->Data, "hhiihhii", 8));
    /* An incomplete or mismatched second target must not change the first. */
    Image *last = d->Next;
    d->Next = NULL;
    CHECK(!img_scale(a, 0, 0, 2, 1, d, LIBIMG_SCALE_TILE, 0, 4, 2));
    d->Next = last;
    last->Width = 3;
    CHECK(!img_scale(a, 0, 0, 2, 1, d, LIBIMG_SCALE_TILE, 0, 4, 2));
    CHECK(!memcmp(d->Data, "AAZZAAZZ", 8));
    last->Width = 4;
    CHECK(img_scale(a, 0, 0, 2, 1, last, LIBIMG_SCALE_TILE, 0, 4, 2) == d);
    CHECK(!memcmp(d->Data, "AZAZAZAZ", 8) && !memcmp(last->Data, "hihihihi", 8));
    uint32_t *saved = last->Data;
    last->Data = a->Data;
    CHECK(!img_scale(a, 0, 0, 2, 1, d, LIBIMG_SCALE_TILE, 0, 4, 2));
    last->Data = (uint32_t *)((unsigned char *)d->Data + 4);
    CHECK(!img_scale(a, 0, 0, 2, 1, d, LIBIMG_SCALE_TILE, 0, 4, 2));
    last->Data = saved;
    b->Next = a;
    CHECK(!img_scale(a, 0, 0, 2, 1, d, LIBIMG_SCALE_TILE, 0, 4, 2));
    a->Previous = b;
    CHECK(!img_scale(a, 0, 0, 2, 1, d, LIBIMG_SCALE_TILE, 0, 4, 2));
    a->Previous = NULL;
    b->Next = NULL;
    CHECK(!memcmp(d->Data, "AZAZAZAZ", 8) && !memcmp(last->Data, "hihihihi", 8));
    void *cropped = img_crop(b, 1, 0, 1, 1);
    CHECK(cropped && cropped == b->Data && *(unsigned char *)cropped == 'i');
    CHECK(a->Width == 2 && b->Width == 1 && b->Delay == 37 && b->Previous == a && a->Next == b);
    CHECK(img_destroy(last) && img_destroy(b));
    return 0;
}

static int gray(void)
{
    Image *src = img_create(1, 1, IMAGE_BPP32);
    CHECK(src);
    src->Data[0] = 0x12345678;
    Image *g = img_convert(src, NULL, IMAGE_BPP8g, 0, 0);
    CHECK(g && *(unsigned char *)g->Data == 0x56);
    CHECK(img_convert(g, src, IMAGE_BPP32, 0, 0) == src && src->Data[0] == 0xff565656);
    Image *dst = img_scale(g, 0, 0, 1, 1, NULL, LIBIMG_SCALE_STRETCH, LIBIMG_INTER_DEFAULT, 2, 2);
    CHECK(dst);
    unsigned char rgb[12] = {0};
    img_to_rgb2(dst, rgb);
    /* Both fixed-point interpolation passes truncate an exact multiple. */
    for (int i = 0; i < 12; i++) CHECK(rgb[i] == 0x54);
#ifndef SHARED
    unsigned char *buf = (unsigned char *)img_encode(g, LIBIMG_FORMAT_PNM, 0);
    CHECK(buf && !memcmp(buf, "P5\n1 1\n255\nV", 12));
    free(buf);
    buf = (unsigned char *)img_encode(g, LIBIMG_FORMAT_PNG, 0);
    CHECK(buf && buf[25] == 2 && !buf[48] && !memcmp(buf + 49, "VVV", 3));
    free(buf);
    buf = (unsigned char *)img_encode(g, LIBIMG_FORMAT_BMP, 0);
    CHECK(buf && buf[28] == 24 && !memcmp(buf + buf[10], "VVV", 3));
    free(buf);
#endif
    CHECK(img_destroy(dst) && img_destroy(src) && img_destroy(g));
    return 0;
}

int main(void)
{
    int n;
    if ((n = geometry()) || (n = formats()) || (n = indexed())) return n;
    if ((n = pixels(IMAGE_BPP8g, 1)) || (n = pixels(IMAGE_BPP24, 3)) ||
        (n = pixels(IMAGE_BPP32, 4)) || (n = frames()) || (n = gray())) return n;
    puts("PASS img_scale");
    return 0;
}
