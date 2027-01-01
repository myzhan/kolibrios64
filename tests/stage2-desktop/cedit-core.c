/* Call the same OB07 components as the editor. No window, disk or application entry point. */
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { CAP = 320 * 1024, LOG = 2 * CAP + 40 + 32 * 8, GRID = (25 << 16) | 73 };
static unsigned char doc[CAP + 16], logbuf[LOG + 16], scratch[2 * CAP + 3 + 0x2600];
static int32_t lines[CAP + 1];
static unsigned char bits[CAP / 8 + 8], workspace[11 * CAP + 8];
static struct {
    int32_t *lines;
    int32_t count, row, column, goal;
    int32_t count_anchor, count_caret, count_chars;
    int32_t highlight_len;
    unsigned char *bits;
    int32_t highlight_tag, highlight_count;
    uint16_t highlight_key[128];
} view = { .lines = lines, .bits = bits };
static struct Tab {
    unsigned char *doc, *log;
    int32_t undo, redo, saved, size, caret, anchor, top, left, slots;
    unsigned char used, dirty, eol, utf8, output, padding, source, detached;
    int32_t widest;
    void *view, *pages;
    unsigned char names[4200 - 80];
    int32_t marks[32];
} tab = { .doc = doc, .log = logbuf };
_Static_assert(sizeof(void *) == 8, "requires x86-64");
_Static_assert(offsetof(struct Tab, marks) == 4200, "CEdit tab layout");

extern const uint32_t cedit_core[];
static intptr_t (*edit)(void *, intptr_t, intptr_t, intptr_t, intptr_t, intptr_t);
static intptr_t (*navigate)(void *, intptr_t, intptr_t, intptr_t, intptr_t, intptr_t);
static intptr_t (*codec)(void *, intptr_t, void *, intptr_t, intptr_t);
static intptr_t (*search)(void *, intptr_t, intptr_t, const char *, void *);
static intptr_t (*context)(void *, void *, intptr_t, intptr_t, intptr_t);
static intptr_t (*block)(void *, void *, intptr_t, intptr_t, intptr_t, intptr_t *);

static void load(const char *file) {
    size_t size = strlen(file);
    memcpy(scratch, file, size);
    intptr_t descriptor = codec(&tab, 0, scratch, size, 0);
    assert(descriptor >= 0);
    codec(&tab, 1, scratch, descriptor, 0);
    navigate(&tab, 0, (intptr_t)&view, 0, 0, GRID);
}

static void save_as(const char *expected) {
    intptr_t n = codec(&tab, 2, scratch, 0, 0);
    assert(n == (intptr_t)strlen(expected) && !memcmp(scratch, expected, n));
    codec(&tab, 3, NULL, 0, 0);
    assert(tab.saved == tab.undo && !tab.dirty);
}

static void change_lines(int cmd) {
    intptr_t state[6] = { tab.caret, tab.anchor };
    intptr_t n = block(doc, scratch, tab.size, CAP, cmd, state);
    assert(n >= 0);
    assert(edit(&tab, 19, (intptr_t)state, (intptr_t)scratch, n, 0) == 1);
}

#define BOM "\xef\xbb\xbf"
static void demo(void) {
    const char *original = BOM "one\r\nстрока\r\n  three\r\n\tfour\r\nlast";
    const char *moved = BOM "строка\r\n  three\r\none\r\n\tfour\r\nlast";
    const char *indented = BOM "\tстрока\r\n\t  three\r\none\r\n\tfour\r\nlast";
    /* check-cedit-path.py moves two marked rows, undoes and redoes
       the move, then inserts two tabs before a 15-byte LF suffix. */
    load(original);
    assert(view.count == 5);
    tab.slots = 1;
    tab.marks[0] = lines[1] + 2;
    tab.anchor = lines[1];
    tab.caret = lines[2];
    change_lines(3);
    save_as(moved);
    assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
    save_as(original);
    assert(edit(&tab, 2, 0, 0, 0, 0) == 1);
    change_lines(1);
    assert(tab.size == 37 && lines[2] == 23 && tab.marks[0] == 3);
    if (memcmp(doc + 22, "\none\n\tfour\nlast", 15)) {
        fprintf(stderr, "Unexpected 15-byte suffix after indent:");
        for (int i = 22; i < tab.size; i++) fprintf(stderr, " %02x", doc[i]);
        fprintf(stderr, "\n");
        assert(0);
    }
    save_as(indented);
    assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
    save_as(moved);
    assert(edit(&tab, 2, 0, 0, 0, 0) == 1);
    save_as(indented);
    change_lines(2); /* Shift+Backspace */
    change_lines(2); /* Shift+Tab */
    change_lines(4); /* Ctrl+Down */
    save_as(BOM "one\r\nстрока\r\nthree\r\n\tfour\r\nlast");
    assert(tab.marks[0] == lines[1] + 2);
    puts("PASS CEdit document moves, undo/redo, indent, outdent, bookmark and exact UTF-8 BOM/CRLF bytes");
}

