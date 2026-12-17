/* Native memory source and heap adapter for the Independent JPEG Group decoder. */
#include "jinclude.h"
#include "jpeglib.h"
#include "jmemsys.h"
#include "raster-image.h"

enum { JPEG_HEAP_LIMIT = 64 * 1024 * 1024, JPEG_READ_CHUNK = 65536 };

struct jpeg_arena {
    unsigned char *base;
    size_t used, mapped;
    unsigned long jump[8];
#ifdef JPEG_RAW_PLUGIN
    unsigned char *blocks;
    unsigned char *output;
    int allocation_failed;
#endif
};

extern long k64_image_rewind(int fd);
extern long k64_image_read(int fd, void *buffer, size_t bytes);
extern int k64_jpeg_setjmp(unsigned long *state) __attribute__((returns_twice));
extern void k64_jpeg_longjmp(unsigned long *state) __attribute__((noreturn));

#ifdef JPEG_RAW_PLUGIN
static void *arena_alloc(j_common_ptr cinfo, size_t bytes);
#else
static void *arena_alloc(j_common_ptr cinfo, size_t bytes)
{
    struct jpeg_arena *arena = cinfo->client_data;
    size_t start = (arena->used + 15) & ~(size_t)15;
    if (bytes > JPEG_HEAP_LIMIT - start)
        return NULL;
    size_t end = start + bytes;
    if (end > arena->mapped) {
        size_t rounded = (end + 65535) & ~(size_t)65535;
        if (k64_image_resize(rounded) < 0)
            return NULL;
        arena->mapped = rounded;
    }
    arena->used = end;
    return arena->base + start;
}

#endif

void *jpeg_get_small(j_common_ptr cinfo, size_t bytes) { return arena_alloc(cinfo, bytes); }
void *jpeg_get_large(j_common_ptr cinfo, size_t bytes) { return arena_alloc(cinfo, bytes); }
void jpeg_free_small(j_common_ptr cinfo, void *data, size_t bytes) {}
void jpeg_free_large(j_common_ptr cinfo, void *data, size_t bytes) {}
long jpeg_mem_init(j_common_ptr cinfo) { return 0; }
void jpeg_mem_term(j_common_ptr cinfo) {}

long jpeg_mem_available(j_common_ptr cinfo, long minimum, long maximum, long allocated)
{
    struct jpeg_arena *arena = cinfo->client_data;
    long remaining = JPEG_HEAP_LIMIT - arena->used;
    return maximum < remaining ? maximum : remaining;
}

static void invalid(j_common_ptr cinfo)
{
    struct jpeg_arena *arena = cinfo->client_data;
    k64_jpeg_longjmp(arena->jump);
}

void jpeg_open_backing_store(j_common_ptr cinfo, backing_store_ptr store, long bytes)
{
    invalid(cinfo);
}

static void diagnostic(j_common_ptr cinfo, int level)
{
    if (level < 0)
        invalid(cinfo);
}

static void reset_error(j_common_ptr cinfo)
{
    cinfo->err->num_warnings = 0;
    cinfo->err->msg_code = 0;
}

char *strncpy(char *dst, const char *src, size_t bytes)
{
    size_t i = 0;
    for (; i < bytes && src[i]; ++i)
        dst[i] = src[i];
    for (; i < bytes; ++i)
        dst[i] = 0;
    return dst;
}

static void input_noop(j_decompress_ptr cinfo) {}

static boolean input_end(j_decompress_ptr cinfo)
{
    invalid((j_common_ptr)cinfo);
    return FALSE;
}

static void input_skip(j_decompress_ptr cinfo, long bytes)
{
    if (bytes <= 0)
        return;
    if ((unsigned long)bytes > cinfo->src->bytes_in_buffer)
        invalid((j_common_ptr)cinfo);
    cinfo->src->bytes_in_buffer -= bytes;
    cinfo->src->next_input_byte += bytes;
}

static unsigned cmyk_to_rgb(const unsigned char *p, int inverted)
{
    unsigned k = inverted ? p[3] : 255 - p[3];
    unsigned r = inverted ? p[0] : 255 - p[0];
    unsigned g = inverted ? p[1] : 255 - p[1];
    unsigned b = inverted ? p[2] : 255 - p[2];
    return (((r * k + 127) / 255) << 16) | (((g * k + 127) / 255) << 8) |
           ((b * k + 127) / 255);
}

