#include <stdint.h>

extern long native_call(long, long, long, long, long);
extern unsigned key_event(void), click_event(void);
extern void present(unsigned, unsigned);
extern void draw_text(unsigned, unsigned, unsigned, const char *);
extern long open_file_dialog(void);
extern int poll_file_dialog(void);
extern unsigned pixels[] __attribute__((visibility("hidden")));
extern char dialog_path[] __attribute__((visibility("hidden")));
extern uint64_t dialog_pid __attribute__((visibility("hidden")));

enum { WIDTH = 700, HEIGHT = 445, MAX_PINS = 16, ICONS = 131, LIST_ROWS = 11,
       SYS_SYSTEM = 13, SYS_WAIT = 15, PLACE = 31, TITLE = 35, CLOSE_EVENTS = 72,
       SYSTEM_DOCK = 95, DOCK_READ_WIDE = 6, DOCK_WRITE_WIDE = 7, SYSTEM_TASKBAR = 96 };
enum { KEY = 1, CLICK = 2, CLOSE = 16, FULL = 1, ALWAYS = 2 };
enum { PAPER = 0xf0f0f0, WHITE = 0xffffff, BLUE = 0xdaeefa, GREY = 0xe2e4e8,
       INK = 0x121212, ACCENT = 0x326684, RED = 0xb63a47 };

struct Pin { uint32_t icon, separator; char name[32], path[4096], args[4096]; };
struct Dock { uint32_t magic, edge, flags, count; struct Pin pins[MAX_PINS]; };
struct Taskbar { uint32_t magic, flags, height, soften, offset, keyboard; };
_Static_assert(sizeof(struct Dock) == 131728, "Docky settings ABI");
_Static_assert(sizeof(struct Taskbar) == 24, "Taskbar settings ABI");

static struct Dock dock_config;
static struct Taskbar taskbar_config;
static unsigned selected, list_top, edit_field, browse_pin, taskbar_page;
static int status;
static const char *const edges[] = {"Disabled", "Top", "Left", "Bottom", "Right"};
static const char *const bar_options[] = {"Show taskbar", "Attach at top", "Menu button", "Clock",
    "Minimize all on left", "Minimize all on right", "Soften top edge", "Soften bottom edge", "Language switcher", "CPU usage"};
static const char *const bar_sizes[] = {"Panel height", "Soften height", "Button offset"};
static const char *const keyboard_layouts[] = {"English", "Finnish", "German", "Russian", "French",
    "Estonian", "Ukrainian", "Italian", "Belgian"};

#define OS(n,a,b,c,d) native_call((n), (long)(a), (long)(b), (long)(c), (long)(d))

static unsigned length(const char *text)
{
    unsigned n = 0;
    while (text[n]) ++n;
    return n;
}

static void box(unsigned x, unsigned y, unsigned w, unsigned h, unsigned color)
{
    for (unsigned row = y; row < y+h; ++row)
        for (unsigned col = x; col < x+w; ++col) pixels[row*WIDTH+col] = color;
}

static void button(unsigned x, unsigned y, unsigned w, unsigned color, const char *label)
{
    box(x, y, w, 22, color);
    draw_text(x+6, y+3, INK, label);
}

static void field(unsigned y, unsigned index, const char *value)
{
    char view[51];
    unsigned n = length(value);
    const char *start = value + (index == edit_field && n > 50 ? n-50 : 0);
    unsigned i = 0;
    while (i < 50 && start[i]) { view[i] = start[i]; ++i; }
    view[i] = 0;
    button(269, y, 414, index == edit_field ? BLUE : WHITE, view);
}

