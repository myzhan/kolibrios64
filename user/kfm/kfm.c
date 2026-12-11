extern long native_call(long, long, long, long, long);
extern unsigned key_event(void), kfm_media(unsigned long *), kfm_modifiers(void);
extern int click_event(void), kfm_scroll(unsigned *);
extern long clock_ticks(void), kfm_open(const char *);
extern long kfm_mutate(unsigned, const char *, const char *, unsigned long);
extern void kfm_text(int, int, unsigned, const char *);
extern void kfm_box(int, int, int, int, unsigned), present(int, int);
extern void *memcpy(void *, const void *, unsigned long);

#define OS(n, a, b, c, d) native_call(n, (long)(a), (long)(b), (long)(c), (long)(d))

enum {
    WIDTH = 800, HEIGHT = 440, PANE_WIDTH = 392, LIST_TOP = 52, ROW_HEIGHT = 17,
    VISIBLE_ROWS = 20, ITEM_LIMIT = 1024, READ_BATCH = 16, PATH_LIMIT = 128,
    DIRECTORY = 0x10, PATH_ROW = 12, FOOTER_Y = 408,
    PHYSICAL_VOLUMES = 4, TEMP_VOLUMES = 10, IMAGE_FIRST = PHYSICAL_VOLUMES + TEMP_VOLUMES,
    OPTICAL_FIRST = IMAGE_FIRST + 32, OPTICAL_DRIVES = 6,
    VOLUME_LIMIT = OPTICAL_FIRST + OPTICAL_DRIVES, DISK_ROWS = 5, INFO_TREE_DEPTH = 8
};
enum { BACK = 0x182532, PANEL = 0x263b4c, SELECTED = 0x365672,
       TEXT = 0xe9edf2, TITLE = 0xade8f4, MUTED = 0xacbccd, MARKED = 0xffd68c };
enum { BY_NAME, BY_EXTENSION, BY_SIZE, BY_DATE };
enum { BROWSE, HELP, DISKS, NEW_FOLDER, COPY_ITEMS, MOVE_ITEMS, DELETE_ITEMS, FILE_INFO };
enum { SYS_OPEN = 4, SYS_CLOSE = 6, SYS_PROCESS = 10, SYS_VOLUMES = 12,
       SYS_SYSTEM = 13, SYS_WAIT = 15 };
enum { MAKE_DIR = 1, DELETE_FILE = 2, MOVE = 3, COPY = 4, DELETE_TREE = 10 };
enum { SHIFT = 3, CTRL = 4, ALT = 8 };
enum { VOLUMES_MEDIUM = 0x32444d56, SYSTEM_OPTICAL_TRAY = 75,
       OPTICAL_LIST = 0, OPTICAL_EJECT = 1, OPTICAL_LOAD = 2 };

typedef struct {
    unsigned attr, padding;
    unsigned long size;
    char raw_name[11], reserved;
    unsigned modified;
    char name[224];
} Dirent;

typedef struct {
    unsigned long bytes;
    unsigned modified;
    unsigned char directory, marked, parent;
    char alias[13], name[224];
} Item;

typedef struct {
    char path[PATH_LIMIT];
    unsigned count, selected, first, sort, volume, root_length, failed, truncated;
    Item items[ITEM_LIMIT];
} Pane;

typedef struct {
    unsigned long bytes, files, directories;
    unsigned partial;
} FileTotals;

_Static_assert(sizeof(Dirent) == 256, "UTF-8 directory ABI");
_Static_assert(sizeof(Item) == 256, "directory item layout");

static Pane panes[2];
static Dirent read_buffer[READ_BATCH];
static unsigned active, dialog, dialog_pane, volume_choice, volume_scroll;
static unsigned clicked_pane, clicked_row;
static unsigned long media_generation, volume_mask, disk_choices;
static unsigned optical_drives;
static long last_click;
static const char *status;
static char prompt[PATH_LIMIT], source_path[PATH_LIMIT], dest_path[PATH_LIMIT];
static FileTotals totals;
static char info_path[PATH_LIMIT];

static unsigned copy_text(char *out, unsigned cap, const char *in) {
    unsigned n = 0;
    while (n + 1 < cap && in[n]) {
        out[n] = in[n];
        ++n;
    }
    out[n] = 0;
    return n;
}

