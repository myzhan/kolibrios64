#include <sys/ksys.h>
#include <sys/background.h>

#define STRING_I(n) #n
#define STRING(n) STRING_I(n)
#define CHECK(expr) do { if (!(expr)) { \
    _ksys_set_window_title("FAIL " STRING(__LINE__)); \
    for (;;) _ksys_delay(10); } } while (0)

static long info(void) { return k64_call(13, 126, 0, -1, 0); }
static long pixel(unsigned index) { return k64_call(13, 168, 3*index, 0, 0); }
static unsigned rgb(rgb_t c) { return c.blue | (c.green << 8) | (c.red << 16); }
static ksys_bitmap_t *map;
static volatile int foreign_status;

static void try_close(void)
{
    foreign_status = _ksys_bg_close_map(map);
}

static void mapping(void)
{
    /* Maps made from the default wallpaper must preserve it on read-only close. */
    long initial = info();
    map = _ksys_bg_get_map();
    CHECK(map && sizeof(*map) == 3 && rgb(*map) == pixel(0));
    CHECK(_ksys_bg_close_map(map) == 1 && info() == initial);

    /* The last pixel belongs to the original strip beyond the desktop cache. */
    _ksys_bg_set_mode(KSYS_BG_MODE_STRETCH);
    _ksys_bg_set_size(1025, 2);
    CHECK(info() == (3L << 32 | 2 << 16 | 1025));
    _ksys_bg_put_pixel(1024, 1, 1025, 0xffc3a51b);
    map = _ksys_bg_get_map();
    CHECK(map && rgb(map[2049]) == 0xc3a51b);
    map[2049].green = 0x66;
    CHECK(_ksys_bg_close_map(map) && pixel(2049) == 0xc3661b);
    map = _ksys_bg_get_map();
    CHECK(map);
    map[0].blue = 1;
    unsigned replacement = 0x654321;
    CHECK(!k64_call(13, 34, (long)&replacement, 0x10001, 1));
    CHECK(!_ksys_bg_close_map(map) && pixel(0) == replacement);

    _ksys_bg_set_size(2, 2);
    _ksys_bg_set_size(0, 2);
    _ksys_bg_set_size(1025, 17);
    _ksys_bg_set_size(65538, 2);
    _ksys_bg_set_mode(3);
    CHECK(info() == (1L << 32 | 2 << 16 | 2));
    _ksys_bg_put_pixel(0, 0, 2, 0x102030);
    ksys_bitmap_t block[2] = {{0x11, 0x22, 0x33}, {0x44, 0x55, 0x66}};
    _ksys_bg_put_bitmap(block, sizeof(block), 1, 0, 2);
    _ksys_bg_put_pixel(1, 1, 2, 0x887766);
    _ksys_bg_put_pixel(0, 0x80000000u, 2, 0);
    _ksys_bg_put_bitmap(block, sizeof(block), 1, 1, 2);
    _ksys_bg_put_bitmap(block, (size_t)-1, 0, 0, 2);
    CHECK(pixel(0) == 0x102030 && pixel(1) == 0x332211);
    CHECK(pixel(2) == 0x665544 && pixel(3) == 0x887766);

    map = _ksys_bg_get_map();
    CHECK(map && !_ksys_bg_get_map());
    CHECK(!_ksys_bg_close_map(NULL) && !_ksys_bg_close_map(map+1));
    _ksys_bg_set_size(1, 1);
    CHECK((unsigned)info() == 0x20002);
    foreign_status = -1;
    long tid = _ksys_create_thread(try_close, NULL);
    CHECK(tid > 0);
    while (_ksys_get_thread_slot(tid)) _ksys_delay(1);
    CHECK(foreign_status == 0);
    CHECK(rgb(map[0]) == 0x102030 && rgb(map[3]) == 0x887766);
    _ksys_bg_put_pixel(1, 0, 2, 0xff2376c9);
    CHECK(rgb(map[1]) == 0x2376c9);
    _ksys_bg_put_bitmap(map+1, 3, 1, 1, 2);
    CHECK(rgb(map[3]) == 0x2376c9);
    map[0].red = 0xdc;
    /* Independent publication changed two channels while the map was open. */
    CHECK(!k64_call(13, 172, 0, 0x103145, 0));
    map[2].blue = 0xb8;
    _ksys_bg_redraw();
    CHECK(pixel(0) == 0xdc3145 && pixel(2) == 0x6655b8);
    map[3].red = 0xea;
    map[3].green = 0xb7;
    map[3].blue = 0x16;
    CHECK(_ksys_bg_close_map(map) == 1);
    CHECK(!_ksys_bg_close_map(map));
    CHECK(pixel(1) == 0x2376c9 && pixel(3) == 0xeab716);
}

static void damage(void)
{
    ksys_pos_t first, last;
    k64_window_result_t r;
    k64_call(13, 184, 0, 0, 0);
    first.x = 26; first.y = 19;
    last.x = 192; last.y = 403;
    _ksys_bg_redraw_bar(first, last);
    r = k64_window_query(13, 184, 0, 0, 0);
    CHECK(r.status == (26 << 16 | 192) && r.value == (19 << 16 | 403));
    _ksys_bg_redraw_bar(last, first);
    last.x = 1024;
    _ksys_bg_redraw_bar(first, last);
    CHECK(!k64_call(15, 524288, 0, 0, 0));
    _ksys_bg_redraw();
    CHECK(k64_call(15, 524288, 0, 0, 0) == 524288);
    r = k64_window_query(13, 184, 0, 0, 0);
    CHECK(r.status == 1023 && r.value == 767);

    /* A single native wait can consume both redraw notifications. */
    unsigned old = _ksys_set_event_mask(KSYS_EVM_REDRAW | KSYS_EVM_BACKGROUND);
    CHECK(!k64_call(13, 99, 16, 0, 0));
    _ksys_bg_redraw();
    CHECK(_ksys_wait_event_timeout(20) == KSYS_EVENT_REDRAW);
    CHECK(_ksys_check_event() == KSYS_EVENT_DESKTOP);
    CHECK(_ksys_bg_get_damage(&first, &last) == 1);
    CHECK(!first.val && last.val == _ksys_screen_size().val);
    CHECK(!k64_call(13, 99, 16, 0, 0));
    _ksys_bg_redraw();
    CHECK(_ksys_wait_event_timeout(20) == KSYS_EVENT_REDRAW);
    CHECK(_ksys_bg_get_damage(&first, &last) == 1 && !_ksys_check_event());
    _ksys_set_event_mask(old);
}

int main(void)
{
    _ksys_start_draw();
    _ksys_create_window(410, 304, 208, 78, "Starting", 0x173554, 0x34);
    _ksys_end_draw();
    mapping();
    damage();
    _ksys_set_window_title("Pave");
    for (;;) {
        unsigned e = _ksys_wait_event();
        if (e == KSYS_EVENT_BUTTON) return 0;
        if (e != KSYS_EVENT_KEY) continue;
        int key = _ksys_get_key().code;
        if (key == 's') {
            _ksys_bg_set_mode(KSYS_BG_MODE_STRETCH);
            CHECK(info() == (3L << 32 | 2 << 16 | 2));
            _ksys_set_window_title("Stretch");
        }
        if (key == 'p') {
            _ksys_bg_set_mode(KSYS_BG_MODE_PAVE);
            CHECK(info() == (1L << 32 | 2 << 16 | 2));
            _ksys_set_window_title("Pave");
        }
        if (key == 'q') return 0;
    }
}