static void transfers(void) {
    /* Cross every 8-byte remainder in payload and suffix, with both
       overlapping and disjoint copies. Check the undo footer as well. */
    for (int n = 1; n <= 16; ++n) {
        for (int tail = 0; tail < 24; ++tail) {
            char input[32] = "abc", expected[48] = "abc";
            memset(input + 3, 't', tail);
            memset(expected + 3, 'p', n);
            memset(expected + 3 + n, 't', tail);
            memset(doc, 0xa5, sizeof(input) + 32);
            load(input);
            assert(doc[tab.size] == 0xa5);
            memset(logbuf, 0x5a, 128);
            assert(edit(&tab, 0, 3, 3, (intptr_t)(expected + 3), n) == 1);
            assert(doc[tab.size] == 0xa5 && logbuf[tab.undo] == 0x5a);
            int32_t footer;
            memcpy(&footer, logbuf + tab.undo - 4, sizeof footer);
            assert(footer == tab.undo);
            save_as(expected);
            assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
            save_as(input);
            assert(edit(&tab, 2, 0, 0, 0, 0) == 1);
            save_as(expected);
            assert(edit(&tab, 0, 3, 3 + n, 0, 0) == 1);
            save_as(input);
            assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
            save_as(expected);
        }
    }
    puts("PASS CEdit 384 insertion/deletion sizes, left/right overlap and untouched guard bytes");
}

static void stats(unsigned chars, unsigned rows) {
    uint64_t counts = edit(&tab, 21, 0, 0, 0, 0);
    assert((uint32_t)counts == chars && (counts >> 32) == rows);
}

static void typed(const char *text, int brackets) {
    assert(edit(&tab, 20, (intptr_t)text, strlen(text), brackets, 0) == 1);
}

static void selections(void) {
    const char *file = BOM "ab🙂cd\r\nёлка лес!\r\nZ";
    struct {
        int32_t active, pending;
        int64_t tick, start, interval;
        int32_t first[2], last[2], x, y, repeat;
    } pointer = { .tick = 10, .interval = 40, .x = 16, .y = 6 };
    load(file);
    assert(edit(&tab, 17, 0, 0, 0, 0) == 0);
    stats(19, 3);
    /* CEdit.click reanchors inside an existing span even with Ctrl.
       A subsequent drag selects text, leaving the undo log untouched. */
    assert(navigate(&tab, 3, (intptr_t)&pointer, 0, 4, GRID) == 1);
    assert(tab.anchor == 2 && tab.caret == 2 && pointer.active);
    stats(0, 0);
    pointer.y = 24;
    pointer.tick = 19;
    assert(navigate(&tab, 3, (intptr_t)&pointer, 1, 4, GRID) == 0);
    pointer.tick = 20;
    assert(navigate(&tab, 3, (intptr_t)&pointer, 1, 4, GRID) == 1);
    assert(tab.caret == 13 && tab.anchor == 2);
    stats(7, 2);
    pointer.x = 0;
    pointer.y = 6;
    assert(navigate(&tab, 3, (intptr_t)&pointer, 2, 4, GRID) == 1);
    assert(tab.caret == 0 && tab.anchor == 2 && !pointer.active && tab.undo == 0);
    stats(2, 1);
    save_as(file);
    tab.anchor = 13;
    tab.caret = 6;
    stats(6, 2);
    assert(edit(&tab, 22, 1, 0, 0, 0) == 1);
    assert(edit(&tab, 22, 1, 1, 0, 0) == 0);
    assert(edit(&tab, 22, 0, 1, 0, 0) == 0);
    typed("(", 1);
    assert(tab.anchor == 7 && tab.caret == 7);
    save_as(BOM "ab🙂()ка лес!\r\nZ");
    assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
    assert(tab.caret == 6 && tab.anchor == 13);
    stats(6, 2);
    save_as(file);
    assert(edit(&tab, 2, 0, 0, 0, 0) == 1);
    assert(tab.anchor == 7 && tab.caret == 7);
    typed("[", 1);
    typed("{", 1);
    typed("(", 0); /* paste or automatic brackets off */
    typed("Ж", 1);
    typed(")", 1);
    save_as(BOM "ab🙂([{(Ж)}])ка лес!\r\nZ");
    load(BOM "abc_7ёлка\tZ");
    tab.caret = tab.anchor = 13;
    assert(edit(&tab, 8, (intptr_t)scratch, 0, 0, 0) == 1);
    assert(tab.caret == 13 && tab.anchor == 13);
    save_as(BOM "abc_7ЁЛКА\tZ");
    assert(edit(&tab, 9, (intptr_t)scratch, 0, 0, 0) == 1);
    tab.anchor = tab.size;
    tab.caret = 5;
    stats(6, 1);
    assert(edit(&tab, 8, (intptr_t)scratch, 0, 0, 0) == 1);
    assert(tab.anchor == tab.size && tab.caret == 5);
    assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
    assert(edit(&tab, 2, 0, 0, 0, 0) == 1);
    assert(tab.anchor == tab.size && tab.caret == 5);
    save_as(BOM "abc_7ЁЛКА\tZ");
    tab.anchor = tab.caret = 14;
    assert(edit(&tab, 9, (intptr_t)scratch, 0, 0, 0) == 0);
    puts("PASS CEdit drag reanchor, counts, nested brackets, literal paste, word case and reverse selection replay");
}

