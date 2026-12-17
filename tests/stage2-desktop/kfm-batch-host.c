// Run the application's selection and job code with a deterministic file service.
#include <assert.h>
#include <stdio.h>
#include "../../user/kfm/kfm.c"
#include <string.h>

static Pane pair[2];
static unsigned writes, conflict, stale, expected_op, refreshes;
static const char *first, *custom_target;
unsigned kfm_media(unsigned long *generation) {
    *generation = media_generation;
    return 1;
}
static unsigned bytes, offset, staged, published, discarded, closed, fault;
enum { SHORT_SOURCE=1, NO_SPACE, RACE, LONG_SOURCE, DENIED, BUSY, PARTIAL, WAIT_DISK };

static unsigned long clipboard[FT_CAP/8], workspace[FT_CAP/8], revision;
static unsigned length, popped;

long ft_workspace(unsigned cap) {
    assert(cap == FT_CAP);
    return (long)workspace;
}
long ft_push(void *list, unsigned n) {
    memcpy(clipboard, list, n);
    length = n;
    revision++;
    return 0;
}
long ft_read(void *out, unsigned cap, unsigned long *seen) {
    assert(length <= cap);
    memcpy(out, clipboard, length);
    *seen = revision;
    return length;
}
unsigned long ft_revision(void) { return revision; }
long ft_pop_at(unsigned long seen) {
    if (seen != revision) return -12;
    length = 0;
    popped++;
    revision++;
    return 0;
}

long clock_ticks(void) { return 10; }

// Each level has a child followed by a file. Returning to an evicted
// parent must skip the child and still visit that file exactly once.
static unsigned scanning, levels[8], positions[8], live, opens;
static long info_service(long n, long a, long b, long c, long d) {
    if (n == SYS_OPEN) {
        const char *path = (const char *)a;
        assert(!strncmp(path, "0:/SRC/DIR", 10));
        path += 10;
        unsigned level = 1;
        while (*path) {
            assert(!strncmp(path, "/X", 2));
            path += 2;
            ++level;
        }
        if (scanning == 2 && level == 11) return -3;
        for (unsigned i = 0; i < 8; ++i) if (!levels[i]) {
            levels[i] = level;
            positions[i] = 0;
            ++live;
            ++opens;
            return i;
        }
        assert(0);
    }
    if (n == SYS_CLOSE) {
        assert((unsigned long)a < 8 && levels[a]);
        levels[a] = 0;
        --live;
        return 0;
    }
    assert(n == SYS_SYSTEM && a == 105 && (unsigned long)b < 8 && levels[b]);
    assert(d == sizeof(Dirent));
    Dirent *e = (Dirent *)c;
    unsigned pos = positions[b]++;
    if (pos == 0 && levels[b] < 24) {
        *e = (Dirent){.attr=DIRECTORY};
        memcpy(e->raw_name, "X          ", sizeof e->raw_name);
        if (levels[b] & 1) strcpy(e->name, "X");
    } else if (pos == (levels[b] < 24)) {
        *e = (Dirent){.size=levels[b]};
    } else return 0;
    return sizeof(*e);
}

static struct {
    Pane panes[2];
    char blocks[8 * NAME_BLOCK];
    unsigned pixels[800 * 440];
} arena;
static unsigned listing, list_pos, block_limit;
static long list_service(long n, long a, long b, long c, long d) {
    if (n == SYS_OPEN) { list_pos = 0; return 3; }
    if (n == SYS_CLOSE) { assert(a == 3); return 0; }
    assert(n == SYS_SYSTEM);
    if (a == 57) {
        long prefix = b - (long)sizeof(arena.pixels);
        assert(prefix >= (long)sizeof(arena.panes));
        if (prefix > (long)sizeof(arena.panes) + block_limit * NAME_BLOCK) return -1;
        return (long)&arena;
    }
    assert(a == 105 && b == 3 && d == sizeof(read_buffer));
    Dirent *entries = (Dirent *)c;
    unsigned i = 0;
    while (i < READ_BATCH && list_pos < listing) {
        Dirent *entry = &entries[i++];
        *entry = (Dirent){.size=listing-list_pos};
        snprintf(entry->name, sizeof entry->name, "document-%05u.txt", listing-list_pos++);
    }
    return i * sizeof(Dirent);
}