static unsigned lower(unsigned c) {
    return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
}

static int compare_text(const char *a, const char *b) {
    while (*a && lower((unsigned char)*a) == lower((unsigned char)*b)) {
        ++a;
        ++b;
    }
    return (int)lower((unsigned char)*a) - (int)lower((unsigned char)*b);
}

static const char *extension(const char *name) {
    const char *dot = 0;
    while (*name) {
        if (*name == '.') dot = name + 1;
        ++name;
    }
    return dot ? dot : name;
}

static int precedes(const Item *a, const Item *b, unsigned sort) {
    if (a->parent != b->parent) return a->parent > b->parent;
    if (a->directory != b->directory) return a->directory > b->directory;
    if (sort == BY_SIZE && a->bytes != b->bytes) return a->bytes < b->bytes;
    if (sort == BY_DATE && a->modified != b->modified) return a->modified < b->modified;
    if (sort == BY_EXTENSION && !a->directory) {
        int cmp = compare_text(extension(a->name), extension(b->name));
        if (cmp) return cmp < 0;
    }
    return compare_text(a->name, b->name) < 0;
}

static void exchange(Item *a, Item *b) {
    Item item = *a;
    *a = *b;
    *b = item;
}

static void sift_down(Pane *pane, unsigned i, unsigned end) {
    Item *items = pane->items;
    while (2 * i + 1 < end) {
        unsigned child = 2 * i + 1;
        if (child + 1 < end && precedes(&items[child], &items[child + 1], pane->sort)) ++child;
        if (!precedes(&items[i], &items[child], pane->sort)) return;
        exchange(&items[i], &items[child]);
        i = child;
    }
}

static void arrange(Pane *pane) {
    for (unsigned i = pane->count / 2; i; --i) sift_down(pane, i - 1, pane->count);
    for (unsigned end = pane->count; end > 1;) {
        exchange(pane->items, &pane->items[--end]);
        sift_down(pane, 0, end);
    }
}

static void alias_name(char *out, const char *raw) {
    unsigned n = 0;
    for (unsigned i = 0; i < 8 && raw[i] != ' '; ++i) out[n++] = raw[i];
    if (raw[8] != ' ') {
        out[n++] = '.';
        for (unsigned i = 8; i < 11 && raw[i] != ' '; ++i) out[n++] = raw[i];
    }
    out[n] = 0;
}

static int root_path(const Pane *pane) {
    return !pane->path[pane->root_length];
}

static void load_pane(Pane *pane) {
    pane->count = pane->selected = pane->first = pane->failed = pane->truncated = 0;
    long fd = OS(SYS_OPEN, pane->path, 0, 0, 0);
    if (fd < 0) {
        pane->failed = 1;
        return;
    }
    if (!root_path(pane)) {
        Item *parent = &pane->items[pane->count++];
        parent->parent = parent->directory = 1;
        parent->marked = 0;
        copy_text(parent->name, sizeof(parent->name), "..");
    }
    for (;;) {
        long bytes = OS(SYS_SYSTEM, 30, fd, read_buffer, sizeof(read_buffer));
        if (bytes <= 0) {
            pane->failed = bytes < 0;
            break;
        }
        for (unsigned i = 0; i < (unsigned)bytes / sizeof(Dirent); ++i) {
            if (pane->count == ITEM_LIMIT) {
                pane->truncated = 1;
                break;
            }
            Dirent *entry = &read_buffer[i];
            Item *item = &pane->items[pane->count++];
            item->bytes = entry->size;
            item->modified = entry->modified;
            item->directory = (entry->attr & DIRECTORY) != 0;
            item->marked = item->parent = 0;
            alias_name(item->alias, entry->raw_name);
            copy_text(item->name, sizeof(item->name), *entry->name ? entry->name : item->alias);
        }
        if (pane->truncated) break;
    }
    OS(SYS_CLOSE, fd, 0, 0, 0);
    arrange(pane);
}

static unsigned volume_path(char *path, unsigned volume) {
    if (volume < PHYSICAL_VOLUMES) {
        copy_text(path, 8, "0:/");
        path[0] += (char)volume;
        return 3;
    }
    if (volume < IMAGE_FIRST) {
        copy_text(path, 8, "/tmp0/");
        path[4] += (char)(volume - PHYSICAL_VOLUMES);
        return 6;
    }
    volume -= IMAGE_FIRST;
    copy_text(path, 8, "/vd0/1/");
    path[3] += (char)(volume / 4);
    path[5] += (char)(volume % 4);
    return 7;
}

