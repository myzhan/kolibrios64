#ifndef K64_SYS_KEYBOARD_H
#define K64_SYS_KEYBOARD_H
#include <sys/ksys.h>

/* Functions 21.2 / 26.2 use 128 OEM bytes per Set 1 plane. */
typedef enum KSYS_KEYBOARD_LAYOUT {
    KSYS_KEYBOARD_LAYOUT_NORMAL = 1,
    KSYS_KEYBOARD_LAYOUT_SHIFT = 2,
    KSYS_KEYBOARD_LAYOUT_ALT = 3
} ksys_keyboard_layout_t;

static inline int _ksys_set_keyboard_layout(ksys_keyboard_layout_t mode, const char *table)
{
    return k64_call(13, 101, 1, mode, (long)table) < 0 ? -1 : 0;
}

static inline int _ksys_keyboard_layout(ksys_keyboard_layout_t layout, unsigned char *buf)
{
    return k64_call(13, 101, 0, layout, (long)buf) < 0 ? -1 : 0;
}

typedef enum KSYS_LANG {
    KSYS_LANG_ENG = 1, KSYS_LANG_FI = 2, KSYS_LANG_GER = 3, KSYS_LANG_RU = 4
} ksys_lang_t;

static inline ksys_lang_t _ksys_get_keyboard_lang(void)
{
    long layout = k64_call(13, 97, -1, 0, 0);
    return layout < 0 ? -1 : layout + 1;
}

static inline int _ksys_set_keyboard_lang(ksys_lang_t lang)
{
    /* The original selector 9 changes only the country indicator. K64
     * selects a stock layout at the same time, clearing all overrides.
     * Preserve all planes, including custom maps installed by the caller. */
    unsigned char maps[3][128];
    if (lang < 1 || lang > 9) return -1;
    if (_ksys_get_keyboard_lang() == lang) return 0;
    for (int i = 0; i < 3; ++i)
        if (_ksys_keyboard_layout(i + 1, maps[i])) return -1;
    if (k64_call(13, 97, lang - 1, 0, 0) < 0) return -1;
    for (int i = 0; i < 3; ++i)
        if (_ksys_set_keyboard_layout(i + 1, (const char *)maps[i])) return -1;
    return 0;
}

/* Functions 21.5 / 26.5. SYSTEM_SETUP numbers languages from zero and
 * uses slot 6 for Spanish (original language 10), not Ukrainian (7).
 * Only apply the language bit so speaker, font and disk settings survive. */
static inline int _ksys_set_lang(ksys_lang_t lang)
{
    if (lang != 10 && (lang < 1 || lang > 8 || lang == 7)) return -1;
    return k64_call(13, 115, 1, lang == 10 ? 6 : lang - 1, 1) < 0 ? -1 : 0;
}

static inline ksys_lang_t _ksys_get_lang(void)
{
    long setup = k64_call(13, 115, 0, 0, 0);
    if (setup < 0) return -1;
    return (setup & 255) == 6 ? 10 : (setup & 255) + 1;
}

/* 66.1 / 66.2 are per-thread window services declared in sys/gui.h.
 * For 66.4 / 66.5 each nibble describes one pair of modifier keys. */
enum KSYS_SYS_HOTKEY_CONTROL_KEY_STATES {
    KSYS_SYS_HOTKEY_SHIFT_NONE = 0x0,
    KSYS_SYS_HOTKEY_SHIFT_ONE = 0x1,
    KSYS_SYS_HOTKEY_SHIFT_BOTH = 0x2,
    KSYS_SYS_HOTKEY_SHIFT_LEFTONLY = 0x3,
    KSYS_SYS_HOTKEY_SHIFT_RIGHTONLY = 0x4,
    KSYS_SYS_HOTKEY_CTRL_NONE = 0x00,
    KSYS_SYS_HOTKEY_CTRL_ONE = 0x10,
    KSYS_SYS_HOTKEY_CTRL_BOTH = 0x20,
    KSYS_SYS_HOTKEY_CTRL_LEFTONLY = 0x30,
    KSYS_SYS_HOTKEY_CTRL_RIGHTONLY = 0x40,
    KSYS_SYS_HOTKEY_ALT_NONE = 0x000,
    KSYS_SYS_HOTKEY_ALT_ONE = 0x100,
    KSYS_SYS_HOTKEY_ALT_BOTH = 0x200,
    KSYS_SYS_HOTKEY_ALT_LEFTONLY = 0x300,
    KSYS_SYS_HOTKEY_ALT_RIGHTONLY = 0x400
};

static inline int _ksys_set_sys_hotkey(uint8_t scancode, uint16_t control_key_states)
{
    return k64_call(10, 53, scancode, control_key_states, 0) < 0 ? 1 : 0;
}

static inline int _ksys_del_sys_hotkey(uint8_t scancode, uint16_t control_key_states)
{
    return k64_call(10, 54, scancode, control_key_states, 0) < 0 ? 1 : 0;
}
#endif
