/* Classic GIMP XCF raster decoder for KIV and zSea. */
#ifndef K64_MEMORY_RASTER
#include "raster-image.h"
#endif

typedef unsigned char Byte;
typedef unsigned long Size;
enum { TILE = 64, MAX_LAYERS = 255, RAW = 0, RLE = 1, HEAP_LIMIT = 64 * 1024 * 1024 };
enum { RGB, GRAY, INDEXED };
enum {
    PROP_END = 0, PROP_COLORMAP = 1, PROP_FLOATING_SELECTION = 5,
    PROP_OPACITY = 6, PROP_MODE = 7, PROP_VISIBLE = 8, PROP_APPLY_MASK = 11,
    PROP_SHOW_MASK = 13, PROP_OFFSETS = 15, PROP_COMPRESSION = 17, PROP_GROUP = 29
};

struct Cursor {
    const Byte *next, *end;
};

struct Xcf {
    const Byte *file, *layers, *palette;
    Size size;
    unsigned width, height, version, type, compression, layer_count, colors;
};

struct Layer {
    unsigned width, height, type, opacity, mode, visible, apply_mask, show_mask;
    int left, top;
    unsigned hierarchy, mask;
};

struct Level {
    const Byte *offsets;
    unsigned tiles_x, tiles_y;
};

static unsigned xcf_word(const Byte *p)
{
    return (p[0] << 8) | p[1];
}

static unsigned xcf_dword(const Byte *p)
{
    return ((unsigned)xcf_word(p) << 16) | xcf_word(p + 2);
}

static const Byte *xcf_take(struct Cursor *c, Size size)
{
    if (size > (Size)(c->end - c->next))
        return 0;
    const Byte *p = c->next;
    c->next += size;
    return p;
}

static int xcf_seek(const struct Xcf *xcf, struct Cursor *c, unsigned offset)
{
    if (offset < 26 || offset >= xcf->size)
        return 0;
    *c = (struct Cursor){xcf->file + offset, xcf->file + xcf->size};
    return 1;
}

static int xcf_string(struct Cursor *c)
{
    const Byte *header = xcf_take(c, 4);
    if (!header)
        return 0;
    unsigned size = xcf_dword(header);
    const Byte *data = xcf_take(c, size);
    return data && (!size || data[size - 1] == 0);
}

/* Older indexed writers stored the palette entry count in the length word. */
static int xcf_property(struct Cursor *c, unsigned *type, unsigned *size, const Byte **value,
                    int image_palette)
{
    const Byte *p = xcf_take(c, 8);
    if (!p)
        return 0;
    *type = xcf_dword(p);
    *size = xcf_dword(p + 4);
    if (*type == PROP_COLORMAP && image_palette) {
        if (c->end - c->next < 4)
            return 0;
        unsigned colors = xcf_dword(c->next);
        if (!colors || colors > 256 || (*size != 4 + colors && *size != 4 + colors * 3))
            return 0;
        *size = 4 + colors * 3;
    }
    *value = xcf_take(c, *size);
    return *value && (*type || !*size);
}

static int xcf_header(struct Xcf *xcf, unsigned max_side, unsigned max_pixels)
{
    const Byte *p = xcf->file;
    if (xcf->size < 26 || xcf_dword(p) != 0x67696d70 || xcf_dword(p + 4) != 0x20786366 ||
        p[8] != ' ' || p[13] != 0)
        return 0;
    if (xcf_dword(p + 9) == 0x66696c65)
        xcf->version = 0;
    else if (p[9] == 'v' && p[10] == '0' && p[11] == '0' && p[12] >= '1' && p[12] <= '3')
        xcf->version = p[12] - '0';
    else
        return 0;
    xcf->width = xcf_dword(p + 14);
    xcf->height = xcf_dword(p + 18);
    xcf->type = xcf_dword(p + 22);
    if (!xcf->width || !xcf->height || xcf->width > max_side || xcf->height > max_side ||
        (Size)xcf->width * xcf->height > max_pixels || xcf->type > INDEXED)
        return 0;
    struct Cursor c = {p + 26, p + xcf->size};
    unsigned type, size;
    do {
        if (!xcf_property(&c, &type, &size, &p, xcf->type == INDEXED && xcf->version))
            return 0;
        if (type == PROP_COMPRESSION) {
            if (size != 1 || p[0] > RLE)
                return 0;
            xcf->compression = p[0];
        } else if (type == PROP_COLORMAP && xcf->type == INDEXED && xcf->version) {
            xcf->colors = xcf_dword(p);
            xcf->palette = p + 4;
        }
    } while (type);
    if (xcf->type == INDEXED && xcf->version && !xcf->colors)
        return 0;
    xcf->layers = c.next;
    while ((p = xcf_take(&c, 4)) && xcf_dword(p)) {
        if (xcf_dword(p) >= xcf->size || ++xcf->layer_count > MAX_LAYERS)
            return 0;
    }
    if (!p)
        return 0;
    /* Skip user channels, which are not rendered in the merged canvas. */
    while ((p = xcf_take(&c, 4)) && xcf_dword(p))
        if (xcf_dword(p) >= xcf->size)
            return 0;
    return p != 0;
}