static char name_clip[PATH_LIMIT + 1];
static int push_error;
long text_clip_read(void *out, unsigned long cap) {
    unsigned len = strlen(name_clip);
    if (len > cap) return -1;
    memcpy(out,name_clip,len);
    return len;
}
long text_clip_push(const char *value, unsigned long len) {
    return native_call(SYS_SYSTEM,131,(long)value,len,0);
}
long native_call(long n, long a, long b, long c, long d) {
    if (n == SYS_SYSTEM && a == 131) {
        assert(d == 0 && c > 0 && c < PATH_LIMIT);
        if (push_error) return -1;
        memcpy(name_clip,(void *)b,c);
        name_clip[c]=0;
        return 0;
    }
    if (listing) return list_service(n,a,b,c,d);
    if (scanning) return info_service(n,a,b,c,d);
    (void)d;
    if (n == SYS_VOLUMES) {
        assert(a == VOLUMES_PATH);
        if (custom_target && !strcmp((const char *)b, custom_target)) return custom_target[0] - '0';
        if (!strcmp((const char *)b, "0:/SRC/DIR")) return 0;
        if (!strcmp((const char *)b, "1:/DST/DIR")) return 1;
        if (!strcmp((const char *)b, "0:/DST/DIR")) return 0;
        if (!strcmp((const char *)b, "0:/SRC/A")) return 0;
        assert(!strcmp((const char *)b, "0:/DST/A") || !strcmp((const char *)b, "1:/DST/A"));
        return *(const char *)b - '0';
    }
    if (n == SYS_OPEN && !strcmp((const char *)a, "0:/SRC/A")) return 0;
    if (n == SYS_CLOSE && !a) { ++closed; return 0; }
    if (n == SYS_MUTATE) {
        assert(a == (batch.tree ? TREE_ABORT : STREAM_ABORT));
        ++discarded;
        return 0;
    }
    if (n == SYS_READ) {
        assert(!a && (void *)b == read_buffer && c > 0 && (unsigned long)c <= sizeof read_buffer);
        if (fault == SHORT_SOURCE && offset) return 0;
        if (offset == bytes) return fault == LONG_SOURCE;
        assert(c <= bytes-offset);
        // A short successful read must not be mistaken for EOF.
        if (!offset) c -= 3;
        for (long i = 0; i < c; i++) ((unsigned char *)b)[i] = (unsigned char)offset++;
        return c;
    }
    if (n == SYS_OPEN) { ++refreshes; return 5; }
    assert(n == SYS_CLOSE || (n == SYS_SYSTEM && a == 105));
    return 0;
}

long ft_stat(const char *path, unsigned long *info) {
    if (!strncmp(path, pair[1].path, 6))
        return conflict && !strcmp(path+7, "B") ? 0 : -3;
    assert(!strncmp(path, "0:/SRC/", 7));
    info[0] = bytes;
    info[1] = !strcmp(path+7, "DIR") ? DIRECTORY : 32;
    info[2] = 123 + stale;
    return 0;
}

long kfm_stream(unsigned op, const void *ptr, unsigned long value, unsigned long gen) {
    assert(gen == 76);
    if (op == STREAM_BEGIN) {
        assert(!strcmp(ptr, custom_target ? custom_target : pair[1].volume ? "1:/DST/A" : "0:/DST/A") && value == 1);
        return fault == DENIED ? -1 : 0;
    }
    if (op == STREAM_APPEND) {
        assert(ptr == read_buffer && staged + value == offset);
        if (fault == NO_SPACE) return -2;
        for (unsigned i = 0; i < value; i++)
            assert(((const unsigned char *)ptr)[i] == (unsigned char)staged++);
        return 0;
    }
    assert(op == STREAM_COPY && !strcmp(ptr, "0:/SRC/A"));
    assert(staged == bytes && value == ((123ul << 8) | 32));
    if (fault == RACE) return FILE_EXISTS;
    ++published;
    return 0;
}

