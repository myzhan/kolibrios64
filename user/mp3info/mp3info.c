/* Native counterpart of KolibriOS MP3 Info. Inspect headers without decoding audio. */
#include <stddef.h>
#include <stdint.h>

extern long native_call(long, long, long, long, long);
extern long key_event(void);
extern long click_event(void);
extern void present(int, int);
extern void draw_text(int, int, unsigned, const char *);
extern void open_file_dialog(void);
extern const char *picked_file(void);
extern long picker_process(void);
extern unsigned pixels[] __attribute__((visibility("hidden")));

enum { WIDTH = 608, HEIGHT = 290, PATH_BYTES = 4096, SCAN_BYTES = 4096 };
enum { BACK = 0xf0f0f0, INK = 0x202020, HEADER = 0xdce0e7 };

struct frame_info {
    unsigned version, layer, rate, bitrate, size, samples, mode, crc, padding;
};

struct file_info {
    struct frame_info frame;
    uint64_t bytes, offset, frames, duration_ms;
    unsigned bitrate, vbr, id3_major, id3_revision, v1, track, genre;
    char title[31], artist[31], album[31], year[5], comment[31];
};

static struct file_info info;
static unsigned char window[SCAN_BYTES + 3];
static char path[PATH_BYTES];
static const char *status;

static uint32_t be32(const unsigned char *data) {
    return (uint32_t)data[0] << 24 | (uint32_t)data[1] << 16 |
           (uint32_t)data[2] << 8 | data[3];
}

static int decode_header(const unsigned char *raw, struct frame_info *out) {
    static const unsigned short bitrates[2][3][16] = {
        {
            {0,32,64,96,128,160,192,224,256,288,320,352,384,416,448,0},
            {0,32,48,56,64,80,96,112,128,160,192,224,256,320,384,0},
            {0,32,40,48,56,64,80,96,112,128,160,192,224,256,320,0},
        }, {
            {0,32,48,56,64,80,96,112,128,144,160,176,192,224,256,0},
            {0,8,16,24,32,40,48,56,64,80,96,112,128,144,160,0},
            {0,8,16,24,32,40,48,56,64,80,96,112,128,144,160,0},
        },
    };
    static const unsigned rates[] = {44100, 48000, 32000};
    uint32_t header = be32(raw);
    unsigned version = (header >> 19) & 3;
    unsigned layer_bits = (header >> 17) & 3;
    unsigned rate = (header >> 10) & 3;
    if ((header >> 21) != 0x7ff || version == 1 || !layer_bits ||
        rate == 3 || (header & 3) == 2) return 0;

    unsigned layer = 4 - layer_bits;
    unsigned bitrate = bitrates[version != 3][layer - 1][(header >> 12) & 15];
    if (!bitrate) return 0;
    rate = rates[rate] >> (version == 3 ? 0 : version == 2 ? 1 : 2);
    unsigned samples = layer == 1 ? 384 : layer == 3 && version != 3 ? 576 : 1152;
    unsigned padding = (header >> 9) & 1;
    unsigned size = (samples / 8) * 1000 * bitrate / rate + padding;
    if (layer == 1) size = (12000 * bitrate / rate + padding) * 4;
    *out = (struct frame_info){version, layer, rate, bitrate, size, samples,
                              (header >> 6) & 3, !(header & 0x10000), padding};
    return 1;
}

static int read_at(long fd, uint64_t offset, void *data, unsigned bytes) {
    return native_call(7, fd, offset, 0, 0) == (long)offset &&
           native_call(5, fd, (long)data, bytes, 0) == bytes;
}

static unsigned char tag_char(unsigned char c) {
    if (c >= 0xf0) return c - 16;
    if (c >= 0xc0) return c - 64;
    if (c == 0xa8) return 0xf0;
    if (c == 0xb8) return 0xf1;
    return c >= 32 && c < 127 ? c : '?';
}

static void tag_text(char *out, const unsigned char *in, unsigned bytes) {
    unsigned i = 0;
    while (i < bytes && in[i]) {
        out[i] = tag_char(in[i]);
        ++i;
    }
    while (i && out[i - 1] == ' ') --i;
    out[i] = 0;
}

static uint64_t read_id3v1(long fd, uint64_t end) {
    unsigned char tail[128];
    if (end < sizeof(tail) || !read_at(fd, end - sizeof(tail), tail, sizeof(tail)) ||
        tail[0] != 'T' || tail[1] != 'A' || tail[2] != 'G') return end;
    info.v1 = 1;
    if (!tail[125] && tail[126]) {
        info.v1 = 2;
        info.track = tail[126];
    }
    tag_text(info.title, tail + 3, 30);
    tag_text(info.artist, tail + 33, 30);
    tag_text(info.album, tail + 63, 30);
    tag_text(info.year, tail + 93, 4);
    tag_text(info.comment, tail + 97, info.track ? 28 : 30);
    info.genre = tail[127];
    return end - sizeof(tail);
}