static void set_volume(Pane *pane, unsigned volume) {
    pane->volume = volume;
    pane->root_length = volume_path(pane->path, volume);
    load_pane(pane);
}

static Item *current(void) {
    Pane *pane = &panes[active];
    return pane->count ? &pane->items[pane->selected] : 0;
}

static void go_parent(Pane *pane) {
    if (root_path(pane)) return;
    unsigned end = 0;
    while (pane->path[end]) ++end;
    while (end > pane->root_length && pane->path[end - 1] != '/') --end;
    if (end > pane->root_length) --end;
    pane->path[end] = 0;
    load_pane(pane);
}

static int child_path(char *out, const char *parent, const char *name) {
    unsigned at = copy_text(out, PATH_LIMIT, parent);
    if (!at || at >= PATH_LIMIT - 1) return 0;
    if (out[at - 1] != '/') out[at++] = '/';
    unsigned len = copy_text(out + at, PATH_LIMIT - at, name);
    return len && !name[len];
}

static int item_path(char *out, const Pane *pane, const Item *item) {
    return child_path(out, pane->path, item->name) || child_path(out, pane->path, item->alias);
}

static void open_item(int edit) {
    Item *item = current();
    Pane *pane = &panes[active];
    if (!item) return;
    if (item->parent) {
        go_parent(pane);
        return;
    }
    if (!item_path(source_path, pane, item)) {
        status = "File path is too long.";
        return;
    }
    if (item->directory) {
        copy_text(pane->path, PATH_LIMIT, source_path);
        load_pane(pane);
        return;
    }
    long pid = edit ? OS(SYS_PROCESS, 26, "/PROGRAMS/TINYPAD.BIN", source_path, 0)
                    : kfm_open(source_path);
    if (pid < 0 && !edit) {
        pid = OS(SYS_PROCESS, 26, "/PROGRAMS/TINYPAD.BIN", source_path, 0);
    }
    if (pid < 0) status = "Could not open the selected file.";
}

static void move_selection(Pane *pane, int amount) {
    if (!pane->count) return;
    int n = (int)pane->selected + amount;
    if (n < 0) n = 0;
    if ((unsigned)n >= pane->count) n = (int)pane->count - 1;
    pane->selected = (unsigned)n;
    if (pane->selected < pane->first) pane->first = pane->selected;
    if (pane->selected >= pane->first + VISIBLE_ROWS) pane->first = pane->selected - VISIBLE_ROWS + 1;
}

static unsigned marked_count(const Pane *pane) {
    unsigned count = 0;
    for (unsigned i = 0; i < pane->count; ++i) count += pane->items[i].marked;
    return count;
}

static void count_directory(const char *path, unsigned depth) {
    if (depth == INFO_TREE_DEPTH) {
        totals.partial = 1;
        return;
    }
    long fd = OS(SYS_OPEN, path, 0, 0, 0);
    if (fd < 0) {
        totals.partial = 1;
        return;
    }
    Dirent entry;
    long bytes;
    while ((bytes = OS(SYS_SYSTEM, 30, fd, &entry, sizeof(entry))) == sizeof(entry)) {
        if (!(entry.attr & DIRECTORY)) {
            totals.bytes += entry.size;
            ++totals.files;
            continue;
        }
        ++totals.directories;
        char child[PATH_LIMIT], alias[13];
        if (*entry.name && child_path(child, path, entry.name)) {
            count_directory(child, depth + 1);
        } else {
            alias_name(alias, entry.raw_name);
            if (child_path(child, path, alias)) count_directory(child, depth + 1);
            else totals.partial = 1;
        }
    }
    if (bytes != 0) totals.partial = 1;
    OS(SYS_CLOSE, fd, 0, 0, 0);
}

