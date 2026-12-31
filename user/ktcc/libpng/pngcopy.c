/* Small KTCC example: expand a PNG to RGBA using the libpng 1.6 API. */
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
    png_image image = {0};
    unsigned char *pixels = NULL;
    int status = 1;
    if (argc != 3 || !strcasecmp(argv[1],argv[2])) {
        fprintf(stderr,"Usage: pngcopy input.png output.png\n");
        return 2;
    }
    image.version = PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_file(&image,argv[1])) goto done;
    image.format = PNG_FORMAT_RGBA;
    /* Check the product in size_t before using the original 32-bit
       PNG_IMAGE_SIZE macro. Limit memory used by this example to 64 MiB. */
    if (!image.width || image.height > (16UL<<20)/image.width) {
        fprintf(stderr,"PNG is too large for this example\n");
        goto done;
    }
    pixels = malloc(PNG_IMAGE_SIZE(image));
    if (!pixels || !png_image_finish_read(&image,NULL,pixels,0,NULL)) goto done;
    if (!png_image_write_to_file(&image,argv[2],0,pixels,0,NULL)) goto done;
    printf("libpng %s: %ux%u RGBA\n",png_get_libpng_ver(NULL),image.width,image.height);
    status = 0;
done:
    if (status) fprintf(stderr,"PNG conversion failed: %s\n",image.message);
    png_image_free(&image);
    free(pixels);
    return status;
}
