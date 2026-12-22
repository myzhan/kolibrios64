/* Classical TIFF strip decoder for the native image viewers. */
#ifndef K64_MEMORY_RASTER
#include "raster-image.h"
#endif
#include "tiff-ccitt.h"

typedef unsigned char Byte;
typedef unsigned long Size;


enum Tag {
    WIDTH, HEIGHT, DEPTH, COMPRESSION, PHOTO, FILL, OFFSETS, ORIENTATION,
    SAMPLES, ROWS, COUNTS, PLANAR, PREDICTOR, COLORS, EXTRA, SAMPLE_FORMAT,
    TAG_COUNT
};

enum Compression { RAW = 1, CCITT_1D = 2, LZW = 5, PACKBITS = 32773 };

struct Field {
    const Byte *data;
    unsigned count, unit;
};

struct Tiff {
    const Byte *file;
    Size size;
    int big;
    struct Field fields[TAG_COUNT];
    unsigned width, height, depth, compression, photo, fill, orientation;
    unsigned samples, rows, planar, predictor, alpha, strips, stride;
};

struct Lzw {
    unsigned short prefix[4096];
    Byte suffix[4096], reversed[4096];
};

static unsigned short tiff_word(const Byte *p, int big)
{
    return big ? (p[0] << 8) | p[1] : (p[1] << 8) | p[0];
}

static unsigned tiff_dword(const Byte *p, int big)
{
    return big ? ((unsigned)tiff_word(p, 1) << 16) | tiff_word(p + 2, 1)
               : ((unsigned)tiff_word(p + 2, 0) << 16) | tiff_word(p, 0);
}

static int tiff_field_id(unsigned tag)
{
    switch (tag) {
    case 256: return WIDTH;
    case 257: return HEIGHT;
    case 258: return DEPTH;
    case 259: return COMPRESSION;
    case 262: return PHOTO;
    case 266: return FILL;
    case 273: return OFFSETS;
    case 274: return ORIENTATION;
    case 277: return SAMPLES;
    case 278: return ROWS;
    case 279: return COUNTS;
    case 284: return PLANAR;
    case 317: return PREDICTOR;
    case 320: return COLORS;
    case 338: return EXTRA;
    case 339: return SAMPLE_FORMAT;
    default: return -1;
    }
}

static const Byte *tiff_span(const struct Tiff *tiff, Size start, Size length)
{
    return start <= tiff->size && length <= tiff->size - start ? tiff->file + start : 0;
}

static int tiff_read_fields(struct Tiff *tiff)
{
    const Byte *file = tiff->file;
    if (tiff->size < 8 ||
        !((file[0] == 'I' && file[1] == 'I') || (file[0] == 'M' && file[1] == 'M')))
        return 0;
    tiff->big = file[0] == 'M';
    if (tiff_word(file + 2, tiff->big) != 42)
        return 0;
    unsigned offset = tiff_dword(file + 4, tiff->big);
    const Byte *ifd = tiff_span(tiff, offset, 2);
    if (offset < 8 || !ifd)
        return 0;
    unsigned entries = tiff_word(ifd, tiff->big);
    if (!tiff_span(tiff, offset, 6UL + 12UL * entries))
        return 0;
    for (const Byte *entry = ifd + 2; entries; --entries, entry += 12) {
        int id = tiff_field_id(tiff_word(entry, tiff->big));
        if (id < 0)
            continue;
        unsigned type = tiff_word(entry + 2, tiff->big);
        unsigned count = tiff_dword(entry + 4, tiff->big);
        struct Field *field = &tiff->fields[id];
        if (field->data || !count || (type != 3 && type != 4))
            return 0;
        unsigned unit = type == 3 ? 2 : 4;
        Size bytes = (Size)count * unit;
        const Byte *data = bytes <= 4 ? entry + 8 : tiff_span(tiff, tiff_dword(entry + 8, tiff->big), bytes);
        if (!data)
            return 0;
        *field = (struct Field){data, count, unit};
    }
    return 1;
}