static void capacity(void) {
    static char full[CAP + 1];
    memset(full, 'a', CAP - 1);
    memset(doc + CAP, 0x6b, 16);
    load(full);
    tab.anchor = tab.caret = CAP - 1;
    assert(edit(&tab, 20, (intptr_t)"(", 1, 1, 0) == -1);
    assert(!tab.undo && !tab.dirty && tab.anchor == tab.size && tab.caret == tab.size);
    assert(!memcmp(doc, full, CAP - 1));
    tab.anchor = CAP - 2;
    typed("(", 1);
    assert(tab.size == CAP && tab.caret == CAP - 1 && tab.anchor == tab.caret);
    assert(!memcmp(doc + CAP - 2, "()", 2));
    assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
    assert(tab.caret == CAP - 1 && tab.anchor == CAP - 2);
    assert(!memcmp(doc, full, CAP - 1));
    int pos = tab.size - 15;
    assert(edit(&tab, 0, pos, pos, (intptr_t)"b", 1) == 1);
    full[pos] = 'b';
    full[CAP - 1] = 'a';
    assert(tab.size == CAP && !memcmp(doc, full, CAP));
    int undo = tab.undo;
    assert(edit(&tab, 0, pos, pos, (intptr_t)"c", 1) == -1);
    assert(tab.undo == undo && tab.size == CAP && !memcmp(doc, full, CAP));
    assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
    full[pos] = 'a';
    assert(tab.size == CAP - 1 && !memcmp(doc, full, CAP - 1));
    for (int i = CAP; i < CAP + 16; ++i) assert(doc[i] == 0x6b);
    puts("PASS CEdit 320 KiB exact fill, overflow rejection and undo without overwriting adjacent history");
}

struct Menu {
    int32_t open, x, y, width, height, sel, pressed, capture;
    struct { uint8_t id, enabled, delimiter, padding; } rows[7];
};
static struct Menu menu;

static int point(int x, int y) { return x + (y << 16); }
static int item(int i) { return point(menu.x + 11, menu.y + i * 22 + 6); }

static void show(int available) {
    assert(context(&tab, &menu, 0, point(637, 542), available) == 1);
    assert(menu.open && menu.width == 184 && menu.height == 152);
    assert(menu.x == 637 - menu.width && menu.y == 542 - menu.height);
    assert(menu.sel == -1 && menu.pressed == -1 && !menu.capture);
    const int ids[] = { 6, 7, 1, 2, 3, 4, 5 };
    for (int i = 0; i < 7; i++) {
        assert(menu.rows[i].id == ids[i]);
        assert(menu.rows[i].delimiter == (i == 1 || i == 5));
    }
}

