/* Folder playback and transport controls. AC97snd owns the decoder and PCM queue. */
#include <stdint.h>
#include "dirent.h"

extern long native_call(long, long, long, long, long);
extern long child_status(long pid);
extern long media_generation(void);
extern long delete_file(const char *path, long generation);
extern unsigned modifiers(void);
extern long window_origin(unsigned size);
extern int pixie_setting(const char *ini, unsigned size, const char *key, char *out, unsigned capacity);
extern long key_event(void);
extern unsigned click_event(void);
extern long clock_ticks(void);
extern void present(int, int);
extern void draw_text(int, int, unsigned, const char *);
extern void open_file_dialog(void);
extern void open_folder_dialog(void);
extern const char *picked_file(void);
extern long picker_process(void);
extern unsigned pixels[] __attribute__((visibility("hidden")));
extern const struct {
    uint32_t palette[256];
    uint8_t indices[75][447];
} pixie_skin __attribute__((visibility("hidden")));
extern void *memcpy(void *, const void *, __SIZE_TYPE__);
extern void *memmove(void *, const void *, __SIZE_TYPE__);

enum { WIDTH = 322, HEADER = 75, ROW = 15, ROWS = 22, FOOTER = 20, CAPACITY = 2000 };
enum { COMPACT_WIDTH = 128, COMPACT_HEIGHT = 31, WIN_TITLE = 24, DESKTOP_W = 1024, WORK_Y = 740 };
enum { PATH = 4096, NAME_BYTES = sizeof(((Dirent *)0)->name) };
enum { SYS_OPEN = 4, SYS_READ, SYS_CLOSE, SYS_SEEK, SYS_STAT,
       SYS_PROCESS = 10, SYS_MUTATE, SYS_SYSTEM = 13, SYS_WAIT = 15 };
enum { SPAWN_CHECKED = 26, TERMINATE = 2, MINIMIZE = 15, READDIR_UTF8 = 105, HEAP_RESIZE = 57, WINDOW_PLACE = 31,
       WINDOW_TITLE = 35, WHEEL = 50, CLOSE_EVENTS = 72, PCM_VOLUME = 80 };
enum { KEY_EVENT = 1, CLICK_EVENT = 2, WHEEL_EVENT = 8, CLOSE_EVENT = 16,
       VOLUME_EVENT = 32, CHILD_EVENT = 256 };
enum { BUSY = -12, NO_TRACK = -1, SHIFT = 3, CTRL = 4, DIR = 16 };
enum { LIST = 0x313031, BORDER = 0x121212, TEXT = 0xadaead, BRIGHT = 0xeeeeee,
       ACTIVE = 0x17a2cc, ROW_SELECTED = 0x434343, SCROLLER = 0xbbbbbb };

#define OS(n,a,b,c,d) native_call((n),(long)(a),(long)(b),(long)(c),(long)(d))

static const char settings[] = "/SETTINGS/PIXIE.INI";
static const char settings_prefix[] = "[Pixie]\nlast_folder=";
static char directory[PATH], remove_path[PATH];
static char (*names)[NAME_BYTES];
static uint16_t order[CAPACITY];
static unsigned count, cursor, first;
static int playing, queued, compact, repeat_track, shuffle, stop_requested, deleting, help, close_requested;
static long player, last_click, folder_generation;
static unsigned placed_size;
static unsigned window_x[2], window_y[2];
static uint32_t random_state;
static const char *status;
static char detail[40];

static unsigned length(const char *text) {
    unsigned n = 0;
    while (text[n]) ++n;
    return n;
}

static unsigned lower(unsigned ch) {
    return ch >= 'A' && ch <= 'Z' ? ch + ('a' - 'A') : ch;
}

static int compare(const char *a, const char *b) {
    while (*a && lower((unsigned char)*a) == lower((unsigned char)*b)) { ++a; ++b; }
    return (int)lower((unsigned char)*a) - (int)lower((unsigned char)*b);
}

static int supported(const char *name) {
    const char *ext = 0;
    for (; *name; ++name) if (*name == '.') ext = name;
    return ext && (!compare(ext, ".mp3") || !compare(ext, ".wav") || !compare(ext, ".xm"));
}

static const char *basename(const char *path) {
    const char *leaf = path;
    for (; *path; ++path) if (*path == '/') leaf = path + 1;
    return leaf;
}

