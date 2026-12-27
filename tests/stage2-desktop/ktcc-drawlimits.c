/* Resize the visible desktop while keeping the physical scanout intact. */
#include <sys/ksys.h>
#define CHECK(expr) do { if (!(expr)) { int line = __LINE__; \
    k64_call(11, 0, (long)"/fail.dat", (long)&line, 4); return 1; } } while (0)

static int size(unsigned w, unsigned h, long output)
{
    ksys_pos_t screen = _ksys_screen_size();
    return screen.x == w - 1 && screen.y == h - 1 &&
           k64_call(13, 94, 4, 0, 0) == (w | h << 16) &&
           k64_call(13, 175, 1, 0, 0) == output;
}

static void paint(unsigned color)
{
    _ksys_start_draw();
    _ksys_create_window(100, 100, 350, 215, "Bounds", color, 0x34);
    _ksys_end_draw();
}

static int next(void)
{
    return _ksys_wait_event_timeout(3000) == KSYS_EVENT_KEY && _ksys_get_key().code == 'n';
}

int main(void)
{
    _ksys_set_event_mask(KSYS_EVM_KEY);
    _ksys_set_key_input_mode(KSYS_KEY_INPUT_MODE_ASCII);
    paint(0x1265aa);
    long output = k64_call(13, 175, 1, 0, 0);
    CHECK(output == (2048L << 16 | 1536));
    CHECK(next());
    _ksys_set_draw_limits(853, 537);
    CHECK(size(853, 537, output));
    ksys_pos_t mouse = _ksys_get_mouse_pos(KSYS_MOUSE_SCREEN_POS);
    CHECK(mouse.x == 852 && mouse.y == 536);
    _ksys_set_draw_limits(2049, 700);
    _ksys_set_draw_limits(950, 1537);
    _ksys_set_draw_limits(65536 + 900, 600);
    _ksys_set_draw_limits(0, 0);
    _ksys_set_draw_limits(65535, 65535);
    CHECK(size(853, 537, output));
    paint(0x148b4d);
    CHECK(next());
    _ksys_set_draw_limits(2048, 1536);
    CHECK(size(2048, 1536, output));
    paint(0xde8f24);
    CHECK(next());
    return 0;
}
