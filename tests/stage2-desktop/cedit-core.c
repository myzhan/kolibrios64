/* Call the same OB07 components as the editor. No window, disk or application entry point. */
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { CAP = 320 * 1024, LOG = 2 * CAP + 40 + 32 * 8, GRID = (25 << 16) | 73 };
static unsigned char doc[CAP + 16], logbuf[LOG + 16], scratch[2 * CAP + 3 + 0x2600];
static int32_t lines[CAP + 1];
static struct {
    int32_t *lines;
    int32_t count, row, column, goal;
    int32_t count_anchor, count_caret, count_chars;
} view = { .lines = lines };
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

int main(void) {
    uintptr_t base = (uintptr_t)cedit_core;
    edit = (__typeof__(edit))(base + cedit_core[0]);
    navigate = (__typeof__(navigate))(base + cedit_core[1]);
    codec = (__typeof__(codec))(base + cedit_core[2]);
    block = (__typeof__(block))(base + cedit_core[3]);
    context = (__typeof__(context))(base + cedit_core[4]);
    demo();
    menu_commands();
    selections();
    transfers();
    capacity();
    return 0;
}
