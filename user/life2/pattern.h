#ifndef LIFE_PATTERN_H
#define LIFE_PATTERN_H

typedef unsigned char Byte;
typedef void (*LifeCell)(int, int, void *);

static unsigned little16(const Byte *p)
{
    return p[0] | (unsigned)p[1] << 8;
}

static unsigned little32(const Byte *p)
{
    return little16(p) | little16(p + 2) << 16;
}

static int prefix(const Byte *p, const Byte *end, const char *str)
{
    for (; *str; ++str, ++p)
        if (p == end || *p != (Byte)*str) return 0;
    return 1;
}

static int coordinate(const Byte **cursor, const Byte *end, int *out)
{
    const Byte *p = *cursor;
    while (p < end && (*p == ' ' || *p == '\t')) ++p;
    int negative = p < end && *p == '-';
    if (p < end && (*p == '-' || *p == '+')) ++p;
    if (p == end || *p < '0' || *p > '9') return 0;
    int value = 0;
    while (p < end && *p >= '0' && *p <= '9') {
        if (value > 100000) return 0;
        value = value * 10 + (*p++ - '0');
    }
    *cursor = p;
    *out = negative ? -value : value;
    return 1;
}

static int text_pattern(const Byte *p, const Byte *end, LifeCell put, void *ctx)
{
    int origin = 0, y = 0;
    while (p < end && *p) {
        const Byte *line = p;
        while (p < end && *p && *p != '\r' && *p != '\n') ++p;
        if (line < p && *line == '#') {
            if (p - line >= 2 && (line[1] == 'P' || line[1] == 'p')) {
                line += 2;
                if (!coordinate(&line, p, &origin) || !coordinate(&line, p, &y)) return 0;
            }
        } else if (line < p) {
            int x = origin;
            for (; line < p; ++line, ++x)
                if (*line == '*' && put) put(x, y, ctx);
            ++y;
        }
        if (p < end && *p == '\r') ++p;
        if (p < end && *p == '\n') ++p;
    }
    return 1;
}

static int binary_pattern(const Byte *p, const Byte *end, LifeCell put, void *ctx)
{
    if (end - p < 4) return 0;
    unsigned w = little16(p), h = little16(p + 2);
    if (!w || !h) return 0;
    unsigned count = w * h, index = 0;
    for (p += 4; p < end && index < count; ++p) {
        if (!*p && put) put((int)(index % w) - (int)(w / 2), (int)(index / w) - (int)(h / 2), ctx);
        unsigned step = *p ? *p : 1;
        if (step > count - index) break;
        index += step;
    }
    return 1;
}

static int bitmap_pattern(const Byte *p, unsigned long length, LifeCell put, void *ctx)
{
    if (length < 54 || p[0] != 'B' || p[1] != 'M' || little32(p+14) != 40 ||
        little16(p+26) != 1 || little32(p+30)) return 0;
    unsigned offset = little32(p+10), w = little32(p+18), bits = little16(p+28);
    int signed_height = (int)little32(p+22);
    if (!w || w > 65535 || !signed_height || signed_height < -65535 || signed_height > 65535 ||
        offset < 54 || offset > length ||
        (bits != 1 && bits != 4 && bits != 8 && bits != 16 && bits != 24 && bits != 32)) return 0;
    unsigned h = signed_height < 0 ? -signed_height : signed_height;
    unsigned pitch = (w * bits + 31) / 32 * 4;
    if (h > (length - offset) / pitch) return 0;
    unsigned colors = 0;
    if (bits <= 8) {
        colors = little32(p+46);
        if (!colors) colors = 1u << bits;
        if (colors > (1u << bits) || offset - 54 < colors * 4) return 0;
    }
    if (!put) return 1;
    for (unsigned y = 0; y < h; ++y) {
        const Byte *row = p + offset + (unsigned long)(signed_height < 0 ? y : h-1-y) * pitch;
        for (unsigned x = 0; x < w; ++x) {
            unsigned sum;
            if (bits <= 8) {
                unsigned bit = x * bits;
                unsigned index = (row[bit/8] >> (8 - bits - bit%8)) & ((1u << bits)-1);
                if (index >= colors) continue;
                const Byte *color = p + 54 + index*4;
                sum = color[0] + color[1] + color[2];
            } else if (bits == 16) {
                unsigned rgb = little16(row + x*2);
                sum = ((rgb & 31) + ((rgb >> 5) & 31) + ((rgb >> 10) & 31)) * 255/31;
            } else {
                const Byte *color = row + x*(bits/8);
                sum = color[0] + color[1] + color[2];
            }
            if (sum >= 384) put((int)x - (int)(w/2), (int)y - (int)(h/2), ctx);
        }
    }
    return 1;
}

static int life_pattern(const Byte *data, unsigned long size, LifeCell put, void *ctx)
{
    const Byte *end = data + size, *p = data;
    if (prefix(p, end, "#Life 1.05")) p += 10;
    else if (prefix(p, end, "#LifeBin 2.0")) p += 12;
    else return bitmap_pattern(data, size, put, ctx);
    while (p < end && (*p == ' ' || *p == '\t' || *p == '\r')) ++p;
    if (p == end || *p++ != '\n') return 0;
    if (data[5] == 'B') return binary_pattern(p, end, put, ctx);
    return text_pattern(p, end, put, ctx);
}
#endif
