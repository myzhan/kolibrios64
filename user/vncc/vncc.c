// SPDX-License-Identifier: GPL-2.0-only
#include <stdint.h>
#include <stddef.h>

extern long native_call(long, long, long, long, long);
extern long resolve_start(const char *);
extern long resolve_poll(void);
extern unsigned key_event(void);
extern uint64_t clock_ticks(void);
extern uint64_t pointer_event(void);
extern void present_canvas(void);
extern void draw_text(int, int, unsigned, const char *);
extern void vnc_encrypt(uint8_t *, const uint8_t *);
extern int inflate_start(void);
extern int inflate_next(void);
extern const uint8_t *zr_input __attribute__((visibility("hidden")));
extern unsigned zr_available __attribute__((visibility("hidden")));
extern uint32_t frame[] __attribute__((visibility("hidden")));
extern void *memcpy(void *, const void *, size_t);
extern void *memmove(void *, const void *, size_t);
extern void *memset(void *, int, size_t);

enum { WIDTH = 640, HEIGHT = 384, HEADER = 36, VIEW_HEIGHT = HEIGHT - HEADER,
       BACK = 0x182532, PANEL = 0x263b4c, INK = 0xe9edf2, TITLE = 0xade8f4 };
enum { PROMPT, DNS, CONNECT, VERSION, SECURITY33, SECURITY_COUNT, SECURITY_TYPES,
       CHALLENGE, PASSWORD, RESULT, INIT, MESSAGE, UPDATE_HEADER, RECT,
       RAW, COPY, RRE_HEADER, RRE_SUBRECT, TRLE, ZRLE_HEADER, ZRLE, CURSOR_PIXELS, CURSOR_MASK, TEXT_HEADER, PALETTE_HEADER, SKIP };
enum { SYS_SYSTEM = 13, SYS_WAIT = 15, NET_CLOSE_DNS = 24, NET_CONNECT = 45,
       NET_SEND = 46, NET_RECV = 47, NET_CLOSE = 48, NET_STATE = 51, SYS_HEAP = 57,
       SYS_SCROLL = 50, SYS_CURSOR = 87, AGAIN = -12, MAX_PIXELS = 4096 * 2160 };
enum { ENC_RAW = 0, ENC_COPY = 1, ENC_RRE = 2, ENC_TRLE = 15, ENC_ZRLE = 16 };
// One DEFLATE dynamic header and the first symbol need fewer than 1024
// input bytes (at most 320 code lengths). The end of a rectangle may be shorter.
enum { ZR_LOOKAHEAD = 1024, ZR_TILE = 64, ZR_PLAIN = ZR_TILE * ZR_TILE * 4 + 1,
       ZR_BUDGET = 65536, ZR_MAX_BYTES = 64 * 1024 * 1024 };
enum { INF_BLOCK_END = -3, INF_EMPTY_STORED = -4 };
enum { CURSOR_SIDE = 64, RFB_CURSOR_SIDE = 1024 };
#define ENC_CURSOR ((uint32_t)-239)
#define ENC_SIZE ((uint32_t)-223)
#define OS(op,a,b) native_call(SYS_SYSTEM, (op), (long)(a), (long)(b), 0)

static unsigned phase, version, security, type_count, open, dirty;
static uint64_t deadline;
static const char *status;
static char endpoint[120], desktop[51], name[120];
static unsigned endpoint_len, port;
static uint8_t pass[8], challenge[16];
static unsigned pass_len;
static char masked[9];
static uint8_t rx[16384], tx[512];
static unsigned rx_start, rx_end, tx_len;
static unsigned skip_bytes, read_server_name, name_len;
static unsigned width, height, view_x, view_y, view_w, view_h, need_full;
static uint32_t *remote;
static unsigned rects, rx_x, rx_y, rx_w, rx_h, row, subrects;
static unsigned tile_x, tile_y, palette_size, view_columns[WIDTH];
static uint32_t palette[127], tile_pixels[ZR_TILE * ZR_TILE];
static unsigned zr_ready, zr_flushed, zr_remaining, zr_plain_len, zr_budget;
static uint8_t zr_plain[ZR_PLAIN];
static unsigned cursor_left, cursor_top, cursor_width, cursor_height;
static uint64_t cursor_shape;
static uint32_t cursor_pixels[CURSOR_SIDE * CURSOR_SIDE];
static unsigned mouse_x, mouse_y, mouse_mask, mouse_valid;
static uint32_t keys_down[512];

