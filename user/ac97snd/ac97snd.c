/* Native AC97snd player using minimp3 and libxm. */
#include <stdint.h>
#include <limits.h>
#define MINIMP3_NO_SIMD
#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"

#define XM_VERBOSE 0
#define XM_LINEAR_INTERPOLATION 1
#define XM_RAMPING 1
#define XM_LIBXM_DELTA_SAMPLES 1
#define XM_STRINGS 0
#define XM_TIMING_FUNCTIONS 0
#define XM_MUTING_FUNCTIONS 0
#define XM_SAMPLE_RATE 48000
#define XM_MICROSTEP_BITS 12
#define XM_PANNING_TYPE 8
#define XM_LOOPING_TYPE 2
#define XM_DISABLED_EFFECTS 0ULL
#define XM_DISABLED_VOLUME_EFFECTS 0ULL
#define XM_DISABLED_FEATURES 0ULL
#include "libxm/load.c"
#include "libxm/play.c"
#include "libxm/xm.c"

extern long native_call(long, long, long, long, long);
extern long key_event(void);
extern long click_event(void);
extern void present(int, int);
extern void draw_text(int, int, unsigned, const char *);
extern void open_file_dialog(void);
extern const char *picked_file(void);
extern long picker_process(void);
extern long create_pipe(long sockets[2]);
extern long pipe_io(long operation, long handle, void *buffer, unsigned count);
extern unsigned pixels[] __attribute__((visibility("hidden")));

enum { WIDTH = 480, PLAYER_HEIGHT = 128, PLAYLIST_HEIGHT = 360, PATH_BYTES = 4096, TRACKS = 96 };
enum { INPUT_BYTES = 16384, MP3_SYNC_TAIL = 6916, OUTPUT_FRAMES = 1024, PCM_RATE = XM_SAMPLE_RATE };
enum { XM_HEAP_BYTES = 64 * 1024 * 1024 };
enum { BACK = 0x182532, PANEL = 0x263b4c, SELECTED = 0x365672,
       INK = 0xe9edf2, GREEN = 0xa0ffa0, MUTED = 0xacbccd };
enum { NONE, MP3, WAVE, XM };
enum { STOPPED, PLAYING, PAUSED, DRAINING };
enum { PLAY, PAUSE, STOP, PREVIOUS, NEXT, QUIET, LOUD, BALANCE_LEFT, BALANCE_RIGHT, TOGGLE, NO_ACTION };
enum { BALANCE_LIMIT = 100 };
enum { WAIT_KEY = 1, WAIT_CLICK = 2, WAIT_WHEEL = 8, WAIT_CLOSE = 16,
       WAIT_PIPE = 128, WAIT_CHILD = 256 };

#define OS(n,a,b,c,d) native_call((n), (long)(a), (long)(b), (long)(c), (long)(d))
static char playlist[TRACKS][PATH_BYTES];
static unsigned tracks, selected, playlist_version;
static int repeat_playlist, hidden, playlist_dirty;
static int balance, balance_gain;
static long playlist_input, playlist_output;
static const char *message;
static long fd;
static unsigned track_format, mode;
static uint64_t data_begin, data_end, stream_pos;
static unsigned rate, wave_channels, wave_bits;
static unsigned input_start, input_end;
static int16_t decoded[MINIMP3_MAX_SAMPLES_PER_FRAME];
static unsigned decoded_position, decoded_total, decoded_channels;
static int16_t output[OUTPUT_FRAMES * 2];
static int16_t balanced_output[OUTPUT_FRAMES * 2];
static unsigned output_total;
static unsigned phase;
static int last_left, last_right, have_last;
static mp3dec_t decoder;
static uint8_t input[INPUT_BYTES];
static char *xm_memory;
static xm_context_t *module;
static float xm_samples[OUTPUT_FRAMES * 2];

static unsigned length(const char *s) {
    unsigned n = 0;
    while (s[n]) ++n;
    return n;
}

