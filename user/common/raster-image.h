#ifndef K64_RASTER_IMAGE_H
#define K64_RASTER_IMAGE_H

unsigned char *k64_read_image_file(int fd, unsigned long bytes, unsigned long preserve_bytes);
long k64_image_resize(unsigned long bytes);

struct k64_decoded_image {
    unsigned char *heap;
    unsigned *pixels;
    unsigned width, height, bits;
};

/* Decode past the bytes that the caller still owns. On failure the heap is
 * restored to preserve_bytes. The caller installs pixels before trimming. */
int k64_jpeg_file(int fd, unsigned long bytes, unsigned long preserve_bytes,
                  struct k64_decoded_image *result, unsigned maximum_side,
                  unsigned maximum_pixels);

struct k64_jpeg_thumbnail {
    struct k64_decoded_image image;
    unsigned source_width, source_height;
};

/* Decode a file or a resident buffer into a thumbnail in the scratch heap.
 * The input buffer, when supplied, must stay valid after trimming the heap
 * to preserve_bytes. The caller copies the result before trimming again. */
int k64_jpeg_preview(int fd, unsigned long bytes, const void *input,
                     struct k64_jpeg_thumbnail *result,
                     unsigned long preserve_bytes, unsigned storage_pixels);

// Install at the heap base and retain the caller's required live region.
int k64_install_image(const struct k64_decoded_image *image, unsigned long required,
                    unsigned long preserve_bytes);

#endif
