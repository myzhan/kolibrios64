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

static void capacity(void) {
    static char full[CAP + 1];
    memset(full, 'a', CAP - 1);
    memset(doc + CAP, 0x6b, 16);
    load(full);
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

int main(void) {
    uintptr_t base = (uintptr_t)cedit_core;
    edit = (__typeof__(edit))(base + cedit_core[0]);
    navigate = (__typeof__(navigate))(base + cedit_core[1]);
    codec = (__typeof__(codec))(base + cedit_core[2]);
    block = (__typeof__(block))(base + cedit_core[3]);
    demo();
    transfers();
    capacity();
    return 0;
}
