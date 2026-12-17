#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "raster-image.h"

enum {
    WIDTH = 640, VIDEO_HEIGHT = 320, PANEL_HEIGHT = 55, HEIGHT = VIDEO_HEIGHT + PANEL_HEIGHT,
    STRIPE_PIXELS = 32768, FULL_MAX_WIDTH = 4096, JPEG_PREVIEW_PIXELS = 1024*768,
    SYS_OPEN = 4, SYS_READ = 5, SYS_CLOSE = 6, SYS_SEEK = 7, SYS_STAT = 8,
    SYS_WAIT = 15, EVENT_KEY = 1, EVENT_POINTER = 2, EVENT_AUX_POINTER = 4,
    EVENT_SCROLL = 8, EVENT_CLOSE = 16,
    BUTTON_LEFT = 1, BUTTON_MIDDLE = 4, PRESS_LEFT = 0x100, PRESS_MIDDLE = 0x400,
    SYSTEM_FULLSCREEN = 28, SYSTEM_POINTER_SCROLL = 50,
    FULLSCREEN_ACQUIRE = 0, FULLSCREEN_PRESENT = 2, FULLSCREEN_RELEASE = 3,
    SEEK_END = 2, TICKS_PER_SECOND = 100
};

extern long native_call(long, long, long, long, long);
extern uint64_t clock_ticks(void);
extern unsigned key_event(void);
extern int open_file_dialog(void), fplay_picker_pending(void);
extern uint64_t fplay_pointer(unsigned), fplay_geometry(void);
extern unsigned fplay_acquire_native(void);
extern long fplay_upload(const unsigned *, unsigned, unsigned);
extern const char *fplay_picker(void);
extern void draw_text(unsigned, unsigned, unsigned, const char *);
extern void present(unsigned, unsigned);
extern unsigned frame[WIDTH * HEIGHT] __attribute__((visibility("hidden")));
extern void *memset(void *, int, size_t);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

#include "avi.c"
#include "mov.c"

static struct avi movie;
static int fd;
static size_t media_bytes;
static unsigned current, anchor, playing, space_held, enter_held, mute_held, middle_held;
static unsigned full_width, full_height, dragging, drag_resume;
static unsigned stripe[STRIPE_PIXELS];
static unsigned source_columns[FULL_MAX_WIDTH];
static uint64_t anchor_time;
static char filename[77];
static const char *notice;

static unsigned min(unsigned a, unsigned b) { return a < b ? a : b; }

static uint64_t frame_time(unsigned index) {
    return movie.scale ? (uint64_t)index*movie.scale : movie.frames[index].time;
}

static unsigned time_frame(uint64_t time) {
    if (movie.scale) return time >= movie.duration ? movie.count-1 : time/movie.scale;
    unsigned low = 0, high = movie.count;
    while (low+1 < high) {
        unsigned mid = (low+high)/2;
        if (movie.frames[mid].time <= time) low = mid;
        else high = mid;
    }
    return low;
}

#include "mp3.c"
#include "aac.c"
#include "pcm.c"
#include "yuv.c"
#include "avc.c"

static void rect(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color) {
    for (unsigned row = y; row < y+h; ++row)
        for (unsigned col = x; col < x+w; ++col)
            frame[row*WIDTH+col] = color;
}

#include "transport.c"

static void show_notice(void) {
    rect(0, 0, WIDTH, VIDEO_HEIGHT, 0x10171f);
    draw_text(18, 18, 0xe9edf2, "Fplay Video");
    draw_text(18, 43, 0xacbccd, notice);
    draw_text(18, 66, 0xacbccd, "Space pauses  |  Left / Right seek  |  Enter fullscreen");
    draw_text(18, 89, 0xacbccd, "Code from FAAD2 is copyright (c) Nero AG, www.nero.com");
    show_controls();
}

struct picture {
    const unsigned char *packet;
    const unsigned *decoded;
    unsigned width, height;
};