static unsigned tiff_value(const struct Tiff *tiff, enum Tag tag, unsigned index)
{
    const struct Field *field = &tiff->fields[tag];
    const Byte *p = field->data + (Size)index * field->unit;
    return field->unit == 2 ? tiff_word(p, tiff->big) : tiff_dword(p, tiff->big);
}

static unsigned tiff_scalar(const struct Tiff *tiff, enum Tag tag, unsigned missing)
{
    unsigned count = tiff->fields[tag].count;
    return count == 1 ? tiff_value(tiff, tag, 0) : count ? ~0u : missing;
}

static int tiff_layout(struct Tiff *t, unsigned max_side, unsigned max_pixels)
{
    t->width = tiff_scalar(t, WIDTH, 0);
    t->height = tiff_scalar(t, HEIGHT, 0);
    t->samples = tiff_scalar(t, SAMPLES, 1);
    t->photo = tiff_scalar(t, PHOTO, ~0u);
    t->compression = tiff_scalar(t, COMPRESSION, RAW);
    t->planar = tiff_scalar(t, PLANAR, 1);
    t->fill = tiff_scalar(t, FILL, 1);
    t->predictor = tiff_scalar(t, PREDICTOR, 1);
    t->orientation = tiff_scalar(t, ORIENTATION, 1);
    t->rows = tiff_scalar(t, ROWS, t->height);
    t->alpha = tiff_scalar(t, EXTRA, 0);
    if (!t->width || !t->height || t->width > max_side || t->height > max_side ||
        (Size)t->width * t->height > max_pixels || !t->rows || t->fields[ROWS].count > 1 ||
        t->photo > 3 || t->samples < 1 || t->samples > 4 || t->alpha > 2 ||
        t->orientation < 1 || t->orientation > 8 || t->planar < 1 || t->planar > 2 ||
        (t->fill != 1 && (t->compression != CCITT_1D || t->fill != 2)) ||
        (t->predictor != 1 && t->predictor != 2) ||
        (t->compression != RAW && t->compression != CCITT_1D &&
         t->compression != LZW && t->compression != PACKBITS))
        return 0;
    unsigned depth_count = t->fields[DEPTH].count;
    if (depth_count && depth_count != t->samples)
        return 0;
    t->depth = depth_count ? tiff_value(t, DEPTH, 0) : 1;
    for (unsigned i = 1; i < depth_count; ++i)
        if (tiff_value(t, DEPTH, i) != t->depth)
            return 0;
    unsigned format_count = t->fields[SAMPLE_FORMAT].count;
    if (format_count && format_count != t->samples)
        return 0;
    for (unsigned i = 0; i < format_count; ++i)
        if (tiff_value(t, SAMPLE_FORMAT, i) != 1)
            return 0;
    unsigned bits = t->depth;
    if (bits != 1 && bits != 2 && bits != 4 && bits != 8 && bits != 16)
        return 0;
    if (t->compression == CCITT_1D &&
        (bits != 1 || t->photo > 1 || t->samples != 1 || t->predictor != 1))
        return 0;
    if ((t->samples > 1 || t->predictor == 2) && bits < 8)
        return 0;
    if (t->photo == 3 && (bits == 16 || t->samples != 1 ||
                          t->fields[COLORS].unit != 2 || t->fields[COLORS].count != (3u << bits)))
        return 0;
    unsigned colors = t->photo == 2 ? 3 : 1;
    if (t->samples < colors || t->samples > colors + 1 || (t->alpha && t->samples == colors))
        return 0;
    if (t->rows > t->height)
        t->rows = t->height;
    t->strips = (t->height - 1) / t->rows + 1;
    unsigned count = t->strips * (t->planar == 2 ? t->samples : 1);
    if (t->fields[OFFSETS].count != count || t->fields[COUNTS].count != count)
        return 0;
    unsigned channels = t->planar == 2 ? 1 : t->samples;
    t->stride = (t->width * channels * bits + 7) / 8;
    return 1;
}

static void tiff_copy(Byte *dst, const Byte *src, Size count)
{
    for (Size i = 0; i < count; ++i)
        dst[i] = src[i];
}