static unsigned be16(const uint8_t *p) { return ((unsigned)p[0] << 8) | p[1]; }
static uint32_t be32(const uint8_t *p) { return ((uint32_t)be16(p) << 16) | be16(p + 2); }
static void put16(uint8_t *p, unsigned v) { p[0] = v >> 8; p[1] = v; }
static void put32(uint8_t *p, uint32_t v) { put16(p, v >> 16); put16(p + 2, v); }
static uint32_t color(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16; }
static int pixel_rect(unsigned x, unsigned y, unsigned w, unsigned h, unsigned max_w, unsigned max_h) {
    return w && h && x + w <= max_w && y + h <= max_h;
}

static void wipe_pass(void) {
    for (unsigned i = 0; i < sizeof pass; ++i) ((volatile uint8_t *)pass)[i] = 0;
    pass_len = 0;
}

static uint64_t packed16(unsigned a, unsigned b, unsigned c, unsigned d) {
    return a | ((uint64_t)b << 16) | ((uint64_t)c << 32) | ((uint64_t)d << 48);
}

static void update_cursor(void) {
    if (cursor_shape)
        native_call(SYS_SYSTEM, SYS_CURSOR, (long)cursor_pixels, cursor_shape,
                    packed16(view_x, view_y, view_w, view_h));
}

static void disconnected(const char *reason) {
    if (phase == DNS) OS(NET_CLOSE_DNS, 0, 0);
    if (open) OS(NET_CLOSE, 0, 0);
    open = tx_len = rx_start = rx_end = zr_ready = 0;
    if (cursor_shape) {
        OS(SYS_CURSOR, 0, 0);
        cursor_shape = 0;
    }
    if (width) OS(SYS_HEAP, 0, 0);
    width = height = mouse_valid = mouse_mask = read_server_name = 0;
    memset(keys_down, 0, sizeof keys_down);
    wipe_pass();
    phase = PROMPT;
    status = reason;
    dirty = 1;
}

static void enqueue(const void *src, unsigned n) {
    // The protocol and input pumps reserve a complete message before calling.
    memcpy(tx + tx_len, src, n);
    tx_len += n;
}

static int flush(void) {
    if (!tx_len) return 1;
    long n = OS(NET_SEND, tx, tx_len);
    if (n == AGAIN) return 1;
    if (n <= 0) return 0;
    tx_len -= n;
    memmove(tx, tx + n, tx_len);
    return 1;
}

static int receive(void) {
    if (rx_start) {
        rx_end -= rx_start;
        memmove(rx, rx + rx_start, rx_end);
        rx_start = 0;
    }
    if (rx_end == sizeof rx) return 1;
    long n = OS(NET_RECV, rx + rx_end, sizeof rx - rx_end);
    if (n == AGAIN) return 1;
    if (n <= 0) return 0;
    rx_end += n;
    return 1;
}

static const uint8_t *take(unsigned n) {
    if (n > rx_end - rx_start) return NULL;
    const uint8_t *p = rx + rx_start;
    rx_start += n;
    return p;
}

static void request_frame(void) {
    uint8_t request[10] = {3, !need_full};
    put16(request + 6, width);
    put16(request + 8, height);
    enqueue(request, sizeof request);
    need_full = 0;
}

static void finish_rect(void) {
    if (--rects) {
        phase = RECT;
    } else {
        request_frame();
        phase = MESSAGE;
        dirty = 1;
    }
}

static int resize(unsigned w, unsigned h) {
    if (!w || !h || w > 4096 || h > 4096 || w * h > MAX_PIXELS) return 0;
    long addr = OS(SYS_HEAP, w * h * 4, 0);
    if (addr <= 0) return 0;
    remote = (uint32_t *)addr;
    width = w;
    height = h;
    memset(remote, 0, w * h * 4);
    view_w = (w < WIDTH && h < VIEW_HEIGHT) ? w : WIDTH;
    view_h = h * view_w / w;
    if (view_h > VIEW_HEIGHT) {
        view_h = VIEW_HEIGHT;
        view_w = w * view_h / h;
    }
    if (!view_h) view_h = 1;
    if (!view_w) view_w = 1;
    for (unsigned x = 0; x < view_w; ++x) view_columns[x] = x * w / view_w;
    view_x = (WIDTH - view_w) / 2;
    view_y = HEADER + (VIEW_HEIGHT - view_h) / 2;
    mouse_valid = 0;
    update_cursor();
    need_full = dirty = 1;
    return 1;
}

