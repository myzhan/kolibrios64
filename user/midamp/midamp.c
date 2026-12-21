extern long native_call(long, long, long, long, long);
extern long load_bounded(const char *, void *, unsigned long);
extern long midamp_speaker(const void *, unsigned);
extern unsigned key_event(void);
extern unsigned midamp_click(unsigned *tick), midamp_modifiers(void);
extern int open_file_dialog(void), open_folder_dialog(void);
extern long midamp_picker_pid(void);
extern const char *midamp_picker(void);
extern void midamp_text(int, int, unsigned, const char *);
extern void midamp_box(int, int, int, int, unsigned);
extern void present(int, int);
extern void *memcpy(void *, const void *, unsigned long);
extern void *memset(void *, int, unsigned long);

#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#include "midi.c"

enum { WIDTH = 440, HEIGHT = 300, PATH = 4096, PLAYLIST = 40, FILE_LIMIT = 524288,
       ROWS = 7, LIST_Y = 96, ROW_HEIGHT = 21, BATCH_LIMIT = 40 };
enum { STOPPED, PLAYING, PAUSED };
enum { PICK_FILE = 1, PICK_FOLDER };
enum { WINDOW_CONTROL = 99, ALLOW_SHADE = 5, TOGGLE_SHADE = 6 };
enum { KEY_SHIFT = 3, KEY_CTRL = 4, POINTER_CONFIG = 49, DOUBLE_CLICK = 2 };
enum { READDIR_UTF8_LONG = 105, DIRENT_BYTES = 1024, DIRENT_NAME = 32, DIRENT_ALIAS = 16 };
enum { BACK = 0x182532, PANEL = 0x263b4c, ON = 0x365672, INK = 0xe9edf2, TITLE = 0xade8f4 };
static const char playlist_file[] = "/SETTINGS/MIDAMP.LST";
static Byte files[2][FILE_LIMIT];
static Song songs[2];
static Plan plans[2];
static unsigned file_slot, plan_slot, track, channel, position, batch_end, state;
static unsigned count, selected, anchor, first, loop_song, shuffle, muted, exiting, auto_exit;
static unsigned editing, length, choice, random_seed, dirty, shown_second, remaining_time;
static unsigned click_row, click_point, click_tick;
static Wide selection;
static unsigned picker_mode;
static int transpose, loaded;
static char (*playlist)[PATH], text_input[PATH], *serialized;
static const char *status;