static int tiff_ccitt_run(const short (*tree)[2], const Byte *src, Size bit_count,
                          Size *position, unsigned order)
{
    int node = 0;
    do {
        if (*position == bit_count)
            return -1;
        Size bit = (*position)++;
        unsigned shift = ((unsigned)bit & 7) ^ order;
        node = tree[node][(src[bit / 8] >> shift) & 1];
    } while (node > 0);
    return node < 0 ? -node - 1 : -1;
}

static int tiff_ccitt(const struct Tiff *t, const Byte *src, Size length,
                      Byte *dst, unsigned lines)
{
    Size bit_count = length * 8, position = 0;
    unsigned order = t->fill == 1 ? 7 : 0;
    for (unsigned y = 0; y < lines; ++y, dst += t->stride) {
        for (unsigned i = 0; i < t->stride; ++i)
            dst[i] = 0;
        unsigned x = 0;
        int black = 0;
        while (x < t->width) {
            const short (*tree)[2] = black ? tiff_ccitt_black : tiff_ccitt_white;
            unsigned run = 0;
            int part;
            do {
                part = tiff_ccitt_run(tree, src, bit_count, &position, order);
                if (part < 0 || (unsigned)part > t->width - x - run)
                    return 0;
                run += (unsigned)part;
            } while (part >= 64);
            if (!run && (x || black))
                return 0;
            if (black)
                for (unsigned i = x; i < x + run; ++i)
                    dst[i / 8] |= 0x80 >> (i & 7);
            x += run;
            black = !black;
        }
        position = (position + 7) & ~7UL;
    }
    return 1;
}

static int tiff_packbits(const Byte *src, Size length, Byte *dst, Size count)
{
    Size in = 0, out = 0;
    while (in < length) {
        unsigned control = src[in++];
        if (control == 128)
            continue;
        unsigned run = control < 128 ? control + 1 : 257 - control;
        if (run > count - out)
            return 0;
        if (control < 128) {
            if (run > length - in)
                return 0;
            tiff_copy(dst + out, src + in, run);
            in += run;
        } else {
            if (in == length)
                return 0;
            Byte byte = src[in++];
            for (unsigned i = 0; i < run; ++i)
                dst[out + i] = byte;
        }
        out += run;
    }
    return out == count;
}

static int tiff_lzw(const Byte *src, Size length, Byte *dst, Size count, struct Lzw *dict)
{
    Size in = 0, out = 0;
    unsigned bits = 0, buffer = 0, width = 9, next_code = 258, last = 4096;
    Byte first = 0;
    if (length < 2 || src[0] != 0x80 || (src[1] & 0x80))
        return 0;
    for (;;) {
        while (bits < width) {
            if (in == length)
                return 0;
            buffer = (buffer << 8) | src[in++];
            bits += 8;
        }
        bits -= width;
        unsigned code = (buffer >> bits) & ((1u << width) - 1);
        if (code == 257)
            return out == count;
        if (code == 256) {
            width = 9;
            next_code = 258;
            last = 4096;
            continue;
        }
        unsigned cursor = code, depth = 0;
        if (cursor == next_code && last != 4096 && next_code < 4096) {
            dict->reversed[depth++] = first;
            cursor = last;
        } else if (cursor >= next_code) {
            return 0;
        }
        while (cursor >= 258) {
            if (depth >= 4095)
                return 0;
            dict->reversed[depth++] = dict->suffix[cursor];
            cursor = dict->prefix[cursor];
        }
        if (cursor >= 256 || depth + 1 > count - out)
            return 0;
        dst[out++] = first = (Byte)cursor;
        while (depth)
            dst[out++] = dict->reversed[--depth];
        if (last != 4096 && next_code < 4096) {
            dict->prefix[next_code] = (unsigned short)last;
            dict->suffix[next_code++] = first;
            if (width < 12 && next_code == (1u << width) - 1)
                ++width;
        }
        last = code;
    }
}