long kfm_move_stream(const char *path, unsigned long value, long fd, unsigned long gen) {
    assert(fd == 0 && gen == 76 && pair[1].volume == 1);
    assert(!strcmp(path, "0:/SRC/A") && value == ((123ul << 8) | 32));
    assert(staged == bytes);
    if (fault == RACE) return FILE_EXISTS;
    if (fault == BUSY) return -12;
    ++published;
    ++closed;
    return fault == PARTIAL;
}

long kfm_mutate(unsigned op, const char *from, const char *to, unsigned long generation) {
    assert(generation == 76);
    if (op == TREE_BEGIN || op == TREE_MOVE || op == TREE_REMOVE) {
        assert(!strcmp(from, "0:/SRC/DIR"));
        if (op == TREE_REMOVE) assert(!to && batch.op == DELETE_ITEMS);
        if (op == TREE_MOVE) assert(!strcmp(to, custom_target ? custom_target : "1:/DST/DIR") && batch.op == MOVE_ITEMS);
        if (op == TREE_BEGIN) assert(!strcmp(to, custom_target ? custom_target : "0:/DST/DIR") && batch.op == COPY_ITEMS);
        if (fault == WAIT_DISK) return TREE_WAIT;
        return fault == BUSY ? -12 : 1;
    }
    if (op == TREE_STEP) {
        assert(!from && !to && batch.tree);
        if (fault == NO_SPACE) return -2;
        if (!batch.copied) return 16385;
        ++published;
        if (fault == PARTIAL) return batch.op == MOVE_ITEMS ? MOVE_PARTIAL : REMOVE_PARTIAL;
        return 0;
    }
    assert(op == expected_op);
    assert(!strcmp(from, writes ? "0:/SRC/B" : first));
    if (op == DELETE_FILE || op == DELETE_TREE) assert(!to);
    else if (!strcmp(from, "0:/SRC/DIR")) assert(!strcmp(to, custom_target ? custom_target : "0:/DST/DIR"));
    else assert(!strcmp(to, custom_target ? custom_target : writes ? "0:/DST/B" : "0:/DST/A"));
    ++writes;
    return 0;
}

static void setup(void) {
    assert(!batch.handle && !batch.tree);
    offset = staged = published = discarded = closed = fault = 0;
    bytes = 10;
    custom_target = 0;
    panes = pair;
    pair[1].volume = 0;
    active = writes = conflict = stale = refreshes = 0;
    dialog = BROWSE;
    media_generation = 76;
    strcpy(pair[0].path, "0:/SRC");
    strcpy(pair[1].path, "0:/DST");
    pair[0].root_length = pair[1].root_length = 3;
    pair[0].count = 4;
    pair[0].selected = 0;
    Item *p = pair[0].items;
    p[0] = (Item){.name="..", .parent=1, .directory=1};
    p[1] = (Item){.name="A", .bytes=10, .attributes=32, .modified=123};
    p[2] = (Item){.name="DIR", .directory=1, .bytes=10, .attributes=DIRECTORY, .modified=123};
    p[3] = (Item){.name="B", .bytes=10, .attributes=32, .modified=123};
    mark_items(pair, 1);
    assert(marked_count(pair) == 3 && !p[0].marked);
    mark_items(pair, 2);
    assert(!marked_count(pair));
    p[1].marked = p[3].marked = 1;
    first = "0:/SRC/A";
    expected_op = COPY;
}

static void check_stream(unsigned op, unsigned failure, int cancel) {
    setup();
    fault = failure;
    if (op == MOVE_ITEMS) {
        pair[1].volume = 1;
        strcpy(pair[1].path, "1:/DST");
    }
    pair[0].items[3].marked = 0;
    pair[0].items[1].bytes = bytes = 2 * sizeof read_buffer + 93;
    start_batch(op);
    advance_batch();
    advance_batch();
    if (cancel) {
        assert(!published && batch.handle && batch.copied == sizeof read_buffer - 3);
        end_batch("Cancelled.");
    }
    for (int i = 0; i < 5 && dialog == PROGRESS; ++i) advance_batch();
    assert(!batch.handle && dialog == BROWSE && closed == 1 && !writes);
    if (failure == PARTIAL) {
        assert(published && !discarded && refreshes == 2 && strstr(status, "Target saved."));
        return;
    }
    if (failure == BUSY) assert(strstr(status, "in use"));
    assert(published == (!failure && !cancel));
    assert(discarded == ((failure && failure != DENIED) || cancel));
    if (failure == RACE) assert(strstr(status, "already exists"));
}

