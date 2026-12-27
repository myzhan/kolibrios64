/* Force external references. All img_* definitions must come from -limg. */
#define K64_LIBIMG_EXTERNAL 1
#include <clayer/libimg.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static unsigned le32(const unsigned char *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24;
}

static int check_bmp(Image *img, unsigned flags)
{
    unsigned char *bmp = (unsigned char *)img_encode(img, LIBIMG_FORMAT_BMP | (flags << 16), 0);
    if (!bmp) return 0;
    int alpha = !(flags & LIBIMG_ENCODE_DELETE_ALPHA);
    unsigned offset = alpha ? 138 : 122;
    int ok = !memcmp(bmp, "BM", 2) && le32(bmp + 2) == offset + 8 &&
        le32(bmp + 10) == offset && le32(bmp + 14) == offset - 14 &&
        le32(bmp + 18) == 1 && le32(bmp + 22) == 2 &&
        le32(bmp + 26) == (alpha ? 0x200001 : 0x180001) &&
        le32(bmp + 30) == (alpha ? 3 : 0) && le32(bmp + 34) == 8;
    if (ok && alpha)
        ok = le32(bmp + 54) == 0xff0000 && le32(bmp + 58) == 0xff00 &&
             le32(bmp + 62) == 0xff && le32(bmp + 66) == 0xff000000;
    /* The bottom pixel comes first. A 24-bit row ends with a padding byte. */
    if (ok) ok = !memcmp(bmp + offset, alpha ? "\x66\x55\x44\xff\x33\x22\x11\x80"
                                             : "\x66\x55\x44\0\x33\x22\x11\0", 8);
    free(bmp);
    return ok;
}

static int check_formats(void)
{
    Image *img = img_create(1, 2, IMAGE_BPP32);
    if (!img) return 14;
    img->Data[0] = 0x80112233;
    img->Data[1] = 0xff445566;
    if (!check_bmp(img, 0)) return 15;
    if (!check_bmp(img, LIBIMG_ENCODE_DELETE_ALPHA)) return 16;

    const char expected[] = "P6\n1 2\n255\n\x11\x22\x33\x44\x55\x66";
    void *pnm = img_encode(img, LIBIMG_FORMAT_PNM, 0);
    if (!pnm || memcmp(pnm, expected, sizeof(expected) - 1)) return 17;
    free(pnm);
    if (img_encode(img, LIBIMG_FORMAT_PNM | (LIBIMG_ENCODE_STRICT_BIT_DEPTH << 16), 0))
        return 18;

    unsigned format = LIBIMG_FORMAT_PNG | (LIBIMG_ENCODE_DELETE_ALPHA << 16);
    unsigned char *png = (unsigned char *)img_encode(img, format, 0);
    if (!png || png[25] != 2) return 19;
    Image *rgb = img_decode(png, 57 + 6 + 5 + 2 * (1 + 3), 0);
    free(png);
    if (!rgb || rgb->Type != IMAGE_BPP24 || rgb->Width != 1 || rgb->Height != 2 ||
        memcmp(rgb->Data, "\x33\x22\x11\x66\x55\x44", 6)) return 20;
    img_destroy(rgb);
    img_destroy(img);
    return 0;
}

static int check_png_blocks(void)
{
    /* 128 RGBA rows of 513 bytes split just before an alpha sample on
     * the last row. The second stored block contains the last 129 bytes. */
    Image *img = img_create(128, 128, IMAGE_BPP32);
    if (!img) return 21;
    for (unsigned i = 0; i < 128 * 128; i++)
        img->Data[i] = 0x80112233u + i * 0x07050301u;
    unsigned char *png = (unsigned char *)img_encode(img, LIBIMG_FORMAT_PNG, 0);
    if (!png || png[25] != 6 || memcmp(png + 37, "IDAT", 4)) return 22;
    const unsigned char *block = png + 41 + 2; /* skip zlib header */
    if (memcmp(block, "\0\xff\xff\0\0", 5) ||
        memcmp(block + 5 + 65535, "\1\x81\0\x7e\xff", 5)) return 23;
    Image *copy = img_decode(png, 57 + 6 + 2 * 5 + 128 * 513, 0);
    free(png);
    if (!copy || copy->Type != IMAGE_BPP32 || copy->Width != 128 || copy->Height != 128 ||
        memcmp(copy->Data, img->Data, 128 * 128 * 4)) return 24;
    img_destroy(copy);
    img_destroy(img);
    return 0;
}

int main(void)
{
    if (img_count(NULL) != -1 || img_from_file("/NOFILE.PNG")) return 1;
    Image *logo = img_from_file("/LOGO.PNG");
    if (!logo || logo->Width != 256 || logo->Height != 256 || img_count(logo) != 1) return 2;
    img_destroy(logo);

    Image *a = img_create(2, 1, IMAGE_BPP32);
    if (!a) return 3;
    a->Data[0] = 0x80112233;
    a->Data[1] = 0xff445566;
    unsigned char out[8] = {0};
    img_to_rgb2(a, out + 1);
    if (memcmp(out, "\0\x33\x22\x11\x66\x55\x44\0", 8)) return 4;
    unsigned *rgb = (unsigned *)img_to_rgb(a);
    if (!rgb || rgb[0] != 2 || rgb[1] != 1 || memcmp(rgb + 2, out + 1, 6)) return 5;
    free(rgb);

    /* A single unfiltered RGBA scanline in one stored DEFLATE block. */
    void *png = img_encode(a, LIBIMG_FORMAT_PNG, 0);
    if (!png) return 6;
    Image *b = img_decode(png, 57 + 6 + 5 + 1 + 8, 0);
    free(png);
    if (!b || b->Width != 2 || b->Height != 1 || b->Type != IMAGE_BPP32 ||
        memcmp(a->Data, b->Data, 8)) return 7;
    Image *c = img_convert(a, NULL, IMAGE_BPP24, 0, 0);
    if (!c || img_resize_data(c, 0, 3) || c->Width != 2 ||
        (void *)img_resize_data(c, 2, 2) != c->Data || c->Height != 2 ||
        memcmp(c->Data, out + 1, 6)) return 8;
    memcpy((unsigned char *)c->Data + 6, "abcdef", 6);
    if (!img_rotate_layer(c, ROTATE_90_CW) ||
        memcmp(c->Data, "abc\x33\x22\x11" "def\x66\x55\x44", 12)) return 9;

    a->Next = b;
    b->Previous = a;
    b->Next = c;
    c->Previous = b;
    if (img_count(b) != 3 || !img_destroy_layer(b) ||
        c->Previous != a || a->Next != c || img_count(c) != 2) return 10;
    if (!img_flip(c, FLIP_HORIZONTAL) || a->Data[0] != 0xff445566 ||
        memcmp(c->Data, "\x33\x22\x11" "abc\x66\x55\x44" "def", 12)) return 11;
    if (!img_rotate(c, ROTATE_90_CCW) || a->Width != 1 || a->Height != 2 ||
        a->Data[0] != 0x80112233 || a->Data[1] != 0xff445566) return 12;
    if (!img_destroy(c)) return 13;
    int status = check_formats();
    if (!status) status = check_png_blocks();
    if (status) return status;
    puts("Libimg archive OK");
    return 0;
}