static int xcf_read_layer(const struct Xcf *xcf, unsigned offset, struct Layer *layer)
{
    struct Cursor c;
    if (!xcf_seek(xcf, &c, offset))
        return 0;
    const Byte *p = xcf_take(&c, 12);
    if (!p)
        return 0;
    *layer = (struct Layer){.width = xcf_dword(p), .height = xcf_dword(p + 4), .type = xcf_dword(p + 8),
                            .opacity = 255, .visible = 1, .apply_mask = 1};
    if (!layer->width || !layer->height || layer->type / 2 != xcf->type || !xcf_string(&c))
        return 0;
    unsigned type, size;
    do {
        if (!xcf_property(&c, &type, &size, &p, 0))
            return 0;
        if (type == PROP_GROUP || type == PROP_FLOATING_SELECTION)
            return 0;
        if (type == PROP_OFFSETS) {
            if (size != 8)
                return 0;
            layer->left = (int)xcf_dword(p);
            layer->top = (int)xcf_dword(p + 4);
        } else if (type == PROP_OPACITY || type == PROP_MODE || type == PROP_VISIBLE ||
                   type == PROP_APPLY_MASK || type == PROP_SHOW_MASK) {
            if (size != 4)
                return 0;
            unsigned value = xcf_dword(p);
            switch (type) {
            case PROP_OPACITY: layer->opacity = value; break;
            case PROP_MODE: layer->mode = value; break;
            case PROP_VISIBLE: layer->visible = value; break;
            case PROP_APPLY_MASK: layer->apply_mask = value; break;
            case PROP_SHOW_MASK: layer->show_mask = value; break;
            }
        }
    } while (type);
    p = xcf_take(&c, 8);
    if (!p || layer->opacity > 255 || layer->mode > 21)
        return 0;
    layer->hierarchy = xcf_dword(p);
    layer->mask = xcf_dword(p + 4);
    return 1;
}

static int xcf_read_level(const struct Xcf *xcf, unsigned offset, unsigned width, unsigned height,
                      unsigned channels, struct Level *level)
{
    struct Cursor c;
    if (!xcf_seek(xcf, &c, offset))
        return 0;
    const Byte *p = xcf_take(&c, 16);
    if (!p || xcf_dword(p) != width || xcf_dword(p + 4) != height || xcf_dword(p + 8) != channels)
        return 0;
    unsigned first = xcf_dword(p + 12);
    if (!xcf_seek(xcf, &c, first))
        return 0;
    p = xcf_take(&c, 8);
    if (!p || xcf_dword(p) != width || xcf_dword(p + 4) != height)
        return 0;
    level->tiles_x = (width + TILE - 1) / TILE;
    level->tiles_y = (height + TILE - 1) / TILE;
    Size count = (Size)level->tiles_x * level->tiles_y;
    level->offsets = xcf_take(&c, (count + 1) * 4);
    if (!level->offsets || xcf_dword(level->offsets + count * 4))
        return 0;
    Size previous = (c.next - xcf->file) - 1;
    for (Size i = 0; i < count; ++i) {
        unsigned tile = xcf_dword(level->offsets + i * 4);
        if (tile <= previous || tile >= xcf->size)
            return 0;
        previous = tile;
    }
    return 1;
}