static void render_rows(const struct picture *picture, unsigned *dest,
                        unsigned width, unsigned height, unsigned first, unsigned rows) {
    unsigned w = width, h = movie.height * width / movie.width;
    if (h > height) {
        h = height;
        w = movie.width * height / movie.height;
    }
    if (!w) w = 1;
    if (!h) h = 1;
    unsigned left = (width-w)/2, top = (height-h)/2;
    unsigned pixel_bytes = movie.video_codec == VIDEO_RGB ? movie.bytes_per_pixel : 1;
    for (unsigned x = 0; x < w; ++x)
        source_columns[x] = (x*picture->width/w)*pixel_bytes;
    memset(dest, 0, width*rows*sizeof *dest);
    for (unsigned y = 0; y < rows; ++y) {
        unsigned relative_y = first+y-top;
        if (relative_y >= h) continue;
        unsigned row = relative_y*picture->height/h;
        unsigned *output = dest + y*width + left;
        if (picture->decoded) {
            const unsigned *pixels = picture->decoded + row*picture->width;
            for (unsigned x = 0; x < w; ++x) output[x] = pixels[source_columns[x]];
        } else if (movie.video_codec == VIDEO_RGB) {
            if (!movie.top_down) row = picture->height-1-row;
            const unsigned char *input = picture->packet + row*movie.stride;
            for (unsigned x = 0; x < w; ++x) {
                const unsigned char *pixel = input + source_columns[x];
                if (movie.rgb_order) {
                    pixel += movie.bytes_per_pixel == 4;  /* QuickTime 32-bit raw is ARGB. */
                    output[x] = FOURCC(pixel[2], pixel[1], pixel[0], 0);
                } else output[x] = FOURCC(pixel[0], pixel[1], pixel[2], 0);
            }
        } else if (movie.video_codec == VIDEO_AVC) {
            avc_render_row(row, output, w);
        } else render_yuv_row(picture->packet, row, output, w);
    }
}

static int full_present(const struct picture *picture) {
    unsigned rows = STRIPE_PIXELS / full_width;
    for (unsigned first = 0; first < full_height; first += rows) {
        unsigned count = min(full_height-first, rows);
        render_rows(picture, stripe, full_width, full_height, first, count);
        if (fplay_upload(stripe, first, count)) return 0;
    }
    return !OS(13, SYSTEM_FULLSCREEN, FULLSCREEN_PRESENT, 0, 0);
}

static void release_fullscreen(void) {
    if (full_width) OS(13, SYSTEM_FULLSCREEN, FULLSCREEN_RELEASE, 0, 0);
    full_width = full_height = 0;
}

static int load_picture(struct picture *picture) {
    if (movie.video_codec == VIDEO_AVC) return avc_picture(current);
    const struct avi_frame *entry = &movie.frames[current];
    size_t preserve = media_bytes + entry->size;
    long base = k64_image_resize(preserve);
    if (base < 0) return 0;
    unsigned char *packet = (unsigned char *)base + media_bytes;
    if (!read_at(fd, entry->offset, packet, entry->size)) return 0;
    picture->packet = packet;
    if (movie.video_codec == VIDEO_MJPEG) {
        struct k64_jpeg_thumbnail jpeg;
        /* Keep enough detail for fullscreen and a possible fall back to the window. */
        if (k64_jpeg_preview(fd, entry->size, packet, &jpeg, preserve, JPEG_PREVIEW_PIXELS) ||
            jpeg.source_width != movie.width || jpeg.source_height != movie.height) return 0;
        picture->decoded = jpeg.image.pixels;
        picture->width = jpeg.image.width;
        picture->height = jpeg.image.height;
    }
    return 1;
}

static int show_frame(void) {
    struct picture picture = {NULL, NULL, movie.width, movie.height};
    if (!load_picture(&picture)) return 0;
    if (full_width) {
        if (full_present(&picture)) return 1;
        release_fullscreen();
    }
    render_rows(&picture, frame, WIDTH, VIDEO_HEIGHT, 0, VIDEO_HEIGHT);
    show_controls();
    return 1;
}

static void close_movie(void) {
    release_fullscreen();
    audio_stop();
    if (fd >= 0) OS(SYS_CLOSE, fd, 0, 0, 0);
    fd = -1;
    playing = current = dragging = 0;
    media_bytes = AVI_INDEX_BYTES;
    memset(&movie, 0, sizeof movie);
    memset(&avc, 0, sizeof avc);
    aac_heap = NULL;
    aac_handle = NULL;
    aac_reset();
    k64_image_resize(0);
}

static void draw_current(void) {
    if (show_frame()) return;
    close_movie();
    notice = "Could not decode this video frame.";
    show_notice();
}