static int choose(int i) {
    context(&tab, &menu, 1, item(i), 0);
    assert(menu.sel == i);
    context(&tab, &menu, 2, item(i), 0);
    assert(menu.pressed == i && menu.capture);
    int command = context(&tab, &menu, 3, item(i), 0);
    assert(!menu.capture && menu.pressed == -1);
    return command;
}

static void menu_commands(void) {
    const char *file = BOM "first\r\nстрока\r\nlast";
    load(file);
    context(&tab, &menu, 0, point(100, 82), 0);
    assert(!menu.open);
    context(&tab, &menu, 0, point(640, 100), 0);
    assert(!menu.open);
    show(0);
    for (int i = 0; i < 6; ++i) {
        assert(!menu.rows[i].enabled && choose(i) == 0 && menu.open);
        assert(tab.caret == 0 && tab.anchor == 0 && tab.undo == 0);
    }
    assert(context(&tab, &menu, 4, 83, 0) == 0 && menu.open && !tab.undo);
    assert(menu.rows[6].enabled);
    assert(context(&tab, &menu, 4, 80, 0) == 1 && menu.sel == 6);
    assert(context(&tab, &menu, 4, 80, 0) == 1 && menu.sel == 0);
    assert(context(&tab, &menu, 4, 72, 0) == 1 && menu.sel == 6);
    assert(context(&tab, &menu, 4, 28, 0) == 2 && !menu.open);
    assert(tab.anchor == 0 && tab.caret == tab.size);
    tab.anchor = lines[2] - 1;
    tab.caret = lines[1];
    for (int i = 2; i <= 4; ++i) {
        show(1);
        assert(menu.rows[i].enabled && choose(i) == "XCV"[i - 2] && !menu.open);
        assert(tab.caret == lines[1] && tab.anchor == lines[2] - 1);
        save_as(file);
    }
    show(1);
    context(&tab, &menu, 2, item(5), 0);
    context(&tab, &menu, 3, item(3), 0);
    assert(menu.open && !menu.capture && !tab.undo);
    assert(choose(5) == 2 && !menu.open);
    save_as(BOM "first\r\n\r\nlast");
    show(1);
    assert(!menu.rows[5].enabled && menu.rows[0].enabled && choose(0) == 2);
    save_as(file);
    show(0);
    assert(!menu.rows[0].enabled && menu.rows[1].enabled && choose(1) == 2);
    save_as(BOM "first\r\n\r\nlast");
    show(0);
    assert(choose(0) == 2);
    show(0);
    assert(context(&tab, &menu, 4, 83, 0) == 2 && !menu.open);
    save_as(BOM "first\r\n\r\nlast");
    show(0);
    assert(context(&tab, &menu, 4, 1, 0) == 1 && !menu.open);
    show(0);
    assert(context(&tab, &menu, 2, point(0, 0), 0) == 1 && !menu.open);
    show(0);
    assert(context(&tab, &menu, 5, 0, 0) == 1 && !menu.open);
    puts("PASS CEdit context menu placement, seven commands, enabled states, release hit tests and keyboard");
}

static int marked(int pos) {
    return (bits[pos / 8] >> (pos % 8)) & 1;
}