static int xcf_read_mask(const struct Xcf *xcf, const struct Layer *layer, struct Level *level)
{
    struct Cursor c;
    if (!xcf_seek(xcf, &c, layer->mask))
        return 0;
    const Byte *p = xcf_take(&c, 8);
    if (!p || xcf_dword(p) != layer->width || xcf_dword(p + 4) != layer->height || !xcf_string(&c))
        return 0;
    unsigned type, size;
    do {
        if (!xcf_property(&c, &type, &size, &p, 0))
            return 0;
    } while (type);
    p = xcf_take(&c, 4);
    return p && xcf_read_level(xcf, xcf_dword(p), layer->width, layer->height, 1, level);
}

static const Byte *xcf_read_tile(const struct Xcf *xcf, const struct Level *level, Size index,
                             unsigned pixels, unsigned channels, Byte *scratch)
{
    unsigned start = xcf_dword(level->offsets + 4 * index);
    Size end = xcf_dword(level->offsets + 4 * index + 4);
    if (!end)
        end = xcf->size;
    struct Cursor c = {xcf->file + start, xcf->file + end};
    if (xcf->compression == RAW)
        return xcf_take(&c, (Size)pixels * channels);
    for (unsigned ch = 0; ch < channels; ++ch) {
        unsigned done = 0;
        while (done < pixels) {
            const Byte *p = xcf_take(&c, 1);
            if (!p)
                return 0;
            unsigned op = *p, count;
            int literal = op >= 128;
            if (op == 127 || op == 128) {
                p = xcf_take(&c, 2);
                if (!p)
                    return 0;
                count = xcf_word(p);
            } else {
                count = literal ? 256 - op : op + 1;
            }
            if (!count || count > pixels - done)
                return 0;
            p = xcf_take(&c, literal ? count : 1);
            if (!p)
                return 0;
            Byte *dst = scratch + done * channels + ch;
            for (unsigned i = 0; i < count; ++i)
                dst[i * channels] = p[literal ? i : 0];
            done += count;
        }
    }
    return scratch;
}

static unsigned xcf_min(unsigned a, unsigned b) { return a < b ? a : b; }
static unsigned xcf_max(unsigned a, unsigned b) { return a > b ? a : b; }
static unsigned xcf_bound(int n) { return n < 0 ? 0 : n > 255 ? 255 : (unsigned)n; }
static unsigned xcf_scale(unsigned a, unsigned b) { return (a * b + 127) / 255; }
static unsigned xcf_rgb(unsigned r, unsigned g, unsigned b) { return (r << 16) | (g << 8) | b; }

static unsigned xcf_blend_channel(unsigned d, unsigned s, unsigned mode)
{
    switch (mode) {
    case 3: return xcf_scale(d, s);
    case 4: return 255 - xcf_scale(255 - d, 255 - s);
    case 5: case 19: return xcf_scale(d, d) + xcf_scale(2 * xcf_scale(d, 255 - d), s);
    case 6: return xcf_max(d, s) - xcf_min(d, s);
    case 7: return xcf_min(d + s, 255);
    case 8: return d > s ? d - s : 0;
    case 9: return xcf_min(d, s);
    case 10: return xcf_max(d, s);
    case 15: return s ? xcf_min(d * 255 / s, 255) : d ? 255 : 0;
    case 16: return s < 255 ? xcf_min(d * 255 / (255 - s), 255) : d ? 255 : 0;
    case 17: return s ? 255 - xcf_min((255 - d) * 255 / s, 255) : d == 255 ? 255 : 0;
    case 18: return s < 128 ? xcf_scale(2 * d, s) : 255 - xcf_scale(2 * (255 - d), 255 - s);
    case 20: return xcf_bound((int)d - (int)s + 128);
    case 21: return xcf_bound((int)(d + s) - 128);
    default: return s;
    }
}

static unsigned xcf_color_min(unsigned color)
{
    return xcf_min((color >> 16) & 255, xcf_min((color >> 8) & 255, color & 255));
}

static unsigned xcf_color_max(unsigned color)
{
    return xcf_max((color >> 16) & 255, xcf_max((color >> 8) & 255, color & 255));
}