static void fill_remote(unsigned x, unsigned y, unsigned w, unsigned h, uint32_t pixel) {
    for (unsigned iy = 0; iy < h; ++iy)
        for (unsigned ix = 0; ix < w; ++ix)
            remote[(y + iy) * width + x + ix] = pixel;
}

static void copy_remote(unsigned x, unsigned y) {
    // Reverse row order when the destination overlaps from below.
    for (unsigned n = 0; n < rx_h; ++n) {
        unsigned iy = rx_y > y ? rx_h - 1 - n : n;
        memmove(remote + (rx_y + iy) * width + rx_x,
                remote + (y + iy) * width + x, rx_w * 4);
    }
}

// Decode a compact-pixel tile into scratch storage before updating the screen.
// Return the bytes consumed, zero for a partial tile, or -1 for invalid data.
static int decode_tile(const uint8_t *start, const uint8_t *end, unsigned size) {
    const uint8_t *p = start;
    unsigned w = rx_w - tile_x, h = rx_h - tile_y;
    if (w > size) w = size;
    if (h > size) h = size;
    unsigned total = w * h;
    if (p == end) return 0;
    unsigned mode = *p++;
    unsigned count = mode & 127;
    int reuse = mode == 127 || mode == 129;
    int rle = mode >= 128;
    uint32_t local[127];
    const uint32_t *colors = local;
    if (reuse) {
        count = palette_size;
        colors = palette;
        if (size == ZR_TILE || !count) return -1;
    } else if (count) {
        if (!rle && count > 16) return -1;
        if (end - p < count * 3) return 0;
        for (unsigned i = 0; i < count; ++i, p += 3) local[i] = color(p);
    }

    if (!rle && !count) {
        if (end - p < total * 3) return 0;
        for (unsigned i = 0; i < total; ++i, p += 3) tile_pixels[i] = color(p);
    } else if (!rle && count == 1) {
        for (unsigned i = 0; i < total; ++i) tile_pixels[i] = colors[0];
    } else if (!rle) {
        if (count > 16) return -1;
        unsigned bits = count <= 2 ? 1 : count <= 4 ? 2 : 4;
        unsigned stride = (w * bits + 7) / 8;
        if (end - p < stride * h) return 0;
        for (unsigned y = 0; y < h; ++y, p += stride) {
            for (unsigned x = 0; x < w; ++x) {
                unsigned bit = x * bits;
                unsigned index = (p[bit / 8] >> (8 - bits - bit % 8)) & ((1u << bits) - 1);
                if (index >= count) return -1;
                tile_pixels[y * w + x] = colors[index];
            }
        }
    } else {
        for (unsigned i = 0; i < total;) {
            uint32_t pixel;
            int has_length = 1;
            if (count) {
                if (p == end) return 0;
                unsigned index = *p++;
                has_length = index & 128;
                index &= 127;
                if (index >= count) return -1;
                pixel = colors[index];
            } else {
                if (end - p < 3) return 0;
                pixel = color(p);
                p += 3;
            }
            unsigned length = 1;
            if (has_length) {
                unsigned part;
                do {
                    if (p == end) return 0;
                    part = *p++;
                    length += part;
                    if (length > total - i) return -1;
                } while (part == 255);
            }
            for (; length; --length) tile_pixels[i++] = pixel;
        }
    }

    if (!reuse && count > 1) {
        memcpy(palette, local, count * 4);
        palette_size = count;
    }
    for (unsigned y = 0; y < h; ++y)
        memcpy(remote + (rx_y + tile_y + y) * width + rx_x + tile_x, tile_pixels + y * w, w * 4);
    tile_x += w;
    if (tile_x == rx_w) {
        tile_x = 0;
        tile_y += h;
    }
    return p - start;
}

