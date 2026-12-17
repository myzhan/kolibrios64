// Keep recent directory handles open. For deeper paths, replay the prefix of
// an evicted directory on return, charging each skipped record to the slice.
enum { INFO_HANDLES = 8, INFO_SLICE = 16 };
typedef struct {
    unsigned length, consumed, skip;
    int handle; // fd + 1, including descriptor zero
} InfoFrame;
static struct {
    unsigned running, marked, next, depth;
    unsigned long painted;
    InfoFrame frames[PATH_LIMIT / 2];
} info;

static void close_info_frame(InfoFrame *frame) {
    if (frame->handle) OS(SYS_CLOSE, frame->handle - 1, 0, 0, 0);
    frame->handle = 0;
}

static void stop_info(void) {
    while (info.depth) close_info_frame(&info.frames[--info.depth]);
    info.running = 0;
}

static void push_info(unsigned length) {
    if (info.depth >= INFO_HANDLES)
        close_info_frame(&info.frames[info.depth - INFO_HANDLES]);
    info.frames[info.depth++] = (InfoFrame){.length = length};
}

static void scan_info_entry(void) {
    InfoFrame *frame = &info.frames[info.depth - 1];
    source_path[frame->length] = 0;
    if (!frame->handle) {
        long fd = OS(SYS_OPEN, source_path, 0, 0, 0);
        if (fd < 0) {
            totals.partial = 1;
            --info.depth;
            return;
        }
        frame->handle = fd + 1;
        frame->skip = frame->consumed;
        return;
    }
    Dirent *entry = read_buffer;
    long bytes = OS(SYS_SYSTEM, 105, frame->handle - 1, entry, sizeof(*entry));
    if (bytes != sizeof(*entry)) {
        if (bytes || frame->skip) totals.partial = 1;
        close_info_frame(frame);
        --info.depth;
        return;
    }
    if (frame->skip) {
        --frame->skip;
        return;
    }
    ++frame->consumed;
    if (!(entry->attr & DIRECTORY)) {
        totals.bytes += entry->size;
        ++totals.files;
        return;
    }
    ++totals.directories;
    unsigned at = frame->length + 1;
    if (at >= PATH_LIMIT || info.depth == PATH_LIMIT / 2) {
        totals.partial = 1;
        return;
    }
    char alias[13];
    const char *name = entry->name;
    unsigned n = copy_text(source_path + at, PATH_LIMIT - at, name);
    if (!n || name[n]) {
        alias_name(alias, entry->raw_name);
        n = copy_text(source_path + at, PATH_LIMIT - at, alias);
        if (!n || alias[n]) {
            totals.partial = 1;
            return;
        }
    }
    source_path[at - 1] = '/';
    push_info(at + n);
}

static int advance_info(void) {
    Pane *pane = &panes[active];
    for (unsigned step = 0; step < INFO_SLICE; ++step) {
        if (info.depth) {
            scan_info_entry();
            continue;
        }
        if (info.next == pane->count) {
            info.running = 0;
            return 1;
        }
        unsigned i = info.next++;
        Item *item = &pane->items[i];
        if (item->parent || (info.marked ? !item->marked : i != pane->selected)) continue;
        if (!item_path(source_path, pane, item)) {
            totals.partial = 1;
            continue;
        }
        if (!info.marked) {
            copy_text(info_path, PATH_LIMIT, source_path);
            info.next = pane->count;
        }
        if (item->directory) {
            ++totals.directories;
            unsigned length = 0;
            while (source_path[length]) ++length;
            push_info(length);
        } else {
            ++totals.files;
            totals.bytes += item->bytes;
        }
    }
    unsigned long now = clock_ticks();
    if (now - info.painted < 5) return 0;
    info.painted = now;
    return 1;
}

static void show_file_info(void) {
    Pane *pane = &panes[active];
    info.marked = marked_count(pane);
    if (!info.marked && (!pane->count || pane->items[pane->selected].parent)) return;
    totals = (FileTotals){0};
    copy_text(info_path, PATH_LIMIT, pane->path);
    info.next = info.marked ? 0 : pane->selected;
    info.painted = clock_ticks();
    info.running = 1;
    dialog = FILE_INFO;
    advance_info();
}