static unsigned lowercase(unsigned c) {
    return c >= 'A' && c <= 'Z' ? c + 32 : c;
}

static int extension(const char *file, const char *suffix) {
    unsigned len = length(file), ext = length(suffix);
    if (len < ext) return 0;
    file += len - ext;
    while (*suffix)
        if (lowercase(*file++) != (unsigned)*suffix++) return 0;
    return 1;
}

static unsigned le16(const uint8_t *p) {
    return p[0] | p[1] << 8;
}

static uint32_t le32(const uint8_t *p) {
    return le16(p) | (uint32_t)le16(p + 2) << 16;
}

static int read_at(uint64_t position, void *dst, unsigned count) {
    return OS(7, fd, position, 0, 0) == (long)position &&
           OS(5, fd, dst, count, 0) == count;
}

static int load_module(unsigned size) {
    if (size < 60 || size >= XM_HEAP_BYTES) return 0;
    unsigned file_bytes = (size + 15) & ~15u;
    long heap = OS(13, 57, file_bytes, 0, 0);
    if (heap <= 0) return 0;
    xm_memory = (char *)heap;
    for (unsigned offset = 0; offset < size;) {
        unsigned count = size - offset;
        if (count > INPUT_BYTES) count = INPUT_BYTES;
        if (!read_at(offset, xm_memory + offset, count)) return 0;
        offset += count;
    }
    xm_prescan_data_t prescan;
    if (memcmp(xm_memory, "Extended Module: ", 17) ||
        !xm_prescan_module(xm_memory, size, &prescan)) return 0;
    unsigned context_bytes = xm_size_for_context(&prescan);
    if (context_bytes > XM_HEAP_BYTES - file_bytes ||
        OS(13, 57, file_bytes + context_bytes, 0, 0) != heap) return 0;
    module = xm_create_context(xm_memory + file_bytes, &prescan, xm_memory, size);
    xm_set_max_loop_count(module, 1);
    return 1;
}

static int wave_header(uint64_t size) {
    uint8_t head[16];
    if (size < 12 || !read_at(0, head, 12) || le32(head) != 0x46464952 ||
        le32(head + 8) != 0x45564157) return 0; /* RIFF WAVE */
    uint64_t end = 8UL + le32(head + 4);
    if (end > size) return 0;
    int have_format = 0;
    for (uint64_t pos = 12; pos + 8 <= end;) {
        if (!read_at(pos, head, 8)) return 0;
        unsigned kind = le32(head), bytes = le32(head + 4);
        pos += 8;
        if ((uint64_t)bytes + (bytes & 1) > end - pos) return 0;
        if (kind == 0x20746d66) { /* fmt */
            if (bytes < 16 || !read_at(pos, head, 16) || le16(head) != 1) return 0;
            wave_channels = le16(head + 2);
            rate = le32(head + 4);
            wave_bits = le16(head + 14);
            if ((wave_channels != 1 && wave_channels != 2) ||
                (wave_bits != 8 && wave_bits != 16) || rate < 8000 || rate > PCM_RATE ||
                le16(head + 12) != wave_channels * (wave_bits / 8)) return 0;
            have_format = 1;
        } else if (kind == 0x61746164 && have_format) { /* data */
            unsigned stride = wave_channels * (wave_bits / 8);
            if (!bytes || bytes % stride) return 0;
            data_begin = pos;
            data_end = pos + bytes;
            return 1;
        }
        pos += (uint64_t)bytes + (bytes & 1);
    }
    return 0;
}

static void close_track(void) {
    OS(13, 81, 0, 0, 0);
    if (fd >= 0) OS(6, fd, 0, 0, 0);
    fd = -1;
    if (xm_memory) OS(13, 57, 0, 0, 0);
    xm_memory = 0;
    module = 0;
    track_format = NONE;
    mode = STOPPED;
}

