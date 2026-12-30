/* Guest KTCC client. Let the host inspect each pointer before switching. */
#include <sys/mouse.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { int line = __LINE__; \
    k64_call(11, 0, (long)"/fail.dat", (long)&line, 4); return 1; } } while (0)
#define mouse _ksys_set_mouse_settings
static unsigned pixels[1024];

static int key(int code)
{
    return _ksys_wait_event_timeout(1500) == KSYS_EVENT_KEY && _ksys_get_key().code == code;
}

static int buttons(unsigned mask)
{
    for (int i = 0; i < 1500; ++i) {
        if (_ksys_get_mouse_buttons() == mask) return 1;
        _ksys_delay(1);
    }
    return 0;
}

int main(void)
{
    _ksys_set_event_mask(KSYS_EVM_KEY);
    _ksys_set_key_input_mode(KSYS_KEY_INPUT_MODE_ASCII);
    _ksys_start_draw();
    _ksys_create_window(100, 100, 350, 215, "Starting", 0x223344, 0x34);
    _ksys_end_draw();
    unsigned speed = mouse(KSYS_MOUSE_GET_SPEED, 0);
    unsigned sens = mouse(KSYS_MOUSE_GET_SENS, 0);
    unsigned delay = mouse(KSYS_MOUSE_GET_DOUBLE_CLICK_DELAY, 0);
    mouse(KSYS_MOUSE_SET_SPEED, 7);
    mouse(KSYS_MOUSE_SET_SENS, 5);
    mouse(KSYS_MOUSE_SET_DOUBLE_CLICK_DELAY, 24);
    CHECK(mouse(KSYS_MOUSE_GET_SPEED, 0) == 7);
    CHECK(mouse(KSYS_MOUSE_GET_SENS, 0) == 5);
    CHECK(mouse(KSYS_MOUSE_GET_DOUBLE_CLICK_DELAY, 0) == 24);
    CHECK(mouse(KSYS_MOUSE_SET_SPEED, 65) == (unsigned)-1);
    mouse(KSYS_MOUSE_SET_SPEED, speed);
    mouse(KSYS_MOUSE_SET_SENS, sens);
    mouse(KSYS_MOUSE_SET_DOUBLE_CLICK_DELAY, delay);
    _ksys_set_window_title("Ready");
    CHECK(key('p'));
    CHECK(!_ksys_center_mouse());
    ksys_pos_t center = _ksys_get_mouse_pos(KSYS_MOUSE_SCREEN_POS);
    ksys_pos_t screen = _ksys_screen_size();
    CHECK(center.x == (screen.x+1)/2 && center.y == (screen.y+1)/2);
    CHECK(_ksys_set_mouse_settings(KSYS_MOUSE_SET_POS, 65535u) != 0);
    CHECK(!_ksys_set_mouse_pos(240, 210));
    CHECK(_ksys_set_mouse_pos(65535, 0));
    ksys_pos_t pos = _ksys_get_mouse_pos(KSYS_MOUSE_SCREEN_POS);
    CHECK(pos.x == 240 && pos.y == 210);
    void *file = _ksys_load_cursor("/A.CUR", KSYS_CURSOR_FROM_FILE);
    CHECK(file && !_ksys_set_cursor(file));
    _ksys_set_window_title("File");
    CHECK(key('m'));

    ksys_ufile_t f = _ksys_load_file("/A.CUR");
    CHECK(f.data && f.size > 22);
    void *mem = _ksys_load_cursor(f.data, KSYS_CURSOR_FROM_MEM);
    CHECK(mem && mem != file);
    memset((char *)f.data + 18, 255, 4);
    CHECK(!_ksys_load_cursor(f.data, KSYS_CURSOR_FROM_MEM));
    memset((char *)f.data + 4, 255, 2);
    CHECK(!_ksys_load_cursor(f.data, KSYS_CURSOR_FROM_MEM));
    _ksys_free(f.data);
    CHECK(!_ksys_load_cursor((void *)0x100800000L, KSYS_CURSOR_FROM_MEM));
    CHECK(_ksys_set_cursor(mem) == file && !_ksys_delete_cursor(file));
    _ksys_set_window_title("Memory");
    CHECK(key('r'));

    for (int i = 0; i < 1024; ++i) pixels[i] = 0xff12c4a7;
    void *raw = _ksys_load_cursor(pixels, 0x05090000 | KSYS_CURSOR_INDIRECT);
    CHECK(raw && _ksys_set_cursor(raw) == mem);
    CHECK(_ksys_set_cursor(file) == raw && _ksys_delete_cursor(file) < 0);
    CHECK(!_ksys_set_cursor(raw) && !_ksys_delete_cursor(mem));
    _ksys_set_window_title("Raw");
    CHECK(key('d'));
    CHECK(!_ksys_delete_cursor(raw) && !_ksys_set_cursor(0));
    _ksys_set_window_title("Arrow");

    /* Original 37.7 consumes the two signed 16-bit counters together.
       Reading a vertical up event must not borrow from horizontal. */
    for (int i=0; i<2; ++i) {
        unsigned value=0;
        for (int wait=0; !value && wait<1000; ++wait) {
            _ksys_delay(1);
            value=_ksys_get_mouse_wheels();
        }
        if (value != (i ? 0xffffu : 1u)) {
            unsigned failure[3] = {__LINE__, i, value};
            k64_call(11,0,(long)"/fail.dat",(long)failure,sizeof failure);
            return 1;
        }
        CHECK(!_ksys_get_mouse_wheels());
        _ksys_set_window_title(i ? "WheelUp" : "WheelDown");
    }
    CHECK(buttons(1));
    CHECK(mouse(KSYS_MOUSE_SIM_STATE, 32));
    CHECK(!mouse(KSYS_MOUSE_SIM_STATE, 6) && buttons(7));
    CHECK(k64_call(13, 139, 6, 0, 0) == -5);
    CHECK(k64_call(13, 139, 4, 30, 0) == -5);
    CHECK(!mouse(KSYS_MOUSE_SIM_STATE, 0) && buttons(1));
    _ksys_set_window_title("USB");
    CHECK(buttons(0));
    CHECK(!mouse(KSYS_MOUSE_SIM_STATE, 2) && buttons(2));
    _ksys_set_window_title("Cancel");
    CHECK(buttons(0));
    _ksys_set_window_title("Passed");
    _ksys_delay(250);
    return 0;
}