static int zrle_data(void) {
    if (zr_plain_len) {
        if (tile_y == rx_h) return -1;
        int used = decode_tile(zr_plain, zr_plain + zr_plain_len, ZR_TILE);
        if (used < 0) return -1;
        if (used) {
            zr_plain_len -= used;
            memmove(zr_plain, zr_plain + used, zr_plain_len);
            return 1;
        }
    }
    if (zr_flushed) {
        if (zr_plain_len || tile_y != rx_h) return -1;
        finish_rect();
        return 1;
    }
    if (!zr_budget) return 2;
    if (zr_plain_len == sizeof zr_plain) return -1;

    unsigned available = rx_end - rx_start;
    if (available > zr_remaining) available = zr_remaining;
    const int at_rectangle_tail = available == zr_remaining;
    zr_input = rx + rx_start;
    zr_available = available;
    if (!zr_ready) {
        if (available < 2) return at_rectangle_tail ? -1 : 0;
        if (inflate_start()) return -1;
        zr_ready = 1;
    }

    unsigned before = zr_plain_len;
    while (zr_budget && zr_plain_len < sizeof zr_plain) {
        if (!at_rectangle_tail && zr_available < ZR_LOOKAHEAD) break;
        --zr_budget;
        int value = inflate_next();
        if (value >= 0) {
            if (tile_y == rx_h) return -1;
            zr_plain[zr_plain_len++] = value;
        } else if (value == INF_EMPTY_STORED) {
            if (at_rectangle_tail && !zr_available) {
                zr_flushed = 1;
                break;
            }
        } else if (value != INF_BLOCK_END) {
            // A ZRLE rectangle ends with a sync flush, retaining its zlib dictionary.
            return -1;
        }
    }

    unsigned consumed = available - zr_available;
    rx_start += consumed;
    zr_remaining -= consumed;
    return consumed || zr_plain_len != before || zr_flushed ? 1 : 0;
}

static void after_security(void) {
    uint8_t shared = 1;
    enqueue(&shared, 1);
    phase = INIT;
}

static void security_selected(void) {
    if (security == 2) phase = CHALLENGE;
    else if (version == 8) phase = RESULT;
    else after_security();
}

// Crop the image around its hotspot and consume all wire rows.
static unsigned crop_cursor(unsigned size, unsigned hotspot) {
    if (size <= CURSOR_SIDE) return 0;
    unsigned start = hotspot > CURSOR_SIDE / 2 ? hotspot - CURSOR_SIDE / 2 : 0;
    return start < size - CURSOR_SIDE ? start : size - CURSOR_SIDE;
}

static int start_cursor(void) {
    if (!rx_w || !rx_h) {
        // An empty shape hides the pointer only over the remote framebuffer.
        cursor_pixels[0] = 0;
        cursor_shape = packed16(1, 1, 0, 0);
        update_cursor();
        finish_rect();
        return 1;
    }
    if (rx_w > RFB_CURSOR_SIDE || rx_h > RFB_CURSOR_SIDE || rx_x >= rx_w || rx_y >= rx_h)
        return -1;
    cursor_left = crop_cursor(rx_w, rx_x);
    cursor_top = crop_cursor(rx_h, rx_y);
    cursor_width = rx_w < CURSOR_SIDE ? rx_w : CURSOR_SIDE;
    cursor_height = rx_h < CURSOR_SIDE ? rx_h : CURSOR_SIDE;
    row = 0;
    phase = CURSOR_PIXELS;
    return 1;
}

static int cursor_update(void) {
    const int mask = phase == CURSOR_MASK;
    const uint8_t *p = take(mask ? (rx_w + 7) / 8 : rx_w * 4);
    if (!p) return 0;
    if (row >= cursor_top && row - cursor_top < cursor_height) {
        uint32_t *dst = cursor_pixels + (row - cursor_top) * cursor_width;
        for (unsigned x = 0; x < cursor_width; ++x) {
            unsigned source_x = cursor_left + x;
            if (!mask) dst[x] = color(p + source_x * 4);
            else if (p[source_x / 8] & (128 >> (source_x % 8))) dst[x] |= 0xff000000u;
        }
    }
    if (++row == rx_h) {
        if (mask) {
            cursor_shape = packed16(cursor_width, cursor_height, rx_x - cursor_left, rx_y - cursor_top);
            update_cursor();
            finish_rect();
        } else {
            row = 0;
            phase = CURSOR_MASK;
        }
    }
    return 1;
}