static void show_file_info(void) {
    Pane *pane = &panes[active];
    unsigned selected = marked_count(pane);
    if (!selected && (!pane->count || pane->items[pane->selected].parent)) return;
    totals = (FileTotals){0};
    copy_text(info_path, PATH_LIMIT, pane->path);
    for (unsigned i = 0; i < pane->count; ++i) {
        Item *item = &pane->items[i];
        if (item->parent || (selected ? !item->marked : i != pane->selected)) continue;
        if (!item_path(source_path, pane, item)) {
            totals.partial = 1;
            continue;
        }
        if (!selected) copy_text(info_path, PATH_LIMIT, source_path);
        if (item->directory) {
            ++totals.directories;
            count_directory(source_path, 0);
        } else {
            ++totals.files;
            totals.bytes += item->bytes;
        }
    }
    dialog = FILE_INFO;
}

static void set_wallpaper(unsigned stretch) {
    Item *item = current();
    if (!item || item->directory) return;
    char argument[PATH_LIMIT];
    if (!item_path(source_path, &panes[active], item)) {
        status = "File path is too long.";
        return;
    }
    argument[0] = '\\';
    argument[1] = stretch ? 's' : 't';
    argument[2] = ' ';
    unsigned n = copy_text(argument + 3, PATH_LIMIT - 3, source_path);
    if (source_path[n] || OS(SYS_PROCESS, 26, "/PROGRAMS/KIV.BIN", argument, 0) < 0)
        status = "Could not open the image for wallpaper.";
}

static void mutate_items(unsigned op) {
    Pane *pane = &panes[active];
    Pane *other = &panes[active ^ 1];
    unsigned selected = marked_count(pane), done = 0;
    if (!pane->count) return;
    for (unsigned i = 0; i < pane->count; ++i) {
        Item *item = &pane->items[i];
        if (item->parent || (selected ? !item->marked : i != pane->selected)) continue;
        if (!item_path(source_path, pane, item)) break;
        if (op == DELETE_ITEMS) {
            if (kfm_mutate(item->directory ? DELETE_TREE : DELETE_FILE,
                           source_path, 0, media_generation)) break;
        } else {
            if (!item_path(dest_path, other, item) ||
                kfm_mutate(op == COPY_ITEMS ? COPY : MOVE, source_path, dest_path, media_generation)) break;
        }
        ++done;
    }
    if (!selected && !pane->items[pane->selected].parent) selected = 1;
    status = done == selected ? "Done." : done ? "Some entries could not be changed." : "Operation failed.";
    load_pane(pane);
    load_pane(other);
}

static const char *const commands[] = {
    "F1 Help", "F3 View", "F4 Edit", "F5 Copy", "F6 Move", "F7 Mkdir", "F8 Delete", "F12 Exit"
};
static const char *const sorts[] = {"Name", "Type", "Size", "Date"};
static const char *const help[] = {
    "Tab selects the other pane. Enter opens the current item.",
    "Alt+F1 and Alt+F2 select the left and right volume.",
    "Ctrl+F3 through Ctrl+F6 sort by name, type, size and date.",
    "Insert marks one item. Ctrl+A marks all. Keypad - clears marks.",
    "F5 and F6 copy or move the marked items to the other pane.",
    "Alt+Enter shows totals. Shift+W tiles, Ctrl+W stretches wallpaper.",
    "Esc returns to the panes."
};

static void decimal(char *out, unsigned long number) {
    unsigned n = 0;
    do { out[n++] = (char)('0' + number % 10); number /= 10; } while (number);
    for (unsigned i = 0; i < n / 2; ++i) {
        char c = out[i];
        out[i] = out[n - i - 1];
        out[n - i - 1] = c;
    }
    out[n] = 0;
}

static void clipped(char *out, const char *name, unsigned cells) {
    unsigned n = 0;
    while (*name && cells) {
        unsigned char ch = (unsigned char)*name;
        if ((ch & 0xc0) != 0x80) --cells;
        out[n++] = *name++;
        while (*name && ((unsigned char)*name & 0xc0) == 0x80) out[n++] = *name++;
    }
    out[n] = 0;
}

