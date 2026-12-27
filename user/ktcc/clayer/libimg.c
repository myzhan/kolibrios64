/* Written by turbocat2001 (Logaev Maxim) */

#include <clayer/libimg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ksys.h>

#define NEW_IMG_H 128
#define NEW_IMG_W 128
#define IMG_H 256
#define IMG_W 256

Image *image_blend;
ksys_colors_table_t sys_color_table;

void *load_img(const char *fname, uint32_t *read_sz)
{
    FILE *f = fopen(fname, "rb");
    if (!f) return NULL;
    void *fdata = NULL;
    if (fseek(f, 0, SEEK_END)) goto done;
    long filesize = ftell(f);
    if (filesize <= 0 || filesize > UINT32_MAX) goto done;
    rewind(f);
    fdata = malloc(filesize);
    if (!fdata) goto done;
    *read_sz = fread(fdata, 1, filesize, f);
    if (*read_sz != filesize || ferror(f)) {
        free(fdata);
        fdata = NULL;
    }
done:
    fclose(f);
    return fdata;
}

void draw_gui(void)
{
    _ksys_start_draw();
    _ksys_create_window(10, 40, IMG_W + NEW_IMG_W + 50, IMG_H + 50, "Libimg", sys_color_table.work_area, 0x34);
    img_draw(image_blend, 10, 10, IMG_W * 2, IMG_H, 0, 0);
    _ksys_end_draw();
}

int main(void)
{
    _ksys_get_system_colors(&sys_color_table);
    _ksys_set_event_mask(0xC0000027);
    uint32_t img_size;
    void *file_data = load_img("logo.png", &img_size);
    if (!file_data)
        file_data = load_img("/kolibrios/develop/tcc/samples/clayer/logo.png", &img_size);
    if (!file_data) {
        puts("Can't read logo.png");
        return 1;
    }
    Image *image = img_decode(file_data, img_size, 0);
    free(file_data);
    if (!image || image->Width != IMG_W || image->Height != IMG_H) goto failed;
    if (image->Type != IMAGE_BPP32) {
        Image *converted = img_convert(image, NULL, IMAGE_BPP32, 0, 0);
        img_destroy(image);
        image = converted;
        if (!image) goto failed;
    }

    image_blend = img_create(IMG_W + NEW_IMG_W, IMG_H, IMAGE_BPP32);
    if (!image_blend) goto failed;
    img_fill_color(image_blend, IMG_W + NEW_IMG_W, IMG_H, sys_color_table.work_area);
    if (!img_blend(image_blend, image, 0, 0, 0, 0, IMG_W, IMG_H)) goto failed;
    Image *small = img_scale(image, 0, 0, IMG_W, IMG_H, NULL, LIBIMG_SCALE_STRETCH,
                             LIBIMG_INTER_BILINEAR, NEW_IMG_W, NEW_IMG_H);
    img_destroy(image);
    image = small;
    if (!img_blend(image_blend, image, IMG_W, 0, 0, 0, NEW_IMG_W, NEW_IMG_H)) goto failed;
    img_destroy(image);

    while (1) {
        switch (_ksys_get_event()) {
        case KSYS_EVENT_REDRAW:
            draw_gui();
            break;
        case KSYS_EVENT_KEY:
            _ksys_get_key();
            break;
        case KSYS_EVENT_BUTTON:
            if (_ksys_get_button() == 1) {
                img_destroy(image_blend);
                return 0;
            }
            break;
        }
    }
failed:
    img_destroy(image);
    img_destroy(image_blend);
    puts("Libimg: cannot prepare logo.png");
    return 1;
}