static void start_at(unsigned index, unsigned resume) {
    if (!movie.count) return;
    current = anchor = index;
    playing = resume;
    audio_seek(index);
    anchor_time = clock_ticks();
    draw_current();
}

static void open_movie(const char *path) {
    close_movie();
    fd = OS(SYS_OPEN, path, 0, 0, 0);
    if (fd < 0) {
        notice = "Could not open this file.";
        show_notice();
        return;
    }
    long size = OS(SYS_SEEK, fd, 0, SEEK_END, 0);
    long address = k64_image_resize(AVI_INDEX_BYTES);
    if (address >= 0) {
        movie.frames = (struct avi_frame *)address;
        movie.audio = (struct avi_audio_packet *)(address+AVI_VIDEO_INDEX_BYTES);
    }
    unsigned char signature[4];
    int is_avi = size >= 4 && movie.frames && read_at(fd, 0, signature, sizeof signature) &&
                 le32(signature) == FOURCC('R','I','F','F');
    if (size < 8 || !movie.frames ||
        !(is_avi ? load_avi(fd, size, &movie) : load_mov(fd, size, &movie))) {
        close_movie();
        notice = is_avi ? "Unsupported or damaged AVI. Use MJPEG, RGB or YUV video."
                        : "Unsupported or damaged MOV/MP4. Use H.264 Baseline, JPEG, RGB or 2vuy.";
        show_notice();
        return;
    }
    if (is_avi) movie.duration = (uint64_t)movie.count*movie.scale;
    if (movie.audio_count && movie.audio_codec == AUDIO_MP3 && !mp3_prepare())
        movie.audio_count = 0;
    if (movie.audio_count && movie.audio_codec == AUDIO_AAC && !aac_prepare())
        movie.audio_count = 0;
    const char *name = path;
    for (const char *scan = path; *scan; ++scan)
        if (*scan == '/') name = scan+1;
    unsigned n = 0;
    while (name[n] && n+1 < sizeof filename) { filename[n] = name[n]; ++n; }
    filename[n] = 0;
    OS(13, 35, filename, n < 63 ? n : 63, 0);
    start_at(0, 1);
}

static void toggle(void) {
    if (!movie.count) return;
    if (!playing && current+1 == movie.count) {
        start_at(0, 1);
        return;
    }
    playing ^= 1;
    anchor = current;
    anchor_time = clock_ticks();
    audio_seek(current);
    show_controls();
}

static void seek_relative(int ahead) {
    if (!movie.count) return;
    uint64_t distance = (uint64_t)movie.rate*5, at = frame_time(current);
    start_at(time_frame(ahead ? at+distance : at > distance ? at-distance : 0), playing);
}

static void toggle_fullscreen(void) {
    if (!movie.count || dragging) return;
    if (full_width) {
        release_fullscreen();
    } else {
        unsigned size = fplay_acquire_native();
        if (!size) {
            if (OS(13, SYSTEM_FULLSCREEN, FULLSCREEN_ACQUIRE, 0, 0)) return;
            size = 1024 | 768<<16;
        }
        full_width = size & 65535;
        full_height = size >> 16;
    }
    draw_current();
}

static void choose_file(void) {
    if (full_width) toggle_fullscreen();
    open_file_dialog();
}

static void set_volume(int value) {
    volume = value < 0 ? 0 : min(value, 10);
    mute = 0;
    show_controls();
}

static void preview_seek(int x) {
    unsigned previous = current;
    current = position_on_track(x);
    if (previous != current) draw_current();
    else show_controls();
}

static void track_drag(uint64_t pointer) {
    uint64_t geometry = fplay_geometry();
    unsigned width = (uint16_t)(geometry >> 32);
    if ((int32_t)pointer >= 0 && width) {
        int x = (int)(uint16_t)pointer - (int)(uint16_t)geometry;
        unsigned index = position_on_track(x*WIDTH/(int)width);
        if (index != current) {
            current = index;
            draw_current();
        }
    }
    if (dragging && (!(pointer >> 32 & BUTTON_LEFT) || !width)) {
        dragging = 0;
        playing = drag_resume;
        anchor = current;
        anchor_time = clock_ticks();
        audio_seek(current);
        show_controls();
    }
}