static unsigned full_path(unsigned item, char path[PATH]) {
    unsigned n = length(directory);
    memcpy(path, directory, n);
    if (path[n - 1] != '/') path[n++] = '/';
    const char *name = names[order[item]];
    unsigned size = length(name);
    memcpy(path + n, name, size + 1);
    return n + size;
}

static unsigned height(void) {
    unsigned rows = count < ROWS ? count : ROWS;
    return compact ? COMPACT_HEIGHT : HEADER + rows * ROW + FOOTER;
}

static void remember_position(void) {
    if (!placed_size) return;
    long point = window_origin(placed_size);
    if (point < 0 || (unsigned)(point >> 16) < WIN_TITLE) return;
    window_x[compact] = point & 65535;
    window_y[compact] = (unsigned)(point >> 16) - WIN_TITLE;
}

static void place(void) {
    unsigned w = compact ? COMPACT_WIDTH : WIDTH, h = height();
    unsigned x = window_x[compact], y = window_y[compact];
    if (x > DESKTOP_W - w) x = DESKTOP_W - w;
    if (y > WORK_Y - WIN_TITLE - h) y = WORK_Y - WIN_TITLE - h;
    unsigned size = w | h << 16;
    if (OS(SYS_SYSTEM, WINDOW_PLACE, size, x | y << 16, 0) == 0) placed_size = size;
}

static void switch_mode(void) {
    remember_position();
    compact = !compact;
    place();
}

static void select_row(unsigned row) {
    if (row >= count) return;
    cursor = row;
    if (row < first) first = row;
    else if (row >= first + ROWS) first = row - ROWS + 1;
}

static void stop_player(void) {
    if (!player || stop_requested) return;
    OS(SYS_SYSTEM, TERMINATE, player, 0, 0);
    stop_requested = 1;
}

static void queue_track(int track) {
    queued = track;
    if (track >= 0) select_row((unsigned)track);
    stop_player();
}

static unsigned next_track(int backwards) {
    if (shuffle && count > 1) {
        random_state = 1664525u * random_state + 1013904223u;
        unsigned candidate = (random_state >> 8) % (count - 1);
        unsigned current = playing >= 0 ? (unsigned)playing : cursor;
        return candidate + (candidate >= current);
    }
    int current = playing >= 0 ? playing : (int)cursor;
    return (unsigned)(current + (backwards ? -1 : 1));
}

static int poll_player(void) {
    if (player) {
        long result = child_status(player);
        if (result == BUSY) return 0;
        player = 0;
        if (!stop_requested) {
            if (result) status = "Could not play this file";
            else {
                unsigned next = repeat_track ? (unsigned)playing : next_track(0);
                if (next < count) queued = next;
            }
        }
        playing = NO_TRACK;
        stop_requested = 0;
    } else if (queued < 0) return 0;
    if (queued >= 0 && (unsigned)queued < count) {
        char argument[PATH + 3];
        memcpy(argument, "-h ", 3);
        if (full_path(queued, argument + 3) + 3 >= PATH) {
            status = "Path too long for AC97snd";
            queued = NO_TRACK;
            return 1;
        }
        player = OS(SYS_PROCESS, SPAWN_CHECKED, "/PROGRAMS/AC97SND.BIN", argument, 0);
        if (player > 0) {
            playing = queued;
            select_row(playing);
            status = 0;
        } else {
            player = 0;
            status = "Could not start AC97snd";
        }
    }
    queued = NO_TRACK;
    return 1;
}

static char *store_number(char *out, const char *key, unsigned value) {
    unsigned size = length(key);
    memcpy(out, key, size);
    out += size;
    char digits[10];
    unsigned count = 0;
    do { digits[count++] = '0' + value % 10; value /= 10; } while (value);
    while (count) *out++ = digits[--count];
    *out++ = '\n';
    return out;
}

static void save_settings(void) {
    char content[PATH + 128];
    unsigned n = sizeof(settings_prefix) - 1, size = length(directory);
    remember_position();
    memcpy(content, settings_prefix, n);
    memcpy(content + n, directory, size);
    n += size;
    content[n++] = '\n';
    char *end = store_number(content + n, "compact=", compact);
    end = store_number(end, "win_x_normal=", window_x[0]);
    end = store_number(end, "win_y_normal=", window_y[0]);
    end = store_number(end, "win_x_small=", window_x[1]);
    end = store_number(end, "win_y_small=", window_y[1]);
    OS(SYS_MUTATE, 0, settings, content, end - content);
}