static void tiff_undo_predictor(const struct Tiff *t, Byte *row, unsigned channels)
{
    unsigned step = channels * (t->depth / 8);
    for (unsigned i = step; i < t->stride; i += t->depth / 8) {
        if (t->depth == 8) {
            row[i] += row[i - step];
        } else {
            unsigned result = tiff_word(row + i, t->big) + tiff_word(row + i - step, t->big);
            row[i + t->big] = (Byte)result;
            row[i + !t->big] = (Byte)(result >> 8);
        }
    }
}

static unsigned tiff_sample(const struct Tiff *t, const Byte *row, unsigned index)
{
    unsigned bits = t->depth;
    if (bits == 16)
        return tiff_word(row + 2 * index, t->big) >> 8;
    if (bits == 8)
        return row[index];
    unsigned bit = index * bits;
    return (row[bit / 8] >> (8 - bits - (bit % 8))) & ((1u << bits) - 1);
}

static Size tiff_pixel_offset(const struct Tiff *t, unsigned x, unsigned y)
{
    unsigned direction = t->orientation;
    if (direction >= 5) {
        unsigned column = (direction == 6 || direction == 7) ? t->height - 1 - y : y;
        unsigned row = direction >= 7 ? t->width - 1 - x : x;
        return (Size)row * t->height + column;
    }
    if (direction == 2 || direction == 3)
        x = t->width - 1 - x;
    if (direction >= 3)
        y = t->height - 1 - y;
    return (Size)y * t->width + x;
}

static unsigned tiff_gray(const struct Tiff *t, unsigned sample_value)
{
    unsigned max = t->depth <= 8 ? (1u << t->depth) - 1 : 255;
    if (!t->photo)
        sample_value = max - sample_value;
    return (sample_value * 255 / max) * 0x010101;
}

static unsigned tiff_palette(const struct Tiff *t, unsigned index)
{
    unsigned n = 1u << t->depth;
    unsigned red = tiff_value(t, COLORS, index) >> 8;
    unsigned green = tiff_value(t, COLORS, index + n) >> 8;
    unsigned blue = tiff_value(t, COLORS, index + 2 * n) >> 8;
    return red << 16 | green << 8 | blue;
}

static void tiff_draw_row(const struct Tiff *t, const Byte *row, unsigned *pixels,
                     unsigned y, unsigned plane)
{
    unsigned channels = t->planar == 2 ? 1 : t->samples;
    for (unsigned x = 0; x < t->width; ++x) {
        unsigned *pixel = pixels + tiff_pixel_offset(t, x, y);
        unsigned i = x * channels;
        unsigned first = tiff_sample(t, row, i);
        if (t->planar == 2 && plane) {
            unsigned shift = t->photo == 2 && plane < 3 ? 8 * (2 - plane) : 24;
            *pixel |= first << shift;
        } else if (t->photo == 2) {
            *pixel = first << 16;
            if (channels >= 3)
                *pixel |= tiff_sample(t, row, i + 1) << 8 | tiff_sample(t, row, i + 2);
            if (channels == 4)
                *pixel |= tiff_sample(t, row, i + 3) << 24;
        } else if (t->photo == 3) {
            *pixel = tiff_palette(t, first);
        } else {
            *pixel = tiff_gray(t, first);
            if (channels == 2)
                *pixel |= tiff_sample(t, row, i + 1) << 24;
        }
    }
}

static void tiff_composite(unsigned *pixels, Size count, unsigned alpha_type)
{
    for (Size i = 0; i < count; ++i) {
        unsigned pixel = pixels[i], alpha = pixel >> 24;
        unsigned bgrx = 0;
        for (unsigned shift = 0; shift < 24; shift += 8) {
            unsigned channel = (pixel >> shift) & 255;
            if (alpha_type == 2)
                channel = (channel * alpha + 127) / 255;
            channel += 255 - alpha;
            bgrx |= (channel > 255 ? 255 : channel) << shift;
        }
        pixels[i] = bgrx;
    }
}

