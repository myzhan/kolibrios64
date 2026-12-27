#include <clayer/libimg.h>
#include <stdio.h>

int main(void)
{
    unsigned char bad_png[40] = {0x89, 'P', 'N', 'G', 13, 10, 26, 10};
    if (img_decode(bad_png, sizeof(bad_png), 0) || img_create(0, 1, IMAGE_BPP32)) return 1;
    Image *bgr = img_create(2, 1, IMAGE_BPP24);
    if (!bgr) return 2;
    memcpy(bgr->Data, "\x56\x34\x12\x33\x22\x11", 6);
    Image *bgra = img_convert(bgr, NULL, IMAGE_BPP32, 0, 0);
    if (!bgra || bgra->Data[0] != 0xff123456 || bgra->Data[1] != 0xff112233) return 3;
    Image *out = img_scale(bgra, 1, 0, 1, 1, NULL, LIBIMG_SCALE_STRETCH,
                           LIBIMG_INTER_BILINEAR, 2, 2);
    if (!out || out->Data[0] != 0xfd0f2031 || out->Data[3] != out->Data[0]) return 4;
    if (img_scale(bgra, 1, 0, 2, 1, NULL, LIBIMG_SCALE_STRETCH, LIBIMG_INTER_NONE, 2, 2) ||
        img_blend(out, bgra, UINT32_MAX, 0, 0, 0, 2, 1) ||
        img_blend(out, bgra, 0, 0, 1, 0, 2, 1)) return 5;
    img_fill_color(out, 2, 2, 0xff000000);
    bgra->Data[1] = 0x80402010;
    if (img_blend(out, bgra, 1, 1, 1, 0, 1, 1) != out ||
        out->Data[3] != 0xff201008 || out->Data[2] != 0xff000000) return 6;
    img_destroy(out);
    img_destroy(bgra);
    img_destroy(bgr);
    puts("Libimg checks OK");
    return 0;
}