static unsigned load_number(const char *content, unsigned size, const char *key, unsigned fallback) {
    char digits[5];
    int n = pixie_setting(content, size, key, digits, sizeof(digits));
    if (n <= 0) return fallback;
    unsigned value = 0;
    for (int i = 0; i < n; ++i) {
        unsigned digit = (unsigned)(digits[i] - '0');
        if (digit > 9) return fallback;
        value = value * 10 + digit;
    }
    return value;
}

static void load_settings(char folder[PATH]) {
    window_x[0] = 100;
    window_y[0] = 90;
    window_x[1] = DESKTOP_W - COMPACT_WIDTH;
    window_y[1] = WORK_Y - WIN_TITLE - COMPACT_HEIGHT;
    char content[PATH + 128];
    long fd = OS(SYS_OPEN, settings, 0, 0, 0);
    if (fd < 0) return;
    long got = OS(SYS_READ, fd, content, sizeof(content), 0);
    OS(SYS_CLOSE, fd, 0, 0, 0);
    if (got <= 0) return;
    pixie_setting(content, got, "last_folder", folder, PATH);
    compact = load_number(content, got, "compact", 0) == 1;
    window_x[0] = load_number(content, got, "win_x_normal", window_x[0]);
    window_y[0] = load_number(content, got, "win_y_normal", window_y[0]);
    window_x[1] = load_number(content, got, "win_x_small", window_x[1]);
    window_y[1] = load_number(content, got, "win_y_small", window_y[1]);
}

static int add_entry(const char *name, unsigned size) {
    // Keep a small directory cheap. The native heap retains its base on growth.
    static unsigned slots;
    if (count == slots) {
        unsigned next = slots ? 2 * slots : 32;
        if (next > CAPACITY) next = CAPACITY;
        long base = OS(SYS_SYSTEM, HEAP_RESIZE, next * sizeof(*names), 0, 0);
        if (base <= 0) return 0;
        names = (char (*)[NAME_BYTES])base;
        slots = next;
    }
    unsigned at = count;
    while (at && compare(name, names[order[at - 1]]) < 0) {
        order[at] = order[at - 1];
        --at;
    }
    memcpy(names[count], name, size + 1);
    order[at] = count++;
    return 1;
}

static void load_folder(const char *path) {
    unsigned size = length(path);
    if (!size || size >= PATH) { status = "Path is too long"; return; }
    uint64_t info[8];
    if (OS(SYS_STAT, path, info, 0, 0)) { status = "Could not open path"; return; }
    int is_folder = (info[1] & DIR) != 0;
    const char *leaf = is_folder ? 0 : basename(path);
    if (leaf && !supported(leaf)) { status = "Open an MP3, WAV or XM file"; return; }
    if (leaf && length(leaf) >= NAME_BYTES) { status = "File name is too long"; return; }
    unsigned prefix = leaf ? (unsigned)(leaf - path) : size;
    if (!prefix) { status = "Use an absolute file path"; return; }
    char folder[PATH];
    memcpy(folder, path, prefix);
    if (prefix > 1 && folder[prefix - 1] == '/' && folder[prefix - 2] != ':') --prefix;
    folder[prefix] = 0;
    long generation = media_generation();
    long fd = OS(SYS_OPEN, folder, 0, 0, 0);
    if (fd < 0) { status = "Could not open folder"; return; }
    remember_position();
    queue_track(NO_TRACK);
    playing = NO_TRACK;
    count = cursor = first = 0;
    folder_generation = generation;
    status = 0;
    memcpy(directory, folder, prefix + 1);
    Dirent entry;
    char alias[13];
    long result = 0;
    if (leaf && !add_entry(leaf, length(leaf))) {
        OS(SYS_CLOSE, fd, 0, 0, 0);
        status = "Out of memory";
        place();
        return;
    }
    while (count < CAPACITY && (result = OS(SYS_SYSTEM, READDIR_UTF8, fd, &entry, sizeof(entry))) > 0) {
        const char *name = entry.name;
        if (!*name) { alias_name(alias, entry.raw_name); name = alias; }
        unsigned n = length(name);
        if ((entry.attr & DIR) || !supported(name) || prefix + n + (folder[prefix - 1] != '/') >= PATH)
            continue;
        if (leaf && !compare(leaf, name)) memcpy(names[0], name, n + 1);
        else if (!add_entry(name, n)) { status = "Out of memory"; break; }
    }
    OS(SYS_CLOSE, fd, 0, 0, 0);
    if (result < 0) status = "Could not read every entry";
    else if (!count) status = "No supported audio files";
    if (leaf) {
        for (unsigned i = 0; i < count; ++i) {
            if (compare(leaf, names[order[i]])) continue;
            uint16_t chosen = order[i];
            memmove(order + 1, order, i * sizeof(*order));
            order[0] = chosen;
            queued = 0;
            break;
        }
    }
    place();
}

