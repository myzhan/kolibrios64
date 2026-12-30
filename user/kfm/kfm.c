#include "../common/file-transfer.h"
#include "../common/file-scroll.h"

extern long native_call(long, long, long, long, long);
#include "../common/resize.h"
#define WIDTH client_width
#define HEIGHT client_height
#define PANE_WIDTH (WIDTH/2-8)
#define VISIBLE_ROWS ((HEIGHT-50-LIST_TOP)/ROW_HEIGHT)
#define LIST_HEIGHT (VISIBLE_ROWS*ROW_HEIGHT)
#define FOOTER_Y (HEIGHT-20)
extern unsigned long kfm_key_event(void), text_key_event(void);
extern unsigned kfm_media(unsigned long *), kfm_modifiers(void);
extern unsigned long nav_pointer(void);
extern int kfm_scroll(unsigned *), kfm_hscroll(unsigned *);
extern long clock_ticks(void), kfm_open(const char *), load_bounded(const char *,void *,long);
extern const unsigned char *kfm_icons(void), *kfm_toolbar(void), *glyphs(void);
extern long kfm_mutate(unsigned, const char *, const char *, unsigned long);
extern void kfm_text(int, int, unsigned, const char *);
extern void present(int, int);
extern void *memcpy(void *, const void *, unsigned long);

#include "../common/file-ops.h"
enum {
    LIST_TOP = 70, ROW_HEIGHT = 10,
    ITEM_LIMIT = 32768, READ_BATCH = 16, PATH_LIMIT = FT_PATH,
    PHYSICAL_VOLUMES = 6, TEMP_VOLUMES = 10, IMAGE_FIRST = PHYSICAL_VOLUMES + TEMP_VOLUMES,
    OPTICAL_FIRST = IMAGE_FIRST + 32, OPTICAL_DRIVES = 6,
    VOLUME_LIMIT = OPTICAL_FIRST + OPTICAL_DRIVES, DISK_ROWS = 5
};
enum { BACK = 0x182532, PANEL = 0x263b4c, SELECTED = 0x365672,
       TEXT = 0xe9edf2, TITLE = 0xade8f4, MUTED = 0xacbccd, MARKED = 0xffd68c };
enum { BY_NAME, BY_EXTENSION, BY_SIZE, BY_DATE };
enum { BROWSE, HELP, DISKS, NEW_FOLDER, NEW_FILE, COPY_ITEMS, MOVE_ITEMS, DELETE_ITEMS, FILE_INFO, PASTE_ITEMS, RENAME_ITEM, COPY_AS, MOVE_AS, COPY_HERE, PROGRESS };
enum { SHIFT = 3, CTRL = 4, ALT = 8 };
enum { VOLUMES_MEDIUM = 0x32444d56, SYSTEM_OPTICAL_TRAY = 75,
       OPTICAL_LIST = 0, OPTICAL_EJECT = 1, OPTICAL_LOAD = 2 };

#include "../common/dir-names.h"

typedef struct {
    unsigned long bytes;
    unsigned modified;
    unsigned char directory:1, parent:1, marked:1;
    unsigned char attributes, icon;
    const char *name;
} Item;

typedef struct {
    char path[PATH_LIMIT];
    unsigned count, selected, first, sort, volume, root_length, failed, truncated;
    NamePool names;
    Item items[ITEM_LIMIT];
} Pane;

typedef struct {
    unsigned long bytes, files, directories;
    unsigned partial;
} FileTotals;

_Static_assert(sizeof(Item) == 24, "directory item layout");

static Pane *panes;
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