static void draw_dock_page(void)
{
    const struct Pin *pin = &dock_config.pins[selected];
    char icon[4];
    unsigned n = 0, value = pin->icon;
    if (value >= 100) icon[n++] = '0' + value/100;
    if (value >= 10) icon[n++] = '0' + value/10%10;
    icon[n++] = '0' + value%10;
    icon[n] = 0;
    draw_text(17, 18, INK, "Dock position");
    for (unsigned i = 0; i < 5; ++i)
        button(151 + 105*i, 14, 98, i == dock_config.edge ? BLUE : GREY, edges[i]);
    button(17, 50, 137, GREY, dock_config.flags & FULL ? "[x] Full size" : "[ ] Full size");
    button(165, 50, 161, GREY, dock_config.flags & ALWAYS ? "[x] Always show" : "[ ] Always show");
    button(340, 50, 243, GREY, pin->separator == 1 ? "[x] Separator after (F4)" : "[ ] Separator after (F4)");
    draw_text(17, 90, INK, "Shortcuts");
    box(17, 114, 225, 22*LIST_ROWS, WHITE);
    for (unsigned row = 0; row < LIST_ROWS && list_top+row < dock_config.count; ++row) {
        unsigned index = list_top+row;
        char name[27];
        const char *source = dock_config.pins[index].name;
        unsigned i = 0;
        while (i < 26 && source[i]) { name[i] = source[i]; ++i; }
        name[i] = 0;
        button(17, 114+22*row, 225, index == selected ? BLUE : WHITE, i ? name : "(unnamed)");
    }
    draw_text(269, 90, INK, "Name");
    field(114, 1, pin->name);
    draw_text(269, 151, INK, "Program path");
    field(174, 2, pin->path);
    button(269, 203, 94, GREY, "Browse");
    draw_text(269, 238, INK, "Arguments");
    field(261, 3, pin->args);
    draw_text(269, 300, INK, "Icon index (0-130)");
    field(323, 4, icon);
    button(17, 370, 91, GREY, "Add");
    button(120, 370, 122, GREY, "Remove");
}

static uint32_t *bar_size(unsigned index)
{
    if (index == 0) return &taskbar_config.height;
    if (index == 1) return &taskbar_config.soften;
    return &taskbar_config.offset;
}

static void draw_taskbar_page(void)
{
    for (unsigned i = 0; i < sizeof(bar_options)/sizeof(bar_options[0]); ++i) {
        unsigned x = 17+301*(i/5), y = 22+36*(i%5);
        int enabled = (taskbar_config.flags >> i) & 1;
        button(x, y, 278, enabled ? BLUE : GREY, enabled ? "[x]" : "[ ]");
        draw_text(x+36, y+3, INK, bar_options[i]);
    }
    for (unsigned i = 0; i < sizeof(bar_sizes)/sizeof(bar_sizes[0]); ++i) {
        unsigned y = 213+40*i, n = *bar_size(i);
        char digits[3] = {'0'+n/10, '0'+n%10, 0};
        draw_text(17, y+3, INK, bar_sizes[i]);
        button(204, y, 25, GREY, "-");
        draw_text(244, y+3, INK, n < 10 ? digits+1 : digits);
        button(280, y, 25, GREY, "+");
    }
    draw_text(318, 216, INK, "Startup keyboard layout");
    button(318, 253, 175, GREY, keyboard_layouts[taskbar_config.keyboard]);
    button(318, 293, 235, GREY, "Reload TASKBAR.INI (F5)");
    draw_text(17, 370, INK, "Ctrl+Esc opens the menu.");
}

static void paint(void)
{
    box(0, 0, WIDTH, HEIGHT, PAPER);
    if (taskbar_page) draw_taskbar_page();
    else draw_dock_page();
    button(269, 370, 104, BLUE, "Apply");
    button(400, 370, 109, taskbar_page ? BLUE : GREY, "Taskbar");
    button(525, 370, 109, taskbar_page ? GREY : BLUE, "Docky");
    const char *hint = taskbar_page ? "F2 Apply   F5 Reload INI   F6 Docky" : "F2 Apply   F3 Browse   F5 Add   F6 Taskbar   F8 Remove";
    draw_text(17, 408, status < 0 ? RED : status > 0 ? ACCENT : INK,
              status == -2 ? "Could not reload TASKBAR.INI." :
              status == 2 ? "INI reloaded. F2 saves the panel settings." :
              status < 0 ? "Could not save panel settings." : status > 0 ? "Settings applied." : hint);
    present(WIDTH, HEIGHT);
}