static int tiff_decode(const struct Tiff *t, unsigned *pixels, Byte *scratch, struct Lzw *dict,
                       int keep_alpha)
{
    unsigned planes = t->planar == 2 ? t->samples : 1;
    unsigned channels = t->planar == 2 ? 1 : t->samples;
    for (unsigned plane = 0; plane < planes; ++plane) {
        for (unsigned i = 0; i < t->strips; ++i) {
            unsigned index = plane * t->strips + i;
            unsigned length = tiff_value(t, COUNTS, index);
            const Byte *source = tiff_span(t, tiff_value(t, OFFSETS, index), length);
            unsigned y = i * t->rows;
            unsigned lines = t->height - y;
            if (lines > t->rows)
                lines = t->rows;
            Size bytes = (Size)lines * t->stride;
            if (!source || !length)
                return 0;
            if (t->compression == RAW) {
                if (length < bytes)
                    return 0;
                tiff_copy(scratch, source, bytes);
            } else if (t->compression == CCITT_1D) {
                if (!tiff_ccitt(t, source, length, scratch, lines))
                    return 0;
            } else if (t->compression == PACKBITS) {
                if (!tiff_packbits(source, length, scratch, bytes))
                    return 0;
            } else if (!tiff_lzw(source, length, scratch, bytes, dict)) {
                return 0;
            }
            for (unsigned line = 0; line < lines; ++line) {
                Byte *row = scratch + (Size)line * t->stride;
                if (t->predictor == 2)
                    tiff_undo_predictor(t, row, channels);
                tiff_draw_row(t, row, pixels, y + line, plane);
            }
        }
    }
    if (keep_alpha) {
        for (Size i = 0; i < (Size)t->width * t->height; ++i) {
            if (!t->alpha) {
                pixels[i] |= 0xff000000u;
            } else if (t->alpha == 1) {
                // TIFF associated alpha stores premultiplied color channels.
                unsigned pixel = pixels[i], alpha = pixel >> 24, color = alpha << 24;
                for (unsigned shift = 0; alpha && shift < 24; shift += 8) {
                    unsigned value = (((pixel >> shift) & 255) * 255 + alpha / 2) / alpha;
                    color |= (value > 255 ? 255 : value) << shift;
                }
                pixels[i] = color;
            }
        }
    } else if (t->alpha)
        tiff_composite(pixels, (Size)t->width * t->height, t->alpha);
    else if (t->samples == 2 || t->samples == 4)
        for (Size i = 0; i < (Size)t->width * t->height; ++i)
            pixels[i] &= 0xffffff;
    return 1;
}

#ifndef K64_MEMORY_RASTER
#define HEAP_LIMIT (64UL * 1024 * 1024)
int k64_tiff_file(int fd, Size bytes, Size preserve, struct k64_decoded_image *image,
                  unsigned max_side, unsigned max_pixels)
{
    Byte *heap = k64_read_image_file(fd, bytes, preserve);
    if (!heap)
        return -1;
    struct Tiff tiff = { .file = heap + preserve, .size = bytes };
    if (tiff_read_fields(&tiff) && tiff_layout(&tiff, max_side, max_pixels)) {
        Size start = (preserve + bytes + 3) & ~3UL;
        Size raster_end = start + (Size)tiff.width * tiff.height * 4;
        Size scratch_end = (raster_end + (Size)tiff.stride * tiff.rows + 1) & ~1UL;
        Size total = scratch_end + (tiff.compression == LZW ? sizeof(struct Lzw) : 0);
        if (total <= HEAP_LIMIT && k64_image_resize(total) >= 0 &&
            tiff_decode(&tiff, (unsigned *)(heap + start), heap + raster_end,
                   (struct Lzw *)(heap + scratch_end), 0)) {
            unsigned width = tiff.width, height = tiff.height;
            if (tiff.orientation >= 5) {
                width = tiff.height;
                height = tiff.width;
            }
            *image = (struct k64_decoded_image){heap, (unsigned *)(heap + start),
                                               width, height, tiff.depth * tiff.samples};
            return 0;
        }
    }
    k64_image_resize(preserve);
    return -1;
}
#endif