static void remove_entry(int from_disk) {
    if (!count) return;
    if (from_disk) {
        if (player && playing == (int)cursor) {
            queue_track(NO_TRACK);
            OS(SYS_PROCESS, 11, player, 0, 0); /* reap before removing the open file */
            player = 0;
            playing = NO_TRACK;
            stop_requested = 0;
        }
        if (delete_file(remove_path, folder_generation)) {
            status = "Could not delete file";
            return;
        }
    }
    if (playing == (int)cursor) { queue_track(NO_TRACK); playing = NO_TRACK; }
    else if (playing > (int)cursor) --playing;
    if (queued == (int)cursor) queued = NO_TRACK;
    else if (queued > (int)cursor) --queued;
    remember_position();
    unsigned slot = order[cursor];
    --count;
    memmove(order + cursor, order + cursor + 1, (count - cursor) * sizeof(*order));
    if (slot < count) {
        memcpy(names[slot], names[count], sizeof(*names));
        for (unsigned i = 0; i < count; ++i) if (order[i] == count) { order[i] = slot; break; }
    }
    if (cursor >= count) cursor = count ? count - 1 : 0;
    if (first > (count > ROWS ? count - ROWS : 0)) first = count > ROWS ? count - ROWS : 0;
    place();
}

static void info(void) {
    if (!count) return;
    const char *name = names[order[cursor]];
    char path[PATH];
    full_path(cursor, path);
    if (length(name) >= 4 && compare(name + length(name) - 4, ".mp3") == 0) {
        if (OS(SYS_PROCESS, SPAWN_CHECKED, "/PROGRAMS/MP3INFO.BIN", path, 0) > 0) return;
    }
    uint64_t record[8];
    if (OS(SYS_STAT, path, record, 0, 0)) { status = "Could not read file information"; return; }
    unsigned n = 0;
    char digits[21];
    uint64_t size = record[0];
    do { digits[n++] = '0' + size % 10; size /= 10; } while (size);
    for (unsigned i = 0; i < n; ++i) detail[i] = digits[n - 1 - i];
    memcpy(detail + n, " bytes", 7);
    status = detail;
}

static void box(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color) {
    for (unsigned r = y; r < y + h; ++r)
        for (unsigned c = x; c < x + w; ++c)
            pixels[r * WIDTH + c] = color;
}

static void skin_piece(unsigned x, unsigned y, unsigned w, unsigned h, unsigned sx, unsigned sy) {
    unsigned stride = compact ? COMPACT_WIDTH : WIDTH;
    for (unsigned r = 0; r < h; ++r)
        for (unsigned c = 0; c < w; ++c)
            pixels[(y + r) * stride + x + c] = pixie_skin.palette[pixie_skin.indices[sy + r][sx + c]];
}

static void draw_label(unsigned x, unsigned y, unsigned color, const char *text,
                       unsigned max_glyphs, int omit_extension) {
    char label[4 * 48 + 1];
    const char *end = text + length(text);
    if (omit_extension) {
        for (const char *p = end; p != text;) if (*--p == '.') { end = p; break; }
    }
    unsigned n = 0;
    while (text < end && max_glyphs && n + 4 < sizeof(label)) {
        label[n++] = *text++;
        while (text < end && ((uint8_t)*text & 0xc0) == 0x80 && n + 1 < sizeof(label))
            label[n++] = *text++;
        --max_glyphs;
    }
    label[n] = 0;
    draw_text(x, y, color, label);
}

