#include <stdint.h>

extern long native_call(long, long, long, long, long);
extern unsigned key_event(void);
extern unsigned click_event(void);
extern void present(unsigned, unsigned);
extern void draw_text(unsigned, unsigned, unsigned, const char *);
extern long open_file_dialog(void);
extern int poll_file_dialog(void);
extern unsigned pixels[] __attribute__((visibility("hidden")));
extern char dialog_path[] __attribute__((visibility("hidden")));
extern uint64_t dialog_pid __attribute__((visibility("hidden")));

enum { WIDTH = 700, HEIGHT = 370, ACTIONS = 4, TEXT_BYTES = 4096,
       FORM_X = 112, FIELD_WIDTH = 534, FIELD_COLUMNS = 65, ROW_TOP = 82, ROW_STEP = 54 };
enum { SYSTEM = 13, WAIT = 15, PLACE = 31, CAPTION = 35, CLOSE_EVENTS = 72, HOT_ANGLES = 93, READ_WIDE = 2, WRITE_WIDE = 3 };
enum { KEY_EVENT = 1, CLICK_EVENT = 2, CLOSE_EVENT = 16 };
enum { PAPER = 0xf0f0f0, FIELD = 0xffffff, INK = 0x121212, BLUE = 0xdaeefa,
       BUTTON = 0xe2e4e8, ACCENT = 0x326684, ERROR_INK = 0xa53442 };

struct Action { char path[TEXT_BYTES], arguments[TEXT_BYTES]; };
struct Angles { uint32_t magic, mode, key, radius; struct Action actions[ACTIONS]; };
_Static_assert(sizeof(struct Angles) == 32784, "Hot Angles settings ABI");

static struct Angles settings;
static unsigned focus_field, caret, capture_key, picked_row;
static int status;
static const char *const modes[] = {"Disabled", "Classic mode", "Hot key mode", "Gesture mode"};
static const char *const corners[] = {"Upper left", "Lower left", "Upper right", "Lower right"};

#define OS(n,a,b,c,d) native_call((n), (long)(a), (long)(b), (long)(c), (long)(d))

static unsigned length(const char *text)
{
    unsigned size = 0;
    while (text[size]) ++size;
    return size;
}

static void box(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color)
{
    for (unsigned row = y; row < y+h; ++row)
        for (unsigned col = x; col < x+w; ++col) pixels[row*WIDTH+col] = color;
}

static void button(unsigned x, unsigned y, unsigned w, const char *text)
{
    box(x, y, w, 23, BUTTON);
    draw_text(x+6, y+3, INK, text);
}

static char *text_field(unsigned field)
{
    struct Action *action = &settings.actions[field/2];
    return field & 1 ? action->arguments : action->path;
}

static void field_text(unsigned y, unsigned index)
{
    char view[FIELD_COLUMNS+1];
    const char *value = text_field(index);
    int active = index == focus_field && !capture_key;
    unsigned start = active && caret >= FIELD_COLUMNS ? caret - FIELD_COLUMNS + 1 : 0;
    unsigned n = 0;
    while (n < FIELD_COLUMNS && value[start+n]) { view[n] = value[start+n]; ++n; }
    view[n] = 0;
    box(FORM_X, y, FIELD_WIDTH, 22, active ? BLUE : FIELD);
    draw_text(FORM_X+5, y+2, INK, view);
    if (active) box(FORM_X+5+(caret-start)*8, y+18, 7, 1, ACCENT);
}

static char *number(char *out, unsigned value)
{
    char reversed[4];
    unsigned n = 0;
    do { reversed[n++] = '0' + value%10; value /= 10; } while (value);
    while (n) *out++ = reversed[--n];
    *out = 0;
    return out;
}

static const char *key_name(char *out)
{
    switch (settings.key) {
    case 57: return "Space";
    case 42: return "Left Shift";
    case 54: return "Right Shift";
    case 29: return "Left Ctrl";
    case 285: return "Right Ctrl";
    case 56: return "Left Alt";
    case 312: return "Right Alt";
    default: number(out, settings.key); return out;
    }
}

static void draw(void)
{
    char digits[5];
    box(0, 0, WIDTH, HEIGHT, PAPER);
    draw_text(14, 16, INK, "Mode");
    button(73, 13, 168, modes[settings.mode]);
    draw_text(264, 16, INK, "Key");
    button(307, 13, 150, capture_key ? "Press a key" : key_name(digits));
    draw_text(475, 16, INK, "Radius");
    button(535, 13, 24, "-");
    number(digits, settings.radius);
    draw_text(568, 16, INK, digits);
    button(600, 13, 24, "+");
    draw_text(14, 52, INK, "Corner");
    draw_text(FORM_X, 52, INK, "Program path and arguments");
    for (unsigned i = 0; i < ACTIONS; ++i) {
        unsigned y = ROW_TOP + ROW_STEP*i;
        draw_text(14, y+2, INK, corners[i]);
        draw_text(14, y+26, INK, "Arguments");
        field_text(y, i*2);
        field_text(y+24, i*2+1);
        button(651, y, 36, "...");
    }
    button(14, 310, 83, "Apply");
    draw_text(112, 314, INK, "F1 Mode   F2 Apply   F3 Browse   F4 Key   F7 Clear");
    if (status == 1) draw_text(14, 343, ACCENT, "Settings applied.");
    else if (status == -1) draw_text(14, 343, ERROR_INK, "Could not apply settings. Check paths and disk permissions.");
    else if (status == -2) draw_text(14, 343, ERROR_INK, "Could not open the file picker.");
    else draw_text(14, 343, INK, "Leave a path empty or enter - to disable a corner.");
    present(WIDTH, HEIGHT);
}