static void highlights(void) {
    /* Preview is a read-only operation. The initial probe requests
       scratch only on a miss, then the map survives scratch reuse. */
    const char *text = "bEtA beta_b beta\nBETA beta";
    load(text);
    tab.anchor = 4;
    struct Tab before = tab;
    assert(search(&tab, 4, 0, NULL, NULL) == -2);
    assert(search(&tab, 4, 0, NULL, workspace) == 4);
    assert(memcmp(&before, &tab, sizeof tab) == 0);
    for (int i = 0; i < tab.size; ++i)
        assert(marked(i) == (i < 4 || (12 <= i && i < 16) ||
                             (17 <= i && i < 21) || 22 <= i));
    memset(workspace, 0xdb, sizeof workspace);
    assert(search(&tab, 4, 0, NULL, NULL) == 4);
    tab.anchor = 3; /* partial word */
    assert(!search(&tab, 4, 0, NULL, NULL));
    tab.anchor = 9; tab.caret = 5; /* trailing underscore */
    assert(!search(&tab, 4, 0, NULL, NULL));
    tab.anchor = 16; tab.caret = 0; /* includes spaces */
    assert(!search(&tab, 4, 0, NULL, NULL));
    tab.anchor = 21; tab.caret = 12; /* spans LF */
    assert(!search(&tab, 4, 0, NULL, NULL));
    tab.anchor = 4; tab.caret = 0;
    memcpy(tab.names, "/src/t.CPP", sizeof "/src/t.CPP");
    assert(search(&tab, 4, 0, NULL, NULL) == -2);
    assert(search(&tab, 4, 0, NULL, workspace) == 1 && marked(0) && !marked(22));
    tab.names[0] = 0;
    /* Explicit case and whole-word settings override word selection.
       F3 uses the same bytes and counts. A replacement invalidates the
       map even when it leaves size, encoding and word lengths unchanged. */
    char prompt[256] = "beta";
    strcpy(prompt + 128, "next");
    assert(search(&tab, 3, 0, prompt, workspace) == 5 && marked(5));
    assert(search(&tab, 3, 2, prompt, workspace) == 3 && !marked(0));
    assert(search(&tab, 3, 6, prompt, workspace) == 2 && !marked(5));
    assert(search(&tab, 0, 6, prompt, workspace) == ((INT64_C(2) << 32) | 1));
    assert(tab.anchor == 12 && tab.caret == 16);
    assert(search(&tab, 3, 6, prompt, NULL) == 2);
    assert(search(&tab, 2, 6, prompt, workspace) == 2);
    assert(search(&tab, 3, 6, prompt, NULL) == -2);
    assert(!search(&tab, 3, 6, prompt, workspace));
    assert(!search(&tab, 3, 6, prompt, NULL));
    for (int i = 0; i < tab.size; ++i) assert(!marked(i));
    save_as("bEtA beta_b next\nBETA next");
    assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
    assert(search(&tab, 3, 6, prompt, NULL) == -2);
    assert(search(&tab, 3, 6, prompt, workspace) == 2);
    save_as(text);
    navigate(&tab, 0, (intptr_t)&view, 0, 0, GRID);
    assert(search(&tab, 3, 6, prompt, NULL) == -2);

    load(BOM "ёж ЁЖ ёжик🙂ёж");
    tab.caret = 4;
    assert(search(&tab, 4, 0, NULL, workspace) == 3);
    assert(marked(0) && marked(5) && !marked(10) && marked(tab.size - 1));
    assert(search(&tab, 3, 0, "🙂", workspace) == 1);
    for (int i = 0; i < tab.size; ++i) assert(marked(i) == (18 <= i && i < 22));
    /* The two legacy pages encode lower and upper ё at different offsets. */
    uint16_t pages[256] = { [0xf0-128]=0x401, [0xf1-128]=0x451,
                            [0xa8]=0x401, [0xb8]=0x451 };
    tab.pages = pages;
    for (int enc = 0; enc < 2; ++enc) {
        unsigned char legacy[4];
        memcpy(legacy, enc ? "\xa8 \xb8" : "\xf0 \xf1", 4);
        intptr_t desc = codec(&tab, 0, legacy, 3, enc ? 3 : 1);
        assert(desc > 0);
        codec(&tab, 1, legacy, desc, 0);
        navigate(&tab, 0, (intptr_t)&view, 0, 0, GRID);
        tab.anchor = 1;
        assert(search(&tab, 4, 0, NULL, workspace) == 2);
        assert(marked(0) && !marked(1) && marked(2));
        assert(search(&tab, 3, 2, "ё", workspace) == 1);
        assert(!marked(0) && marked(2));
    }
    tab.pages = NULL;

    load("aaaaa");
    assert(search(&tab, 3, 0, "aa", workspace) == 2 && !marked(4));
    static char full[CAP + 1];
    memset(full, 'a', CAP);
    load(full);
    tab.anchor = CAP;
    assert(!search(&tab, 4, 0, NULL, NULL)); /* do not truncate a long word */
    bits[CAP / 8] = 0xab;
    assert(search(&tab, 3, 0, "a", workspace) == CAP);
    assert(bits[CAP / 8] == 0xab);
    for (int i = 0; i < CAP / 8; ++i) assert(bits[i] == 0xff);
    puts("PASS CEdit word highlighting, live search, F3, replace-all, cache invalidation and full bitmap");
}