static void configure(void) {
    const uint8_t format[20] = {0,0,0,0,32,24,0,1,0,255,0,255,0,255,16,8,0};
    uint8_t encodings[32] = {2,0,0,7};
    put32(encodings + 4, ENC_COPY);
    put32(encodings + 8, ENC_ZRLE);
    put32(encodings + 12, ENC_TRLE);
    put32(encodings + 16, ENC_RRE);
    put32(encodings + 20, ENC_RAW);
    put32(encodings + 24, ENC_SIZE);
    put32(encodings + 28, ENC_CURSOR);
    enqueue(format, sizeof format);
    enqueue(encodings, sizeof encodings);
    request_frame();
    phase = MESSAGE;
    deadline = 0;
    status = desktop;
    dirty = 1;
}

static int protocol_step(void) {
    const uint8_t *p;
    switch (phase) {
    case VERSION: {
        p = take(12);
        if (!p) return 0;
        const char prefix[] = "RFB 003.";
        for (unsigned i = 0; i < 8; ++i) if (p[i] != prefix[i]) return -1;
        unsigned advertised = 0;
        for (unsigned i = 8; i <= 10; ++i) {
            if (p[i] < '0' || p[i] > '9') return -1;
            advertised = advertised * 10 + p[i] - '0';
        }
        if (advertised < 3 || p[11] != '\n') return -1;
        version = advertised >= 8 ? 8 : advertised == 7 ? 7 : 3;
        char reply[] = "RFB 003.003\n";
        reply[10] = '0' + version;
        enqueue(reply, 12);
        phase = version == 3 ? SECURITY33 : SECURITY_COUNT;
        break;
    }
    case SECURITY33:
        p = take(4);
        if (!p) return 0;
        security = be32(p);
        if (security != 1 && security != 2) return -2;
        security_selected();
        break;
    case SECURITY_COUNT:
        p = take(1);
        if (!p) return 0;
        type_count = *p;
        if (!type_count) return -2;
        phase = SECURITY_TYPES;
        break;
    case SECURITY_TYPES: {
        p = take(type_count);
        if (!p) return 0;
        for (unsigned i = 0; i < type_count; ++i) {
            if (p[i] == 2) security = 2;
            else if (p[i] == 1 && !security) security = 1;
        }
        if (!security) return -2;
        uint8_t choice = security;
        enqueue(&choice, 1);
        security_selected();
        break;
    }
    case CHALLENGE:
        p = take(16);
        if (!p) return 0;
        memcpy(challenge, p, sizeof challenge);
        phase = PASSWORD;
        status = "VNC password";
        dirty = 1;
        break;
    case RESULT:
        p = take(4);
        if (!p) return 0;
        if (be32(p)) return -3;
        after_security();
        break;
    case INIT:
        p = take(24);
        if (!p) return 0;
        if (be32(p + 20) > 1048576 || !resize(be16(p), be16(p + 2))) return -1;
        skip_bytes = be32(p + 20);
        read_server_name = 1;
        name_len = 0;
        phase = SKIP;
        break;
    case MESSAGE:
        p = take(1);
        if (!p) return 0;
        switch (*p) {
        case 0: phase = UPDATE_HEADER; break;
        case 1: phase = PALETTE_HEADER; break;
        case 2: break; // Bell
        case 3: phase = TEXT_HEADER; break;
        default: return -1;
        }
        break;
    case UPDATE_HEADER:
        p = take(3);
        if (!p) return 0;
        rects = be16(p + 1);
        if (rects) phase = RECT;
        else { request_frame(); phase = MESSAGE; }
        break;
    case RECT: {
        p = take(12);
        if (!p) return 0;
        rx_x = be16(p); rx_y = be16(p + 2); rx_w = be16(p + 4); rx_h = be16(p + 6);
        uint32_t encoding = be32(p + 8);
        if (encoding == ENC_CURSOR) return start_cursor();
        if (encoding == ENC_SIZE) {
            if (rects != 1 || !resize(rx_w, rx_h)) return -1;
            finish_rect();
            break;
        }
        if (!pixel_rect(rx_x, rx_y, rx_w, rx_h, width, height)) return -1;
        switch (encoding) {
        case ENC_RAW: row = 0; phase = RAW; break;
        case ENC_COPY: phase = COPY; break;
        case ENC_RRE: phase = RRE_HEADER; break;
        case ENC_TRLE: case ENC_ZRLE:
            tile_x = tile_y = palette_size = 0;
            phase = encoding == ENC_TRLE ? TRLE : ZRLE_HEADER;
            break;
        default: return -1;
        }
        break;
    }
    case RAW:
        p = take(rx_w * 4);
        if (!p) return 0;
        memcpy(remote + (rx_y + row) * width + rx_x, p, rx_w * 4);
        if (++row == rx_h) finish_rect();
        break;
    case COPY: {
        p = take(4);
        if (!p) return 0;
        unsigned x = be16(p), y = be16(p + 2);
        if (!pixel_rect(x, y, rx_w, rx_h, width, height)) return -1;
        copy_remote(x, y);
        finish_rect();
        break;
    }
    case RRE_HEADER:
        p = take(8);
        if (!p) return 0;
        subrects = be32(p);
        if (subrects > MAX_PIXELS) return -1;
        fill_remote(rx_x, rx_y, rx_w, rx_h, color(p + 4));
        if (subrects) phase = RRE_SUBRECT;
        else finish_rect();
        return rx_w * rx_h > 65536 ? 2 : 1;
    case RRE_SUBRECT: {
        p = take(12);
        if (!p) return 0;
        unsigned x = be16(p + 4), y = be16(p + 6), w = be16(p + 8), h = be16(p + 10);
        if (!pixel_rect(x, y, w, h, rx_w, rx_h)) return -1;
        fill_remote(rx_x + x, rx_y + y, w, h, color(p));
        if (!--subrects) finish_rect();
        return w * h > 65536 ? 2 : 1;
    }
    case TRLE: {
        int used = decode_tile(rx + rx_start, rx + rx_end, 16);
        if (used <= 0) return used;
        rx_start += used;
        if (tile_y == rx_h) finish_rect();
        break;
    }
    case ZRLE_HEADER:
        p = take(4);
        if (!p) return 0;
        zr_remaining = be32(p);
        if (!zr_remaining || zr_remaining > ZR_MAX_BYTES) return -1;
        zr_plain_len = zr_flushed = 0;
        phase = ZRLE;
        break;
    case ZRLE:
        return zrle_data();
    case CURSOR_PIXELS: case CURSOR_MASK:
        return cursor_update();
    case TEXT_HEADER:
        p = take(7);
        if (!p) return 0;
        skip_bytes = be32(p + 3);
        if (skip_bytes > 1048576) return -1;
        phase = SKIP;
        break;
    case PALETTE_HEADER:
        p = take(5);
        if (!p) return 0;
        skip_bytes = be16(p + 3) * 6;
        phase = SKIP;
        break;
    case SKIP: {
        unsigned n = rx_end - rx_start;
        if (n > skip_bytes) n = skip_bytes;
        p = take(n);
        skip_bytes -= n;
        if (read_server_name) {
            for (unsigned i = 0; i < n && name_len < sizeof desktop - 1; ++i)
                desktop[name_len++] = p[i] >= 32 && p[i] <= 126 ? p[i] : '?';
        }
        if (!skip_bytes) {
            if (read_server_name) {
                desktop[name_len] = 0;
                read_server_name = 0;
                configure();
            } else phase = MESSAGE;
        } else if (!n) return 0;
        break;
    }
    default: return 0;
    }
    return 1;
}