static void select_pin(unsigned index)
{
    if (index >= dock_config.count) return;
    selected = index;
    if (index < list_top) list_top = index;
    else if (index >= list_top+LIST_ROWS) list_top = index-LIST_ROWS+1;
}

static void apply(void)
{
    long result = taskbar_page ? OS(SYS_SYSTEM, SYSTEM_TASKBAR, 1, &taskbar_config, 0) :
                                OS(SYS_SYSTEM, SYSTEM_DOCK, DOCK_WRITE_WIDE, &dock_config, 0);
    status = result ? -1 : 1;
}

static void browse(void)
{
    if (!dialog_pid) {
        browse_pin = selected;
        if (open_file_dialog() < 0) status = -1;
    }
}

static void add_pin(void)
{
    if (dock_config.count == MAX_PINS) return;
    unsigned index = dock_config.count++;
    dock_config.pins[index] = (struct Pin){.icon = 6, .name = "Shortcut"};
    select_pin(index);
    edit_field = 2;
}

static void remove_pin(void)
{
    if (dock_config.count <= 1 || dialog_pid) return;
    --dock_config.count;
    for (unsigned i = selected; i < dock_config.count; ++i) dock_config.pins[i] = dock_config.pins[i+1];
    select_pin(selected < dock_config.count ? selected : dock_config.count-1);
}

static void reload_taskbar(void)
{
    status = OS(SYS_SYSTEM, SYSTEM_TASKBAR, 2, 0, 0) < 0 ||
             OS(SYS_SYSTEM, SYSTEM_TASKBAR, 0, &taskbar_config, 0) < 0 ? -2 : 2;
}

static void taskbar_click(unsigned x, unsigned y)
{
    if (y >= 22 && y < 202 && (y-22)%36 < 22) {
        unsigned option = (y-22)/36;
        if (x >= 17 && x < 295) taskbar_config.flags ^= 1U<<option;
        else if (x >= 318 && x < 596) taskbar_config.flags ^= 1U<<(option+5);
    } else if (x >= 318 && x < 493 && y >= 253 && y < 275) {
        taskbar_config.keyboard = (taskbar_config.keyboard+1) %
                                  (sizeof(keyboard_layouts)/sizeof(keyboard_layouts[0]));
    } else if (x >= 318 && x < 553 && y >= 293 && y < 315) {
        reload_taskbar();
    } else if (y >= 213 && y < 333 && (y-213)%40 < 22) {
        unsigned index = (y-213)/40;
        uint32_t *n = bar_size(index);
        unsigned minimum = index == 0 ? 20 : 0;
        unsigned maximum = index == 0 ? 99 : index == 1 ? 16 : 98;
        if (x >= 204 && x < 229 && *n > minimum) --*n;
        else if (x >= 280 && x < 305 && *n < maximum) ++*n;
    }
}

static void click(unsigned xy)
{
    unsigned x = xy & 65535, y = xy >> 16;
    if (x >= WIDTH || y >= HEIGHT) return;
    status = 0;
    if (y >= 370 && y < 392) {
        if (x >= 400 && x < 509) { taskbar_page = 1; return; }
        if (x >= 525 && x < 634) { taskbar_page = 0; return; }
        if (x >= 269 && x < 373) { apply(); return; }
    }
    if (taskbar_page) { taskbar_click(x, y); return; }
    if (y >= 14 && y < 36 && x >= 151 && x < 669) dock_config.edge = (x-151)/105;
    else if (y >= 50 && y < 72 && x >= 17 && x < 154) dock_config.flags ^= FULL;
    else if (y >= 50 && y < 72 && x >= 165 && x < 326) dock_config.flags ^= ALWAYS;
    else if (y >= 50 && y < 72 && x >= 340 && x < 583)
        dock_config.pins[selected].separator = dock_config.pins[selected].separator != 1;
    else if (x >= 17 && x < 242 && y >= 114 && y < 356) { select_pin(list_top+(y-114)/22); edit_field = 0; }
    else if (x >= 269 && x < 683) {
        if (y >= 114 && y < 136) edit_field = 1;
        else if (y >= 174 && y < 196) edit_field = 2;
        else if (y >= 203 && y < 225 && x < 363) browse();
        else if (y >= 261 && y < 283) edit_field = 3;
        else if (y >= 323 && y < 345) edit_field = 4;
    } else if (y >= 370 && y < 392) {
        if (x >= 17 && x < 108) add_pin();
        else if (x >= 120 && x < 242) remove_pin();
    }
}

