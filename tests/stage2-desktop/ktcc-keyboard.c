/* Compiled and linked by guest KTCC. Exchange milestones with the USB driver
 * test over the temporary FAT volume, including the failing C line and key. */
#include <sys/ksys.h>
#include <string.h>

static unsigned last_key;
static void milestone(int step)
{
    unsigned report[2] = {step, last_key};
    k64_call(11, 0, (long)"/keys.dat", (long)report, sizeof(report));
}
#define CHECK(x) do { if (!(x)) { milestone(-__LINE__); return 1; } } while (0)

static int expect(unsigned packed)
{
    /* Peek twice before consuming the event, including E0 continuations. */
    if (_ksys_wait_event_timeout(1500) != KSYS_EVENT_KEY ||
        _ksys_check_event() != KSYS_EVENT_KEY) return 0;
    last_key = _ksys_get_key().val;
    return last_key == packed;
}

static volatile int thread_mode;
static void worker(void)
{
    thread_mode = 1 + _ksys_get_key_input_mode();
    _ksys_set_key_input_mode(KSYS_KEY_INPUT_MODE_ASCII);
    thread_mode += 2;
}

int main(void)
{
    unsigned char original[3][128], active[3][128], copy[128];
    ksys_thread_t self;
    ksys_lang_t system = _ksys_get_lang(), keyboard = _ksys_get_keyboard_lang();
    long settings = k64_call(13, 115, 0, 0, 0);
    CHECK(system >= 1 && keyboard >= 1);
    CHECK(!_ksys_set_lang(KSYS_LANG_RU) && _ksys_get_lang() == KSYS_LANG_RU);
    CHECK((k64_call(13, 115, 0, 0, 0) ^ settings) < 256);
    CHECK(!_ksys_set_lang(10) && _ksys_get_lang() == 10);
    CHECK((k64_call(13, 115, 0, 0, 0) & 255) == 6);
    CHECK(_ksys_set_lang(0) == -1 && _ksys_get_lang() == 10);
    CHECK(!_ksys_set_lang(system) && k64_call(13, 115, 0, 0, 0) == settings);
    CHECK(_ksys_get_keyboard_lang() == keyboard);
    CHECK(_ksys_set_keyboard_lang(0) == -1);
    CHECK(_ksys_keyboard_layout(4, copy) == -1);
    CHECK(_ksys_keyboard_layout(KSYS_KEYBOARD_LAYOUT_NORMAL, (unsigned char *)-1) == -1);
    CHECK(_ksys_set_keyboard_layout(0, (const char *)copy) == -1);
    CHECK(_ksys_set_keyboard_layout(KSYS_KEYBOARD_LAYOUT_ALT, NULL) == -1);
    for (int i = 0; i < 3; ++i)
        CHECK(!_ksys_keyboard_layout(i+1, original[i]));
    memcpy(active, original, sizeof(active));
    active[0][0x1e] = 'z';
    active[1][0x1e] = 'Q';
    active[2][0x1e] = '#';
    active[0][0x30] = 'b';
    for (int i = 0; i < 3; ++i)
        CHECK(!_ksys_set_keyboard_layout(i+1, (const char *)active[i]));
    CHECK(!_ksys_set_keyboard_lang(KSYS_LANG_GER));
    CHECK(_ksys_get_keyboard_lang() == KSYS_LANG_GER && _ksys_get_lang() == system);
    for (int i = 0; i < 3; ++i) {
        CHECK(!_ksys_keyboard_layout(i+1, copy));
        CHECK(!memcmp(copy, active[i], sizeof(copy)));
    }

    _ksys_set_event_mask(KSYS_EVM_KEY);
    _ksys_create_window(180, 180, 320, 90, "KTCC keyboard", 0x374b6c, 0x14);
    CHECK(_ksys_get_key_input_mode() == KSYS_KEY_INPUT_MODE_ASCII);
    _ksys_set_key_input_mode(KSYS_KEY_INPUT_MODE_ASCII);
    CHECK(_ksys_get_key().val == 1);
    milestone(1);
    CHECK(expect(0x1e0000 | ('z' << 8)));
    CHECK(expect(0x1e0000 | ('Q' << 8)));
    CHECK(expect(0x1e0000 | ('#' << 8)));
    CHECK(expect(0x300200)); /* Ctrl+B is ASCII 2, not a hotkey. */
    CHECK(!_ksys_wait_event_timeout(15));
    CHECK(_ksys_get_key().val == 1);
    CHECK(!_ksys_set_keyboard_lang(keyboard));
    for (int i = 0; i < 3; ++i)
        CHECK(!_ksys_set_keyboard_layout(i+1, (const char *)original[i]));

    _ksys_set_key_input_mode(KSYS_KEY_INPUT_MODE_SCANC);
    CHECK(_ksys_thread_info(&self, KSYS_THIS_SLOT) >= 0);
    CHECK(self.key_input_mode == KSYS_KEY_INPUT_MODE_SCANC);
    CHECK(_ksys_create_thread(worker, NULL) > 0);
    for (int i = 0; i < 100 && thread_mode < 3; ++i) _ksys_delay(1);
    CHECK(thread_mode == 3 && _ksys_get_key_input_mode() == KSYS_KEY_INPUT_MODE_SCANC);
    milestone(2);
    CHECK(expect(0x3000));
    CHECK(expect(0xb000));
    CHECK(expect(0xe000) && expect(0x4800));
    CHECK(expect(0xe000) && expect(0xc800));

    /* A minimized subscriber receives modifier-only, make and break
     * hotkeys along with the side flags recorded when each was pressed. */
    int right = KSYS_SYS_HOTKEY_CTRL_RIGHTONLY;
    CHECK(_ksys_set_sys_hotkey(0x40, 0x500) == 1);
    CHECK(_ksys_del_sys_hotkey(0x40, right) == 1);
    CHECK(!_ksys_set_sys_hotkey(0, right));
    CHECK(!_ksys_set_sys_hotkey(0x40, right));
    CHECK(!_ksys_set_sys_hotkey(0xc1, KSYS_SYS_HOTKEY_ALT_NONE));
    _ksys_minimize_current_window();
    milestone(3);
    CHECK(expect(2 | (KSYS_CONTROL_RCTRL << 16)));
    CHECK(expect(2 | 0x4000 | (KSYS_CONTROL_RCTRL << 16)));
    CHECK(expect(2 | 0xc100));
    CHECK(!_ksys_del_sys_hotkey(0, right));
    CHECK(!_ksys_del_sys_hotkey(0x40, right));
    CHECK(!_ksys_del_sys_hotkey(0xc1, 0));
    CHECK(_ksys_del_sys_hotkey(0x40, right) == 1);
    int both = KSYS_SYS_HOTKEY_SHIFT_BOTH | KSYS_SYS_HOTKEY_ALT_BOTH;
    for (int scan = 0; scan < 256; ++scan)
        CHECK(!_ksys_set_sys_hotkey(scan, both));
    CHECK(_ksys_set_sys_hotkey(0x40, right) == 1);
    for (int scan = 0; scan < 256; ++scan)
        CHECK(!_ksys_del_sys_hotkey(scan, both));
    CHECK(!_ksys_set_sys_hotkey(0x40, right));
    CHECK(!_ksys_del_sys_hotkey(0x40, right));
    milestone(4);
    return 0;
}