static void prepare_paste(unsigned op, unsigned count) {
    setup();
    active = 1;
    // Both panes can point away from the original clipboard owner.
    strcpy(pair[0].path, "0:/OTHER");
    if (op == FT_MOVE) {
        pair[1].volume = 1;
        strcpy(pair[1].path, "1:/DST");
    }
    popped = 0;
    bytes = 2 * sizeof read_buffer + 53;
    assert(ft_begin("0:/SRC", op, 76));
    for (unsigned i = 0; i < count; i++) {
        char name[32];
        if (i < 2) strcpy(name, i ? "B" : "A");
        else snprintf(name, sizeof name, "e%u", i);
        assert(!ft_add(name, bytes, 123, 32));
    }
    ft_publish();
    begin_paste();
    assert(dialog == PROGRESS && batch.preview);
    for (unsigned i = 0; i < count; i++) {
        assert(dialog == PROGRESS && progress_name());
        advance_batch();
    }
    assert(dialog == PASTE_ITEMS && !writes && !published);
    paste_pass(0);
}

static void check_paste(void) {
    setup();
    active = 1;
    assert(ft_begin("0:/SRC", FT_COPY, 76));
    assert(!ft_add("A", bytes, 123, 32));
    assert(!ft_add("B", bytes, 123, 32));
    ft_publish();
    // A valid first record followed by an unterminated second name must
    // never reach the confirmation dialog or the progress label renderer.
    memset((char *)clipboard + length - 8, 'x', 8);
    begin_paste();
    assert(dialog == PROGRESS && batch.preview);
    advance_batch();
    assert(!strcmp(progress_name(), "Checking clipboard file list..."));
    advance_batch();
    assert(dialog == BROWSE && !writes && strstr(status, "Invalid clipboard"));
    ((TransferHeader *)clipboard)->count = ~0u;
    begin_paste();
    assert(dialog == BROWSE && strstr(status, "Invalid clipboard"));

    prepare_paste(FT_COPY, ITEM_LIMIT + 1);
    assert(batch.count > ITEM_LIMIT && !strcmp(progress_name(), "A"));
    conflict = 1;
    advance_batch();
    advance_batch();
    assert(dialog == BROWSE && !writes && !published && strstr(status, "already exists"));

    prepare_paste(FT_MOVE, 1);
    revision++;
    advance_batch();
    assert(dialog == BROWSE && !popped && !published && strstr(status, "Clipboard changed"));

    prepare_paste(FT_MOVE, 1);
    advance_batch();
    advance_batch();
    assert(batch.handle && staged && !published);
    revision++;
    advance_batch();
    assert(dialog == BROWSE && discarded && closed && !popped && !published);

    prepare_paste(FT_MOVE, 1);
    advance_batch();
    advance_batch();
    media_generation++;
    advance_batch();
    assert(dialog == BROWSE && !published && !popped && discarded && closed);
    assert(strstr(status, "Media changed"));

    prepare_paste(FT_COPY, 1);
    advance_batch();
    advance_batch();
    end_batch("Cancelled.");
    assert(discarded && closed && length && !published);

    for (unsigned op = FT_MOVE; op <= FT_COPY; op++) {
        prepare_paste(op, 1);
        for (unsigned i = 0; i < 5 && dialog == PROGRESS; ++i) advance_batch();
        assert(dialog == BROWSE && published && closed && !discarded);
        assert(popped == (op == FT_MOVE) && !!length == (op == FT_COPY));
        assert(!strcmp(status, op == FT_MOVE ? "Moved 1 item." : "Copied 1 item."));
    }
    prepare_paste(FT_MOVE, 1);
    fault = PARTIAL;
    for (unsigned i = 0; i < 5 && dialog == PROGRESS; ++i) advance_batch();
    assert(dialog == BROWSE && published && length && !popped && refreshes == 2);
}