struct Panel {
    char query[128], native[128], replacement[128], draft[3][128];
    unsigned char options, hidden, replace_mode;
};
_Static_assert(offsetof(struct Panel, options) == 768, "CEdit panel state");

static void panel_keys(void) {
    enum { ESC = 1, TAB = 15, ENTER = 28, F3 = 61, F4, F5, F6, OPEN = 255,
           SHIFT = 1 << 16, CTRL = 4 << 16, FIND = 3, REQUEST = 4, GOTO = 5, WITH = 9 };
    struct Panel panel = { .query="old", .replacement="new" };
    char input[129] = "ёлка";
    #define PRESS(mode, key) search(&tab, 5, ((mode) << 8) | (key), (const char *)&panel, input)
    load("ёлка\nЁЛКА\nёлка");
    assert(PRESS(FIND, OPEN) == 1);
    assert(PRESS(FIND, TAB) == WITH && !strcmp(input, "new"));
    strcpy(input, "🙂");
    assert(PRESS(WITH, TAB) == GOTO && !input[0]);
    strcpy(input, "2");
    assert(PRESS(GOTO, TAB) == FIND && !strcmp(input, "ёлка"));
    assert(PRESS(FIND, SHIFT | TAB) == GOTO && !strcmp(input, "2"));
    assert(PRESS(GOTO, SHIFT | TAB) == WITH && !strcmp(input, "🙂"));
    assert(PRESS(WITH, SHIFT | TAB) == FIND && !strcmp(input, "ёлка"));
    assert(PRESS(FIND, ESC) == 2 && !panel.hidden);
    assert(!strcmp(panel.query, "old") && !strcmp(panel.replacement, "new"));
    assert(!tab.undo && !tab.dirty);

    /* Ctrl+H, Enter, F3 in Replace With. The input stays in place, and
       Shift reverses Backwards for just one find. */
    assert(PRESS(REQUEST, OPEN) == 1);
    assert(PRESS(REQUEST, ENTER) == WITH && !strcmp(input, "new"));
    strcpy(input, "🙂");
    assert(PRESS(WITH, SHIFT | TAB) == REQUEST && !strcmp(input, "ёлка"));
    assert(PRESS(REQUEST, ENTER) == WITH && !strcmp(input, "🙂"));
    assert(PRESS(WITH, F6) == 1 && panel.options == 1);
    assert(PRESS(WITH, F3) == 10 && !strcmp(input, "🙂"));
    assert(!strcmp(panel.query, "ёлка") && !strcmp(panel.replacement, "new"));
    assert(search(&tab, 0, panel.options, panel.query, workspace) == (INT64_C(3)<<32) + 3);
    assert(tab.anchor == 18 && tab.caret == 26);
    assert(PRESS(WITH, SHIFT | F3) == 10);
    assert(search(&tab, 0, panel.options | 8, panel.query, workspace) == (INT64_C(3)<<32) + 1);
    assert(tab.anchor == 0 && tab.caret == 8 && !tab.dirty);
    assert(PRESS(WITH, F4) == 1 && PRESS(WITH, F5) == 1 && panel.options == 7);
    assert(PRESS(WITH, F3) == 10);
    assert(search(&tab, 0, panel.options, panel.query, workspace) == (INT64_C(2)<<32) + 2);
    assert(PRESS(WITH, ENTER) == 12 && !strcmp(panel.replacement, "🙂"));
    strcpy(panel.native, panel.replacement);
    assert(search(&tab, 1, panel.options, (const char *)&panel, workspace) == 1);
    save_as("ёлка\nЁЛКА\n🙂");
    assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
    save_as("ёлка\nЁЛКА\nёлка");

    strcpy(input, "next");
    assert(PRESS(FIND, OPEN) == 1);
    assert(PRESS(FIND, CTRL | 34) == GOTO && !input[0]);
    strcpy(input, "2");
    assert(PRESS(GOTO, CTRL | 35) == REQUEST && !strcmp(input, "next"));
    assert(PRESS(REQUEST, CTRL | 33) == FIND);
    assert(PRESS(FIND, SHIFT | ESC) == 2 && panel.hidden && !strcmp(panel.query, "next"));
    input[0] = 0;
    assert(PRESS(GOTO, OPEN) == 1 && !panel.hidden);
    strcpy(input, "2");
    assert(PRESS(GOTO, ENTER) == 13);
    assert(navigate(&tab, 4, (intptr_t)input, 0, 0, GRID) == 1);
    assert(tab.caret == lines[1] && tab.anchor == tab.caret);

    input[0] = 0;
    assert(PRESS(FIND, OPEN) == 1);
    assert(PRESS(FIND, F3) == 1 && PRESS(FIND, ENTER) == 1);
    assert(!strcmp(panel.query, "next"));
    memset(input, 'x', 128);
    input[128] = 0;
    assert(PRESS(FIND, TAB) == 1 && !panel.draft[0][0]); /* never overrun a field */
    input[127] = 0;
    assert(PRESS(FIND, TAB) == WITH && PRESS(WITH, SHIFT | TAB) == FIND);
    assert(strlen(input) == 127 && !strcmp(panel.replacement, "🙂"));
    assert(PRESS(FIND, ENTER) == 11 && strlen(panel.query) == 127);
    assert(PRESS(FIND, F6) == 1 && PRESS(FIND, F5) == 1 && PRESS(FIND, F4) == 1);
    assert(panel.options == 0);
    #undef PRESS
    puts("PASS CEdit three search fields, draft limits, hide/cancel, backward F3 and UTF-8 replace/undo");
}