static void connect_to(unsigned ip) {
    if (OS(NET_CONNECT, ip, port) < 0) {
        disconnected("Could not open a TCP connection");
        return;
    }
    phase = CONNECT;
    open = 1;
}

static void dial(uint64_t ticks) {
    unsigned n = 0;
    while (endpoint[n] && endpoint[n] != ':') {
        name[n] = endpoint[n];
        ++n;
    }
    name[n] = 0;
    port = 5900;
    if (endpoint[n] == ':') {
        port = 0;
        for (++n; endpoint[n]; ++n) {
            unsigned digit = (unsigned)endpoint[n] - '0';
            if (digit > 9 || port > (65535 - digit) / 10) { port = 0; break; }
            port = port * 10 + digit;
        }
    }
    if (!name[0] || !port) { disconnected("Enter a host or IPv4 address and optional port"); return; }
    deadline = ticks + 1500;
    status = "Connecting...";
    dirty = 1;
    security = 0;
    phase = DNS;
    long ip = resolve_start(name);
    if (ip < 0) disconnected("Could not resolve the server");
    else if (ip) connect_to(ip);
}

static void pump_network(uint64_t ticks) {
    // Password waits are local and can outlive the handshake timeout.
    if (phase == PROMPT || phase == PASSWORD) return;
    if (deadline && ticks >= deadline) { disconnected("Connection timed out"); return; }
    if (phase == DNS) {
        long ip = resolve_poll();
        if (ip < 0) disconnected("Could not resolve the server");
        else if (ip) { OS(NET_CLOSE_DNS, 0, 0); connect_to(ip); }
        return;
    }
    if (phase == CONNECT) {
        long connected = OS(NET_STATE, 0, 0);
        if (connected < 0) disconnected("Connection failed");
        else if (connected) phase = VERSION;
        return;
    }
    if (!flush() || !receive()) { disconnected("Connection closed"); return; }
    zr_budget = ZR_BUDGET;
    for (unsigned work = 0; work < 256 && tx_len <= sizeof tx - 64; ++work) {
        int r = protocol_step();
        if (r == 0 || r == 2) break;
        if (r == -2) { disconnected("Server offers no supported VNC authentication"); break; }
        if (r == -3) { disconnected("VNC authentication failed"); break; }
        if (r < 0) { disconnected("Unsupported or invalid framebuffer data"); break; }
    }
}