static void check_waiting(unsigned op, int cancel) {
    setup();
    mark_items(pair, 0);
    pair[0].selected = 2;
    if (op == MOVE_ITEMS) strcpy(pair[1].path, "1:/DST");
    fault = WAIT_DISK;
    start_batch(op);
    advance_batch();
    advance_batch();
    assert(batch.waiting && !batch.tree && !published);
    assert(!advance_batch() && batch.waiting && !batch.tree);
    if (cancel) {
        end_batch("Cancelled.");
        assert(dialog == BROWSE && !batch.waiting && !discarded && !published);
        return;
    }
    fault = 0;
    advance_batch();
    assert(!batch.waiting && batch.tree);
    advance_batch();
    advance_batch();
    assert(dialog == BROWSE && published == 1 && !discarded);
}

static void check_tree(unsigned op, unsigned failure, int cancel) {
    setup();
    mark_items(pair, 0);
    pair[0].selected = 2;
    fault = failure;
    if (op == MOVE_ITEMS) {
        pair[1].volume = 1;
        strcpy(pair[1].path, "1:/DST");
    }
    start_batch(op);
    advance_batch();
    advance_batch();
    if (failure == BUSY) {
        assert(dialog == BROWSE && !discarded && !published);
        return;
    }
    assert(batch.tree && !batch.copied && dialog == PROGRESS);
    advance_batch();
    if (!failure || failure == PARTIAL) {
        assert(batch.tree && batch.copied == 16384 && !published);
        if (cancel) end_batch("Cancelled.");
        else advance_batch();
    }
    assert(!batch.tree && dialog == BROWSE);
    if (failure == PARTIAL) {
        assert(published && !discarded && refreshes == 2 && batch.partial_change);
        assert(strstr(status, op == MOVE_ITEMS ? "Target saved." : "Folder removed."));
        return;
    }
    assert(published == (!failure && !cancel));
    assert(discarded == (failure || cancel));
    assert(refreshes == 2 * published);
}

static void check_name_editor(void) {
    setup();
    begin_action(COPY_ITEMS);
    assert(dialog == COPY_ITEMS && !name_dialog());
    dialog_key(1,0);
    mark_items(pair,0);
    pair->selected = 1;
    begin_action(COPY_ITEMS);
    assert(dialog == COPY_AS && caret!=anchor && !strcmp(prompt, "A"));
    dialog_key(1,0);
    assert(dialog == BROWSE && !writes);
    begin_name(NEW_FILE, "");
    edit_name(0,0x444);
    edit_name(0,0x4e2d);
    edit_name(0,0x1f30d);
    edit_name(0,0xd800);
    assert(!strcmp(prompt,"ф中🌍") && caret == 9 && caret_column() == 4);
    char clipped_name[32];
    clipped(clipped_name,prompt,2);
    assert(!strcmp(clipped_name,"ф"));
    clipped(clipped_name,prompt,3);
    assert(!strcmp(clipped_name,"ф中"));
    place_caret(2);
    assert(caret==2 && caret_column()==1);
    place_caret(3);
    assert(caret==5 && caret_column()==3);
    assert(name_shortcut(0x2e) && !strcmp(name_clip,prompt));
    push_error = 1;
    assert(name_shortcut(0x2d) && edit_error && !strcmp(prompt,"ф中🌍"));
    push_error = 0;
    assert(name_shortcut(0x2d) && !*prompt && !edit_error);
    begin_name(RENAME_ITEM,".txt");
    edit_name(0x147,0);
    assert(name_shortcut(0x2f) && !strcmp(prompt,"ф中🌍.txt") && caret == 9);
    name_shortcut(0x1e);
    strcpy(name_clip,"one/two");
    name_shortcut(0x2f);
    assert(edit_error && caret!=anchor && !strcmp(prompt,"ф中🌍.txt"));
    strcpy(name_clip,"hello\\world");
    name_shortcut(0x2f);
    assert(edit_error && caret!=anchor);
    strcpy(name_clip,"文字");
    name_shortcut(0x2f);
    assert(!edit_error && !strcmp(prompt,"文字") && caret == 6);
    memset(name_clip,'a',PATH_LIMIT-5);
    name_clip[PATH_LIMIT-5] = 0;
    name_shortcut(0x2f);
    assert(edit_error && !strcmp(prompt,"文字") && caret == 6);
    begin_name(RENAME_ITEM, "file.txt");
    edit_name(0x147,0);
    for (int i=0;i<4;i++) assert(move_editor(0x14d,1));
    name_shortcut(0x2e);
    assert(!strcmp(name_clip,"file"));
    edit_name(0,'Z');
    assert(!strcmp(prompt,"Z.txt"));
    begin_name(RENAME_ITEM, "图形.dat");
    edit_name(0x147,0);
    edit_name(0x14d,0);
    edit_name(0x153,0);
    assert(!strcmp(prompt, "图.dat"));
    edit_name(0x0e,0);
    edit_name(0,'X');
    assert(!strcmp(prompt, "X.dat"));
    place_caret(2);
    edit_name(0,'Z');
    assert(!strcmp(prompt, "X.Zdat"));
    begin_name(RENAME_ITEM, "0123456789012345678901234567890123456789012345678901234567890123456789");
    assert(caret_column() == NAME_CELLS && view_start == 4);
    edit_name(0,'Q');
    assert(caret_column() == 1 && !view_start && !strcmp(prompt,"Q"));
    edit_name(0x147,0);
    assert(!caret_column() && !view_start);
    begin_action(MOVE_ITEMS);
    dialog_key(0,'.');
    dialog_key(0,'.');
    dialog_key(0x1c,0);
    assert(dialog == BROWSE && !writes && !strcmp(status,"Invalid name."));
    begin_action(COPY_ITEMS);
    dialog_key(0,'B');
    dialog_key(0x1c,0);
    conflict = 1;
    advance_batch();
    assert(dialog == BROWSE && !writes && strstr(status,"Destination already exists"));
}