#include "icons.h"
static void read_icons(void) {
    static char ini[8192];
    long n = load_bounded("/KOLIBRIOS/UTILS/KFM/KFM.INI", ini, sizeof ini-1);
    ini[n < 0 ? 0 : n] = 0;
    parse_icons(ini);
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

#include "names.h"

static int root_path(const Pane *pane) {
    return !pane->path[pane->root_length];
}

static void load_pane(Pane *pane) {
    release_names(pane);
    pane->count = pane->selected = pane->first = pane->failed = pane->truncated = 0;
    long fd = OS(SYS_OPEN, pane->path, 0, 0, 0);
    if (fd < 0) {
        pane->failed = 1;
        trim_names();
        return;
    }
    if (!root_path(pane)) {
        Item *parent = &pane->items[pane->count++];
        parent->parent = parent->directory = 1;
        parent->marked = 0;
        parent->icon = 1;
        parent->name = "..";
    }
    for (;;) {
        long bytes = OS(SYS_SYSTEM, 105, fd, read_buffer, sizeof(read_buffer));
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
            const char *name = store_name(pane, entry);
            if (!name) {
                pane->truncated = 1;
                break;
            }
            Item *item = &pane->items[pane->count++];
            item->name = name;
            item->bytes = entry->size;
            item->attributes = entry->attr;
            item->modified = entry->modified;
            item->directory = (entry->attr & DIRECTORY) != 0;
            item->marked = item->parent = 0;
            item->icon = item->directory ? 0 : file_icon(item->name);
        }
        if (pane->truncated) break;
    }
    OS(SYS_CLOSE, fd, 0, 0, 0);
    trim_names();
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

static void move_selection(Pane *pane, int amount) {
    if (!pane->count) return;
    int n = (int)pane->selected + amount;
    if (n < 0) n = 0;
    if ((unsigned)n >= pane->count) n = (int)pane->count - 1;
    pane->selected = (unsigned)n;
    if (pane->selected < pane->first) pane->first = pane->selected;
    if (pane->selected >= pane->first + VISIBLE_ROWS) pane->first = pane->selected - VISIBLE_ROWS + 1;
}

static void sort_pane(Pane *pane, unsigned sort) {
    pane->sort = sort;
    if (!pane->count) return;
    const char *selected = pane->items[pane->selected].name;
    arrange(pane);
    for (unsigned i = 0; i < pane->count; ++i) {
        if (pane->items[i].name == selected) {
            pane->selected = i;
            move_selection(pane, 0);
            return;
        }
    }
}

// A reload releases the name blocks, so keep a separate copy of the key.
static void reload_at(Pane *pane, const char *key, unsigned fallback) {
    static char saved[PATH_LIMIT];
    copy_text(saved, sizeof saved, key);
    load_pane(pane);
    for (unsigned i = 0; i < pane->count; ++i) {
        const char *name = pane->items[i].name;
        unsigned j = 0;
        while (saved[j] && name[j] == saved[j]) ++j;
        if (name[j] == saved[j]) {
            fallback = i;
            break;
        }
    }
    move_selection(pane, fallback);
}

static void refresh_pane(Pane *pane) {
    if (pane->count) reload_at(pane, pane->items[pane->selected].name, pane->selected);
    else load_pane(pane);
}

static void go_parent(Pane *pane) {
    if (root_path(pane)) return;
    unsigned end = 0;
    while (pane->path[end]) ++end;
    while (end > pane->root_length && pane->path[end - 1] != '/') --end;
    copy_text(source_path, PATH_LIMIT, pane->path + end);
    if (end > pane->root_length) --end;
    pane->path[end] = 0;
    reload_at(pane, source_path, 0);
}

static int child_path(char *out, const char *parent, const char *name) {
    unsigned at = copy_text(out, PATH_LIMIT, parent);
    if (!at || at >= PATH_LIMIT - 1) return 0;
    if (out[at - 1] != '/') out[at++] = '/';
    unsigned len = copy_text(out + at, PATH_LIMIT - at, name);
    return len && !name[len];
}

static int item_path(char *out, const Pane *pane, const Item *item) {
    return child_path(out, pane->path, item->name);
}

static void open_item(int edit) {
    Item *item = current();
    Pane *pane = &panes[active];
    if (!item) return;
    if (edit && item->directory) return;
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

static unsigned marked_count(const Pane *pane) {
    unsigned count = 0;
    for (unsigned i = 0; i < pane->count; ++i) count += pane->items[i].marked;
    return count;
}

#include "info.h"

static void set_wallpaper(unsigned stretch) {
    Item *item = current();
    if (!item || item->directory) return;
    static char argument[PATH_LIMIT];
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

static const char *copy_file_list(Pane *pane, unsigned op) {
    if (!ft_begin(pane->path, op, media_generation)) return "Cannot allocate clipboard list.";
    unsigned marked = marked_count(pane);
    for (unsigned i = 0; i < pane->count; ++i) {
        Item *entry = &pane->items[i];
        if (entry->parent || (marked ? !entry->marked : i != pane->selected)) continue;
        const char *err = ft_add(entry->name, entry->bytes, entry->modified, entry->attributes);
        if (err) return err;
    }
    return ft_publish();
}

// The original KFar edits paths relative to the active panel. Classic
// KFM edits the final name relative to the opposite panel.
#ifndef KFAR_COPY_DIALOG
#define KFAR_COPY_DIALOG 0
#endif
#include "batch.h"

enum { COMMAND_COUNT=12 };
static const char *const commands[4][COMMAND_COUNT] = {
    {"Help","","View","Edit","Copy","Move","Dir","Del","File","","","Exit"},
    {"","","","","","Ren","","","","","",""},
    {"","","Name","Type","Size","Date","","","","","",""},
    {"Left","Right","","","","","","","","","",""}
};
static unsigned modifier_row;
static unsigned function_row(unsigned mods) {
    return (mods & SHIFT) ? 1 : (mods & CTRL) ? 2 : (mods & ALT) ? 3 : 0;
}
static const char *const sorts[] = {"Name", "Type", "Size", "Date"};
static const char *const help[] = {
    "Tab selects the other pane. Enter opens the current item.",
    "Alt+F1 and Alt+F2 select the left and right volume.",
    "Ctrl+F3 through Ctrl+F6 sort by name, type, size and date.",
    "Insert marks one item. Ctrl+A marks all. Ctrl+KP- clears marks.",
    "F5 copies, F6 moves. Use folder/name or folder/ to keep the name.",
    "Shift+F6 renames. F7 creates a folder. F9 creates a file.",
    "Alt+Enter shows totals. Shift+W tiles, Ctrl+W stretches wallpaper.",
    "Ctrl+C Copy   Ctrl+X Cut   Ctrl+V Paste here   Esc Back"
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

enum { NAME_CELLS = 66 };
#include "../common/edit-line.h"

enum { TRACK = 14 };
static int scroll_pane, scroll_grab;
static FileScroll pane_track(const Pane *pane) {
    return file_scroll(LIST_HEIGHT,VISIBLE_ROWS,pane->count,pane->first);
}
static int scroll_to(Pane *pane, int top) {
    int limit = pane_track(pane).limit;
    if (top > limit) top = limit;
    if (top < 0) top = 0;
    if ((unsigned)top == pane->first) return 0;
    pane->selected = pane->selected - pane->first + top;
    pane->first = top;
    last_click = 0;
    return 1;
}

#include "panels.h"

enum { DIALOG_W = 576, DIALOG_H = 176, DISK_TOP = 41 };
static int dialog_x(void) { return (WIDTH - DIALOG_W) / 2; }
static int dialog_y(void) { return (HEIGHT - DIALOG_H - 16) / 2; }
static void dialog_text(int x, int y, unsigned ink, const char *text) {
    kfm_text(dialog_x() + x, dialog_y() + y, ink, text);
}

#include "name-edit.h"

static void paint_info(void) {
    char value[66 * 4 + 1];
    clipped(value, info_path, 66);
    dialog_text(16, 14, TITLE, "File information");
    dialog_text(16, 39, TEXT, value);
    dialog_text(16, 67, MUTED, "Files");
    decimal(value, totals.files);
    dialog_text(148, 67, TEXT, value);
    dialog_text(16, 89, MUTED, "Folders");
    decimal(value, totals.directories);
    dialog_text(148, 89, TEXT, value);
    dialog_text(16, 111, MUTED, "Bytes");
    decimal(value, totals.bytes);
    dialog_text(148, 111, TEXT, value);
    if (info.running) dialog_text(16, 140, MUTED, "Counting... Esc cancels.");
    else if (totals.partial) dialog_text(16, 140, MARKED, "Some entries could not be counted.");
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
    kfm_box(dialog_x(), dialog_y(), DIALOG_W, DIALOG_H, PANEL);
    if (dialog == PROGRESS) {
        char line[66 * 4 + 1];
        const char *action = !batch.applying ? "Checking" : batch.op == COPY_ITEMS ? "Copying" :
                             batch.op == MOVE_ITEMS ? "Moving" : "Deleting";
        char *p = ft_number(ft_append(ft_append(line, action), " "), batch.cursor + 1);
        ft_number(ft_append(p, " of "), batch.count);
        dialog_text(16, 16, TITLE, line);
        clipped(line, progress_name(), 66);
        dialog_text(16, 46, TEXT, line);
        if (*batch.target_name && compare_text(batch.target_name, progress_name())) {
            clipped(line, batch.target_name, 62);
            dialog_text(16, 64, MUTED, "To");
            dialog_text(48, 64, TEXT, line);
        }
        kfm_box(dialog_x()+16, dialog_y()+82, 544, 15, 0x00ff00);
        kfm_box(dialog_x()+16, dialog_y()+82, 544 * batch.cursor / batch.count, 15,
                !batch.applying ? DRIVE : batch.op == COPY_ITEMS ? 0xff7700 : 0xff0000);
        if (batch.waiting) {
            dialog_text(16, 126, MUTED, "Waiting for another disk operation. Esc cancels.");
        } else if (batch.tree) {
            decimal(line, batch.copied);
            ft_append(line + ft_length(line, 24), batch.op == DELETE_ITEMS ?
                      " bytes checked. Esc cancels deletion." : " bytes staged. Esc cancels this folder.");
            dialog_text(16, 126, MUTED, line);
        } else if (batch.handle) {
            unsigned long size = batch.paste ? ft_entry(batch.at)->size :
                                 panes[active].items[batch.rows[batch.cursor]].bytes;
            kfm_box(dialog_x()+16, dialog_y()+105, 544, 10, BACK);
            kfm_box(dialog_x()+16, dialog_y()+105, 544 * batch.copied / size, 10,
                    batch.op == MOVE_ITEMS ? 0xff0000 : 0xff7700);
            p = ft_number(line, batch.copied);
            p = ft_number(ft_append(p, " / "), size);
            ft_append(p, batch.op == MOVE_ITEMS ? " bytes. Esc cancels this move." :
                                                 " bytes. Esc discards this copy.");
            dialog_text(16, 126, MUTED, line);
        } else dialog_text(16, 122, MUTED, "Esc stops after the current item.");
    } else if (dialog == PASTE_ITEMS) {
        char label[65 * 4 + 1];
        dialog_text(16, 20, TITLE, ft_message);
        clipped(label, transfer->directory, 65);
        dialog_text(16, 43, MUTED, label);
        clipped(label, ft_entry(transfer->first)->name, 65);
        dialog_text(16, 65, TEXT, label);
        dialog_text(16, 89, MUTED, "Destination");
        clipped(label, panes[active].path, 65);
        dialog_text(16, 111, TEXT, label);
        dialog_text(16, 144, MUTED, "Enter confirms. Esc cancels.");
    } else if (dialog == HELP) {
        for (unsigned i = 0; i < sizeof(help) / sizeof(*help); ++i)
            dialog_text(16, 14 + 20 * (int)i, TEXT, help[i]);
    } else if (dialog == DISKS) {
        dialog_text(16, 14, TITLE, dialog_pane ? "Right volume" : "Left volume");
        int y = DISK_TOP;
        unsigned row = 0;
        for (unsigned i = 0; i < VOLUME_LIMIT && y < DISK_TOP + DISK_ROWS * 24; ++i) {
            if (!(disk_choices & (1ul << i)) || row++ < volume_scroll) continue;
            char label[16];
            if (i < OPTICAL_FIRST) volume_path(label, i);
            else {
                copy_text(label, sizeof(label), "Optical drive 0");
                label[14] += (char)(i - OPTICAL_FIRST);
            }
            if (i == volume_choice) kfm_box(dialog_x()+16, dialog_y()+y, 148, 22, SELECTED);
            dialog_text(28, y + 3, TEXT, label);
            y += 24;
        }
        if (optical_drive(volume_choice) >= 0) dialog_text(188, 41, MUTED, "Ins loads the tray. Del ejects.");
    } else if (dialog == FILE_INFO) {
        paint_info();
    } else if (name_dialog()) {
        paint_name();
    } else {
        const char *question = dialog == COPY_ITEMS ? "Copy to the other pane?"
            : dialog == MOVE_ITEMS ? "Move to the other pane?" : "Delete the selected entries?";
        dialog_text(16, 20, TITLE, question);
        dialog_text(16, 68, MUTED, "Enter confirms. Esc cancels.");
    }
}

static void paint(void) {
    paint_panels();
    draw_grip();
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

static void rename_current(void) {
    Pane *pane = &panes[active];
    Item *item = current();
    if (!item || item->parent ||
        !item_path(source_path,pane,item) || !child_path(dest_path,pane->path,prompt)) {
        status = "Invalid name.";
        return;
    }
    if (!compare_text(item->name, prompt)) return;
    unsigned long info[8];
    if (!source_matches(item)) {
        status="Source changed. Refresh the directory.";
        return;
    }
    long exists=ft_stat(dest_path,info);
    if (exists!=-3) {
        status=exists ? "Cannot check destination." : "File already exists.";
        return;
    }
    long result=kfm_mutate(MOVE,source_path,dest_path,media_generation);
    if (result) {
        status = result==FILE_EXISTS ? "File already exists." : "Could not rename the item.";
        return;
    }
    load_pane(pane);
    if (!compare_text(pane->path,panes[active^1].path)) load_pane(&panes[active^1]);
    for (unsigned i=0;i<pane->count;i++)
        if (!compare_text(pane->items[i].name,prompt)) {move_selection(pane,i);break;}
    status="Renamed.";
}

static void dialog_key(unsigned raw, unsigned character) {
    if (dialog == PROGRESS) {
        if (raw == 1) end_batch("Cancelled.");
        return;
    }
    if (raw == 1 || dialog == HELP || (dialog == FILE_INFO && raw == 0x1c)) {
        if (dialog == FILE_INFO) stop_info();
        dialog = BROWSE;
        return;
    }
    if (dialog == FILE_INFO) return;
    if (dialog == DISKS) {
        if (raw == 0x150 || raw == 0x148) next_disk(raw == 0x150 ? 1 : -1);
        if (disk_choices && (raw == 0x147 || raw == 0x149 || raw == 0x14f || raw == 0x151)) {
            volume_choice = raw == 0x147 || raw == 0x149 ?
                (unsigned)__builtin_ctzl(disk_choices) : 63u - (unsigned)__builtin_clzl(disk_choices);
            reveal_disk();
        }
        if (character >= '0' && character < '0'+PHYSICAL_VOLUMES && (volume_mask & (1ul << (character - '0')))) {
            volume_choice = character - '0';
            reveal_disk();
        }
        if (raw == 0x1c) select_disk();
        if (raw == 0x152) change_tray(OPTICAL_LOAD);
        if (raw == 0x153) change_tray(OPTICAL_EJECT);
        return;
    }
    if (name_dialog() && raw != 0x1c) {
        edit_name(raw, character);
        return;
    }
    if (raw != 0x1c) return;
    unsigned action = dialog;
    if (name_dialog() && !transfer_dialog(action) && !ft_name(prompt, sizeof prompt)) {
        dialog = BROWSE;
        status = "Invalid name.";
        return;
    }
    dialog = BROWSE;
    if (action == RENAME_ITEM) {
        rename_current();
    } else if (action == PASTE_ITEMS) {
        paste_pass(0);
    } else if (action == NEW_FOLDER || action == NEW_FILE) {
        Pane *pane = &panes[active];
        unsigned op = action == NEW_FILE ? CREATE_FILE : MAKE_DIR;
        long result = child_path(dest_path, pane->path, prompt) ?
                       kfm_mutate(op, dest_path, 0, media_generation) : -1;
        if (action == NEW_FILE) {
            status = result == FILE_EXISTS ? "File already exists."
                : result ? "Could not create the file." : "File created.";
            if (!result) load_pane(pane);
        } else {
            status = result ? "Could not create the folder." : "Folder created.";
            load_pane(pane);
        }
    } else {
        start_batch(action);
    }
}

static void begin_action(unsigned action) {
    if (action == NEW_FOLDER || action == NEW_FILE) {
        begin_name(action, "");
        return;
    }
    Item *item = current();
    unsigned marked = marked_count(&panes[active]);
    if (KFAR_COPY_DIALOG && (action == COPY_ITEMS || action == MOVE_ITEMS) &&
        (marked || (item && !item->parent))) {
        begin_destination(marked ? action : action == COPY_ITEMS ? COPY_AS : MOVE_AS, active ^ 1);
    } else if (marked) dialog = action;
    else if (item && !item->parent) {
        if (action == COPY_ITEMS || action == MOVE_ITEMS)
            begin_name(action == COPY_ITEMS ? COPY_AS : MOVE_AS, item->name);
        else dialog = action;
    }
}

static void mark_items(Pane *pane, unsigned mode) {
    for (unsigned i = 0; i < pane->count; ++i) {
        Item *item = &pane->items[i];
        if (!item->parent) item->marked = mode == 2 ? !item->marked : mode;
    }
}

static int on_key(unsigned raw, unsigned character, unsigned modifiers) {
    if (raw == 0x11c) raw = 0x1c;  /* keypad Enter */
    if ((dialog == BROWSE || dialog == DISKS) && raw >= 0x47 && raw <= 0x53 &&
        raw != 0x4a && raw != 0x4e && !(dialog == DISKS && character >= '0' && character <= '9'))
        raw |= 0x100;
    if (dialog != BROWSE) {
        if (name_dialog() && (modifiers & CTRL) && name_shortcut(raw)) return 0;
        if (name_dialog() && (modifiers & SHIFT) && move_editor(raw, 1)) return 0;
        dialog_key(raw, character);
        return 0;
    }
    Pane *pane = &panes[active];
    status = 0;
    if ((modifiers & SHIFT) && raw == 0x3f) {
        Item *item=current();
        if (KFAR_COPY_DIALOG && marked_count(pane)) begin_destination(COPY_HERE, active);
        else if (item && !item->parent) begin_name(COPY_HERE, item->name);
    } else if ((modifiers & SHIFT) && raw == 0x40) {
        Item *item=current();
        if (item && !item->parent) {
            begin_name(RENAME_ITEM, item->name);
        }
    } else if ((modifiers & ALT) && (raw == 0x3b || raw == 0x3c)) {
        choose_disk(raw == 0x3c);
    } else if ((modifiers & ALT) && raw == 0x1c) {
        show_file_info();
    } else if ((modifiers & (SHIFT | CTRL)) && raw == 0x11) {
        set_wallpaper((modifiers & CTRL) != 0);
    } else if ((modifiers & CTRL) && raw >= 0x3d && raw <= 0x40) {
        sort_pane(pane, raw - 0x3d);
    } else if (modifiers & (SHIFT|CTRL|ALT) && ((raw>=0x3b && raw<=0x44) || raw==0x57 || raw==0x58)) {
        return 0;
    } else if ((modifiers & CTRL) && (raw == 0x2e || raw == 0x2d)) {
        status = copy_file_list(pane, raw == 0x2d ? FT_MOVE : FT_COPY);
    } else if ((modifiers & CTRL) && raw == 0x2f) {
        begin_paste();
    } else if ((modifiers & CTRL) && raw == 0x13) refresh_pane(pane);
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
    else if (raw == 0x43 && !(modifiers & (SHIFT | CTRL | ALT))) begin_action(NEW_FILE);
    else if (raw == 1 || raw == 0x58) return 1;
    return 0;
}

static int on_click(int packed) {
    if (packed < 0) return 0;
    int x = (unsigned)packed & 0xffff, y = (unsigned)packed >> 16;
    if (x >= WIDTH || y >= HEIGHT) return 0;
    if (name_dialog()) {
        x -= dialog_x();
        y -= dialog_y();
        if (x >= 16 && x < 556 && y >= 44 && y < 66)
            place_caret((unsigned)(x - 16) / 8);
        if (y >= 134 && y < 158) {
            if (x >= 336 && x < 434) dialog_key(0x1c, 0);
            if (x >= 446 && x < 556) dialog_key(1, 0);
        }
        return 0;
    }
    if (dialog == DISKS) {
        x -= dialog_x() + 16;
        y -= dialog_y() + DISK_TOP;
        if (x < 0 || x >= 148 || y < 0 || y >= DISK_ROWS * 24) return 0;
        unsigned row = volume_scroll + y / 24;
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
    if (y < LIST_TOP || y >= LIST_TOP+LIST_HEIGHT) last_click=0;
    if (y >= FOOTER_Y) {
        if (y < FOOTER_Y+15) for (unsigned i=0;i<COMMAND_COUNT;i++)
            if (x >= command_x(i) && x < command_x(i+1)-2 && *commands[modifier_row][i])
                return on_key(i<10?0x3b+i:0x57+i-10,0,kfm_modifiers());
        return 0;
    }
    if (y >= TOOL_Y && y < TOOL_Y+16 && x>=TOOL_X) {
        unsigned slot=(x-TOOL_X)/TOOL_STEP;
        if (slot>=8 || (x-TOOL_X)%TOOL_STEP>=16) return 0;
        static const unsigned keys[]={0x0e,0x13,0x41,0x3f,0x40,0x2d,0x2f,0x42};
        return on_key(keys[slot],0,slot==1 || slot==5 || slot==6 ? CTRL : 0);
    }
    if (y>=40 && y<53 && x>=4 && (x-4)/DRIVE_WIDTH<(WIDTH-8)/DRIVE_WIDTH) {
        unsigned volume=drive_at((x-4)/DRIVE_WIDTH);
        if (volume<VOLUME_LIMIT && (x-4)%DRIVE_WIDTH<DRIVE_WIDTH-2) {
            set_volume(&panes[active],volume);
            status=0;
        }
        return 0;
    }
    unsigned which = x >= WIDTH / 2;
    int local_x = x - which * (WIDTH/2);
    if (y<19 || (y>=56 && y<68 && local_x>=4 && local_x<64)) {
        choose_disk(which);
        return 0;
    }
    if (y>=56 && y<68) {
        for(unsigned i=0;i<4;i++)
            if(local_x>=4+column_x(i) && local_x<4+column_x(i+1)-2) {
                sort_pane(panes + which, i);
            }
        return 0;
    }
    if (y < LIST_TOP || y >= LIST_TOP + LIST_HEIGHT) return 0;
    active = which;
    Pane *pane = &panes[active];
    FileScroll track = pane_track(pane);
    if (local_x < 4 || local_x >= 4 + PANE_WIDTH) return 0;
    if (local_x >= 4 + PANE_WIDTH - TRACK) {
        if (!track.limit) return 0;
        int offset = (int)y - LIST_TOP - track.offset;
        if (offset < 0 || offset >= track.length)
            scroll_to(pane,(int)pane->first + (offset < 0 ? -VISIBLE_ROWS : VISIBLE_ROWS));
        else {
            scroll_pane = active;
            scroll_grab = offset;
        }
        last_click = 0;
        return 0;
    }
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
    if (dialog == PROGRESS) {
        close_stream(1);
        status = "Media changed. Operation stopped.";
    }
    if (dialog == FILE_INFO) stop_info();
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
    long base = create_canvas(2 * sizeof(Pane),800,440,704,320);
    if (base <= 0) return;
    panes = (Pane *)base;
    scroll_pane = -1;
    read_icons();
    volume_mask = read_volumes(&media_generation);
    unsigned volume = volume_mask ? (unsigned)__builtin_ctzl(volume_mask) : 0;
    set_volume(&panes[0], volume);
    set_volume(&panes[1], volume);
    if (*arg == '/' || (*arg >= '0' && *arg < '0'+PHYSICAL_VOLUMES && arg[1] == ':'))
        open_initial_directory(&panes[0], arg);
    paint();
    for (;;) {
        int running = dialog == PROGRESS;
        int delay = info.running ? 0 : running ? (batch.waiting ? 5 : 0) : (scroll_pane >= 0 ? 1 : 20);
        long events = OS(SYS_WAIT, 11 | 512 | (retry_resize ? 0 : RESIZE_EVENT), delay, 0, 0);
        if (events < 0) return;
        int dirty = update_media();
        if (((events & RESIZE_EVENT) || retry_resize) && resize_canvas()) {
            for (unsigned i=0;i<2;i++) {
                unsigned max_top = pane_track(&panes[i]).limit;
                if (panes[i].first > max_top) panes[i].first = max_top;
                move_selection(&panes[i],0);
            }
            last_click = 0;
            dirty = 1;
        }
        if (dirty) scroll_pane = -1;
        unsigned row = function_row(kfm_modifiers());
        if (row != modifier_row) {modifier_row = row;dirty = 1;}
        if (events & 1) {
            unsigned long packed = kfm_key_event();
            unsigned raw = (packed >> 32) & 0xffff;
            if (raw && !(raw & 128)) {
                last_click = 0;
                scroll_pane = -1;
                if (on_key(raw, (unsigned)packed, packed >> 48)) return;
                dirty = 1;
            }
        }
        if ((events & 2) || scroll_pane >= 0) {
            unsigned long sample = nav_pointer();
            int xy = (int)sample;
            unsigned buttons = sample >> 32;
            if (xy < 0 || !(buttons & 1)) scroll_pane = -1;
            if (xy >= 0 && (buttons & 256)) {
                scroll_pane = -1;
                if (on_click(xy)) return;
                dirty = 1;
            } else if (scroll_pane >= 0) {
                Pane *pane = &panes[scroll_pane];
                int offset = (xy >> 16) - LIST_TOP - scroll_grab;
                dirty |= scroll_to(pane,file_scroll_drag(pane_track(pane),offset));
            }
        }
        for (unsigned axis = 0; axis < 2; ++axis) {
            if (!(events & (axis ? 512 : 8))) continue;
            unsigned xy;
            int steps = axis ? kfm_hscroll(&xy) : kfm_scroll(&xy);
            int x = xy & 0xffff, y = xy >> 16;
            if (dialog == BROWSE && x < WIDTH && y >= LIST_TOP && y < LIST_TOP + LIST_HEIGHT) {
                Pane *pane = &panes[x >= WIDTH/2];
                dirty |= scroll_to(pane,(int)pane->first+steps);
            }
        }
        if (running && dialog == PROGRESS) dirty |= advance_batch();
        if (info.running) dirty |= advance_info();
        if (dirty) paint();
    }
}
