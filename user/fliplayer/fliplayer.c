#include <stddef.h>
#include <stdint.h>

enum {
    WIDTH = 336, HEIGHT = 286, VIDEO_X = 10, VIDEO_Y = 78, VIDEO_W = 320, VIDEO_H = 200,
    MAX_SIDE = 2048, MAX_PACKET = 8 * 1024 * 1024, PATH_BYTES = 4096,
    FLI = 0xaf11, FLC = 0xaf12, FRAME = 0xf1fa, PREFIX = 0xf100
};

extern long native_call(long, long, long, long, long);
extern unsigned key_event(void), click_event(void);
extern uint64_t clock_ticks(void);
extern void present(unsigned, unsigned);
extern void draw_text(unsigned, unsigned, unsigned, const char *);
extern void *memcpy(void *, const void *, size_t);
extern void *memset(void *, int, size_t);
extern unsigned frame[WIDTH * HEIGHT] __attribute__((visibility("hidden")));
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

static struct {
    uint32_t end, position;
    unsigned width, height, delay, format, frames, shown, frame_delay;
    unsigned char *pixels;
    uint32_t palette[256];
} clip;

static int fd, playing;
static uint64_t next_time;
static unsigned timing_remainder;
static char path[PATH_BYTES];
static unsigned path_length;
static const char *error;

static unsigned le16(const unsigned char *p) { return p[0] | (unsigned)p[1] << 8; }
static uint32_t le32(const unsigned char *p) { return le16(p) | (uint32_t)le16(p+2) << 16; }
static int read_at(uint32_t offset, void *dest, unsigned bytes) {
    unsigned char *out = dest;
    if (OS(7,fd,offset,0,0) != offset) return 0;
    while (bytes) {
        unsigned step = bytes < 65536 ? bytes : 65536;
        long got = OS(5,fd,out,step,0);
        if (got <= 0) return 0;
        out += got;
        bytes -= got;
    }
    return 1;
}

struct input { const unsigned char *ptr; size_t left; };

static const unsigned char *take(struct input *in, unsigned bytes) {
    if (bytes > in->left) return NULL;
    const unsigned char *p = in->ptr;
    in->ptr += bytes;
    in->left -= bytes;
    return p;
}

static int palette_chunk(struct input in, unsigned shift) {
    const unsigned char *p = take(&in,2);
    if (!p) return 0;
    unsigned packets = le16(p), color = 0;
    while (packets--) {
        p = take(&in,2);
        if (!p) return 0;
        color += p[0];
        unsigned count = p[1] ? p[1] : 256;
        if (color + count > 256 || !(p = take(&in,3*count))) return 0;
        while (count--) {
            unsigned mask = 255 >> shift;
            clip.palette[color++] = ((p[0]&mask) << (16+shift)) |
                                     ((p[1]&mask) << (8+shift)) | ((p[2]&mask) << shift);
            p += 3;
        }
    }
    return 1;
}

static int run_pixels(struct input *in, unsigned char *row, unsigned width,
                      unsigned *column, unsigned count, unsigned unit, int repeat) {
    unsigned bytes = count*unit;
    if (bytes > width-*column) return 0;
    const unsigned char *p = take(in,repeat ? unit : bytes);
    if (!p) return 0;
    unsigned char *out = row+*column;
    if (!repeat) memcpy(out,p,bytes);
    else if (unit == 1) memset(out,p[0],count);
    else for (unsigned n = 0; n < bytes; n += 2) {
        out[n] = p[0];
        out[n+1] = p[1];
    }
    *column += bytes;
    return 1;
}

static int brun_chunk(struct input in) {
    for (unsigned y = 0; y < clip.height; ++y) {
        if (!take(&in,1)) return 0;    /* obsolete per-line packet count */
        unsigned column = 0;
        while (column < clip.width) {
            const unsigned char *p = take(&in,1);
            if (!p || !p[0]) return 0;
            int count = (int8_t)p[0];
            if (!run_pixels(&in,clip.pixels+y*clip.width,clip.width,&column,
                            count < 0 ? -count : count,1,count > 0)) return 0;
        }
    }
    return 1;
}

static int delta_packets(struct input *in, unsigned y, unsigned packets, unsigned unit) {
    unsigned column = 0;
    unsigned char *row = clip.pixels + y*clip.width;
    while (packets--) {
        const unsigned char *p = take(in,2);
        if (!p) return 0;
        column += p[0];
        int count = (int8_t)p[1];
        if (column > clip.width ||
            !run_pixels(in,row,clip.width,&column,count < 0 ? -count : count,unit,count < 0)) return 0;
    }
    return 1;
}