static uint64_t skip_id3v2(long fd, uint64_t end) {
    unsigned char head[10];
    if (end < sizeof(head) || !read_at(fd, 0, head, sizeof(head)) ||
        head[0] != 'I' || head[1] != 'D' || head[2] != '3' ||
        head[3] < 2 || head[3] > 4 || head[4] == 255) return 0;
    unsigned size = 0;
    for (unsigned i = 6; i < 10; ++i) {
        if (head[i] & 128) return 0;
        size = (size << 7) | head[i];
    }
    unsigned skip = size + (head[3] == 4 && (head[5] & 16) ? 20 : 10);
    if (skip > end) return 0;
    info.id3_major = head[3];
    info.id3_revision = head[4];
    return skip;
}

static int scan_frames(long fd, uint64_t base, uint64_t end) {
    unsigned char next[4];
    for (; base + 4 <= end; base += SCAN_BYTES) {
        unsigned size = end - base < sizeof(window) ? (unsigned)(end - base) : sizeof(window);
        if (!read_at(fd, base, window, size)) return -1;
        for (unsigned i = 0; i + 4 <= size; ++i) {
            struct frame_info current, following;
            if (window[i] != 255 || !decode_header(window + i, &current)) continue;
            uint64_t after = base + i + current.size;
            if (after > end) continue;
            if (after != end) {
                if (after + 4 > end) continue;
                const unsigned char *raw;
                if (after + 4 <= base + size) {
                    raw = window + (after - base);
                } else {
                    if (!read_at(fd, after, next, sizeof(next))) return -1;
                    raw = next;
                }
                if (!decode_header(raw, &following) || following.version != current.version ||
                    following.layer != current.layer || following.rate != current.rate)
                    continue;
            }
            info.frame = current;
            info.offset = base + i;
            return 1;
        }
    }
    return 0;
}

static void read_xing(long fd, uint64_t stream_bytes) {
    const struct frame_info *frame = &info.frame;
    if (frame->layer != 3) return;
    unsigned side = frame->version == 3 ? (frame->mode == 3 ? 17 : 32) :
                    (frame->mode == 3 ? 9 : 17);
    unsigned offset = 4 + side + frame->crc * 2;
    unsigned char data[16];
    for (unsigned attempt = 0; attempt <= frame->crc; ++attempt, offset -= 2) {
        if (offset + 8 > frame->size) continue;
        unsigned len = frame->size - offset < sizeof(data) ? frame->size - offset : sizeof(data);
        if (!read_at(fd, info.offset + offset, data, len)) return;
        uint32_t kind = be32(data);
        if (kind != 0x58696e67 && kind != 0x496e666f) continue;  /* Xing, Info */
        uint32_t flags = be32(data + 4);
        unsigned pos = 8;
        if ((flags & 1) && pos + 4 <= len) {
            unsigned frames = be32(data + pos);
            if (frames) info.frames = frames;
            pos += 4;
        }
        info.duration_ms = info.frames * frame->samples * 1000 / frame->rate;
        if ((flags & 2) && pos + 4 <= len && info.duration_ms) {
            unsigned bytes = be32(data + pos);
            if (bytes && bytes <= stream_bytes)
                info.bitrate = (8UL * bytes + info.duration_ms / 2) / info.duration_ms;
        }
        info.vbr = kind == 0x58696e67;
        return;
    }
}

static const char *inspect(const char *file) {
    info = (struct file_info){0};
    long fd = native_call(4, (long)file, 0, 0, 0);
    if (fd < 0) return "Could not open the file.";
    long bytes = native_call(7, fd, 0, 2, 0);
    const char *result = "Could not read the file.";
    if (bytes >= 0) {
        info.bytes = bytes;
        uint64_t end = read_id3v1(fd, bytes);
        uint64_t start = skip_id3v2(fd, end);
        int found = scan_frames(fd, start, end);
        if (found > 0) {
            uint64_t stream_bytes = end - info.offset;
            info.bitrate = info.frame.bitrate;
            info.frames = stream_bytes / info.frame.size;
            info.duration_ms = stream_bytes * 8 / info.bitrate;
            read_xing(fd, stream_bytes);
            result = 0;
        } else if (!found) {
            result = "No complete MPEG audio frames.";
        }
    }
    native_call(6, fd, 0, 0, 0);
    return result;
}