static void pointer_press(void) {
    uint64_t pointer = fplay_pointer(1);
    unsigned flags = pointer >> 32;
    if ((int32_t)pointer < 0) return;
    if (flags & PRESS_MIDDLE) {
        middle_held = 1;
        toggle_fullscreen();
        return;
    }
    if (!(flags & PRESS_LEFT)) return;
    unsigned x = (uint16_t)pointer, y = (uint32_t)pointer >> 16;
    if (y < VIDEO_HEIGHT) toggle();
    else if (movie.count && y >= PROGRESS_Y && y < PROGRESS_Y+PROGRESS_H &&
             x >= PROGRESS_X && x < PROGRESS_X+PROGRESS_W) {
        drag_resume = playing;
        dragging = 1;
        playing = 0;
        audio_stop();
        preview_seek(x);
    } else if (x >= PLAY_X && x < PLAY_X+32 && y >= PLAY_Y && y < PLAY_Y+32) toggle();
    else if (x >= STOP_X && x < STOP_X+24 && y >= STOP_Y && y < STOP_Y+24) start_at(0, 0);
    else if (x >= VOLUME_X && x < VOLUME_X+VOLUME_TRACK+12 && y >= VOLUME_Y && y < VOLUME_Y+11)
        set_volume(((int)x-VOLUME_X-6)*10/VOLUME_TRACK);
    else if (x >= FULL_X && x < FULL_X+18 && y >= VIDEO_HEIGHT+24 && y < VIDEO_HEIGHT+42)
        toggle_fullscreen();
    else if (x >= OPEN_X && x < OPEN_X+32 && y >= VIDEO_HEIGHT+25 && y < VIDEO_HEIGHT+41)
        choose_file();
}

void fplay_main(const char *path) {
    fd = -1;
    volume = 10;
    notice = "Open an AVI or MOV file  |  O or F2";
    if (path && *path) open_movie(path);
    else show_notice();
    for (;;) {
        long wait = playing || dragging || full_width ? 1 : fplay_picker_pending() ? 5 : -1;
        long events = OS(SYS_WAIT, EVENT_KEY|EVENT_POINTER|EVENT_AUX_POINTER|EVENT_SCROLL|EVENT_CLOSE,
                         wait, 0, 0);
        if (events < 0) break;
        if (events & EVENT_CLOSE) break;
        if (events & EVENT_KEY) {
            unsigned scan = key_event() >> 8;
            if (scan == 1) {
                if (!full_width) break;
                toggle_fullscreen();
            }
            if (scan == 0x39 && !space_held) { space_held = 1; toggle(); }
            if (scan == 0xb9) space_held = 0;
            if (scan == 0x122) toggle();      /* Consumer Play/Pause */
            if (scan == 0x124) start_at(0, 0); /* Consumer Stop */
            if (scan == 0x14b || scan == 0x14d) seek_relative(scan == 0x14d);
            if (scan == 0x148) set_volume(volume+1);
            if (scan == 0x150) set_volume((int)volume-1);
            if (scan == 0x32 && !mute_held) { mute_held = 1; mute ^= 1; show_controls(); }
            if (scan == 0xb2) mute_held = 0;
            if (scan == 0x1c && !enter_held) { enter_held = 1; toggle_fullscreen(); }
            if (scan == 0x9c) enter_held = 0;
            if (scan == 0x18 || scan == 0x3c) choose_file();
        }
        if (full_width) {
            unsigned held = (fplay_pointer(0) >> 32 & BUTTON_MIDDLE) != 0;
            if (held && !middle_held) toggle_fullscreen();
            middle_held = held;
        } else if (dragging) {
            track_drag(fplay_pointer(0));
        } else if (events & (EVENT_POINTER|EVENT_AUX_POINTER)) {
            pointer_press();
        }
        if (events & EVENT_SCROLL) {
            long steps = OS(13, SYSTEM_POINTER_SCROLL, 0, 0, 0);
            if (steps) set_volume((int)volume-steps);
        }
        const char *picked = fplay_picker();
        if (picked) open_movie(picked);
        if (!playing) continue;
        uint64_t elapsed = clock_ticks()-anchor_time;
        audio_pump(elapsed);
        uint64_t at = frame_time(anchor) + elapsed*movie.rate/TICKS_PER_SECOND;
        if (at >= movie.duration) {
            if (current+1 != movie.count) start_at(movie.count-1, 0);
            playing = 0;
            show_controls();
            continue;
        }
        unsigned target = time_frame(at);
        if (target != current) {
            current = target;
            draw_current();
        }
    }
    close_movie();
}