static uint32_t keysym(unsigned scan, unsigned ascii) {
    switch (scan) {
    case 1: return 0xff1b;
    case 0x0e: return 0xff08;
    case 0x0f: return 0xff09;
    case 0x1c: case 0x11c: return 0xff0d;
    case 0x1d: return 0xffe3;
    case 0x11d: return 0xffe4;
    case 0x2a: return 0xffe1;
    case 0x36: return 0xffe2;
    case 0x38: return 0xffe9;
    case 0x138: return 0xffea;
    case 0x3a: return 0xffe5;
    case 0x147: return 0xff50;
    case 0x148: return 0xff52;
    case 0x149: return 0xff55;
    case 0x14b: return 0xff51;
    case 0x14d: return 0xff53;
    case 0x14f: return 0xff57;
    case 0x150: return 0xff54;
    case 0x151: return 0xff56;
    case 0x152: return 0xff63;
    case 0x153: return 0xffff;
    case 0x157: return 0xffc8;
    case 0x158: return 0xffc9;
    }
    if (scan >= 0x3b && scan <= 0x44) return 0xffbe + scan - 0x3b;
    if (ascii >= 32 && ascii < 127) return ascii;
    if (ascii >= 1 && ascii <= 26) return 'a' - 1 + ascii;
    return 0;
}

static int key_input(unsigned key, uint64_t ticks) {
    unsigned raw = key >> 8, ascii = key & 255;
    unsigned scan = raw & 0x17f, down = !(raw & 128);
    if (phase == PROMPT || phase == PASSWORD) {
        if (!down) return 1;
        if (scan == 1) {
            if (phase == PROMPT) return 0;
            disconnected("Cancelled");
        } else if (scan == 0x1c || scan == 0x11c) {
            if (phase == PROMPT) dial(ticks);
            else {
                vnc_encrypt(challenge, pass);
                enqueue(challenge, sizeof challenge);
                wipe_pass();
                phase = RESULT;
                deadline = ticks + 1500;
                status = "Authenticating...";
            }
            dirty = 1;
        } else if (scan == 0xe) {
            if (phase == PASSWORD && pass_len) pass[--pass_len] = 0;
            if (phase == PROMPT && endpoint_len) endpoint[--endpoint_len] = 0;
            dirty = 1;
        } else if (ascii >= 32 && ascii <= 126) {
            if (phase == PASSWORD && pass_len < sizeof pass) pass[pass_len++] = ascii;
            if (phase == PROMPT && endpoint_len < sizeof endpoint - 1) endpoint[endpoint_len++] = ascii;
            dirty = 1;
        }
        return 1;
    }
    if (down && scan == 0x58) { disconnected("Disconnected"); return 1; }
    if (deadline) return 1;

    uint32_t symbol = keys_down[scan];
    if (down && !symbol) symbol = keysym(scan, ascii);
    if (symbol) {
        uint8_t message[8] = {4, down};
        put32(message + 4, symbol);
        enqueue(message, sizeof message);
        keys_down[scan] = down ? symbol : 0;
    }
    return 1;
}