static void select_field(unsigned index)
{
    focus_field = index;
    caret = length(text_field(index));
}

static void choose(unsigned index)
{
    if (!dialog_pid) {
        picked_row = index;
        if (open_file_dialog() < 0) status = -2;
    }
}

static void apply(void)
{
    status = OS(SYSTEM, HOT_ANGLES, WRITE_WIDE, &settings, 0) == 0 ? 1 : -1;
}

static int key(unsigned event)
{
    unsigned scan = event >> 8, ch = event & 255;
    if (scan & 128) return 1;
    status = 0;
    if (capture_key) {
        capture_key = 0;
        if (scan != 1 && (scan & 127)) settings.key = scan;
        return 1;
    }
    char *value = text_field(focus_field);
    unsigned size = length(value);
    switch (scan) {
    case 1: return 0;
    case 0x0f: select_field((focus_field+1) % (ACTIONS*2)); return 1;
    case 0x3b: settings.mode = (settings.mode+1)%4; return 1;
    case 0x3c: case 0x1c: apply(); return 1;
    case 0x3d: choose(focus_field/2); return 1;
    case 0x3e: capture_key = 1; return 1;
    case 0x41: value[0] = 0; caret = 0; return 1;
    case 0x147: caret = 0; return 1;
    case 0x14f: caret = size; return 1;
    case 0x14b: if (caret) --caret; return 1;
    case 0x14d: if (caret < size) ++caret; return 1;
    case 14: if (!caret) return 1; --caret; /* fall through */
    case 0x153:
        for (unsigned i = caret; i < size; ++i) value[i] = value[i+1];
        return 1;
    }
    if (ch >= 32 && ch < 127 && size < TEXT_BYTES-1) {
        for (unsigned i = size+1; i > caret; --i) value[i] = value[i-1];
        value[caret++] = ch;
    }
    return 1;
}

static void click(unsigned xy)
{
    unsigned x = xy & 65535, y = xy >> 16;
    if (x < WIDTH && y < HEIGHT) status = 0;
    if (y >= 13 && y < 36) {
        if (x >= 73 && x < 241) settings.mode = (settings.mode+1)%4;
        else if (x >= 307 && x < 457) capture_key = 1;
        else if (x >= 535 && x < 559 && settings.radius > 1) --settings.radius;
        else if (x >= 600 && x < 624 && settings.radius < 255) ++settings.radius;
    } else if (y >= 310 && y < 333 && x >= 14 && x < 97) apply();
    else if (y >= ROW_TOP && y < ROW_TOP+ROW_STEP*ACTIONS) {
        unsigned row = (y-ROW_TOP)/ROW_STEP, top = (y-ROW_TOP)%ROW_STEP;
        if (x >= 651 && x < 687 && top < 22) choose(row);
        else if (x >= FORM_X && x < FORM_X+FIELD_WIDTH && (top < 22 || (top >= 24 && top < 46)))
            select_field(row*2+(top >= 24));
    }
}

int haconfig_main(void)
{
    if (OS(SYSTEM, HOT_ANGLES, READ_WIDE, &settings, 0) < 0) return 1;
    if (OS(SYSTEM, PLACE, WIDTH | HEIGHT<<16, 136 | 112<<16, 0) < 0) return 1;
    OS(SYSTEM, CAPTION, "Hot Angles Config", 17, 0);
    OS(SYSTEM, CLOSE_EVENTS, 1, 0, 0);
    select_field(0);
    for (;;) {
        if (poll_file_dialog()) {
            char *value = settings.actions[picked_row].path;
            unsigned i = 0;
            while (i < TEXT_BYTES-1 && dialog_path[i]) { value[i] = dialog_path[i]; ++i; }
            value[i] = 0;
            select_field(picked_row*2);
        }
        draw();
        long events = OS(WAIT, KEY_EVENT | CLICK_EVENT | CLOSE_EVENT | (dialog_pid ? 256 : 0), -1, 0, dialog_pid);
        if (events < 0 || (events & CLOSE_EVENT)) break;
        if ((events & KEY_EVENT) && !key(key_event())) break;
        if (events & CLICK_EVENT) click(click_event());
    }
    return 0;
}