static int key(unsigned value)
{
    unsigned scan = value >> 8, ch = value & 255;
    if (scan & 128) return 1;
    status = 0;
    if (scan == 1) return 0;
    if (scan == 0x40) { taskbar_page ^= 1; return 1; }
    if (scan == 0x3c || scan == 0x1c) { apply(); return 1; }
    if (taskbar_page) {
        if (scan == 0x3f) reload_taskbar();
        return 1;
    }
    switch (scan) {
    case 15: edit_field = (edit_field+1)%5; return 1;
    case 0x148: if (selected) select_pin(selected-1); return 1;
    case 0x150: select_pin(selected+1); return 1;
    case 0x3b: dock_config.edge = (dock_config.edge+1)%5; return 1;
    case 0x3d: browse(); return 1;
    case 0x3e: dock_config.pins[selected].separator = dock_config.pins[selected].separator != 1; return 1;
    case 0x3f: add_pin(); return 1;
    case 0x42: remove_pin(); return 1;
    }
    struct Pin *pin = &dock_config.pins[selected];
    if (edit_field == 4) {
        if (scan == 0x41) pin->icon = 0;
        else if (scan == 14) pin->icon /= 10;
        else if (ch >= '0' && ch <= '9' && pin->icon*10+ch-'0' < ICONS) pin->icon = pin->icon*10+ch-'0';
    } else if (edit_field) {
        char *text = edit_field == 1 ? pin->name : edit_field == 2 ? pin->path : pin->args;
        unsigned limit = edit_field == 1 ? sizeof(pin->name) : sizeof(pin->path);
        unsigned n = length(text);
        if (scan == 0x41) text[0] = 0;
        else if (scan == 14 && n) text[n-1] = 0;
        else if (ch >= 32 && ch < 127 && n < limit-1) { text[n] = ch; text[n+1] = 0; }
    }
    return 1;
}

int barscfg_main(void)
{
    if (OS(SYS_SYSTEM, SYSTEM_DOCK, DOCK_READ_WIDE, &dock_config, 0) < 0) return 1;
    if (OS(SYS_SYSTEM, SYSTEM_TASKBAR, 0, &taskbar_config, 0) < 0) return 1;
    if (OS(SYS_SYSTEM, PLACE, WIDTH | HEIGHT<<16, 150 | 111<<16, 0) < 0) return 1;
    OS(SYS_SYSTEM, TITLE, "Panels", 6, 0);
    OS(SYS_SYSTEM, CLOSE_EVENTS, 1, 0, 0);
    for (;;) {
        if (poll_file_dialog()) {
            char *path = dock_config.pins[browse_pin].path;
            unsigned n = 0;
            while (n < sizeof(dock_config.pins[0].path)-1 && dialog_path[n]) { path[n] = dialog_path[n]; ++n; }
            path[n] = 0;
            select_pin(browse_pin);
            edit_field = 2;
        }
        paint();
        long events = OS(SYS_WAIT, KEY | CLICK | CLOSE | (dialog_pid ? 256 : 0), -1, 0, dialog_pid);
        if (events < 0 || (events & CLOSE)) break;
        if ((events & KEY) && !key(key_event())) break;
        if (events & CLICK) click(click_event());
    }
    return 0;
}