static void reset_decoder(uint64_t position) {
    OS(13, 81, 0, 0, 0);
    stream_pos = position;
    input_start = input_end = 0;
    decoded_total = decoded_position = output_total = 0;
    phase = have_last = 0;
    mp3dec_init(&decoder);
    if (module) xm_reset_context(module);
}

static int start_track(unsigned index) {
    close_track();
    if (index >= tracks) return 0;
    selected = index;
    playlist_dirty = 1;
    const char *file = playlist[index];
    fd = OS(4, file, 0, 0, 0);
    if (fd < 0) {
        message = "Could not open this track.";
        return 0;
    }
    long size = OS(7, fd, 0, 2, 0);
    data_begin = 0;
    data_end = size < 0 ? 0 : (uint64_t)size;
    if (size > 0 && extension(file, ".wav")) {
        if (wave_header(size)) track_format = WAVE;
    } else if (size > 0 && size < XM_HEAP_BYTES && extension(file, ".xm")) {
        if (load_module((unsigned)size)) track_format = XM;
    } else if (size > 0 && (extension(file, ".mp3") || extension(file, ".mp2"))) {
        track_format = MP3;
        rate = 0;
        uint8_t tail[3];
        if (size >= 128 && read_at(size - 128, tail, 3) &&
            tail[0] == 'T' && tail[1] == 'A' && tail[2] == 'G')
            data_end -= 128;
    }
    if (track_format == NONE) {
        close_track();
        message = "Unsupported or damaged audio file.";
        return 0;
    }
    reset_decoder(data_begin);
    mode = PLAYING;
    message = 0;
    return 1;
}

static void add_track(const char *list, char *line, unsigned count) {
    while (count && (line[count - 1] == ' ' || line[count - 1] == '\t')) --count;
    unsigned skip = 0;
    while (skip < count && (line[skip] == ' ' || line[skip] == '\t')) ++skip;
    if (skip == count || line[skip] == '#' || tracks == TRACKS) return;
    unsigned prefix = 0;
    if (line[skip] != '/' && !(count - skip > 2 && line[skip + 1] == ':' && line[skip + 2] == '/'))
        for (unsigned i = 0; list[i]; ++i)
            if (list[i] == '/') prefix = i + 1;
    unsigned total = prefix + count - skip;
    if (total >= PATH_BYTES) return;
    char *out = playlist[tracks];
    for (unsigned i = 0; i < prefix; ++i) out[i] = list[i];
    while (skip < count) {
        char c = line[skip++];
        if ((unsigned char)c < 32) return;
        out[prefix++] = c == '\\' ? '/' : c;
    }
    out[prefix] = 0;
    ++tracks;
}

#include "listplay-path.c"

static void load_playlist(const char *path, int standalone) {
    close_track();
    tracks = selected = 0;
    ++playlist_version;
    playlist_dirty = 1;
    message = 0;
    if (!path || !*path) return;
    int m3u = extension(path, ".m3u") || extension(path, ".m3u8");
    if (!standalone && !m3u) {
        unsigned n = length(path);
        if (n < PATH_BYTES) {
            memcpy(playlist[0], path, n + 1);
            tracks = 1;
        }
    } else {
        long list = OS(4, path, 0, 0, 0);
        if (list < 0) { message = "Could not open the playlist."; return; }
        char line[PATH_BYTES];
        unsigned count = 0;
        int first = 1, legacy = standalone && !m3u;
        long n = 0;
        while (tracks < TRACKS && (n = OS(5, list, input, sizeof(input), 0)) > 0) {
            unsigned i = first && n >= 3 && input[0] == 239 &&
                         input[1] == 187 && input[2] == 191 ? 3 : 0;
            if (i) legacy = 0;
            first = 0;
            for (; tracks < TRACKS && i < (unsigned)n; ++i) {
                unsigned c = input[i];
                if (c == '\r' || c == '\n') {
                    if (standalone) add_listplay_track(path, line, count, legacy);
                    else if (count < PATH_BYTES) add_track(path, line, count);
                    count = 0;
                } else if (count < PATH_BYTES) {
                    line[count++] = c;
                }
            }
        }
        OS(6, list, 0, 0, 0);
        if (n < 0) {
            tracks = 0;
            message = "Could not read the playlist.";
            return;
        }
        if (standalone) add_listplay_track(path, line, count, legacy);
        else if (count < PATH_BYTES) add_track(path, line, count);
    }
    if (!tracks) { message = "No playable entries."; return; }
    if (!standalone) start_track(0);
}