static void check_named_transfer(unsigned op, unsigned kind) {
    setup();
    mark_items(pair,0);
    pair->selected = kind == 2 ? 2 : 1;
    if (kind == 1) pair->items[1].bytes = bytes = sizeof read_buffer + 5;
    if (op == MOVE_ITEMS && kind) {
        pair[1].volume = 1;
        strcpy(pair[1].path,"1:/DST");
    }
    custom_target = pair[1].volume ? "1:/DST/NEW" : "0:/DST/NEW";
    expected_op = op == MOVE_ITEMS ? MOVE : COPY;
    begin_action(op);
    assert(dialog == (op == MOVE_ITEMS ? MOVE_AS : COPY_AS));
    assert(!strcmp(prompt, kind == 2 ? "DIR" : "A"));
    for (const char *p = "NEW"; *p; ++p) dialog_key(0, *p);
    dialog_key(0x1c,0);
    assert(dialog == PROGRESS && !strcmp(batch.target_name, "NEW"));
    prompt[0] = 0;
    for (unsigned i=0; i<10 && dialog==PROGRESS; ++i) advance_batch();
    assert(dialog==BROWSE && (kind ? published : writes)==1 && refreshes==2);
}

static void check_large_panes(void) {
    panes = arena.panes;
    client_width = 800;
    client_height = 440;
    listing = 12000;
    block_limit = 8;
    set_volume(panes, 0);
    set_volume(panes+1, 1);
    assert(!panes->truncated && panes->count == listing && name_blocks == 8);
    assert(!strcmp(panes->items[0].name,"document-00001.txt"));
    assert(!strcmp(panes[1].items[11999].name,"document-12000.txt"));
    assert(frame == arena.pixels);
    panes->selected = 7345;
    panes->items[7345].modified = 1;
    panes->items[7345].marked = 1;
    sort_pane(panes, BY_DATE);
    assert(panes->selected == 11999 && panes->items[11999].marked);
    refresh_pane(panes);
    assert(!strcmp(panes->items[panes->selected].name, "document-07346.txt"));
    strcpy(panes->path, "0:/document-04123.txt");
    go_parent(panes);
    assert(!strcmp(panes->path, "0:/") && panes->selected == 4122);
    listing = 20000;
    load_pane(panes);
    assert(panes->truncated && panes->count > 12000 && panes->count < listing);
    assert(!strcmp(panes[1].items[0].name,"document-00001.txt"));
    listing = 1;
    load_pane(panes);
    load_pane(panes+1);
    assert(name_blocks == 2 && !panes->truncated && !panes[1].truncated);
    assert(client_prefix == (long)sizeof(arena.panes) + 2 * NAME_BLOCK);
    release_names(panes);
    release_names(panes+1);
    trim_names();
    assert(!name_blocks);
    listing = 0;
}