static void draw(void) {
    int active = player && !stop_requested;
    if (compact) {
        for (unsigned y = 0; y < COMPACT_HEIGHT; ++y)
            for (unsigned x = 126; x < COMPACT_WIDTH; ++x) pixels[y * COMPACT_WIDTH + x] = BORDER;
        skin_piece(0, 0, 126, COMPACT_HEIGHT, 321, 0);
        if (active) skin_piece(46, 6, 27, 19, 405, 32);
        present(COMPACT_WIDTH, COMPACT_HEIGHT);
        return;
    }
    unsigned size = height();
    box(0, HEADER, WIDTH, size - HEADER, LIST);
    skin_piece(0, 0, WIDTH, HEADER, 0, 0);
    if (active) skin_piece(47, 46, 41, 21, 323, 32);
    if (repeat_track) skin_piece(189, 51, 14, 14, 366, 34);
    if (shuffle) skin_piece(212, 51, 14, 14, 381, 34);
    const char *folder = basename(directory);
    draw_label(8, 4, BRIGHT, *folder ? folder : *directory ? directory : "Pixie", 28, 0);
    const char *title = status ? status : playing >= 0 ? names[order[playing]] : 0;
    if (title) draw_label(8, 23, !status && playing >= 0 ? ACTIVE : TEXT, title, 38, !status);
    else if (!count) draw_text(8, 23, TEXT, "Open an MP3, WAV or XM file");
    unsigned list_width = count > ROWS ? WIDTH - 9 : WIDTH;
    for (unsigned row = 0; row < ROWS && first + row < count; ++row) {
        unsigned index = first + row, y = HEADER + row * ROW;
        if (index == cursor) box(0, y, list_width, ROW, ROW_SELECTED);
        if ((int)index == playing) draw_text(6, y, BRIGHT, ">");
        draw_label(20, y, (int)index == playing ? ACTIVE : TEXT, names[order[index]], 36, 1);
    }
    if (count > ROWS) {
        unsigned space = ROW * ROWS - 4;
        unsigned thumb = space * ROWS / count;
        if (thumb < 12) thumb = 12;
        box(list_width, HEADER, 9, ROW * ROWS, BORDER);
        box(list_width + 2, HEADER + 2 + first * (space - thumb) / (count - ROWS), 5, thumb, SCROLLER);
    }
    unsigned y = size - FOOTER;
    box(0, y, WIDTH, FOOTER, BORDER);
    long volume = OS(SYS_SYSTEM, PCM_VOLUME, 0, 0, 0);
    char level[] = "Volume 00/10";
    if (volume >= 0) {
        level[7] += (int)volume / 10;
        level[8] += (int)volume % 10;
    }
    const char *footer = deleting ? "Delete file? Enter / Esc" :
                         help ? "O Open / P Play / R Repeat / S Shuffle" :
                         volume >= (1L << 32) ? "Muted" : level;
    draw_text(8, y + 2, TEXT, footer);
    present(WIDTH, size);
}

static void toggle(void) {
    if (player && !stop_requested) queue_track(NO_TRACK);
    else if (count) queue_track(cursor);
}

static void step(int back) {
    unsigned next = next_track(back);
    if (next < count) queue_track(next);
}

static int key(unsigned scancode) {
    if (scancode & 0x80) return 1;
    unsigned mods = modifiers();
    if (deleting) {
        if (scancode == 0x1c) remove_entry(1);
        if (scancode == 0x1c || scancode == 1) deleting = 0;
        return 1;
    }
    switch (scancode) {
    case 1: return 0;
    case 0x3b: help = !help; break;
    case 0x3c: switch_mode(); break;
    case 0x3d: case 0x18: open_file_dialog(); break;
    case 0x3e: open_folder_dialog(); break;
    case 0x19: case 0x39: toggle(); break;
    case 0x1c: if (count) queue_track(cursor); break;
    case 0x13: repeat_track = !repeat_track; break;
    case 0x1f: shuffle = !shuffle; break;
    case 0x17: info(); break;
    case 0x32: OS(SYS_SYSTEM, PCM_VOLUME, 4, 0, 0); break;
    case 0x14b: case 0x14d:
        if (mods & CTRL) step(scancode == 0x14b);
        else OS(SYS_SYSTEM, PCM_VOLUME, scancode == 0x14b ? 3 : 2, 0, 0);
        break;
    case 0x148: if (cursor) select_row(cursor - 1); break;
    case 0x150: select_row(cursor + 1); break;
    case 0x147: select_row(0); break;
    case 0x14f: if (count) select_row(count - 1); break;
    case 0x153:
        if (count && mods & SHIFT) {
            full_path(cursor, remove_path);
            deleting = 1;
            if (compact) switch_mode();
        } else remove_entry(0);
        break;
    }
    return 1;
}