static int refill(void) {
    unsigned left = input_end - input_start;
    if (input_start) memmove(input, input + input_start, left);
    input_start = 0;
    uint64_t available = data_end - stream_pos - left;
    unsigned count = sizeof(input) - left;
    if (count > available) count = available;
    if (count && !read_at(stream_pos + left, input + left, count)) return 0;
    input_end = left + count;
    return 1;
}

static void advance_input(unsigned count) {
    input_start += count;
    stream_pos += count;
}

static int next_frame(void) {
    decoded_position = decoded_total = 0;
    if (input_end - input_start < 8192 && !refill()) return -1;
    unsigned remaining = input_end - input_start;
    if (!remaining) return 0;
    if (track_format == WAVE) {
        unsigned stride = wave_channels * (wave_bits / 8);
        unsigned frames = remaining / stride;
        if (frames > 1152) frames = 1152;
        if (!frames) return -1;
        const uint8_t *p = input + input_start;
        for (unsigned i = 0; i < frames * wave_channels; ++i) {
            decoded[i] = wave_bits == 16 ? (int16_t)le16(p) : ((int)*p - 128) * 256;
            p += wave_bits / 8;
        }
        decoded_channels = wave_channels;
        decoded_total = frames;
        advance_input(frames * stride);
    } else {
        mp3dec_frame_info_t frame = {0};
        int samples = mp3dec_decode_frame(&decoder, input + input_start, remaining, decoded, &frame);
        if (frame.frame_bytes <= 0 || (unsigned)frame.frame_bytes > remaining ||
            (!samples && (unsigned)frame.frame_bytes == remaining &&
             remaining < data_end - stream_pos)) {
            /* Retain enough bytes for a partial sync candidate, including
             * the lookahead for free-track_format MPEG frames. */
            advance_input(remaining == data_end - stream_pos ? remaining : remaining - MP3_SYNC_TAIL);
            return 1;
        }
        advance_input(frame.frame_bytes);
        if (samples <= 0) return 1;
        if (frame.hz < 8000 || frame.hz > PCM_RATE ||
            (frame.channels != 1 && frame.channels != 2) || samples > 1152) return -1;
        if (rate != (unsigned)frame.hz) {
            have_last = 0;
            rate = frame.hz;
        }
        decoded_channels = frame.channels;
        decoded_total = samples;
    }
    return 1;
}

static void emit_sample(int left, int right) {
    output[2 * output_total] = left;
    output[2 * output_total + 1] = right;
    ++output_total;
}

static void resample(void) {
    while (decoded_position < decoded_total && output_total <= OUTPUT_FRAMES - 6) {
        unsigned i = decoded_position++ * decoded_channels;
        int left = decoded[i], right = decoded_channels == 2 ? decoded[i + 1] : left;
        if (!have_last) {
            emit_sample(left, right);
            phase = rate;
            have_last = 1;
        } else {
            while (phase <= PCM_RATE) {
                emit_sample(last_left + (int64_t)(left - last_left) * phase / PCM_RATE,
                     last_right + (int64_t)(right - last_right) * phase / PCM_RATE);
                phase += rate;
            }
            phase -= PCM_RATE;
        }
        last_left = left;
        last_right = right;
    }
}

