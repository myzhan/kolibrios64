/* X11 XBM, with the padded 16-bit rows used by early X10 bitmaps. */
#ifndef K64_MEMORY_RASTER
#include "raster-image.h"
#endif

typedef unsigned long Size;
struct xbm_token { const unsigned char *start; unsigned length; };
struct xbm_input { const unsigned char *cursor, *end; };

static int is_name(unsigned c)
{
    return c == '_' || (c >= '0' && c <= '9') || ((c | 32) >= 'a' && (c | 32) <= 'z');
}

static struct xbm_token next(struct xbm_input *input)
{
    const unsigned char *p = input->cursor, *end = input->end;
    while (p < end) {
        if (*p == ' ' || (*p >= '\t' && *p <= '\r')) {
            ++p;
        } else if (end-p >= 2 && p[0]=='/' && p[1]=='*') {
            p += 2;
            while (end-p >= 2 && (p[0]!='*' || p[1]!='/'))
                ++p;
            p = end-p >= 2 ? p+2 : end;
        } else if (end-p >= 2 && p[0]=='/' && p[1]=='/') {
            do { ++p; } while (p < end && *p!='\n');
        } else {
            break;
        }
    }
    const unsigned char *start = p;
    if (p < end && is_name(*p)) {
        do { ++p; } while (p < end && is_name(*p));
    } else if (p < end) {
        ++p;
    }
    input->cursor = p;
    return (struct xbm_token){start, (unsigned)(p-start)};
}

static int equal(struct xbm_token token, const char *word)
{
    unsigned i = 0;
    while (i < token.length && word[i] && token.start[i] == (unsigned char)word[i])
        ++i;
    return i == token.length && !word[i];
}

static unsigned number(struct xbm_token token, unsigned limit)
{
    const unsigned char *p = token.start, *end = p + token.length;
    unsigned base = 10, value = 0;
    if (end-p >= 2 && p[0]=='0') {
        base = 8;
        if ((p[1] | 32)=='x') {
            base = 16;
            p += 2;
        }
    }
    if (p == end)
        return limit+1;
    while (p < end) {
        unsigned ch = *p++;
        unsigned digit = ch >= '0' && ch <= '9' ? ch-'0' : (ch|32)-'a'+10;
        if (digit >= base || value > limit/base)
            return limit+1;
        value = value*base+digit;
    }
    return value;
}

static unsigned suffix_length(struct xbm_token token)
{
    if (token.length > 6 && equal((struct xbm_token){token.start+token.length-6,6},"_width"))
        return 6;
    if (token.length > 7 && equal((struct xbm_token){token.start+token.length-7,7},"_height"))
        return 7;
    return 0;
}

static int field(struct xbm_token token, struct xbm_token stem, const char *suffix)
{
    if (stem.length >= token.length)
        return 0;
    for (unsigned i=0; i<stem.length; ++i)
        if (token.start[i] != stem.start[i])
            return 0;
    token.start += stem.length;
    token.length -= stem.length;
    return equal(token,suffix);
}

struct xbm_layout {
    struct xbm_input data;
    unsigned width, height, word_bits;
};

static int xbm_header(const unsigned char *file, Size bytes, struct xbm_layout *layout)
{
    struct xbm_input in = {file, file+bytes};
    struct xbm_token header = next(&in), stem = {0};
    unsigned width=0, height=0;
    while (equal(header,"#")) {
        if (!equal(next(&in),"define"))
            return -1;
        struct xbm_token name=next(&in);
        struct xbm_token value=next(&in);
        if (!stem.length) {
            unsigned suffix=suffix_length(name);
            if (suffix)
                stem=(struct xbm_token){name.start,name.length-suffix};
        }
        if (stem.length && field(name,stem,"_width"))
            width=number(value,8192);
        else if (stem.length && field(name,stem,"_height"))
            height=number(value,8192);
        header=next(&in);
    }
    if (!width || !height || width>8192 || height>8192 || !equal(header,"static"))
        return -1;
    struct xbm_token type=next(&in);
    if (equal(type,"const"))
        type=next(&in);
    if (equal(type,"unsigned"))
        type=next(&in);
    unsigned word_bits=equal(type,"short") ? 16 : 8;
    if ((word_bits==8 && !equal(type,"char")) || !field(next(&in),stem,"_bits") ||
        !equal(next(&in),"["))
        return -1;
    struct xbm_token bracket=next(&in);
    if (bracket.length && is_name(bracket.start[0]))
        bracket=next(&in);
    if (!equal(bracket,"]") || !equal(next(&in),"=") || !equal(next(&in),"{"))
        return -1;

    *layout=(struct xbm_layout){in,width,height,word_bits};
    return 0;
}

static int xbm_pixels(struct xbm_layout layout, unsigned *pixels)
{
    struct xbm_input in=layout.data;
    unsigned width=layout.width,height=layout.height,word_bits=layout.word_bits;
    struct xbm_token separator;
    unsigned maximum=(1u<<word_bits)-1;
    for (unsigned y=0; y<height; ++y) {
        unsigned x=0;
        while (x<width) {
            unsigned value=number(next(&in),maximum);
            if (value>maximum)
                return -1;
            for (unsigned bit=0; bit<word_bits && x<width; ++bit,++x)
                pixels[(Size)y*width+x] = value & (1u<<bit) ? 0 : 0xffffff;
            separator=next(&in);
            if ((x<width || y+1<height) && !equal(separator,","))
                return -1;
        }
    }
    if (equal(separator,","))
        separator=next(&in);
    if (!equal(separator,"}"))
        return -1;
    return 0;
}

#ifndef K64_MEMORY_RASTER
static int decode_xbm(unsigned char *heap, Size offset, Size bytes, struct k64_decoded_image *image)
{
    struct xbm_layout layout;
    if (xbm_header(heap+offset,bytes,&layout))
        return -1;
    unsigned width=layout.width,height=layout.height;
    Size count=(Size)width*height;
    Size start=(offset+bytes+3)&~3UL;
    if (count*4+start > 64UL*1024*1024 || k64_image_resize(count*4+start)<0)
        return -1;
    unsigned *pixels=(unsigned *)(heap+start);
    if (xbm_pixels(layout,pixels))
        return -1;
    *image=(struct k64_decoded_image){heap, pixels, width, height, 1};
    return 0;
}

int k64_xbm_file(int fd, Size bytes, Size preserve, struct k64_decoded_image *image)
{
    unsigned char *heap=k64_read_image_file(fd,bytes,preserve);
    if (!heap)
        return -1;
    if (!decode_xbm(heap,preserve,bytes,image))
        return 0;
    k64_image_resize(preserve);
    return -1;
}
#endif
