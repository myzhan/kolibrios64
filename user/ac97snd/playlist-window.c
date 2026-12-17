/* The playlist is a separate native window. Two owned pipe endpoints
 * carry complete snapshots and controls between it and the player. */
enum { PROC_SPAWN = 0, PIPE_READ = 19, PIPE_WRITE = 20, PIPE_CLOSE = 21, PIPE_TRANSFER = 22 };
enum { PIPE_AGAIN = -12, PIPE_MISSING = -3, LIST_LABEL = 42, LIST_ROW = 18, LIST_ROWS = 19 };
enum { LIST_PLAY_TRACK = 1, LIST_CONTROL = 2 };

struct list_snapshot {
    unsigned count, active, version;
    char labels[TRACKS][LIST_LABEL];
};

struct list_request {
    unsigned operation, argument, version;
};

static_assert(sizeof(struct list_snapshot) <= 4096);
static struct list_snapshot list_view;

static int open_window(const char *title, unsigned height, unsigned top) {
    return !OS(13, 35, title, length(title), 0) &&
           !OS(13, 31, WIDTH | height << 16, 184 | top << 16, 0) &&
           !OS(13, 72, 1, 0, 0);
}

static void close_pipe(long handle) {
    if (handle) OS(10, PIPE_CLOSE, handle, 0, 0);
}

static void close_playlist_window(void) {
    close_pipe(playlist_input);
    close_pipe(playlist_output);
    playlist_input = playlist_output = 0;
}

/* Handles are opaque. Pass the kernel's two returned values to the child. */
static char *write_handle(char *out, unsigned long handle) {
    char reversed[20];
    unsigned count = 0;
    do {
        reversed[count++] = '0' + handle % 10;
        handle /= 10;
    } while (handle);
    while (count) *out++ = reversed[--count];
    return out;
}

static void toggle_playlist_window(void) {
    if (playlist_input) {
        close_playlist_window();
        return;
    }
    long to_child[2] = {0}, to_player[2] = {0};
    if (!create_pipe(to_child) && !create_pipe(to_player)) {
        char args[56] = "--playlist ";
        char *end = write_handle(args + 11, to_child[0]);
        *end++ = ' ';
        *write_handle(end, to_player[1]) = 0;
        long pid = OS(10, PROC_SPAWN, "/PROGRAMS/AC97SND.BIN", args, 0);
        if (pid > 0 && !OS(10, PIPE_TRANSFER, to_child[0], pid, 0) &&
            !OS(10, PIPE_TRANSFER, to_player[1], pid, 0)) {
            playlist_input = to_player[0];
            playlist_output = to_child[1];
            playlist_dirty = 1;
            return;
        }
    }
    close_pipe(to_child[0]);
    close_pipe(to_child[1]);
    close_pipe(to_player[0]);
    close_pipe(to_player[1]);
    message = "Could not open the playlist window.";
}

static int poll_playlist_window(void) {
    if (!playlist_input) return 0;
    struct list_request request;
    long received = pipe_io(PIPE_READ, playlist_input, &request, sizeof(request));
    if (received != sizeof(request) && received != PIPE_AGAIN) {
        close_playlist_window();
        return 1;
    }
    if (received == sizeof(request)) {
        if (request.operation == LIST_PLAY_TRACK && request.version == playlist_version)
            start_track(request.argument);
        if (request.operation == LIST_CONTROL && request.argument < NO_ACTION) command(request.argument);
    }
    if (playlist_dirty) {
        list_view.count = tracks;
        list_view.active = selected;
        list_view.version = playlist_version;
        for (unsigned i = 0; i < tracks; ++i) {
            const char *label = name(playlist[i]);
            unsigned count = length(label);
            if (count >= LIST_LABEL) count = LIST_LABEL - 1;
            memcpy(list_view.labels[i], label, count);
            list_view.labels[i][count] = 0;
        }
        long sent = pipe_io(PIPE_WRITE, playlist_output, &list_view, sizeof(list_view));
        if (sent == sizeof(list_view)) playlist_dirty = 0;
        else if (sent != PIPE_AGAIN) close_playlist_window();
    }
    return received == sizeof(request) || !playlist_input;
}

static long read_handle(const char **argument) {
    const char *p = *argument;
    unsigned long result = 0;
    while (*p >= '0' && *p <= '9') {
        unsigned digit = *p++ - '0';
        if (result > (LONG_MAX - digit) / 10) return 0;
        result = result * 10 + digit;
    }
    *argument = p;
    return (long)result;
}