static void seek_track(unsigned step) {
    if (fd < 0 || !track_format) return;
    if (module) {
        unsigned orders = xm_get_module_length(module);
        unsigned order = orders * step / 1000;
        if (order >= orders) order = orders - 1;
        reset_decoder(0);
        xm_seek(module, (uint8_t)order, 0, 0);
        if (mode == DRAINING) mode = PLAYING;
        return;
    }
    uint64_t bytes = data_end - data_begin;
    uint64_t offset = bytes * step / 1000;
    if (track_format == WAVE) {
        unsigned stride = wave_channels * (wave_bits / 8);
        offset -= offset % stride;
    }
    reset_decoder(data_begin + offset);
    if (mode == DRAINING) mode = PLAYING;
}

static int fill_module_output(void) {
    if (!output_total && !xm_get_loop_count(module)) {
        xm_generate_samples(module, xm_samples, OUTPUT_FRAMES);
        for (unsigned i = 0; i < OUTPUT_FRAMES * 2; ++i) {
            float sample = xm_samples[i] * 32768.0f;
            if (sample > 32767.0f) sample = 32767.0f;
            if (sample < -32768.0f) sample = -32768.0f;
            output[i] = (int16_t)sample;
        }
        output_total = OUTPUT_FRAMES;
    }
    return xm_get_loop_count(module) != 0;
}

static const int16_t *pcm_output(void) {
    if (!balance) return output;
    unsigned channel = balance < 0; /* Attenuate the channel opposite the balance. */
    for (unsigned i = 0; i < output_total * 2; i += 2) {
        balanced_output[i + channel] = (int32_t)output[i + channel] * balance_gain / 32768;
        balanced_output[i + (channel ^ 1)] = output[i + (channel ^ 1)];
    }
    return balanced_output;
}

static void pump_playback(void) {
    if (mode != PLAYING && mode != DRAINING) return;
    long pending = OS(13, 62, 0, 0, 0);
    if (pending == -12) return; /* another process owns the device */
    if (pending < 0) {
        close_track();
        message = "PCM output is unavailable.";
        return;
    }
    if (mode == DRAINING) {
        if (pending) return;
        if (hidden) mode = STOPPED;
        else if (selected + 1 < tracks) start_track(selected + 1);
        else if (repeat_playlist) start_track(0);
        else mode = STOPPED;
        return;
    }
    if (pending >= 2) return;
    int eos = module ? fill_module_output() : 0;
    for (unsigned rounds = 0; !module && output_total <= OUTPUT_FRAMES - 6 && rounds < 16; ++rounds) {
        if (decoded_position == decoded_total) {
            int result = next_frame();
            if (result < 0) {
                close_track();
                message = "Could not read this audio track.";
                return;
            }
            if (!result) { eos = 1; break; }
        }
        resample();
    }
    if (output_total) {
        unsigned bytes = output_total * 4;
        long written = OS(13, 61, pcm_output(), bytes, 2);
        if (written == -12) return;
        if (written != bytes) {
            close_track();
            message = "Could not send samples to the audio device.";
            return;
        }
        output_total = 0;
    }
    if (eos) {
        if (track_format == MP3 && !rate) {
            close_track();
            message = "No decodable MPEG audio frames.";
        } else {
            mode = DRAINING;
        }
    }
}

static const char *name(const char *path) {
    const char *base = path;
    for (; *path; ++path) if (*path == '/') base = path + 1;
    return base;
}

static void box(unsigned x, unsigned y, unsigned w, unsigned h, unsigned ink) {
    for (unsigned row = 0; row < h; ++row)
        for (unsigned col = 0; col < w; ++col)
            pixels[(y + row) * WIDTH + x + col] = ink;
}

