/* Use the public LP64 declarations and import the implementations from LIBIMG.K64. */
#define K64_LIBIMG_EXTERNAL
#include <clayer/libimg.h>
#include <stdio.h>

int main(void)
{
    Image *src = img_create(3, 2, IMAGE_BPP32);
    Image *dst = img_create(4, 2, IMAGE_BPP32);
    if (!src || !dst || img_count(src) != 1 || img_count(NULL) != -1) return 1;
    for (unsigned i = 0; i < 6; ++i) src->Data[i] = 0xff102030 + i;

    /* All four stack arguments of the ten-argument scale call matter. */
    if (img_scale(src, 2, 0, 2, 2, dst, LIBIMG_SCALE_STRETCH, LIBIMG_INTER_NONE, 4, 2)) return 2;
    if (img_scale(src, 1, 0, 2, 2, dst, LIBIMG_SCALE_STRETCH, LIBIMG_INTER_NONE, 4, 2) != dst)
        return 3;
    for (unsigned i = 0; i < 8; ++i)
        if (dst->Data[i] != src->Data[1 + i / 4 * 3 + (i % 4) / 2]) return 4;

    if (!img_flip(dst, FLIP_HORIZONTAL) || !img_rotate(dst, ROTATE_90_CW)) return 5;
    if (dst->Width != 2 || dst->Height != 4) return 6;
    Image *bgr = img_convert(dst, NULL, IMAGE_BPP24, 0, 0);
    if (!bgr || bgr->Type != IMAGE_BPP24) return 7;
    unsigned char pixels[24];
    img_to_rgb2(bgr, pixels);
    const unsigned indices[] = {5, 2, 5, 2, 4, 1, 4, 1};
    for (unsigned i = 0; i < 8; ++i) {
        if (dst->Data[i] != src->Data[indices[i]]) return 8;
        if (pixels[3*i] != 0x30 + indices[i] || pixels[3*i+1] != 0x20 ||
            pixels[3*i+2] != 0x10) return 9;
    }

    /* Traverse from a non-head node and free the complete list. */
    src->Next = dst;
    dst->Previous = src;
    if (img_count(dst) != 2 || !img_destroy(dst) || !img_destroy(bgr)) return 10;
    puts("Shared LibImg OK");
    return 0;
}