/* Encoding is the preflight step. A successful filesystem commit is
   the only event that marks the undo position as saved. */
static void encoded(int trim, const char *expected) {
    struct Tab before = tab;
    intptr_t n = codec(&tab, 2, scratch, trim, 0);
    assert(n == (intptr_t)strlen(expected) && !memcmp(scratch, expected, n));
    assert(!memcmp(&tab, &before, sizeof tab));
}

static void trimming(void) {
    const char *file = BOM "\tПривет \tмир \t\r\n \t\r\n🙂\xc2\xa0  \r\nlast\t ";
    const char *clean = BOM "\tПривет \tмир\r\n\r\n🙂\xc2\xa0\r\nlast";
    load(file);
    tab.anchor = tab.size;
    tab.caret = lines[1] + 2;
    tab.slots = 1;
    tab.marks[0] = tab.caret;
    assert(edit(&tab, 22, 2, 1, 0, 0) == 0);
    assert(edit(&tab, 22, 2, 0, 0, 0) == 1);
    assert(edit(&tab, 22, 3, 1, 0, 0) == 0);
    assert(edit(&tab, 22, 3, 0, 0, 0) == 1);
    assert(!tab.dirty && !tab.undo);
    encoded(1, clean);
    encoded(0, file);
    int pos = tab.size;
    assert(edit(&tab, 0, pos, pos, (intptr_t)" ", 1) == 1);
    assert(tab.dirty);
    encoded(1, clean);
    codec(&tab, 3, NULL, 0, 0);
    assert(!tab.dirty && tab.saved == tab.undo && tab.size == pos + 1);
    assert(edit(&tab, 1, 0, 0, 0, 0) == 1);
    assert(tab.dirty && tab.anchor == pos && tab.caret == tab.marks[0]);
    encoded(0, file);
    assert(edit(&tab, 2, 0, 0, 0, 0) == 1);
    assert(!tab.dirty && tab.size == pos + 1 && doc[pos] == ' ');
    codec(&tab, 5, NULL, 0, 0); /* the emoji cannot be saved as CP866 */
    struct Tab before = tab;
    assert(codec(&tab, 2, scratch, 1, 0) == -3);
    assert(!memcmp(&before, &tab, sizeof tab) && tab.dirty);

    load(" \t  ");
    encoded(1, "");
    encoded(0, " \t  ");
    load(BOM " \t  ");
    encoded(1, BOM);
    load("\t \r \t\r\r");
    encoded(1, "\r\r\r");
    load("  x\ty\t\n\n\ty \t\n");
    encoded(1, "  x\ty\n\n\ty\n");

    const char *legacy[] = {"\t\x9f\xff \t\r\x91\t", "\t\xdf\xa0 \t\r\xd1\t"};
    const char *stripped[] = {"\t\x9f\xff\r\x91", "\t\xdf\xa0\r\xd1"};
    for (int enc = 0; enc < 2; ++enc) {
        strcpy((char *)scratch, legacy[enc]);
        intptr_t desc = codec(&tab, 0, scratch, strlen(legacy[enc]), enc ? 3 : 1);
        assert(desc >= 0);
        codec(&tab, 1, scratch, desc, 0);
        navigate(&tab, 0, (intptr_t)&view, 0, 0, GRID);
        encoded(1, stripped[enc]);
        encoded(0, legacy[enc]);
        codec(&tab, 5, NULL, 3, 0);
        codec(&tab, 4, NULL, 0, 0);
        encoded(1, BOM "\tЯ\xc2\xa0\r\nС");
    }

    /* A full document of newlines reaches the literal raw limit when
       converted to CRLF plus BOM. No trimming can remove a separator. */
    static char full[CAP + 1];
    memset(full, '\n', CAP);
    load(full);
    codec(&tab, 5, NULL, 3, 0);
    codec(&tab, 4, NULL, 0, 0);
    scratch[2 * CAP + 3] = 0xad;
    assert(codec(&tab, 2, scratch, 1, 0) == 2 * CAP + 3);
    assert(!memcmp(scratch, BOM, 3) && scratch[2 * CAP + 3] == 0xad);
    for (int i = 0; i < CAP; ++i) assert(!memcmp(scratch + 3 + i * 2, "\r\n", 2));
    /* Validate the normalized 320 KiB limit after trimming. One CP866
       Cyrillic byte grows to two UTF-8 bytes, replacing the last space. */
    memset(scratch, 'x', CAP);
    scratch[0] = 0x9f;
    scratch[CAP - 1] = ' ';
    intptr_t desc = codec(&tab, 0, scratch, CAP, 1);
    assert(desc >= 0);
    codec(&tab, 1, scratch, desc, 0);
    navigate(&tab, 0, (intptr_t)&view, 0, 0, GRID);
    codec(&tab, 5, NULL, 2, 0);
    assert(codec(&tab, 2, scratch, 0, 0) == -1);
    assert(codec(&tab, 2, scratch, 1, 0) == CAP);
    assert(!memcmp(scratch, "Я", 2) && !memcmp(scratch + 2, doc + 1, CAP - 2));
    assert(doc[CAP - 1] == ' ');
    puts("PASS CEdit trim on save, exact UTF-8/legacy bytes, EOL, BOM, undo and capacity limits");
}