static unsigned progress(void) {
    if (module) {
        if (xm_get_loop_count(module)) return 1000;
        uint8_t order, pattern, row;
        xm_get_position(module, &order, &pattern, &row, 0);
        unsigned rows = xm_get_number_of_rows(module, pattern);
        if (row >= rows) row = 0;
        return ((unsigned)order * rows + row) * 1000 / (xm_get_module_length(module) * rows);
    }
    if (!track_format || data_end == data_begin) return 0;
    return (stream_pos - data_begin) * 1000 / (data_end - data_begin);
}

static void draw(void) {
    static const char controls[][7] = {"Play","Pause","Stop","<<",">>","Vol-","Vol+"};
    box(0, 0, WIDTH, PLAYER_HEIGHT, BACK);
    for (unsigned i = 0; i < 7; ++i) {
        box(8 + 66 * i, 8, 62, 22, PANEL);
        draw_text(14 + 66 * i, 11, GREEN, controls[i]);
    }
    box(8, 38, 462, 12, PANEL);
    box(8, 38, progress() * 462 / 1000, 12, GREEN);
    if (tracks) draw_text(8, 58, INK, name(playlist[selected]));
    draw_text(8, 78, MUTED, message ? message : mode == PLAYING || mode == DRAINING ?
              "Playing" : mode == PAUSED ? "Paused" : tracks ? "Stopped" : "Open an audio file or playlist.");
    box(8, 100, 108, 21, PANEL);
    draw_text(14, 103, INK, "Open F3");
    box(125, 100, 142, 21, PANEL);
    draw_text(132, 103, playlist_input ? GREEN : INK, "Playlist P");
    box(276, 100, 132, 21, PANEL);
    draw_text(283, 103, repeat_playlist ? GREEN : INK, "Repeat R");
    if (balance) {
        unsigned amount = balance < 0 ? -balance : balance;
        char label[] = "L 000";
        if (balance > 0) label[0] = 'R';
        label[2] += amount / 100;
        label[3] += amount / 10 % 10;
        label[4] += amount % 10;
        draw_text(416, 103, INK, label);
    } else {
        draw_text(416, 103, MUTED, "Center");
    }
    present(WIDTH, PLAYER_HEIGHT);
}

static unsigned media_action(unsigned scan) {
    switch (scan) {
    case 0x110: return PREVIOUS;
    case 0x119: return NEXT;
    case 0x122: return TOGGLE;
    case 0x124: return STOP;
    default: return NO_ACTION;
    }
}

static void command(unsigned action) {
    if (action == TOGGLE) action = mode == STOPPED ? PLAY : PAUSE;
    switch (action) {
    case PLAY:
        if (mode == PAUSED) mode = PLAYING;
        else if (mode == STOPPED && tracks) start_track(selected);
        break;
    case PAUSE:
        if (mode == PAUSED) mode = PLAYING;
        else if (mode == PLAYING || mode == DRAINING) mode = PAUSED;
        break;
    case STOP:
        if (track_format) reset_decoder(data_begin);
        mode = STOPPED;
        break;
    case PREVIOUS:
        if (selected > 0) start_track(selected - 1);
        break;
    case NEXT:
        if (selected + 1 < tracks) start_track(selected + 1);
        else if (tracks && repeat_playlist) start_track(0);
        break;
    case QUIET:
        OS(13, 80, 3, 0, 0);
        break;
    case LOUD:
        OS(13, 80, 2, 0, 0);
        break;
    case BALANCE_LEFT:
    case BALANCE_RIGHT: {
        if (action == BALANCE_LEFT && balance > -BALANCE_LIMIT) --balance;
        if (action == BALANCE_RIGHT && balance < BALANCE_LIMIT) ++balance;
        unsigned attenuation = balance < 0 ? -balance : balance;
        /* Infinity Sound uses 100-unit steps and 2^(attenuation/600). */
        balance_gain = (int)(exp2f(-(float)attenuation / 6.0f) * 32768.0f + 0.5f);
        break;
    }
    }
}

#include "playlist-window.c"