static void paint_pane(unsigned which) {
    const Pane *pane = &panes[which];
    int x = which ? WIDTH / 2 + 4 : 4;
    char text[224];
    kfm_box(x, 7, PANE_WIDTH, 25, which == active ? SELECTED : PANEL);
    clipped(text, pane->path, 46);
    kfm_text(x + 8, PATH_ROW, TITLE, text);
    kfm_box(x, 34, PANE_WIDTH, 16, PANEL);
    kfm_text(x + 24, 34, MUTED, sorts[pane->sort]);
    kfm_text(x + 286, 34, MUTED, "Bytes");
    for (unsigned i = pane->first; i < pane->count && i < pane->first + VISIBLE_ROWS; ++i) {
        const Item *item = &pane->items[i];
        int y = LIST_TOP + (int)(i - pane->first) * ROW_HEIGHT;
        if (i == pane->selected) kfm_box(x, y, PANE_WIDTH, ROW_HEIGHT, which == active ? SELECTED : PANEL);
        if (item->marked) kfm_text(x + 7, y, MARKED, "*");
        clipped(text, item->name, 31);
        kfm_text(x + 24, y, item->marked ? MARKED : item->directory ? TITLE : TEXT, text);
        if (item->directory) kfm_text(x + 286, y, MUTED, "<DIR>");
        else {
            decimal(text, item->bytes);
            kfm_text(x + 286, y, MUTED, text);
        }
    }
    if (pane->failed) kfm_text(x + 10, 390, MARKED, "Could not read the directory.");
    else if (pane->truncated) kfm_text(x + 10, 390, MARKED, "Showing the first 1024 entries.");
}

static void paint_info(void) {
    char value[PATH_LIMIT];
    clipped(value, info_path, 66);
    kfm_text(128, 138, TITLE, "File information");
    kfm_text(128, 163, TEXT, value);
    kfm_text(128, 191, MUTED, "Files");
    decimal(value, totals.files);
    kfm_text(260, 191, TEXT, value);
    kfm_text(128, 213, MUTED, "Folders");
    decimal(value, totals.directories);
    kfm_text(260, 213, TEXT, value);
    kfm_text(128, 235, MUTED, "Bytes");
    decimal(value, totals.bytes);
    kfm_text(260, 235, TEXT, value);
    if (totals.partial) kfm_text(128, 264, MARKED, "Some entries could not be counted.");
}

static int optical_drive(unsigned selection) {
    if (selection >= OPTICAL_FIRST) return (int)(selection - OPTICAL_FIRST);
    if (selection >= PHYSICAL_VOLUMES) return -1;
    long medium = OS(SYS_VOLUMES, VOLUMES_MEDIUM, selection, 0, 0);
    if (medium < 0 || medium >= OPTICAL_DRIVES || !(optical_drives & (1u << medium))) return -1;
    return (int)medium;
}

static void paint_dialog(void) {
    if (dialog == BROWSE) return;
    kfm_box(112, 124, 576, 176, PANEL);
    if (dialog == HELP) {
        for (unsigned i = 0; i < sizeof(help) / sizeof(*help); ++i)
            kfm_text(128, 138 + 20 * (int)i, TEXT, help[i]);
    } else if (dialog == DISKS) {
        kfm_text(128, 138, TITLE, dialog_pane ? "Right volume" : "Left volume");
        int y = 165;
        unsigned row = 0;
        for (unsigned i = 0; i < VOLUME_LIMIT && y < 165 + DISK_ROWS * 24; ++i) {
            if (!(disk_choices & (1ul << i)) || row++ < volume_scroll) continue;
            char label[16];
            if (i < OPTICAL_FIRST) volume_path(label, i);
            else {
                copy_text(label, sizeof(label), "Optical drive 0");
                label[14] += (char)(i - OPTICAL_FIRST);
            }
            if (i == volume_choice) kfm_box(128, y, 148, 22, SELECTED);
            kfm_text(140, y + 3, TEXT, label);
            y += 24;
        }
        if (optical_drive(volume_choice) >= 0) kfm_text(300, 165, MUTED, "Ins loads the tray. Del ejects.");
    } else if (dialog == FILE_INFO) {
        paint_info();
    } else if (dialog == NEW_FOLDER) {
        char text[PATH_LIMIT];
        kfm_text(128, 138, TITLE, "Create folder in the active pane");
        kfm_box(128, 168, 540, 22, BACK);
        clipped(text, prompt, 66);
        kfm_text(132, 171, TEXT, text);
        kfm_text(128, 212, MUTED, "Enter creates the folder. Esc cancels.");
    } else {
        const char *question = dialog == COPY_ITEMS ? "Copy to the other pane?"
            : dialog == MOVE_ITEMS ? "Move to the other pane?" : "Delete the selected entries?";
        kfm_text(128, 144, TITLE, question);
        kfm_text(128, 192, MUTED, "Enter confirms. Esc cancels.");
    }
}

