#ifndef K64_SYS_KEYBOARD_H
#define K64_SYS_KEYBOARD_H
#include <sys/ksys.h>

/* libc.obj/include/sys/ksys.h, (C) KolibriOS team, GPLv2.
 * K64 translates USB HID reports to these Set 1 bytes. In scan mode,
 * KSYS_SCANCODE_EXT precedes each extended make and break separately.
 * The following byte can share its low 7 bits with an ordinary key. */
enum KSYS_SCANCODES {
    KSYS_SCANCODE_ANY = 0,
    KSYS_SCANCODE_ESC = 1, KSYS_SCANCODE_1 = 2, KSYS_SCANCODE_2 = 3, KSYS_SCANCODE_3 = 4,
    KSYS_SCANCODE_4 = 5, KSYS_SCANCODE_5 = 6, KSYS_SCANCODE_6 = 7, KSYS_SCANCODE_7 = 8,
    KSYS_SCANCODE_8 = 9, KSYS_SCANCODE_9 = 10, KSYS_SCANCODE_0 = 11,
    KSYS_SCANCODE_MINUS = 12, KSYS_SCANCODE_EQUAL = 13, KSYS_SCANCODE_BACKSPACE = 14,
    KSYS_SCANCODE_TAB = 15,
    KSYS_SCANCODE_Q = 16, KSYS_SCANCODE_W = 17, KSYS_SCANCODE_E = 18,
    KSYS_SCANCODE_R = 19, KSYS_SCANCODE_T = 20, KSYS_SCANCODE_Y = 21,
    KSYS_SCANCODE_U = 22, KSYS_SCANCODE_I = 23, KSYS_SCANCODE_O = 24,
    KSYS_SCANCODE_P = 25, KSYS_SCANCODE_LBRACE = 26, KSYS_SCANCODE_RBRACE = 27,
    KSYS_SCANCODE_ENTER = 28, KSYS_SCANCODE_EXT_NUMPAD_ENTER = 28,
    KSYS_SCANCODE_LCTRL = 29, KSYS_SCANCODE_EXT_RCTRL = 29,
    KSYS_SCANCODE_A = 30, KSYS_SCANCODE_S = 31, KSYS_SCANCODE_D = 32,
    KSYS_SCANCODE_F = 33, KSYS_SCANCODE_G = 34, KSYS_SCANCODE_H = 35,
    KSYS_SCANCODE_J = 36, KSYS_SCANCODE_K = 37, KSYS_SCANCODE_L = 38,
    KSYS_SCANCODE_SEMICOLON = 39, KSYS_SCANCODE_SQUOTE = 40, KSYS_SCANCODE_BQUOTE = 41,
    KSYS_SCANCODE_LSHIFT = 42, KSYS_SCANCODE_BACKSLASH = 43,
    KSYS_SCANCODE_Z = 44, KSYS_SCANCODE_X = 45, KSYS_SCANCODE_C = 46,
    KSYS_SCANCODE_V = 47, KSYS_SCANCODE_B = 48, KSYS_SCANCODE_N = 49,
    KSYS_SCANCODE_M = 50, KSYS_SCANCODE_COMMA = 51, KSYS_SCANCODE_POINT = 52,
    KSYS_SCANCODE_SLASH = 53, KSYS_SCANCODE_EXT_NUMPAD_DIV = 53,
    KSYS_SCANCODE_RSHIFT = 54, KSYS_SCANCODE_NUMPAD_MULT = 55,
    KSYS_SCANCODE_EXT_PRTSCR = 55, KSYS_SCANCODE_LALT = 56, KSYS_SCANCODE_EXT_RALT = 56,
    KSYS_SCANCODE_SPACE = 57, KSYS_SCANCODE_CAPSLOCK = 58,
    KSYS_SCANCODE_F1 = 59, KSYS_SCANCODE_F2 = 60, KSYS_SCANCODE_F3 = 61,
    KSYS_SCANCODE_F4 = 62, KSYS_SCANCODE_F5 = 63, KSYS_SCANCODE_F6 = 64,
    KSYS_SCANCODE_F7 = 65, KSYS_SCANCODE_F8 = 66, KSYS_SCANCODE_F9 = 67,
    KSYS_SCANCODE_F10 = 68,
    KSYS_SCANCODE_NUMLOCK = 69, KSYS_SCANCODE_SCRLOCK = 70,
    KSYS_SCANCODE_NUMPAD_7 = 71, KSYS_SCANCODE_EXT_HOME = 71,
    KSYS_SCANCODE_NUMPAD_8 = 72, KSYS_SCANCODE_EXT_UP = 72, KSYS_SCANCODE_NUMPAD_9 = 73,
    KSYS_SCANCODE_EXT_PGUP = 73, KSYS_SCANCODE_NUMPAD_MINUS = 74,
    KSYS_SCANCODE_NUMPAD_4 = 75, KSYS_SCANCODE_EXT_LEFT = 75,
    KSYS_SCANCODE_NUMPAD_5 = 76, KSYS_SCANCODE_NUMPAD_6 = 77,
    KSYS_SCANCODE_EXT_RIGHT = 77, KSYS_SCANCODE_NUMPAD_PLUS = 78,
    KSYS_SCANCODE_NUMPAD_1 = 79, KSYS_SCANCODE_EXT_END = 79, KSYS_SCANCODE_NUMPAD_2 = 80,
    KSYS_SCANCODE_EXT_DOWN = 80, KSYS_SCANCODE_NUMPAD_3 = 81,
    KSYS_SCANCODE_EXT_PGDOWN = 81, KSYS_SCANCODE_NUMPAD_0 = 82,
    KSYS_SCANCODE_EXT_INSERT = 82, KSYS_SCANCODE_NUMPAD_COMMA = 83,
    KSYS_SCANCODE_EXT_DELETE = 83,
    KSYS_SCANCODE_F11 = 87, KSYS_SCANCODE_F12 = 88,
    KSYS_SCANCODE_EXT_LWIN = 91, KSYS_SCANCODE_EXT_RWIN = 92,
    KSYS_SCANCODE_EXT_MENU = 93,
    KSYS_SCANCODE_EXT = 0xE0,
    KSYS_SCANCODE_UNK_M_UP = 250
};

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
