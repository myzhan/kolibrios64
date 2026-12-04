extern long native_call(long, long, long, long, long);
extern long load_bounded(const char *, void *, unsigned long);
extern long midamp_speaker(const void *, unsigned);
extern unsigned key_event(void);
extern int click_event(void), open_file_dialog(void), midamp_picker_pending(void);
extern const char *midamp_picker(void);
extern void midamp_text(int, int, unsigned, const char *);
extern void midamp_box(int, int, int, int, unsigned);
extern void present(int, int);
extern void *memcpy(void *, const void *, unsigned long);
extern void *memset(void *, int, unsigned long);

#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#include "midi.c"

enum { WIDTH = 440, HEIGHT = 300, PATH = 128, PLAYLIST = 40, FILE_LIMIT = 524288,
       ROWS = 7, LIST_Y = 96, ROW_HEIGHT = 21, BATCH_LIMIT = 40 };
enum { STOPPED, PLAYING, PAUSED };
enum { BACK = 0x182532, PANEL = 0x263b4c, ON = 0x365672, INK = 0xe9edf2, TITLE = 0xade8f4 };
static const char playlist_file[] = "/SETTINGS/MIDAMP.LST";
static Byte files[2][FILE_LIMIT];
static Song songs[2];
static Plan plans[2];
static unsigned file_slot, plan_slot, track, channel, position, batch_end, state;
static unsigned count, selected, first, loop_song, shuffle, muted, exiting, auto_exit;
static unsigned editing, length, choice, random_seed, dirty, elapsed_second;
static int transpose, loaded;
static char playlist[PLAYLIST][PATH], text_input[PATH], serialized[PLAYLIST*PATH + 1];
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
static void select_item(unsigned index) {
    selected = index;
    if (selected < first) first = selected;
    if (selected >= first + ROWS) first = selected - ROWS + 1;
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
    long n = load_bounded(playlist_file, serialized, sizeof(serialized) - 1);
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
    first = selected = 0;
}
static void save_playlist(void) {
    unsigned n = 0;
    for (unsigned i = 0; i < count; ++i) {
        n += copy(serialized + n, playlist[i], PATH);
        serialized[n++] = '\n';
    }
    if (OS(11, 0, playlist_file, serialized, n) < 0) status = "Playlist could not be saved.";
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
static void play(void) {
    if (!count) { status = "Add a MIDI file with F3 or F4."; return; }
    stop_playback();
    if (loaded != (int)selected && !prepare_track(selected)) return;
    state = PLAYING;
    status = "Playing";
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
static void move_track(int forward) {
    if (!count) return;
    unsigned current = loaded < 0 ? selected : (unsigned)loaded;
    unsigned target = forward ? (current + 1) % count : (current + count - 1) % count;
    if (shuffle && count > 1) {
        random_seed = random_seed * 1664525u + 1013904223u;
        target = (current + 1 + (random_seed >> 8) % (count - 1)) % count;
    }
    select_item(target);
    play();
}
static void finished(void) {
    if (auto_exit) { exiting = 1; return; }
    if (loop_song) {
        position = batch_end = 0;
    } else if (count > 1 && (shuffle || (unsigned)loaded + 1 < count)) {
        move_track(1);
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
static void pump(void) {
    if (state != PLAYING) return;
    measure_batch(0);
    if (position / 100 != elapsed_second) { elapsed_second = position / 100; dirty = 1; }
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
    if (!count) return;
    if (loaded == (int)selected) { stop_playback(); loaded = -1; status = "Stopped"; }
    else if (loaded > (int)selected) --loaded;
    for (unsigned i = selected; i + 1 < count; ++i) copy(playlist[i], playlist[i+1], PATH);
    --count;
    if (count && selected >= count) select_item(count - 1);
    else if (!count) selected = first = 0;
    save_playlist();
}
static void add_and_save(const char *path) {
    if (!add_path(path)) { status = "Path is invalid or playlist is full."; return; }
    status = "File added.";
    save_playlist();
}
static void edit_path(void) {
    editing = 1;
    length = 0;
    text_input[0] = 0;
}
static void browse(void) {
    if (open_file_dialog() < 0) edit_path();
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
    char stats[] = "00:00  Trk 00  Ch 00  Tone +00";
    unsigned seconds = position / 100, minutes = (seconds / 60) % 100;
    stats[0] += minutes / 10; stats[1] += minutes % 10;
    stats[3] += seconds % 60 / 10; stats[4] += seconds % 10;
    stats[11] += track / 10; stats[12] += track % 10;
    stats[18] += channel / 10; stats[19] += channel % 10;
    unsigned magnitude = transpose < 0 ? -transpose : transpose;
    stats[27] = transpose < 0 ? '-' : '+';
    stats[28] += magnitude / 10; stats[29] += magnitude % 10;
    midamp_text(8, 73, INK, stats);
    for (unsigned i = first; i < count && i < first + ROWS; ++i) {
        int y = LIST_Y + (i - first)*ROW_HEIGHT;
        midamp_box(8, y, 424, ROW_HEIGHT - 2, i == selected ? ON : PANEL);
        char row[49];
        copy(row, basename(playlist[i]), sizeof(row));
        midamp_text(16, y + 2, i == (unsigned)loaded ? TITLE : INK, row);
    }
    if (editing) {
        midamp_box(8, 250, 424, 27, ON);
        unsigned tail = length > 50 ? length - 50 : 0;
        midamp_text(14, 255, INK, text_input + tail);
        midamp_text(8, 281, TITLE, "Type path, Enter to add, Esc to cancel.");
    } else {
        midamp_box(8, 250, 92, 23, PANEL);
        midamp_box(106, 250, 92, 23, PANEL);
        midamp_box(204, 250, 100, 23, loop_song ? ON : PANEL);
        midamp_box(310, 250, 122, 23, shuffle ? ON : PANEL);
        midamp_text(14, 253, INK, "Add F3");
        midamp_text(112, 253, INK, "Path F4");
        midamp_text(210, 253, INK, "Repeat");
        midamp_text(316, 253, INK, "Shuffle");
        midamp_text(8, 281, TITLE, "Del remove   [ ] select voice   Home/End tone");
    }
    present(WIDTH, HEIGHT);
}
static void keyboard(unsigned event) {
    unsigned scan = event >> 8, ascii = event & 255;
    if (!scan || (scan & 128)) return;
    dirty = 1;
    if (editing) {
        if (scan == 1) editing = 0;
        else if (scan == 0x1c) { if (length) add_and_save(text_input); editing = 0; }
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
    case 0x148: if (selected) select_item(selected - 1); return;
    case 0x150: if (selected + 1 < count) select_item(selected + 1); return;
    case 0x14b: choose_track(-1); return;
    case 0x14d: choose_channel(1); return;
    case 0x153: delete_selected(); return;
    case 0x1c: play(); return;
    case 0x39: pause_resume(); return;
    case 0x3d: browse(); return;
    case 0x3e: edit_path(); return;
    case 0x0e: rewind_song(); return;
    case 0x147: shift_pitch(1); return;
    case 0x14f: shift_pitch(-1); return;
    }
    switch (ascii | 32) {
    case 'z': move_track(0); break;
    case 'x': play(); break;
    case 'c': pause_resume(); break;
    case 'v': stop_playback(); status = "Stopped"; break;
    case 'b': move_track(1); break;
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
static void pointer(unsigned point) {
    unsigned x = point & 65535, y = point >> 16;
    if (editing || x < 8 || x >= 432) return;
    dirty = 1;
    if (y >= 8 && y < 31) {
        switch ((x - 8) / 70) {
        case 0: move_track(0); break;
        case 1: play(); break;
        case 2: pause_resume(); break;
        case 3: stop_playback(); status = "Stopped"; break;
        case 4: move_track(1); break;
        default: measure_batch(1); muted = !muted; break;
        }
    } else if (y >= LIST_Y && y < LIST_Y + ROWS*ROW_HEIGHT) {
        unsigned row = first + (y - LIST_Y) / ROW_HEIGHT;
        if (row < count) select_item(row);
    } else if (y >= 250 && y < 273) {
        if (x < 100) browse();
        else if (x < 198) edit_path();
        else if (x < 304) loop_song = !loop_song;
        else shuffle = !shuffle;
    }
}
void midamp_main(const char *argument) {
    loaded = -1;
    state = STOPPED;
    status = "Stopped";
    read_playlist();
    if (*argument) {
        int flag = (argument[1] == ' ') ? (argument[0] | 32) : 0;
        const char *path = flag == 'p' || flag == 'h' || flag == 'w' ? argument + 2 : argument;
        if (add_path(path) && (flag == 'p' || flag == 'h')) {
            auto_exit = flag == 'h';
            play();
        }
    }
    dirty = 1;
    while (!exiting) {
        if (dirty) { paint(); dirty = 0; }
        int pending = midamp_picker_pending();
        long events = OS(15, 1 | 2 | 16 | (pending ? 64 : 0),
                         state == PLAYING ? 1 : pending ? 10 : -1, 0, 0);
        if (events & 16) break;
        if (events & 1) keyboard(key_event());
        if (events & 2) pointer(click_event());
        if (pending) {
            const char *path = midamp_picker();
            if (path) { add_and_save(path); dirty = 1; }
        }
        pump();
    }
    stop_playback();
}