static void paint(void) {
    kfm_box(0, 0, WIDTH, HEIGHT, BACK);
    paint_pane(0);
    paint_pane(1);
    if (status) kfm_text(12, 390, MARKED, status);
    for (unsigned i = 0; i < 8; ++i) {
        kfm_box((int)i * 100 + 4, FOOTER_Y, 92, 26, PANEL);
        kfm_text((int)i * 100 + 9, FOOTER_Y + 5, TEXT, commands[i]);
    }
    paint_dialog();
    present(WIDTH, HEIGHT);
}

static void reveal_disk(void) {
    unsigned row = 0;
    for (unsigned i = 0; i < volume_choice; ++i)
        row += (unsigned)((disk_choices >> i) & 1ul);
    if (row < volume_scroll) volume_scroll = row;
    else if (row >= volume_scroll + DISK_ROWS) volume_scroll = row - DISK_ROWS + 1;
}

static int update_media(void);

static void refresh_disk_choices(void) {
    OS(SYS_VOLUMES, 0, 0, 0, 0);       /* Discover readable optical volumes. */
    update_media();
    optical_drives = (unsigned)OS(SYS_SYSTEM, SYSTEM_OPTICAL_TRAY, OPTICAL_LIST, 0, 0);
    disk_choices = volume_mask | ((unsigned long)optical_drives << OPTICAL_FIRST);
}

static void choose_disk(unsigned which) {
    refresh_disk_choices();
    dialog = DISKS;
    dialog_pane = which;
    volume_choice = panes[which].volume;
    volume_scroll = 0;
    reveal_disk();
}

static void next_disk(int step) {
    for (unsigned i = 0; i < VOLUME_LIMIT; ++i) {
        int next = (int)volume_choice + step;
        if (next < 0) next = VOLUME_LIMIT - 1;
        if (next >= VOLUME_LIMIT) next = 0;
        volume_choice = (unsigned)next;
        if (disk_choices & (1ul << volume_choice)) break;
    }
    reveal_disk();
}

static void select_disk(void) {
    if (!(disk_choices & (1ul << volume_choice))) return;
    unsigned volume = volume_choice;
    if (volume >= OPTICAL_FIRST) {
        int drive = optical_drive(volume);
        refresh_disk_choices();
        for (volume = 0; volume < PHYSICAL_VOLUMES; ++volume) {
            if ((volume_mask & (1ul << volume)) && optical_drive(volume) == drive) break;
        }
        if (volume == PHYSICAL_VOLUMES) {
            status = "No readable disc in this drive.";
            dialog = DISKS;
            return;
        }
    }
    set_volume(&panes[dialog_pane], volume);
    active = dialog_pane;
    status = 0;
    dialog = BROWSE;
}

static void change_tray(unsigned op) {
    int drive = optical_drive(volume_choice);
    if (drive < 0) return;
    if (OS(SYS_SYSTEM, SYSTEM_OPTICAL_TRAY, op, drive, 0) == 0) {
        refresh_disk_choices();
        dialog = DISKS;
        status = op == OPTICAL_LOAD ? "Tray closed." : "Disc ejected.";
    } else {
        status = "Could not operate the optical tray.";
    }
}

static void dialog_key(unsigned raw, unsigned ascii) {
    if (raw == 1 || dialog == HELP || (dialog == FILE_INFO && raw == 0x1c)) {
        dialog = BROWSE;
        return;
    }
    if (dialog == FILE_INFO) return;
    if (dialog == DISKS) {
        if (raw == 0x150 || raw == 0x148) next_disk(raw == 0x150 ? 1 : -1);
        if (ascii >= '0' && ascii <= '3' && (volume_mask & (1ul << (ascii - '0')))) {
            volume_choice = ascii - '0';
            reveal_disk();
        }
        if (raw == 0x1c) select_disk();
        if (raw == 0x152) change_tray(OPTICAL_LOAD);
        if (raw == 0x153) change_tray(OPTICAL_EJECT);
        return;
    }
    if (dialog == NEW_FOLDER && raw != 0x1c) {
        unsigned n = 0;
        while (prompt[n]) ++n;
        if (raw == 0x0e && n) prompt[n - 1] = 0;
        else if (ascii >= 32 && ascii < 127 && ascii != '/' && n + 1 < PATH_LIMIT) {
            prompt[n++] = (char)ascii;
            prompt[n] = 0;
        }
        return;
    }
    if (raw != 0x1c) return;
    unsigned action = dialog;
    dialog = BROWSE;
    if (action == NEW_FOLDER) {
        Pane *pane = &panes[active];
        long result = child_path(dest_path, pane->path, prompt) ?
                       kfm_mutate(MAKE_DIR, dest_path, 0, media_generation) : -1;
        status = result ? "Could not create the folder." : "Folder created.";
        load_pane(pane);
    } else {
        mutate_items(action);
    }
}