static unsigned copy(char *out, const char *src, unsigned cap) {
    unsigned n = 0;
    while (n + 1 < cap && src[n]) { out[n] = src[n]; ++n; }
    out[n] = 0;
    return n;
}
static const char *basename(const char *path) {
    const char *name = path;
    for (; *path; ++path) if (*path == '/') name = path + 1;
    return name;
}
static void focus_item(unsigned index) {
    selected = index;
    if (selected < first) first = selected;
    if (selected >= first + ROWS) first = selected - ROWS + 1;
}
static void select_item(unsigned index) {
    focus_item(index);
    anchor = index;
    selection = 1UL << index;
}
static void extend_selection(unsigned index, unsigned modifiers) {
    if (modifiers & KEY_SHIFT) {
        unsigned lo = index < anchor ? index : anchor;
        unsigned hi = index > anchor ? index : anchor;
        Wide range = ((1UL << (hi + 1)) - 1) ^ ((1UL << lo) - 1);
        if (!(modifiers & KEY_CTRL)) selection = 0;
        selection |= range;
    } else if (modifiers & KEY_CTRL) {
        selection ^= 1UL << index;
        anchor = index;
    } else {
        select_item(index);
        return;
    }
    focus_item(index);
}
static int add_path(const char *path) {
    unsigned len = 0;
    while (len < PATH && path[len] && path[len] != '\r' && path[len] != '\n') ++len;
    if (!len || len == PATH || path[len] || count == PLAYLIST) return 0;
    copy(playlist[count++], path, PATH);
    select_item(count - 1);
    return 1;
}
static void read_playlist(void) {
    long n = load_bounded(playlist_file, serialized, PLAYLIST * PATH);
    if (n <= 0) return;
    serialized[n] = 0;
    char *at = serialized;
    while (*at && count < PLAYLIST) {
        char *line = at;
        while (*at && *at != '\n' && *at != '\r') ++at;
        if (*at) *at++ = 0;
        add_path(line);
        while (*at == '\n' || *at == '\r') ++at;
    }
    if (count) select_item(0);
}
static void save_playlist(void) {
    unsigned n = 0;
    for (unsigned i = 0; i < count; ++i) {
        n += copy(serialized + n, playlist[i], PATH);
        serialized[n++] = '\n';
    }
    if (OS(11, 6, playlist_file, 0, 0) >= 0) {
        unsigned done = 0;
        while (done < n) {
            unsigned chunk = n - done > 32768 ? 32768 : n - done;
            if (OS(11, 7, serialized + done, chunk, 0) < 0) break;
            done += chunk;
        }
        if (done == n && OS(11, 8, 0, 0, 0) >= 0) return;
        OS(11, 9, 0, 0, 0);
    }
    status = "Playlist could not be saved.";
}
static unsigned first_channel(unsigned mask) {
    unsigned melodic = mask & ~(1u << 9);
    return __builtin_ctz(melodic ? melodic : mask);
}
static int prepare_track(unsigned index) {
    unsigned slot = file_slot ^ 1, dest = plan_slot ^ 1;
    long len = load_bounded(playlist[index], files[slot], FILE_LIMIT);
    Song *song = &songs[slot];
    if (len <= 0 || !parse_song(song, files[slot], len)) {
        status = "Cannot read this MIDI file.";
        return 0;
    }
    unsigned tr = 0;
    while (tr < song->count && !song->tracks[tr].channels) ++tr;
    if (tr == song->count) { status = "The MIDI file contains no notes."; return 0; }
    unsigned ch = first_channel(song->tracks[tr].channels);
    if (!plan_song(&plans[dest], song, tr, ch)) {
        status = "MIDI timing exceeds the playback limits.";
        return 0;
    }
    file_slot = slot;
    plan_slot = dest;
    loaded = index;
    track = tr;
    channel = ch;
    position = batch_end = 0;
    return 1;
}
static unsigned pitch_divisor(int note) {
    static const unsigned short octave[] = {
        18242, 17218, 16252, 15340, 14479, 13666, 12899, 12175, 11492, 10847, 10238, 9664
    };
    if (note < 0 || muted) return 0;
    note += transpose;
    if (note < 0) note = 0;
    if (note > 127) note = 127;
    unsigned value = octave[note % 12];
    int shift = note / 12 - 3;
    if (shift >= 0) return value >> shift;
    value <<= -shift;
    return value > 65535 ? 65535 : value;
}
static void measure_batch(int stop) {
    if (batch_end <= position) return;
    long left = OS(13, 83, stop != 0, 0, 0);
    if (left >= 0 && (unsigned)left <= batch_end - position) position = batch_end - left;
    if (stop || left < 0) batch_end = position;
}
static void stop_playback(void) {
    measure_batch(1);
    position = batch_end = 0;
    state = STOPPED;
}
static void play_track(unsigned index) {
    stop_playback();
    if (loaded != (int)index && !prepare_track(index)) return;
    state = PLAYING;
    status = "Playing";
}
static void play(void) {
    if (!count) { status = "Add a MIDI file with F3 or F4."; return; }
    play_track(selected);
}
static void pause_resume(void) {
    if (state == PAUSED) {
        state = PLAYING;
        status = "Playing";
    } else if (state == PLAYING) {
        measure_batch(1);
        state = PAUSED;
        status = "Paused";
    }
}
static void move_track(int forward, int automatic) {
    if (!count) return;
    unsigned current = loaded < 0 ? selected : (unsigned)loaded;
    unsigned target = forward ? (current + 1) % count : (current + count - 1) % count;
    if (shuffle && count > 1) {
        random_seed = random_seed * 1664525u + 1013904223u;
        target = (current + 1 + (random_seed >> 8) % (count - 1)) % count;
    }
    if (!automatic) select_item(target);
    play_track(target);
}
static void finished(void) {
    if (auto_exit) { exiting = 1; return; }
    if (loop_song) {
        position = batch_end = 0;
    } else if (count > 1 && (shuffle || (unsigned)loaded + 1 < count)) {
        move_track(1, 1);
    } else {
        state = STOPPED;
        status = "Finished";
    }
}
static unsigned span_at(const Plan *plan, unsigned time) {
    unsigned lo = 0, hi = plan->count;
    while (lo < hi) {
        unsigned mid = lo + (hi - lo) / 2;
        if (plan->spans[mid].end <= time) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}
static unsigned displayed_seconds(void) {
    if (remaining_time) return loaded < 0 ? 0 : (plans[plan_slot].length - position) / 100;
    return position / 100;
}
static void pump(void) {
    if (state != PLAYING) return;
    measure_batch(0);
    unsigned seconds = displayed_seconds();
    if (seconds != shown_second) { shown_second = seconds; dirty = 1; }
    if (position < batch_end) return;
    const Plan *plan = &plans[plan_slot];
    if (position >= plan->length) { finished(); dirty = 1; return; }
    Byte wire[32*3];
    unsigned result = position, count = 0, limit = position + BATCH_LIMIT;
    for (unsigned i = span_at(plan, position); i < plan->count && result < limit && count < 32; ++i) {
        const Segment *span = &plan->spans[i];
        unsigned end = span->end < limit ? span->end : limit;
        unsigned divisor = pitch_divisor(span->note);
        wire[count*3] = end - result;
        wire[count*3+1] = divisor;
        wire[count*3+2] = divisor >> 8;
        ++count;
        result = end;
    }
    if (midamp_speaker(wire, count) == 0) batch_end = result;
}
static void configure_voice(unsigned tr, unsigned ch) {
    if (loaded < 0) return;
    const Song *song = &songs[file_slot];
    if (tr >= song->count || ch >= 16 || !plan_song(&plans[plan_slot ^ 1], song, tr, ch)) {
        status = "No playable notes in that track and channel.";
        return;
    }
    unsigned old = state;
    stop_playback();
    state = old;
    plan_slot ^= 1;
    track = tr;
    channel = ch;
    status = state == PLAYING ? "Playing" : state == PAUSED ? "Paused" : "Stopped";
}
static void choose_track(int direction) {
    if (loaded < 0) return;
    const Song *song = &songs[file_slot];
    int index = track;
    for (unsigned n = 0; n < song->count; ++n) {
        index = (index + direction + (int)song->count) % (int)song->count;
        unsigned mask = song->tracks[index].channels;
        if (mask) {
            configure_voice(index, mask & (1u << channel) ? channel : first_channel(mask));
            return;
        }
    }
}
static void choose_channel(int direction) {
    if (loaded < 0) return;
    unsigned mask = songs[file_slot].tracks[track].channels;
    unsigned ch = channel;
    do { ch = (ch + direction) & 15; } while (!(mask & (1u << ch)));
    configure_voice(track, ch);
}
static void rewind_song(void) {
    measure_batch(1);
    position = batch_end = 0;
}
static void shift_pitch(int step) {
    if (transpose + step < -24 || transpose + step > 24) return;
    rewind_song();
    transpose += step;
}
static void delete_selected(void) {
    if (!selection) return;
    unsigned next = __builtin_ctzl(selection), kept = 0;
    int surviving_track = -1;
    for (unsigned i = 0; i < count; ++i) {
        if (selection & (1UL << i)) continue;
        if ((int)i == loaded) surviving_track = kept;
        if (i != kept) copy(playlist[kept], playlist[i], PATH);
        ++kept;
    }
    if (loaded >= 0 && surviving_track < 0) {
        stop_playback();
        track = channel = 0;
        status = "Stopped";
    }
    loaded = surviving_track;
    count = kept;
    unsigned last_page = count > ROWS ? count - ROWS : 0;
    if (first > last_page) first = last_page;
    if (count) select_item(next < count ? next : count - 1);
    else { selected = anchor = 0; selection = 0; }
    save_playlist();
}
static void add_and_save(const char *path) {
    if (!add_path(path)) { status = "Path is invalid or playlist is full."; return; }
    status = "File added.";
    save_playlist();
}
static int midi_name(const char *name, unsigned len) {
    if (len > 5 && name[len-5] == '.' && (name[len-4] | 32) == 'm' &&
        (name[len-3] | 32) == 'i' && (name[len-2] | 32) == 'd' && (name[len-1] | 32) == 'i') return 1;
    if (len <= 4 || name[len-4] != '.') return 0;
    unsigned a = name[len-3] | 32, b = name[len-2] | 32, c = name[len-1] | 32;
    return (a == 'm' && b == 'i' && c == 'd') || (a == 'k' && b == 'a' && c == 'r');
}
static const char *directory_name(const Byte *entry, char *alias) {
    if (entry[DIRENT_NAME]) return (const char *)entry + DIRENT_NAME;
    const Byte *name = entry + DIRENT_ALIAS;
    unsigned len = 0;
    while (len < 8 && name[len] != ' ') {
        alias[len] = name[len];
        ++len;
    }
    if (name[8] != ' ') {
        alias[len++] = '.';
        for (unsigned i = 8; i < 11 && name[i] != ' '; ++i) alias[len++] = name[i];
    }
    alias[len] = 0;
    return alias;
}
static void add_directory(const char *directory) {
    char path[PATH], alias[13];
    Byte entry[DIRENT_BYTES];
    unsigned prefix = copy(path, directory, sizeof(path));
    if (!prefix || directory[prefix] || prefix + 1 >= PATH) {
        status = "Folder path is too long.";
        return;
    }
    if (count == PLAYLIST) { status = "Playlist is full."; return; }
    long fd = OS(4, directory, 0, 0, 0);
    if (fd < 0) { status = "Cannot open this folder."; return; }
    if (path[prefix-1] != '/') path[prefix++] = '/';
    unsigned before = count;
    long size = 0;
    while (count < PLAYLIST && (size = OS(13, READDIR_UTF8_LONG, fd, entry, sizeof(entry))) == sizeof(entry)) {
        if (entry[0] & 0x18) continue; /* directories and volume labels */
        const char *name = directory_name(entry, alias);
        unsigned len = copy(path + prefix, name, sizeof(path) - prefix);
        if (!name[len] && midi_name(name, len)) add_path(path);
    }
    OS(6, fd, 0, 0, 0);
    if (count == before) {
        status = size < 0 ? "Cannot read this folder." : "No MIDI files to add.";
        return;
    }
    status = size < 0 ? "Folder read stopped. Added files kept." :
        count == PLAYLIST ? "Playlist is full." : "Folder added.";
    save_playlist();
}
static void add_selection(const char *path, unsigned mode) {
    if (mode == PICK_FOLDER) add_directory(path);
    else add_and_save(path);
}
static void edit_path(unsigned mode) {
    editing = mode;
    length = 0;
    text_input[0] = 0;
}
static void browse(unsigned mode) {
    if (midamp_picker_pid()) return;
    long result = mode == PICK_FOLDER ? open_folder_dialog() : open_file_dialog();
    if (result < 0) edit_path(mode);
    else picker_mode = mode;
}
static void paint(void) {
    midamp_box(0, 0, WIDTH, HEIGHT, BACK);
    static const char *const buttons[] = {"Prev","Play","Pause","Stop","Next"};
    for (int i = 0; i < 5; ++i) {
        midamp_box(8 + i*70, 8, 66, 23, PANEL);
        midamp_text(14 + i*70, 12, INK, buttons[i]);
    }
    midamp_box(360, 8, 72, 23, muted ? ON : PANEL);
    midamp_text(370, 12, INK, "Mute");
    midamp_box(8, 38, 424, 6, PANEL);
    if (loaded >= 0 && plans[plan_slot].length) {
        unsigned part = (Wide)position * 424 / plans[plan_slot].length;
        if (part) midamp_box(8, 38, part, 6, TITLE);
    }
    midamp_text(8, 51, TITLE, status);
    char time_text[] = "-00:00";
    shown_second = displayed_seconds();
    unsigned minutes = (shown_second / 60) % 100;
    time_text[1] += minutes / 10; time_text[2] += minutes % 10;
    time_text[4] += shown_second % 60 / 10; time_text[5] += shown_second % 10;
    midamp_text(8, 73, INK, time_text + !remaining_time);
    char stats[] = "Trk 00  Ch 00  Tone +00";
    stats[4] += track / 10; stats[5] += track % 10;
    stats[11] += channel / 10; stats[12] += channel % 10;
    unsigned magnitude = transpose < 0 ? -transpose : transpose;
    stats[20] = transpose < 0 ? '-' : '+';
    stats[21] += magnitude / 10; stats[22] += magnitude % 10;
    midamp_text(64, 73, INK, stats);
    for (unsigned i = first; i < count && i < first + ROWS; ++i) {
        int y = LIST_Y + (i - first)*ROW_HEIGHT;
        int marked = (selection >> i) & 1;
        midamp_box(8, y, 424, ROW_HEIGHT - 2, marked ? ON : PANEL);
        if (i == selected && !marked) midamp_box(8, y, 2, ROW_HEIGHT - 2, INK);
        char row[49];
        copy(row, basename(playlist[i]), sizeof(row));
        midamp_text(16, y + 2, i == (unsigned)loaded ? TITLE : INK, row);
    }
    if (editing) {
        midamp_box(8, 250, 424, 27, ON);
        unsigned tail = length > 50 ? length - 50 : 0;
        midamp_text(14, 255, INK, text_input + tail);
        midamp_text(8, 281, TITLE, editing == PICK_FOLDER ?
                    "Type folder path, Enter to add, Esc to cancel." :
                    "Type path, Enter to add, Esc to cancel.");
    } else {
        midamp_box(8, 250, 74, 23, PANEL);
        midamp_box(88, 250, 76, 23, PANEL);
        midamp_box(170, 250, 94, 23, PANEL);
        midamp_box(270, 250, 72, 23, loop_song ? ON : PANEL);
        midamp_box(348, 250, 84, 23, shuffle ? ON : PANEL);
        midamp_text(14, 253, INK, "Add F3");
        midamp_text(94, 253, INK, "Path F4");
        midamp_text(176, 253, INK, "Add Dir F5");
        midamp_text(276, 253, INK, "Repeat");
        midamp_text(354, 253, INK, "Shuffle");
        midamp_text(8, 281, TITLE, "Del remove   [ ] select voice   Home/End tone");
    }
    present(WIDTH, HEIGHT);
}
static void keyboard(unsigned event) {
    unsigned scan = event >> 8, ascii = event & 255;
    if (!scan || (scan & 128)) return;
    click_row = PLAYLIST;
    dirty = 1;
    if (editing) {
        if (scan == 1) editing = 0;
        else if (scan == 0x1c) { if (length) add_selection(text_input, editing); editing = 0; }
        else if (scan == 0x0e && length) text_input[--length] = 0;
        else if (ascii >= 32 && ascii < 127 && length + 1 < PATH) {
            text_input[length++] = ascii;
            text_input[length] = 0;
        }
        return;
    }
    if (choice && ascii >= '0' && ascii <= '9') {
        unsigned n = ascii - '0';
        if (choice == 1 && loaded >= 0 && n < songs[file_slot].count && songs[file_slot].tracks[n].channels)
            configure_voice(n, first_channel(songs[file_slot].tracks[n].channels));
        else if (choice == 2) configure_voice(track, n);
        else status = "No playable notes on that track.";
        choice = 0;
        return;
    }
    choice = 0;
    switch (scan) {
    case 1: exiting = 1; return;
    case 0x148: if (selected) extend_selection(selected - 1, midamp_modifiers() & KEY_SHIFT); return;
    case 0x150: if (selected + 1 < count) extend_selection(selected + 1, midamp_modifiers() & KEY_SHIFT); return;
    case 0x14b: choose_track(-1); return;
    case 0x14d: choose_channel(1); return;
    case 0x153: delete_selected(); return;
    case 0x1c: play(); return;
    case 0x110: move_track(0, 0); return;
    case 0x119: move_track(1, 0); return;
    case 0x122: if (state == STOPPED) play(); else pause_resume(); return;
    case 0x124: stop_playback(); status = "Stopped"; return;
    case 0x39: pause_resume(); return;
    case 0x3d: browse(PICK_FILE); return;
    case 0x3e: edit_path(PICK_FILE); return;
    case 0x3f: browse(PICK_FOLDER); return;
    case 0x0e: rewind_song(); return;
    case 0x147: shift_pitch(1); return;
    case 0x14f: shift_pitch(-1); return;
    case 0x1e:
        if (midamp_modifiers() & KEY_CTRL) selection = (1UL << count) - 1;
        return;
    }
    switch (ascii | 32) {
    case 'z': move_track(0, 0); break;
    case 'x': play(); break;
    case 'c': pause_resume(); break;
    case 'v': stop_playback(); status = "Stopped"; break;
    case 'b': move_track(1, 0); break;
    case 'm': measure_batch(1); muted = !muted; break;
    }
    if (ascii == '[' || ascii == ']') {
        choice = ascii == '[' ? 1 : 2;
        status = choice == 1 ? "Type track number (0-9)." : "Type channel number (0-9).";
    } else if (ascii == '\\' && loaded >= 0) {
        int current = loaded;
        stop_playback();
        if (prepare_track(current)) status = "Default voice selected.";
    }
}
static void click_track(unsigned row, unsigned point, unsigned tick) {
    unsigned modifiers = midamp_modifiers() & (KEY_SHIFT | KEY_CTRL);
    extend_selection(row, modifiers);
    if (modifiers) {
        click_row = PLAYLIST;
        return;
    }
    if (row == click_row) {
        int dx = (int)(point & 65535) - (int)(click_point & 65535);
        int dy = (int)(point >> 16) - (int)(click_point >> 16);
        long interval = OS(13, POINTER_CONFIG, DOUBLE_CLICK, -1, 0);
        if (interval > 0 && tick - click_tick <= (unsigned long)interval &&
            dx >= -4 && dx <= 4 && dy >= -4 && dy <= 4) {
            click_row = PLAYLIST;
            play();
            return;
        }
    }
    click_row = row;
    click_point = point;
    click_tick = tick;
}
static void pointer(unsigned point, unsigned tick) {
    unsigned x = point & 65535, y = point >> 16;
    if (editing || x < 8 || x >= 432) return;
    dirty = 1;
    if (y >= LIST_Y && y < LIST_Y + ROWS*ROW_HEIGHT) {
        unsigned row = first + (y - LIST_Y) / ROW_HEIGHT;
        if (row < count && (y - LIST_Y) % ROW_HEIGHT < ROW_HEIGHT - 2) {
            click_track(row, point, tick);
            return;
        }
    }
    click_row = PLAYLIST;
    if (y >= 8 && y < 31) {
        switch ((x - 8) / 70) {
        case 0: move_track(0, 0); break;
        case 1: play(); break;
        case 2: pause_resume(); break;
        case 3: stop_playback(); status = "Stopped"; break;
        case 4: move_track(1, 0); break;
        default: measure_batch(1); muted = !muted; break;
        }
    } else if (x < 56 && y >= 73 && y < 89) {
        remaining_time = !remaining_time;
    } else if (y >= 250 && y < 273) {
        if (x < 82) browse(PICK_FILE);
        else if (x >= 88 && x < 164) edit_path(PICK_FILE);
        else if (x >= 170 && x < 264) browse(PICK_FOLDER);
        else if (x >= 270 && x < 342) loop_song = !loop_song;
        else if (x >= 348) shuffle = !shuffle;
    }
}
void midamp_main(const char *argument) {
    loaded = -1;
    click_row = PLAYLIST;
    state = STOPPED;
    status = "Stopped";
    OS(13, WINDOW_CONTROL, ALLOW_SHADE, 0, 0);
    // Separate playlist storage from the two fixed MIDI decoder workspaces.
    long base = OS(13, 57, 2 * PLAYLIST * PATH + 1, 0, 0);
    if (base <= 0) return;
    playlist = (char (*)[PATH])base;
    serialized = (char *)(playlist + PLAYLIST);
    read_playlist();
    if (*argument) {
        int flag = (argument[1] == ' ') ? (argument[0] | 32) : 0;
        const char *path = flag == 'p' || flag == 'h' || flag == 'w' ? argument + 2 : argument;
        if (add_path(path) && prepare_track(selected)) {
            if (flag == 'h') {
                auto_exit = 1;
                OS(13, WINDOW_CONTROL, TOGGLE_SHADE, 0, 0);
            }
            if (flag == 'p' || flag == 'h') play();
            else status = "Ready";
        }
    }
    dirty = 1;
    while (!exiting) {
        if (dirty) { paint(); dirty = 0; }
        long pending = midamp_picker_pid();
        long events = OS(15, 1 | 2 | 16 | (pending ? 256 : 0),
                         state == PLAYING ? 1 : -1, 0, pending);
        if (events < 0 || (events & 16)) break;
        if (events & 1) keyboard(key_event());
        if (events & 2) {
            unsigned tick;
            unsigned point = midamp_click(&tick);
            pointer(point, tick);
        }
        if (pending) {
            const char *path = midamp_picker();
            if (path) { add_selection(path, picker_mode); dirty = 1; }
        }
        pump();
    }
    stop_playback();
}