static void fixture(const char *path, char *data) {
    FILE *in = fopen(path, "rb");
    assert(in);
    size_t n = fread(data, 1, CAP + 1, in);
    assert(feof(in) && !ferror(in) && n <= CAP && !memchr(data, 0, n));
    data[n] = 0;
    assert(!fclose(in));
}

static void documents(int argc, char **argv) {
    static char input[CAP + 1], trimmed[CAP + 1];
    assert(argc % 2 == 1);
    for (int i = 1; i < argc; i += 2) {
        fixture(argv[i], input);
        fixture(argv[i + 1], trimmed);
        size_t bytes = strlen(input);
        load(input);
        encoded(1, trimmed);
        encoded(0, input);
        const char *ext = strrchr(argv[i], '.');
        if (ext && (!strcmp(ext, ".c") || !strcmp(ext, ".asm"))) {
            /* check-open-paths.py inserts x before the first LF. */
            assert(view.count > 1 && tab.size < CAP && strlen(input) == (size_t)tab.size);
            int pos = lines[1] - 1;
            assert(edit(&tab, 0, pos, pos, (intptr_t)"x", 1) == 1);
            memmove(input + pos + 1, input + pos, strlen(input + pos) + 1);
            input[pos] = 'x';
            encoded(1, input);
        }
        printf("PASS CEdit save fixture %s (%zu bytes untrimmed, %zu trimmed)\n",
               argv[i], bytes, strlen(trimmed));
    }
}

int main(int argc, char **argv) {
    uintptr_t base = (uintptr_t)cedit_core;
    edit = (__typeof__(edit))(base + cedit_core[0]);
    navigate = (__typeof__(navigate))(base + cedit_core[1]);
    codec = (__typeof__(codec))(base + cedit_core[2]);
    block = (__typeof__(block))(base + cedit_core[3]);
    context = (__typeof__(context))(base + cedit_core[4]);
    search = (__typeof__(search))(base + cedit_core[5]);
    demo();
    highlights();
    panel_keys();
    menu_commands();
    selections();
    transfers();
    capacity();
    trimming();
    documents(argc, argv);
    return 0;
}