static void click(unsigned point) {
    if (deleting) return;
    unsigned x = point & 65535, y = point >> 16;
    if (y >= height() || x >= (compact ? COMPACT_WIDTH : WIDTH)) return;
    if (compact) {
        if (x >= 106 && x < 126) {
            if (y < 15) close_requested = 1;
            else switch_mode();
        } else if (y >= 6 && y < 25) {
            if (x >= 20 && x < 46) step(1);
            else if (x >= 46 && x < 72) toggle();
            else if (x >= 72 && x < 98) step(0);
        }
        return;
    }
    if (y < 18 && x >= 237) {
        if (x < 266) switch_mode();
        else if (x < 294) OS(SYS_SYSTEM, MINIMIZE, 1, 0, 0);
        else close_requested = 1;
    } else if (y >= 46 && y < 67) {
        if (x >= 7 && x < 46) step(1);
        else if (x >= 47 && x < 88) toggle();
        else if (x >= 88 && x < 127) step(0);
        else if (x >= 184 && x < 207) repeat_track = !repeat_track;
        else if (x >= 207 && x < 231) shuffle = !shuffle;
        else if (x >= 258 && x < 280) open_file_dialog();
        else if (x >= 288 && x < 310) OS(SYS_PROCESS, SPAWN_CHECKED, "/PROGRAMS/VOLUME.BIN", 0, 0);
    } else if (y >= HEADER && y < height() - FOOTER) {
        if (count > ROWS && x >= WIDTH - 9) {
            first = (y - HEADER) * (count - ROWS) / (ROW * ROWS - 1);
            return;
        }
        unsigned item = first + (y - HEADER) / ROW;
        if (item >= count) return;
        long tick = clock_ticks();
        if (item == cursor && last_click && tick - last_click <= 35) {
            queue_track(item);
            last_click = 0;
        } else {
            select_row(item);
            last_click = tick;
        }
    }
}

int pixie_main(const char *argument) {
    char path[PATH];
    path[0] = 0;
    playing = queued = NO_TRACK;
    random_state = clock_ticks();
    load_settings(path);
    OS(SYS_SYSTEM, WINDOW_TITLE, "Pixie Audio", 11, 0);
    OS(SYS_SYSTEM, CLOSE_EVENTS, 1, 0, 0);
    place();
    if (argument && *argument) {
        unsigned size = length(argument);
        if (size > 1 && argument[0] == '"' && argument[size-1] == '"' && size - 2 < PATH) {
            memcpy(path, argument + 1, size - 2);
            path[size - 2] = 0;
            argument = path;
        }
        load_folder(argument);
    } else if (*path) load_folder(path);
    draw();
    for (;;) {
        const char *chosen = picked_file();
        if (chosen) load_folder(chosen);
        if (poll_player() || chosen) draw();
        long picker = picker_process();
        unsigned mask = KEY_EVENT | CLICK_EVENT | WHEEL_EVENT | CLOSE_EVENT | VOLUME_EVENT;
        long watched = player ? player : picker;
        if (watched) mask |= CHILD_EVENT;
        long events = OS(SYS_WAIT, mask, player && picker ? 10 : -1, 0, watched);
        if (events < 0 || (events & CLOSE_EVENT)) break;
        if ((events & KEY_EVENT) && !key(key_event() >> 8)) break;
        if (events & CLICK_EVENT) click(click_event());
        if (close_requested) break;
        if (events & WHEEL_EVENT) {
            long steps = OS(SYS_SYSTEM, WHEEL, 0, 0, 0);
            if (!deleting && !compact && count) {
                long row = (long)cursor - steps;
                select_row(row < 0 ? 0 : row >= count ? count - 1 : row);
            }
        }
        if (events & (KEY_EVENT | CLICK_EVENT | WHEEL_EVENT | VOLUME_EVENT)) draw();
    }
    stop_player();
    long picker = picker_process();
    if (picker) OS(SYS_SYSTEM, TERMINATE, picker, 0, 0);
    save_settings();
    return 0;
}