static void begin_action(unsigned action) {
    if (action == NEW_FOLDER) {
        prompt[0] = 0;
        dialog = NEW_FOLDER;
        return;
    }
    Item *item = current();
    if ((item && !item->parent) || marked_count(&panes[active])) dialog = action;
}

static void mark_items(Pane *pane, unsigned mode) {
    for (unsigned i = 0; i < pane->count; ++i) {
        Item *item = &pane->items[i];
        if (!item->parent) item->marked = mode == 2 ? !item->marked : mode;
    }
}

static int on_key(unsigned raw, unsigned ascii, unsigned modifiers) {
    if (dialog != BROWSE) {
        dialog_key(raw, ascii);
        return 0;
    }
    Pane *pane = &panes[active];
    status = 0;
    if ((modifiers & ALT) && (raw == 0x3b || raw == 0x3c)) {
        choose_disk(raw == 0x3c);
    } else if ((modifiers & ALT) && raw == 0x1c) {
        show_file_info();
    } else if ((modifiers & (SHIFT | CTRL)) && raw == 0x11) {
        set_wallpaper((modifiers & CTRL) != 0);
    } else if ((modifiers & CTRL) && raw >= 0x3d && raw <= 0x40) {
        pane->sort = raw - 0x3d;
        arrange(pane);
        pane->selected = pane->first = 0;
    } else if ((modifiers & CTRL) && raw == 0x13) load_pane(pane);
    else if ((modifiers & CTRL) && (raw == 0x1e || raw == 0x4e)) mark_items(pane, 1);
    else if ((modifiers & CTRL) && raw == 0x4a) mark_items(pane, 0);
    else if ((modifiers & CTRL) && (raw == 0x37 || raw == 0x137)) mark_items(pane, 2);
    else if (raw == 0x148) move_selection(pane, -1);
    else if (raw == 0x150) move_selection(pane, 1);
    else if (raw == 0x149) move_selection(pane, -VISIBLE_ROWS);
    else if (raw == 0x151) move_selection(pane, VISIBLE_ROWS);
    else if (raw == 0x147) move_selection(pane, -ITEM_LIMIT);
    else if (raw == 0x14f) move_selection(pane, ITEM_LIMIT);
    else if (raw == 0x0f) active ^= 1;
    else if (raw == 0x0e) go_parent(pane);
    else if (raw == 0x152 || raw == 0x52) {
        Item *item = current();
        if (item && !item->parent) item->marked ^= 1;
        move_selection(pane, 1);
    } else if (raw == 0x1c || raw == 0x3d) open_item(0);
    else if (raw == 0x3e) open_item(1);
    else if (raw == 0x3b) dialog = HELP;
    else if (raw == 0x3f) begin_action(COPY_ITEMS);
    else if (raw == 0x40) begin_action(MOVE_ITEMS);
    else if (raw == 0x41) begin_action(NEW_FOLDER);
    else if (raw == 0x42 || raw == 0x153) begin_action(DELETE_ITEMS);
    else if (raw == 1 || raw == 0x58) return 1;
    return 0;
}