static int lc_chunk(struct input in) {
    const unsigned char *p = take(&in,4);
    if (!p) return 0;
    unsigned y = le16(p), count = le16(p+2);
    if (y+count > clip.height) return 0;
    while (count--) {
        p = take(&in,1);
        if (!p || !delta_packets(&in,y++,p[0],1)) return 0;
    }
    return 1;
}

static int ss2_chunk(struct input in) {
    const unsigned char *p = take(&in,2);
    if (!p) return 0;
    unsigned y = 0, lines = le16(p);
    if (lines > clip.height) return 0;
    while (lines) {
        p = take(&in,2);
        if (!p || y >= clip.height) return 0;
        unsigned opcode = le16(p);
        switch (opcode >> 14) {
        case 0:
            if (!delta_packets(&in,y++,opcode,2)) return 0;
            --lines;
            break;
        case 2:
            clip.pixels[y*clip.width+clip.width-1] = opcode & 255;
            break;
        case 3:
            y += 65536-opcode;
            break;
        default:
            return 0;
        }
    }
    return 1;
}

static int decode_chunks(struct input in, unsigned count) {
    unsigned area = clip.width*clip.height;
    while (count--) {
        const unsigned char *header = take(&in,6);
        if (!header) return 0;
        unsigned bytes = le32(header);
        if (bytes < 6 || bytes-6 > in.left) return 0;
        struct input data = {take(&in,bytes-6),bytes-6};
        switch (le16(header+4)) {
        case 4:  if (!palette_chunk(data,0)) return 0; break;
        case 7:  if (!ss2_chunk(data)) return 0; break;
        case 11: if (!palette_chunk(data,2)) return 0; break;
        case 12: if (!lc_chunk(data)) return 0; break;
        case 13: memset(clip.pixels,0,area); break;
        case 15: if (!brun_chunk(data)) return 0; break;
        case 16:
            if (data.left < area) return 0;
            memcpy(clip.pixels,data.ptr,area);
            break;
        default: break;                 /* thumbnails and editor extensions */
        }
    }
    return 1;
}

static void close_clip(void) {
    if (fd >= 0) OS(6,fd,0,0,0);
    fd = -1;
    playing = 0;
    clip.pixels = NULL;
    OS(13,57,0,0,0);
}

static int open_clip(void) {
    unsigned char head[128];
    close_clip();
    fd = OS(4,path,0,0,0);
    if (fd < 0) return 0;
    long length = OS(7,fd,0,2,0);
    if (length < (long)sizeof head || !read_at(0,head,sizeof head)) return 0;
    clip.end = le32(head);
    clip.format = le16(head+4);
    clip.frames = le16(head+6);
    clip.width = le16(head+8);
    clip.height = le16(head+10);
    unsigned depth = le16(head+12);
    if (clip.end < sizeof head || clip.end > (uint64_t)length || !clip.frames ||
        (clip.format != FLI && clip.format != FLC) || (depth != 8 && depth != 0)) return 0;
    if (clip.format == FLI) {
        if (!clip.width) clip.width = 320;
        if (!clip.height) clip.height = 200;
    }
    if (!clip.width || clip.width > MAX_SIDE || !clip.height || clip.height > MAX_SIDE) return 0;
    clip.delay = clip.format == FLI ? le16(head+16) : le32(head+16);
    if (!clip.delay) clip.delay = clip.format == FLI ? 5 : 70;
    clip.position = sizeof head;
    clip.shown = 0;
    return 1;
}

static int next_frame(void) {
    unsigned char header[16];
    if (clip.shown == clip.frames) {
        clip.position = 128;
        clip.shown = 0;
    }
    while (clip.end-clip.position >= 6) {
        uint32_t pos = clip.position;
        if (!read_at(pos,header,6)) return 0;
        unsigned size = le32(header), kind = le16(header+4);
        if (size < 6 || size > clip.end-pos) return 0;
        clip.position += size;
        if (kind == PREFIX || kind == 0x00a1) continue;
        if (kind != FRAME || size < sizeof header || size > MAX_PACKET ||
            !read_at(pos+6,header+6,sizeof header-6)) return 0;
        unsigned area = clip.width*clip.height;
        long base = OS(13,57,area+size-sizeof header,0,0);
        if (base < 0) return 0;
        clip.pixels = (unsigned char *)base;
        if (!clip.shown) {
            memset(clip.pixels,0,area);
            memset(clip.palette,0,sizeof clip.palette);
        }
        struct input in = {clip.pixels+area,size-sizeof header};
        if (!read_at(pos+sizeof header,clip.pixels+area,in.left) ||
            !decode_chunks(in,le16(header+6))) return 0;
        ++clip.shown;
        clip.frame_delay = clip.format == FLC ? le16(header+8) : 0;
        if (!clip.frame_delay) clip.frame_delay = clip.delay;
        return 1;
    }
    return 0;
}