static void number(char *out, uint64_t value) {
    char reverse[20];
    unsigned count = 0;
    do {
        reverse[count++] = '0' + value % 10;
        value /= 10;
    } while (value);
    while (count) *out++ = reverse[--count];
    *out = 0;
}

static void numeric(int x, int y, uint64_t value) {
    char line[21];
    number(line, value);
    draw_text(x, y, INK, line);
}

static void draw(void) {
    static const char versions[4][4] = {"2.5", "", "2", "1"};
    static const char modes[4][14] = {"Stereo", "Joint stereo", "Dual channel", "Mono"};
    for (unsigned i = 0; i < WIDTH * HEIGHT; ++i)
        pixels[i] = i < 36 * WIDTH ? HEADER : BACK;
    draw_text(18, 10, INK, "File path");
    draw_text(100, 10, INK, path);
    for (int y = 264; y < 284; ++y)
        for (int x = 18; x < 106; ++x)
            pixels[y * WIDTH + x] = HEADER;
    draw_text(30, 266, INK, "Open F3");

    if (status) {
        draw_text(18, 66, INK, status);
    } else {
        const struct frame_info *f = &info.frame;
        char line[21] = {'2','.','0','.','0',0};
        draw_text(18, 46, INK, "MPEG Version");
        draw_text(162, 46, INK, versions[f->version]);
        draw_text(18, 66, INK, "Layer");
        numeric(162, 66, f->layer);
        draw_text(18, 86, INK, "Channels Mode");
        draw_text(162, 86, INK, modes[f->mode]);
        draw_text(18, 106, INK, "Sample Rate Hz");
        numeric(162, 106, f->rate);
        draw_text(18, 126, INK, "Bit Rate kbps");
        numeric(162, 126, info.bitrate);
        if (info.vbr) draw_text(226, 126, INK, "(VBR)");
        draw_text(18, 146, INK, "File Size bytes");
        numeric(162, 146, info.bytes);
        draw_text(18, 166, INK, "Duration ms");
        numeric(162, 166, info.duration_ms);
        draw_text(18, 186, INK, "Frame Size bytes");
        numeric(162, 186, f->size);
        draw_text(18, 206, INK, "Frame Count");
        numeric(162, 206, info.frames);
        draw_text(18, 226, INK, "Header Found At");
        numeric(162, 226, info.offset);
        draw_text(18, 246, INK, f->padding ? "Padding yes" : "Padding no");
        draw_text(162, 246, INK, f->crc ? "CRC yes" : "CRC no");

        draw_text(280, 46, INK, info.v1 == 2 ? "ID3v1.1" : info.v1 ? "ID3v1.0" : "ID3v1 absent");
        if (info.v1) {
            draw_text(280, 66, INK, "Track");
            if (info.track) numeric(360, 66, info.track);
            draw_text(280, 86, INK, "Title");
            draw_text(360, 86, INK, info.title);
            draw_text(280, 106, INK, "Artist");
            draw_text(360, 106, INK, info.artist);
            draw_text(280, 126, INK, "Album");
            draw_text(360, 126, INK, info.album);
            draw_text(280, 146, INK, "Year");
            draw_text(360, 146, INK, info.year);
            draw_text(280, 166, INK, "Genre");
            if (info.genre != 255) numeric(360, 166, info.genre);
            draw_text(280, 186, INK, "Comment");
            draw_text(360, 186, INK, info.comment);
        }
        draw_text(280, 226, INK, "ID3v2");
        if (info.id3_major) {
            line[2] = '0' + info.id3_major;
            number(line + 4, info.id3_revision);
            draw_text(360, 226, INK, line);
        } else {
            draw_text(360, 226, INK, "absent");
        }
    }
    present(WIDTH, HEIGHT);
}

static void open_path(const char *file) {
    unsigned i = 0;
    for (; i + 1 < PATH_BYTES && file[i]; ++i) path[i] = file[i];
    path[i] = 0;
    status = path[0] ? inspect(path) : "Select an MPEG audio file.";
    draw();
}

void mp3info_main(const char *file) {
    open_path(file);
    for (;;) {
        const char *chosen = picked_file();
        if (chosen) open_path(chosen);
        long picker = picker_process();
        long events = native_call(15, picker ? 3 | 256 : 3, -1, 0, picker);
        if (events & 1) {
            unsigned key = key_event() >> 8;
            if (key == 1) return;
            if (key == 0x3d) open_file_dialog();
        }
        if (events & 2) {
            unsigned pos = click_event();
            unsigned x = pos & 0xffff, y = pos >> 16;
            if (x >= 18 && x < 106 && y >= 264 && y < 284) open_file_dialog();
        }
    }
}