static int on_click(int packed) {
    if (packed < 0) return 0;
    unsigned x = (unsigned)packed & 0xffff, y = (unsigned)packed >> 16;
    if (x >= WIDTH || y >= HEIGHT) return 0;
    if (dialog == DISKS && x >= 128 && x < 276 && y >= 165 && y < 165 + DISK_ROWS * 24) {
        unsigned row = volume_scroll + (y - 165) / 24;
        unsigned long choices = disk_choices;
        while (row && choices) {
            choices &= choices - 1;
            --row;
        }
        if (choices) {
            volume_choice = (unsigned)__builtin_ctzl(choices);
            dialog_key(0x1c, 0);
        }
        return 0;
    }
    if (dialog != BROWSE) return 0;
    if (y >= FOOTER_Y) {
        static const unsigned keys[] = {0x3b, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x58};
        return on_key(keys[x / 100], 0, 0);
    }
    active = x >= WIDTH / 2;
    if (y < 32) {
        choose_disk(active);
        return 0;
    }
    if (y < LIST_TOP || y >= LIST_TOP + VISIBLE_ROWS * ROW_HEIGHT) return 0;
    Pane *pane = &panes[active];
    unsigned row = pane->first + (y - LIST_TOP) / ROW_HEIGHT;
    if (row >= pane->count) return 0;
    pane->selected = row;
    long tick = clock_ticks();
    if (last_click && tick - last_click <= 35 && clicked_pane == active && clicked_row == row) {
        last_click = 0;
        open_item(0);
    } else {
        clicked_pane = active;
        clicked_row = row;
        last_click = tick;
    }
    return 0;
}

static unsigned long read_volumes(unsigned long *generation) {
    unsigned long mask = kfm_media(generation);
    long temporary = OS(SYS_SYSTEM, 73, 0, 0, 0);
    long images = OS(SYS_SYSTEM, 74, 4, 0, 0);
    if (temporary > 0) mask |= (unsigned long)temporary << PHYSICAL_VOLUMES;
    if (images > 0) mask |= (unsigned long)images << IMAGE_FIRST;
    return mask;
}

static int update_media(void) {
    unsigned long generation = 0;
    unsigned long mask = read_volumes(&generation);
    if (generation == media_generation && mask == volume_mask) return 0;
    media_generation = generation;
    volume_mask = mask;
    dialog = BROWSE;
    last_click = 0;
    for (unsigned i = 0; i < 2; ++i) {
        Pane *pane = &panes[i];
        if (!(mask & (1ul << pane->volume)) && mask) {
            set_volume(pane, (unsigned)__builtin_ctzl(mask));
        } else {
            load_pane(pane);
            if (pane->failed && !root_path(pane)) set_volume(pane, pane->volume);
        }
    }
    return 1;
}

static void open_initial_directory(Pane *pane, const char *arg) {
    unsigned length = copy_text(pane->path, PATH_LIMIT, arg);
    pane->root_length = 1;
    for (unsigned i = 0; i < VOLUME_LIMIT; ++i) {
        if (!(volume_mask & (1ul << i))) continue;
        char prefix[8];
        unsigned root = volume_path(prefix, i);
        unsigned j = 0;
        while (j < root && pane->path[j] == prefix[j]) ++j;
        if (j != root) continue;
        pane->volume = i;
        pane->root_length = root;
        break;
    }
    while (length > pane->root_length && pane->path[length - 1] == '/') pane->path[--length] = 0;
    load_pane(pane);
}

void kfm_main(const char *arg) {
    volume_mask = read_volumes(&media_generation);
    unsigned volume = volume_mask ? (unsigned)__builtin_ctzl(volume_mask) : 0;
    set_volume(&panes[0], volume);
    set_volume(&panes[1], volume);
    if (*arg == '/' || (*arg >= '0' && *arg <= '3' && arg[1] == ':'))
        open_initial_directory(&panes[0], arg);
    paint();
    for (;;) {
        long events = OS(SYS_WAIT, 11, 20, 0, 0);
        int dirty = update_media();
        if (events & 1) {
            unsigned packed = key_event();
            unsigned raw = packed >> 8;
            if (raw && !(raw & 128)) {
                last_click = 0;
                if (on_key(raw, packed & 255, kfm_modifiers())) return;
                dirty = 1;
            }
        }
        if (events & 2) {
            if (on_click(click_event())) return;
            dirty = 1;
        }
        if (events & 8) {
            unsigned xy;
            int steps = kfm_scroll(&xy);
            unsigned x = xy & 0xffff, y = xy >> 16;
            if (dialog == BROWSE && x < WIDTH && y >= LIST_TOP &&
                y < LIST_TOP + VISIBLE_ROWS * ROW_HEIGHT && steps) {
                active = x >= WIDTH / 2;
                last_click = 0;
                move_selection(&panes[active], steps * 3);
                dirty = 1;
            }
        }
        if (dirty) paint();
    }
}