/* An affine transform of RGB components preserves hue. Gray uses red hue. */
static unsigned xcf_adjust_range(unsigned hue, unsigned low, unsigned high)
{
    unsigned hmin = xcf_color_min(hue), span = xcf_color_max(hue) - hmin;
    if (!span)
        return xcf_rgb(high, low, low);
    unsigned color = 0;
    for (unsigned shift = 0; shift < 24; shift += 8) {
        unsigned part = ((hue >> shift) & 255) - hmin;
        color |= (low + (part * (high - low) + span / 2) / span) << shift;
    }
    return color;
}

static unsigned xcf_blend_hue(unsigned d, unsigned s, unsigned mode)
{
    unsigned dlo = xcf_color_min(d), dhi = xcf_color_max(d), slo = xcf_color_min(s), shi = xcf_color_max(s);
    if (mode == 11)
        return slo == shi ? d : xcf_adjust_range(s, dlo, dhi);
    if (mode == 12)
        return xcf_adjust_range(d, shi ? (dhi * slo + shi / 2) / shi : dhi, dhi);
    if (mode == 14)
        return xcf_adjust_range(d, dhi ? (shi * dlo + dhi / 2) / dhi : shi, shi);
    unsigned sum = dlo + dhi, source_sum = slo + shi;
    unsigned source_range = xcf_min(source_sum, 510 - source_sum);
    unsigned span = source_range ? (shi - slo) * xcf_min(sum, 510 - sum) / source_range : 0;
    unsigned top = (sum + span + 1) / 2;
    return xcf_adjust_range(s, top - span, top);
}

/* Colors carry straight alpha until the final flatten against white. */
static unsigned xcf_composite(unsigned d, unsigned s, unsigned alpha, unsigned mode)
{
    unsigned da = d >> 24;
    if (!alpha || (mode >= 3 && !da))
        return d;
    if (alpha == 255 && !mode)
        return (s & 0xffffff) | 0xff000000u;
    if (mode >= 11 && mode <= 14)
        s = xcf_blend_hue(d, s, mode);
    unsigned sa = mode ? xcf_min(alpha, da) : alpha;
    unsigned sw = sa * 255, dw = da * (255 - sa), sum = sw + dw;
    unsigned color = (mode ? da : (sum + 127) / 255) << 24;
    for (unsigned shift = 0; shift < 24; shift += 8) {
        unsigned dc = (d >> shift) & 255, sc = (s >> shift) & 255;
        unsigned blended = xcf_blend_channel(dc, sc, mode);
        color |= ((blended * sw + dc * dw + sum / 2) / sum) << shift;
    }
    return color;
}