#ifdef JPEG_RAW_PLUGIN
#include "cnv_jpeg.c"
#else
static int decode(unsigned char *heap, const void *input, size_t bytes,
                  size_t scratch_offset, struct k64_decoded_image *result,
                  unsigned maximum_side, unsigned maximum_pixels,
                  unsigned storage_pixels, unsigned *source_dimensions)
{
    struct jpeg_arena arena = { .base = heap, .used = scratch_offset,
                               .mapped = scratch_offset };
    struct jpeg_decompress_struct decoder;
    struct jpeg_error_mgr errors = { .error_exit = invalid, .emit_message = diagnostic,
                                     .reset_error_mgr = reset_error };
    struct jpeg_source_mgr source = {
        .next_input_byte = input, .bytes_in_buffer = bytes,
        .init_source = input_noop, .fill_input_buffer = input_end,
        .skip_input_data = input_skip, .resync_to_restart = jpeg_resync_to_restart,
        .term_source = input_noop,
    };
    if (k64_jpeg_setjmp(arena.jump))
        return -1;
    decoder.client_data = &arena;
    decoder.err = &errors;
    jpeg_create_decompress(&decoder);
    decoder.src = &source;
    if (jpeg_read_header(&decoder, TRUE) != JPEG_HEADER_OK ||
        decoder.image_width > maximum_side || decoder.image_height > maximum_side ||
        (size_t)decoder.image_width * decoder.image_height > maximum_pixels)
        return -1;
    unsigned components = decoder.num_components;
    decoder.out_color_space = components == 1 ? JCS_GRAYSCALE :
                              components == 4 ? JCS_CMYK : JCS_RGB;
    if (!jpeg_start_decompress(&decoder))
        return -1;
    unsigned width = decoder.output_width;
    unsigned height = decoder.output_height;
    unsigned channels = decoder.output_components;
    unsigned step = 1, stored_width = width, stored_height = height;
    while ((size_t)stored_width * stored_height > storage_pixels) {
        step *= 2;
        stored_width = (width + step - 1) / step;
        stored_height = (height + step - 1) / step;
    }
    unsigned *pixels = arena_alloc((j_common_ptr)&decoder,
                                   (size_t)stored_width * stored_height * 4);
    unsigned char *row = arena_alloc((j_common_ptr)&decoder, (size_t)width * channels);
    if (!pixels || !row)
        return -1;
    unsigned *dest = pixels;
    for (unsigned y = 0; y < height; ++y) {
        if (jpeg_read_scanlines(&decoder, &row, 1) != 1)
            return -1;
        if (y & (step - 1))
            continue;
        for (unsigned x = 0; x < width; x += step) {
            const unsigned char *p = row + x * channels;
            unsigned rgb = channels == 1 ? p[0] * 0x010101u :
                           channels == 4 ? cmyk_to_rgb(p, decoder.saw_Adobe_marker) :
                           (p[0] << 16) | (p[1] << 8) | p[2];
            *dest++ = rgb;
        }
    }
    if (!jpeg_finish_decompress(&decoder))
        return -1;
    jpeg_destroy_decompress(&decoder);
    *result = (struct k64_decoded_image){heap, pixels, stored_width, stored_height, components * 8};
    if (source_dimensions) {
        source_dimensions[0] = width;
        source_dimensions[1] = height;
    }
    return 0;
}


unsigned char *k64_read_image_file(int fd, size_t bytes, size_t preserve_bytes)
{
    if (preserve_bytes >= JPEG_HEAP_LIMIT || !bytes || bytes > JPEG_HEAP_LIMIT - preserve_bytes)
        return NULL;
    long address = k64_image_resize(preserve_bytes + bytes);
    if (address < 0)
        return NULL;
    unsigned char *heap = (unsigned char *)address;
    if (!k64_image_rewind(fd)) {
        size_t offset = 0;
        while (offset < bytes) {
            size_t chunk = bytes - offset;
            if (chunk > JPEG_READ_CHUNK)
                chunk = JPEG_READ_CHUNK;
            if (k64_image_read(fd, heap + preserve_bytes + offset, chunk) != (long)chunk)
                break;
            offset += chunk;
        }
        if (offset == bytes)
            return heap;
    }
    k64_image_resize(preserve_bytes);
    return NULL;
}

int k64_jpeg_file(int fd, size_t bytes, size_t preserve_bytes,
                  struct k64_decoded_image *result, unsigned maximum_side,
                  unsigned maximum_pixels)
{
    unsigned char *heap = k64_read_image_file(fd, bytes, preserve_bytes);
    if (!heap)
        return -1;
    if (!decode(heap, heap + preserve_bytes, bytes, preserve_bytes + bytes,
                result, maximum_side, maximum_pixels, maximum_pixels, NULL))
        return 0;
    k64_image_resize(preserve_bytes);
    return -1;
}

int k64_jpeg_preview(int fd, size_t bytes, const void *input,
                     struct k64_jpeg_thumbnail *result, size_t preserve_bytes,
                     unsigned storage_pixels)
{
    enum { PREVIEW_MAX_SIDE = 2048 };
    if (!bytes || !storage_pixels || preserve_bytes >= JPEG_HEAP_LIMIT)
        return -1;
    unsigned char *heap;
    size_t scratch_offset = preserve_bytes;
    if (input) {
        long address = k64_image_resize(preserve_bytes);
        if (address < 0)
            return -1;
        heap = (unsigned char *)address;
    } else {
        heap = k64_read_image_file(fd, bytes, preserve_bytes);
        if (!heap)
            return -1;
        input = heap + preserve_bytes;
        scratch_offset += bytes;
    }
    unsigned dimensions[2];
    if (decode(heap, input, bytes, scratch_offset, &result->image, PREVIEW_MAX_SIDE,
               PREVIEW_MAX_SIDE * PREVIEW_MAX_SIDE, storage_pixels, dimensions)) {
        k64_image_resize(preserve_bytes);
        return -1;
    }
    result->source_width = dimensions[0];
    result->source_height = dimensions[1];
    return 0;
}

int k64_install_image(const struct k64_decoded_image *image, size_t required,
                    size_t preserve_bytes)
{
    size_t pixels = (size_t)image->width * image->height;
    size_t end = (const unsigned char *)(image->pixels + pixels) - image->heap;
    if (required > end && k64_image_resize(required) < 0) {
        k64_image_resize(preserve_bytes);
        return -1;
    }
    // The new source is always above the destination. Copy forward for overlap.
    unsigned *dest = (unsigned *)image->heap;
    for (size_t i = 0; i < pixels; ++i)
        dest[i] = image->pixels[i];
    k64_image_resize(required);
    return 0;
}
#endif