static void send_pointer(unsigned mask, unsigned x, unsigned y) {
    uint8_t message[6] = {5, mask};
    put16(message + 2, x);
    put16(message + 4, y);
    enqueue(message, sizeof message);
}

static void pump_pointer(void) {
    uint64_t p = pointer_event();
    unsigned x = p & 65535, y = (p >> 16) & 65535, mask = (p >> 32) & 7;
    // The desktop orders right and middle in the opposite order from RFB.
    mask = (mask & 1) | ((mask & 2) << 1) | ((mask & 4) >> 1);
    if (x < view_x || x >= view_x + view_w || y < view_y || y >= view_y + view_h) {
        if (mouse_mask)
            send_pointer(0, mouse_x < width ? mouse_x : width - 1,
                         mouse_y < height ? mouse_y : height - 1);
        mouse_valid = mouse_mask = 0;
        return;
    }
    x = (x - view_x) * width / view_w;
    y = (y - view_y) * height / view_h;
    if (!mouse_valid || x != mouse_x || y != mouse_y || mask != mouse_mask)
        send_pointer(mask, x, y);
    mouse_valid = 1;
    mouse_mask = mask;
    mouse_x = x;
    mouse_y = y;
    long wheel = OS(SYS_SCROLL, 0, 0);
    for (unsigned n = 0; wheel && n < 4; ++n) {
        send_pointer(mask | (wheel < 0 ? 8 : 16), x, y);
        send_pointer(mask, x, y);
        wheel += wheel > 0 ? -1 : 1;
    }
}

static void render(void) {
    dirty = 0;
    for (unsigned y = 0; y < HEIGHT; ++y)
        for (unsigned x = 0; x < WIDTH; ++x)
            frame[y * WIDTH + x] = y < HEADER ? PANEL : BACK;
    draw_text(8, 9, TITLE, "VNC Viewer");
    if (!deadline && width) {
        draw_text(104, 9, INK, status);
        draw_text(520, 9, TITLE, "F12: close");
        for (unsigned y = 0; y < view_h; ++y) {
            const uint32_t *line = remote + (y * height / view_h) * width;
            uint32_t *dst = frame + (view_y + y) * WIDTH + view_x;
            if (view_w == width) memcpy(dst, line, view_w * 4);
            else for (unsigned x = 0; x < view_w; ++x) dst[x] = line[view_columns[x]];
        }
    } else {
        draw_text(8, 54, INK, status);
        if (phase == PROMPT) {
            draw_text(8, 80, TITLE, "Server");
            draw_text(78, 80, INK, endpoint);
            draw_text(8, 110, INK, "Enter to connect, Esc to close");
        } else if (phase == PASSWORD) {
            for (unsigned i = 0; i < pass_len; ++i) masked[i] = '*';
            masked[pass_len] = 0;
            draw_text(8, 80, INK, masked);
            draw_text(8, 110, INK, "Enter to authenticate, Esc to cancel");
        }
    }
    present_canvas();
}

int vnc_main(const char *argument) {
    status = "Enter a host or IPv4 address and optional port";
    while (endpoint_len < sizeof endpoint - 1 && argument[endpoint_len]) {
        endpoint[endpoint_len] = argument[endpoint_len];
        ++endpoint_len;
    }
    dirty = 1;
    if (endpoint_len) dial(clock_ticks());
    for (;;) {
        if (dirty) render();
        long idle = phase == PROMPT || phase == PASSWORD;
        long events = native_call(SYS_WAIT, 1, idle ? -1 : 2, 0, 0);
        if (events < 0) return 1;
        uint64_t ticks = clock_ticks();
        while (tx_len <= sizeof tx - 64) {
            unsigned key = key_event();
            if (!key) break;
            if (!key_input(key, ticks)) return 0;
        }
        pump_network(ticks);
        if (width && !deadline && tx_len <= sizeof tx - 54) pump_pointer();
    }
}