static int xcf_draw_layer(const struct Xcf *xcf, const struct Layer *layer, unsigned mode,
                      unsigned *raster, Byte *scratch)
{
    unsigned color_channels = xcf->type == RGB ? 3 : 1;
    unsigned channels = color_channels + (layer->type & 1);
    struct Level color, mask;
    if (!xcf_read_level(xcf, layer->hierarchy, layer->width, layer->height, channels, &color))
        return 0;
    int show = layer->mask && layer->show_mask;
    int use_mask = layer->mask && (layer->apply_mask || show);
    if (use_mask && !xcf_read_mask(xcf, layer, &mask))
        return 0;
    for (unsigned ty = 0; ty < color.tiles_y; ++ty) {
        for (unsigned tx = 0; tx < color.tiles_x; ++tx) {
            unsigned tw = xcf_min(TILE, layer->width - tx * TILE);
            unsigned th = xcf_min(TILE, layer->height - ty * TILE);
            Size index = (Size)ty * color.tiles_x + tx;
            const Byte *tile = xcf_read_tile(xcf, &color, index, tw * th, channels, scratch);
            const Byte *alpha_tile = use_mask ? xcf_read_tile(xcf, &mask, index, tw * th, 1,
                                                         scratch + TILE * TILE * 4) : 0;
            if (!tile || (use_mask && !alpha_tile))
                return 0;
            for (unsigned y = 0; y < th; ++y) {
                long iy = (long)layer->top + ty * TILE + y;
                if (iy < 0 || (Size)iy >= xcf->height)
                    continue;
                for (unsigned x = 0; x < tw; ++x) {
                    long ix = (long)layer->left + tx * TILE + x;
                    if (ix < 0 || (Size)ix >= xcf->width)
                        continue;
                    unsigned pos = y * tw + x;
                    const Byte *pixel = tile + pos * channels;
                    unsigned alpha = channels > color_channels ? pixel[color_channels] : 255;
                    unsigned value = show ? alpha_tile[pos] : pixel[0];
                    unsigned sample = xcf_rgb(value, value, value);
                    if (!show && xcf->type == RGB)
                        sample = xcf_rgb(pixel[0], pixel[1], pixel[2]);
                    else if (!show && xcf->palette) {
                        if (value >= xcf->colors)
                            return 0;
                        const Byte *entry = xcf->palette + value * 3;
                        sample = xcf_rgb(entry[0], entry[1], entry[2]);
                    }
                    if (alpha_tile && !show)
                        alpha = xcf_scale(alpha, alpha_tile[pos]);
                    alpha = show ? 255 : xcf_scale(alpha, layer->opacity);
                    unsigned *out = raster + (Size)iy * xcf->width + ix;
                    if (mode == 1 && !show) {
                        unsigned random = (unsigned)ix * 0x9e3779b9u ^ (unsigned)iy * 0x85ebca6bu ^ layer->hierarchy;
                        random = (random ^ random >> 16) * 0x7feb352du;
                        alpha = alpha == 255 || ((random >> 24) < alpha) ? 255 : 0;
                    } else if (xcf->type == INDEXED && !show) {
                        alpha = alpha >= 128 ? 255 : 0;
                    }
                    *out = xcf_composite(*out, sample, alpha, mode >= 3 && !show ? mode : 0);
                }
            }
        }
    }
    return 1;
}

static int xcf_render(const struct Xcf *xcf, unsigned *raster, Byte *scratch,
                      unsigned max_side, unsigned max_pixels)
{
    Size count = (Size)xcf->width * xcf->height;
    for (Size i = 0; i < count; ++i)
        raster[i] = 0;
    int bottom = 1;
    Size work = (Size)max_pixels * 32;
    for (unsigned i = xcf->layer_count; i; --i) {
        struct Layer layer;
        if (!xcf_read_layer(xcf, xcf_dword(xcf->layers + (i - 1) * 4), &layer))
            return 0;
        if (!layer.visible)
            continue;
        Size pixels = (Size)layer.width * layer.height;
        if (layer.width > max_side || layer.height > max_side || pixels > max_pixels || pixels > work)
            return 0;
        work -= pixels;
        unsigned mode = layer.mode;
        if ((bottom || xcf->type == INDEXED || (xcf->type == GRAY && mode >= 11 && mode <= 14)) && mode >= 3)
            mode = 0;
        if (mode == 2 || !xcf_draw_layer(xcf, &layer, mode, raster, scratch))
            return 0;
        bottom = 0;
    }
    return 1;
}

#ifndef K64_MEMORY_RASTER
int k64_xcf_file(int fd, Size bytes, Size preserve, struct k64_decoded_image *image,
                 unsigned max_side, unsigned max_pixels)
{
    Byte *heap = k64_read_image_file(fd, bytes, preserve);
    if (!heap)
        return -1;
    struct Xcf xcf = {.file = heap + preserve, .size = bytes};
    if (!xcf_header(&xcf, max_side, max_pixels))
        goto bad;
    Size count = (Size)xcf.width * xcf.height;
    Size start = (preserve + bytes + 3) & ~3UL;
    Size end = start + count * 4;
    Size required = end + TILE * TILE * 5;
    if (required > HEAP_LIMIT || k64_image_resize(required) < 0)
        goto bad;
    unsigned *raster = (unsigned *)(heap + start);
    if (!xcf_render(&xcf, raster, heap + end, max_side, max_pixels))
        goto bad;
    for (Size i = 0; i < count; ++i)
        raster[i] = xcf_composite(0xffffffffu, raster[i], raster[i] >> 24, 0) & 0xffffff;
    *image = (struct k64_decoded_image){heap, raster, xcf.width, xcf.height,
                                       xcf.type == RGB ? 32 : 8};
    return 0;
bad:
    k64_image_resize(preserve);
    return -1;
}
#endif