static void area(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color) {
    for (unsigned row = y; row < y+h; ++row)
        for (unsigned col = x; col < x+w; ++col) frame[row*WIDTH+col] = color;
}

static void draw(void) {
    area(0,0,WIDTH,HEIGHT,0x224466);
    area(10,10,320,19,0);
    draw_text(15,11,0xffffff,path+(path_length > 38 ? path_length-38 : 0));
    for (unsigned x = 15; x <= 75; x += 30) area(x,48,20,20,0xbac6d5);
    for (unsigned col = 0; col < 6; ++col) area(22+col,52+col,1,12-2*col,0x192531);
    area(51,53,2,10,0x192531);
    area(57,53,2,10,0x192531);
    area(81,54,8,8,0x192531);
    area(VIDEO_X,VIDEO_Y,VIDEO_W,VIDEO_H,0);
    if (clip.pixels) {
        unsigned w = VIDEO_W, h = clip.height*w/clip.width;
        if (h > VIDEO_H) { h = VIDEO_H; w = clip.width*h/clip.height; }
        if (!w) w = 1;
        if (!h) h = 1;
        unsigned start = (VIDEO_Y+(VIDEO_H-h)/2)*WIDTH + VIDEO_X+(VIDEO_W-w)/2;
        for (unsigned y = 0; y < h; ++y) {
            const unsigned char *row = clip.pixels + (y*clip.height/h)*clip.width;
            for (unsigned x = 0; x < w; ++x)
                frame[start+y*WIDTH+x] = clip.palette[row[x*clip.width/w]];
        }
    }
    if (error) draw_text(14,VIDEO_Y+10,0xffffff,error);
    present(WIDTH,HEIGHT);
}

static void load_path(void) {
    if (open_clip()) {
        error = NULL;
        playing = 1;
        next_time = clock_ticks();
        timing_remainder = 0;
    } else {
        close_clip();
        error = "Can't load file.";
    }
}

static void toggle_pause(void) {
    if (fd >= 0) {
        playing = !playing;
        if (playing) next_time = clock_ticks();
    }
}

static void step(void) {
    if (!next_frame()) {
        close_clip();
        error = "Damaged animation frame.";
    } else {
        unsigned divisor = clip.format == FLI ? 70 : 1000;
        uint64_t units = (uint64_t)clip.frame_delay*100 + timing_remainder;
        unsigned ticks = units/divisor;
        timing_remainder = units%divisor;
        next_time += ticks ? ticks : 1;
        uint64_t now = clock_ticks();
        if (next_time <= now) next_time = now+1;
    }
    draw();
}

int fliplayer_main(const char *argument) {
    fd = -1;
    int quoted = *argument == '"';
    if (quoted) ++argument;
    while (path_length+1 < PATH_BYTES && *argument && (!quoted || *argument != '"'))
        path[path_length++] = *argument++;
    if (path_length) load_path();
    draw();
    for (;;) {
        uint64_t now = clock_ticks();
        if (playing && now >= next_time) step();
        now = clock_ticks();
        long timeout = playing ? (next_time > now ? (long)(next_time-now) : 0) : -1;
        long events = OS(15,1|2|16,timeout,0,0);
        if (events & 16) break;
        if (events & 1) {
            unsigned key = key_event(), scan = key >> 8, ch = key & 255;
            if (scan == 1) break;
            if (scan == 0x1c) load_path();
            else if (scan == 0x39 && fd >= 0) toggle_pause();
            else if (scan == 0x0e || (scan < 0x80 && ch >= 32 && ch < 255)) {
                close_clip();
                error = NULL;
                if (scan == 0x0e) {
                    if (path_length) path[--path_length] = 0;
                } else if (path_length+1 < PATH_BYTES) {
                    path[path_length++] = ch;
                    path[path_length] = 0;
                }
            }
            draw();
        }
        if (events & 2) {
            unsigned point = click_event(), x = point & 65535, y = point >> 16;
            if (y >= 48 && y < 68) {
                if (x >= 15 && x < 35) load_path();
                else if (x >= 45 && x < 65) toggle_pause();
                else if (x >= 75 && x < 95) { close_clip(); error = NULL; }
                draw();
            }
        }
    }
    close_clip();
    return 0;
}