static int input_key(unsigned key) {
    switch (key) {
    case 1: return 0;
    case 0x1c: case 0x2d: command(PLAY); break;
    case 0x2e: command(PAUSE); break;
    case 0x2f: command(STOP); break;
    case 0x2c: command(PREVIOUS); break;
    case 0x30: command(NEXT); break;
    case 0x149: command(LOUD); break;
    case 0x53: case 0x153: command(BALANCE_LEFT); break;
    case 0x51: case 0x151: command(BALANCE_RIGHT); break;
    case 0x147: seek_track(0); break;
    case 0x14f: seek_track(1000); break;
    case 0x13: repeat_playlist = !repeat_playlist; break;
    case 0x19: toggle_playlist_window(); break;
    case 0x3d: open_file_dialog(); break;
    default: command(media_action(key)); break;
    }
    return 1;
}

static void input_pointer(unsigned xy) {
    unsigned x = xy & 0xffff, y = xy >> 16;
    if (y >= 8 && y < 30 && x >= 8 && x < 470) command((x - 8) / 66);
    else if (y >= 38 && y < 50 && x >= 8 && x < 470)
        seek_track((x - 8) * 1000 / 462);
    else if (y >= 100 && y < 121) {
        if (x >= 8 && x < 116) open_file_dialog();
        else if (x >= 125 && x < 267) toggle_playlist_window();
        else if (x >= 276 && x < 408) repeat_playlist = !repeat_playlist;
    }
}

#include "listplay-window.c"

int ac97snd_main(const char *argument, int standalone) {
    if (!standalone && argument && length(argument) >= 11 && !memcmp(argument, "--playlist ", 11))
        return playlist_window(argument + 11);
    if (!standalone && argument && argument[0] == '-' && argument[1] == 'h' &&
        (argument[2] == 0 || argument[2] == ' ' || argument[2] == '\t')) {
        hidden = 1;
        if (OS(13, 82, 0, 0, 0)) return 1;
        argument += 2;
        while (*argument == ' ' || *argument == '\t') ++argument;
    }
    char path[PATH_BYTES];
    if (argument && *argument == '"') {
        unsigned size = length(argument);
        if (size >= 2 && size - 2 < sizeof(path) && argument[size - 1] == '"') {
            memcpy(path, argument + 1, size - 2);
            path[size - 2] = 0;
            argument = path;
        }
    }
    fd = -1;
    if (standalone) return listplay_window(argument);
    if (!hidden && !open_window("AC97snd", PLAYER_HEIGHT, 168)) return 1;
    load_playlist(argument, 0);
    if (hidden) {
        while (mode != STOPPED) {
            pump_playback();
            if (mode != STOPPED && OS(15, 0, 1, 0, 0) < 0) break;
        }
        close_track();
        return message || !tracks;
    }
    draw();
    for (;;) {
        const char *chosen = picked_file();
        if (chosen) load_playlist(chosen, 0);
        unsigned before = progress();
        unsigned before_mode = mode, before_track = selected;
        const char *before_message = message;
        int playlist_changed = poll_playlist_window();
        pump_playback();
        if (progress() != before || mode != before_mode || selected != before_track ||
            message != before_message || chosen || playlist_changed) draw();
        long picker = picker_process();
        unsigned mask = WAIT_KEY | WAIT_CLICK | WAIT_CLOSE;
        if (playlist_input) mask |= WAIT_PIPE;
        if (picker) mask |= WAIT_CHILD;
        int timeout = mode == PLAYING || mode == DRAINING || (playlist_input && playlist_dirty) ? 1 : -1;
        long events = OS(15, mask, timeout, playlist_input, picker);
        if (events < 0 || (events & WAIT_CLOSE)) break;
        if ((events & WAIT_KEY) && !input_key(key_event() >> 8)) break;
        if (events & WAIT_CLICK) input_pointer(click_event());
        if (events & (WAIT_KEY | WAIT_CLICK)) draw();
    }
    close_playlist_window();
    close_track();
    return 0;
}
