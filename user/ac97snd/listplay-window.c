/* ListPlay keeps the open list and its playback in one native window. */
enum { LISTPLAY_ROWS = 17, LISTPLAY_STATUS_Y = 316, LISTPLAY_CONTROLS_Y = 337 };

static void draw_listplay(unsigned cursor, unsigned first) {
    box(0, 0, WIDTH, PLAYLIST_HEIGHT, BACK);
    for (unsigned row = 0; row < LISTPLAY_ROWS && first + row < tracks; ++row) {
        unsigned item = first + row, y = 8 + row * LIST_ROW;
        box(8, y, WIDTH - 16, LIST_ROW - 1, item == cursor ? SELECTED : PANEL);
        draw_text(16, y + 1, mode != STOPPED && item == selected ? GREEN : INK,
                  name(playlist[item]));
    }
    draw_text(8, LISTPLAY_STATUS_Y, MUTED, message ? message :
              mode == PLAYING || mode == DRAINING ? "Playing" :
              mode == PAUSED ? "Paused" : tracks ? "Select a track to play." : "Open a playlist.");
    box(8, LISTPLAY_CONTROLS_Y, 94, 21, PANEL);
    draw_text(14, LISTPLAY_CONTROLS_Y + 2, INK, "Open F3");
    box(110, LISTPLAY_CONTROLS_Y, 62, 21, PANEL);
    draw_text(116, LISTPLAY_CONTROLS_Y + 2, INK, "Stop");
    box(180, LISTPLAY_CONTROLS_Y, 42, 21, PANEL);
    draw_text(192, LISTPLAY_CONTROLS_Y + 2, INK, "^");
    box(230, LISTPLAY_CONTROLS_Y, 42, 21, PANEL);
    draw_text(242, LISTPLAY_CONTROLS_Y + 2, INK, "v");
    present(WIDTH, PLAYLIST_HEIGHT);
}

static unsigned listplay_cursor(long position) {
    if (position < 0 || !tracks) return 0;
    return (unsigned long)position < tracks ? (unsigned)position : tracks - 1;
}

static int listplay_window(const char *argument) {
    if (!open_window("ListPlay", PLAYLIST_HEIGHT, 168)) return 1;
    repeat_playlist = 1;
    load_playlist(argument, 1);
    unsigned cursor = 0, first = 0;
    int redraw = 1;
    for (;;) {
        unsigned before = selected, before_mode = mode;
        const char *before_message = message;
        pump_playback();
        if (selected != before) {
            cursor = selected;
            redraw = 1;
        }
        if (redraw || mode != before_mode || message != before_message) {
            if (cursor < first) first = cursor;
            if (cursor >= first + LISTPLAY_ROWS) first = cursor + 1 - LISTPLAY_ROWS;
            draw_listplay(cursor, first);
        }
        long picker = picker_process();
        unsigned mask = WAIT_KEY | WAIT_CLICK | WAIT_WHEEL | WAIT_CLOSE;
        if (picker) mask |= WAIT_CHILD;
        long events = OS(15, mask, mode == PLAYING || mode == DRAINING ? 1 : -1, 0, picker);
        if (events < 0 || (events & WAIT_CLOSE)) break;
        redraw = events != 0;
        const char *chosen = picked_file();
        if (chosen) {
            load_playlist(chosen, 1);
            cursor = first = 0;
            redraw = 1;
        }
        if (events & WAIT_KEY) {
            unsigned scan = (unsigned)key_event() >> 8;
            switch (scan) {
            case 1: goto done;
            case 0x3d: open_file_dialog(); break;
            case 0x148: cursor = listplay_cursor((long)cursor - 1); break;
            case 0x150: cursor = listplay_cursor((long)cursor + 1); break;
            case 0x149: cursor = listplay_cursor((long)cursor - LISTPLAY_ROWS); break;
            case 0x151: cursor = listplay_cursor((long)cursor + LISTPLAY_ROWS); break;
            case 0x1c: if (tracks) start_track(cursor); break;
            case 0x2f: case 0x124: close_track(); message = 0; break;
            case 0x122:
                if (mode == STOPPED && tracks) start_track(cursor);
                else command(TOGGLE);
                break;
            case 0x110: case 0x119:
                if (tracks) {
                    unsigned from = mode == STOPPED ? cursor : selected;
                    cursor = (from + (scan == 0x119 ? 1 : tracks - 1)) % tracks;
                    start_track(cursor);
                }
                break;
            }
        }
        if (events & WAIT_CLICK) {
            unsigned xy = (unsigned)click_event(), x = xy & 0xffff, y = xy >> 16;
            if (x >= 8 && x < WIDTH - 8 && y >= 8 && y < 8 + LISTPLAY_ROWS * LIST_ROW) {
                unsigned item = first + (y - 8) / LIST_ROW;
                if (item < tracks) {
                    cursor = item;
                    start_track(cursor);
                }
            } else if (y >= LISTPLAY_CONTROLS_Y && y < LISTPLAY_CONTROLS_Y + 21) {
                if (x >= 8 && x < 102) open_file_dialog();
                if (x >= 110 && x < 172) { close_track(); message = 0; }
                if (x >= 180 && x < 222) cursor = listplay_cursor((long)cursor - 1);
                if (x >= 230 && x < 272) cursor = listplay_cursor((long)cursor + 1);
            }
        }
        if (events & WAIT_WHEEL) cursor = listplay_cursor((long)cursor - OS(13, 50, 0, 0, 0));
    }
done:
    close_track();
    return 0;
}