static void draw_playlist(unsigned cursor, unsigned first) {
    box(0, 0, WIDTH, PLAYLIST_HEIGHT, BACK);
    for (unsigned row = 0; row < LIST_ROWS && first + row < list_view.count; ++row) {
        unsigned item = first + row;
        unsigned y = 8 + row * LIST_ROW;
        box(8, y, WIDTH - 16, LIST_ROW - 1, item == cursor ? SELECTED : PANEL);
        draw_text(16, y + 1, item == list_view.active ? GREEN : INK, list_view.labels[item]);
    }
    if (!list_view.count) draw_text(16, 9, MUTED, "No tracks.");
    present(WIDTH, PLAYLIST_HEIGHT);
}

static unsigned list_cursor(long wanted) {
    if (wanted < 0 || !list_view.count) return 0;
    if ((unsigned long)wanted >= list_view.count) return list_view.count - 1;
    return (unsigned)wanted;
}

static int valid_snapshot(void) {
    if (list_view.count > TRACKS) return 0;
    for (unsigned i = 0; i < list_view.count; ++i)
        list_view.labels[i][LIST_LABEL - 1] = 0;
    return 1;
}

static int playlist_window(const char *args) {
    if (OS(13, 82, 0, 0, 0)) return 1;
    long input_handle = read_handle(&args);
    if (!input_handle || *args++ != ' ') return 1;
    long output_handle = read_handle(&args);
    if (!output_handle || *args) return 1;

    /* The child can enter Ring 3 before the parent transfers the pipes. */
    long received = PIPE_MISSING;
    for (unsigned ticks = 0; ticks < 100; ++ticks) {
        received = pipe_io(PIPE_READ, input_handle, &list_view, sizeof(list_view));
        if (received != PIPE_MISSING && received != PIPE_AGAIN) break;
        OS(15, 0, 1, 0, 0);
    }
    if (received != sizeof(list_view) || !valid_snapshot() ||
        !open_window("PLAYLIST", PLAYLIST_HEIGHT, 326) || OS(13, 82, 1, 0, 0)) return 1;
    unsigned cursor = list_cursor(list_view.active), first = 0;
    struct list_request pending = {0};
    for (;;) {
        if (cursor < first) first = cursor;
        if (cursor >= first + LIST_ROWS) first = cursor + 1 - LIST_ROWS;
        draw_playlist(cursor, first);
        do {
            if (pending.operation) {
                long sent = pipe_io(PIPE_WRITE, output_handle, &pending, sizeof(pending));
                if (sent == sizeof(pending)) pending.operation = 0;
                else if (sent != PIPE_AGAIN) return 0;
            }
            unsigned mask = WAIT_KEY | WAIT_CLICK | WAIT_WHEEL | WAIT_CLOSE | WAIT_PIPE;
            long events = OS(15, mask, pending.operation ? 2 : -1, input_handle, 0);
            if (events < 0 || (events & WAIT_CLOSE)) return 0;
            received = pipe_io(PIPE_READ, input_handle, &list_view, sizeof(list_view));
            if (received == sizeof(list_view) && valid_snapshot()) cursor = list_cursor(list_view.active);
            else if (received != PIPE_AGAIN) return 0;
            if (events & WAIT_KEY) {
                unsigned scan = (unsigned)key_event() >> 8;
                unsigned action = media_action(scan);
                switch (scan) {
                case 1: case 0x19: return 0;
                case 0x148: cursor = list_cursor((long)cursor - 1); break;
                case 0x150: cursor = list_cursor((long)cursor + 1); break;
                case 0x1c: pending = (struct list_request){LIST_PLAY_TRACK, cursor, list_view.version}; break;
                case 0x2c: action = PREVIOUS; break;
                case 0x2d: action = PLAY; break;
                case 0x2e: action = PAUSE; break;
                case 0x2f: action = STOP; break;
                case 0x30: action = NEXT; break;
                case 0x147: action = LOUD; break;
                case 0x14f: action = QUIET; break;
                case 0x53: case 0x153: action = BALANCE_LEFT; break;
                case 0x51: case 0x151: action = BALANCE_RIGHT; break;
                }
                if (action < NO_ACTION) pending = (struct list_request){LIST_CONTROL, action};
            }
            if (events & WAIT_CLICK) {
                unsigned xy = (unsigned)click_event();
                unsigned x = xy & 0xffff, y = xy >> 16;
                if (x >= 8 && x < WIDTH - 8 && y >= 8 && y < 8 + LIST_ROWS * LIST_ROW) {
                    unsigned item = first + (y - 8) / LIST_ROW;
                    if (item < list_view.count) {
                        cursor = item;
                        pending = (struct list_request){LIST_PLAY_TRACK, cursor, list_view.version};
                    }
                }
            }
            if (events & WAIT_WHEEL) cursor = list_cursor((long)cursor - OS(13, 50, 0, 0, 0));
            if (events || received == sizeof(list_view)) break;
        } while (1);
    }
}
