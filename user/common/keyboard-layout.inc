; SYS_SYSTEM. RSI = -1 to read, or a layout index to select for this session.
SYSTEM_KEYBOARD_LAYOUT = 97
KEYBOARD_EN = 0
KEYBOARD_FI = 1
KEYBOARD_DE = 2
KEYBOARD_RU = 3
KEYBOARD_FR = 4
KEYBOARD_ET = 5
KEYBOARD_UA = 6
KEYBOARD_IT = 7
KEYBOARD_BE = 8
KEYBOARD_LAYOUT_COUNT = 9

; SYS_SYSTEM. RSI = operation, RDX = plane, R10 = table pointer for GET/SET.
; Tables hold 128 OEM bytes indexed by the plain Set 1 make code.
; GET returns the replacement or the original stock table. SET and RESET
; affect the current session until the next change of stock layout.
; Raw scancodes, modifiers and desktop shortcuts retain their own behavior.
SYSTEM_KEYBOARD_MAP = 101
KEYBOARD_MAP_GET = 0
KEYBOARD_MAP_SET = 1
KEYBOARD_MAP_RESET = 2
KEYBOARD_MAP_NORMAL = 1
KEYBOARD_MAP_SHIFT = 2
KEYBOARD_MAP_ALT = 3
KEYBOARD_MAP_BYTES = 128
KEYBOARD_LAYOUT_BYTES = 3*KEYBOARD_MAP_BYTES
KEYBOARD_STOCK_BYTES = KEYBOARD_LAYOUT_COUNT*KEYBOARD_LAYOUT_BYTES

; Consume one focused keyboard event from the SYS_READ_KEY queue.
; RAX = Unicode scalar (zero for non-text), RDX = original Set 1 code.
; RAX = RDX = 0 if empty. The layout is captured when the key is queued.
SYSTEM_READ_KEY_TEXT = 134

; Like SYSTEM_READ_KEY_TEXT. R9 bits 0..7 hold the queued INPUT_MOD_* mask.
; Bits 8..15 hold the physical side flags from SYSTEM_INPUT_ACTIVITY (R8).
; Empty reads, focus-loss releases and hotkey notifications return R9=0.
SYSTEM_READ_KEY_EVENT = 204
; Original 66.3 mask. Left/right Shift, Ctrl and Alt in bits 0..5,
; Caps/Num/Scroll locks in bits 6..8, left/right Win in bits 9..10.
SYSTEM_CONTROL_KEYS = 209