static void check_info(void) {
    setup();
    mark_items(pair, 0);
    pair->selected = 2;
    scanning = 1;
    show_file_info();
    assert(dialog == FILE_INFO && info.running && live);
    stop_info();
    assert(!live && !info.running && !info.depth);
    opens = 0;
    show_file_info();
    for (unsigned i = 0; i < 60 && info.running; ++i) advance_info();
    assert(!info.running && !live && opens > 24 && !totals.partial);
    assert(!strcmp(info_path, "0:/SRC/DIR"));
    assert(totals.directories == 24 && totals.files == 24 && totals.bytes == 300);
    scanning = 2;
    mark_items(pair, 1);
    show_file_info();
    for (unsigned i = 0; i < 60 && info.running; ++i) advance_info();
    assert(!info.running && !live && totals.partial && !strcmp(info_path, "0:/SRC"));
    assert(totals.directories == 11 && totals.files == 12 && totals.bytes == 75);
    scanning = 0;
}

int main(void) {
    check_name_editor();
    for (unsigned i=0; i<3; ++i) {
        check_named_transfer(COPY_ITEMS,i);
        check_named_transfer(MOVE_ITEMS,i);
    }
    check_large_panes();
    check_info();
    setup();
    conflict = 1;
    start_batch(COPY_ITEMS);
    advance_batch();
    advance_batch();
    assert(!writes && dialog == BROWSE && strstr(status, "already exists"));
    setup();
    start_batch(COPY_ITEMS);
    advance_batch();
    advance_batch();
    assert(batch.applying && !writes);
    stale = 1;
    advance_batch();
    assert(dialog == BROWSE && !writes && strstr(status, "Source changed"));
    setup();
    expected_op = MOVE;
    start_batch(MOVE_ITEMS);
    advance_batch();
    advance_batch();
    advance_batch();
    assert(writes == 1 && dialog == PROGRESS);
    end_batch("Cancelled.");
    assert(dialog == BROWSE && writes == 1 && refreshes == 2 && strstr(status, "1 of 2"));
    setup();
    start_batch(COPY_ITEMS);
    for (int i = 0; i < 4; ++i) advance_batch();
    assert(writes == 2 && refreshes == 2 && dialog == BROWSE && strstr(status, "2 of 2"));
    setup();
    mark_items(pair, 0);
    pair[0].selected = 2;
    expected_op = MOVE;
    first = "0:/SRC/DIR";
    start_batch(MOVE_ITEMS);
    advance_batch();
    advance_batch();
    assert(writes == 1 && !batch.tree && dialog == BROWSE);
    setup();
    pair[0].items[3].marked = 0;
    pair[0].items[1].bytes = bytes = 3 * sizeof read_buffer;
    expected_op = MOVE;
    start_batch(MOVE_ITEMS);
    advance_batch();
    advance_batch();
    assert(writes == 1 && !published && !closed && dialog == BROWSE);
    check_stream(COPY_ITEMS, 0, 1);
    check_stream(MOVE_ITEMS, 0, 1);
    for (unsigned failure = 0; failure <= DENIED; ++failure) check_stream(COPY_ITEMS, failure, 0);
    for (unsigned failure = 0; failure <= PARTIAL; ++failure) check_stream(MOVE_ITEMS, failure, 0);
    check_paste();
    const unsigned ops[] = {COPY_ITEMS, MOVE_ITEMS, DELETE_ITEMS};
    for (unsigned i = 0; i < 3; ++i) {
        check_waiting(ops[i], 0);
        check_waiting(ops[i], 1);
        check_tree(ops[i], 0, 0);
        check_tree(ops[i], 0, 1);
        check_tree(ops[i], NO_SPACE, 0);
        check_tree(ops[i], BUSY, 0);
        if (ops[i] != COPY_ITEMS) check_tree(ops[i], PARTIAL, 0);
    }
    puts("PASS KFM editable copy/move targets, deep directory totals, selection, preflight, partial move, tree copy/move/deletion, staged copy/move and paste");
    return 0;
}
