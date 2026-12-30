; Native Screen keyboard based on ZKEY by Asper.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/keypanel.inc'
include '../common/keyboard-layout.inc'
TEXT_UNICODE_UTF8 = 1

KEY_RECORD_SIZE = 20
KEY_NORMAL = 0x677889
KEY_MODIFIER = 0x344556
KEY_LATCHED = 0x258778

virtual at 0x100600000
frame          rd CLIENT_W * CLIENT_H
modifiers      rd 1
status         rq 1
effective      rd 1
output_mode    rd 1
caption        rb 5
state:
layout         rd 1
physical       rd 1
normal         rb KEYBOARD_MAP_BYTES
shift          rb KEYBOARD_MAP_BYTES
alt            rb KEYBOARD_MAP_BYTES
STATE_BYTES = $-state
sample         rb STATE_BYTES
end virtual

start:
        cld
        call    update_map
        lea     rax, [default_status]
        mov     [status], rax
        mov     edi, SYSTEM_INPUT_PANEL
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jz      .paint
        lea     rax, [unavailable]
        mov     [status], rax
        call    paint_keyboard
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2
.paint:
        call    update_map
.repaint:
        call    paint_keyboard
.wait:
        ; Layout edits have no notification. Compare the actual three
        ; tables, not just the layout ID, and blit only when they change.
        mov     edi, EVENT_POINTER or EVENT_KEY_LOCKS
        mov     esi, EVENT_TICKS_PER_SECOND/5
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_POINTER
        jnz     .pointer
        call    update_map
        je      .wait
        jmp     .repaint
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        mov     r12d, eax
        sub     eax, 12
        cmp     eax, 24
        jae     .keys
        lea     ecx, [rbx-307]
        cmp     ecx, 48
        jae     .layout
        xor     dword [output_mode], PANEL_SCAN_ONLY
        jmp     .paint
.layout:
        lea     ecx, [rbx-194]
        cmp     ecx, 108
        jae     .wait
        ; Explicit change of the system session layout only.
        mov     esi, [layout]
        inc     esi
        cmp     esi, KEYBOARD_LAYOUT_COUNT
        jb      .switch
        xor     esi, esi
.switch:
        mov     edi, SYSTEM_KEYBOARD_LAYOUT
        mov     eax, SYS_SYSTEM
        syscall
        jmp     .paint
.keys:
        lea     r13, [keys]
.find:
        movzx   eax, word [r13]
        mov     ecx, ebx
        sub     ecx, eax
        movzx   edx, word [r13 + 4]
        cmp     ecx, edx
        jae     .next
        movzx   eax, word [r13 + 2]
        mov     ecx, r12d
        sub     ecx, eax
        movzx   edx, word [r13 + 6]
        cmp     ecx, edx
        jb      .pressed
.next:
        add     r13, KEY_RECORD_SIZE
        lea     rax, [keys_end]
        cmp     r13, rax
        jb      .find
        jmp     .wait
.pressed:
        movzx   eax, word [r13 + 10]
        test    eax, eax
        jz      .tap
        xor     [modifiers], eax
        jmp     .paint
.tap:
        movzx   esi, word [r13 + 8]
        mov     edx, [modifiers]
        or      edx, [output_mode]
        mov     edi, SYSTEM_INPUT_TAP
        mov     eax, SYS_SYSTEM
        syscall
        lea     rcx, [no_target]
        test    eax, eax
        jnz     .status
        lea     rcx, [default_status]
        and     dword [modifiers], PANEL_CAPS
.status:
        mov     [status], rcx
        jmp     .paint

include 'layout.inc'

paint_keyboard:
        call    clear_canvas
        call    draw_layout
        canvas_text 24, 16, COLOR_TITLE, heading
        lea     r12, [keys]
.key:
        movzx   edi, word [r12]
        movzx   esi, word [r12 + 2]
        movzx   edx, word [r12 + 4]
        movzx   r8d, word [r12 + 6]
        movzx   eax, word [r12 + 10]
        mov     ecx, KEY_NORMAL
        test    eax, eax
        jz      .box
        mov     ecx, KEY_MODIFIER
        mov     r9d, KEY_LATCHED
        test    [effective], eax
        cmovnz  ecx, r9d
.box:
        call    fill_box
        call    key_caption
        movzx   edi, word [r12]
        movzx   esi, word [r12 + 2]
        add     edi, 4
        add     esi, 3
        mov     edx, COLOR_TEXT
        call    draw_text
        add     r12, KEY_RECORD_SIZE
        lea     rax, [keys_end]
        cmp     r12, rax
        jb      .key
        mov     edi, 24
        mov     esi, 252
        mov     edx, COLOR_MUTED
        mov     rcx, [status]
        call    draw_text
        jmp     present_canvas

heading        db 'Screen keyboard', 0
default_status db 'Shift, Ctrl and Alt apply to the next key.', 0
no_target      db 'Select the window that should receive keys.', 0
unavailable    db 'The screen keyboard is already open.', 0

; Each fixed-size record carries the same rectangle for paint and hit testing.
macro key x, y, width, height, raw, flag, caption
        local label
        dw x, y, width, height, raw, flag
label:  db caption, 0
        rb 8 - ($ - label)
end macro

keys:
        key  24,  56,  32, 22, 0x01, 0, "Esc"
        key  76,  56,  24, 22, 0x3b, 0, "F1"
        key 102,  56,  24, 22, 0x3c, 0, "F2"
        key 128,  56,  24, 22, 0x3d, 0, "F3"
        key 154,  56,  24, 22, 0x3e, 0, "F4"
        key 187,  56,  24, 22, 0x3f, 0, "F5"
        key 213,  56,  24, 22, 0x40, 0, "F6"
        key 239,  56,  24, 22, 0x41, 0, "F7"
        key 265,  56,  24, 22, 0x42, 0, "F8"
        key 298,  56,  24, 22, 0x43, 0, "F9"
        key 324,  56,  24, 22, 0x44, 0, "F10"
        key 350,  56,  24, 22, 0x57, 0, "F11"
        key 376,  56,  24, 22, 0x58, 0, "F12"
        key 427,  56,  32, 22, 0x137, 0, "Prt"
        key 462,  56,  32, 22, 0x145, 0, "Brk"
        key 497,  56,  40, 22, 0x15b, 0, "LWin"
        key 540,  56,  40, 22, 0x15c, 0, "RWin"
        key 583,  56,  40, 22, 0x15d, 0, "Menu"
        key  24,  87,  24, 22, 0x29, 0, "`"
        key  50,  87,  24, 22, 0x02, 0, "1"
        key  76,  87,  24, 22, 0x03, 0, "2"
        key 102,  87,  24, 22, 0x04, 0, "3"
        key 128,  87,  24, 22, 0x05, 0, "4"
        key 154,  87,  24, 22, 0x06, 0, "5"
        key 180,  87,  24, 22, 0x07, 0, "6"
        key 206,  87,  24, 22, 0x08, 0, "7"
        key 232,  87,  24, 22, 0x09, 0, "8"
        key 258,  87,  24, 22, 0x0a, 0, "9"
        key 284,  87,  24, 22, 0x0b, 0, "0"
        key 310,  87,  24, 22, 0x0c, 0, "-"
        key 336,  87,  24, 22, 0x0d, 0, "="
        key 362,  87,  56, 22, 0x0e, 0, "Bksp"
        key  24, 112,  39, 22, 0x0f, 0, "Tab"
        key  65, 112,  24, 22, 0x10, 0, "Q"
        key  91, 112,  24, 22, 0x11, 0, "W"
        key 117, 112,  24, 22, 0x12, 0, "E"
        key 143, 112,  24, 22, 0x13, 0, "R"
        key 169, 112,  24, 22, 0x14, 0, "T"
        key 195, 112,  24, 22, 0x15, 0, "Y"
        key 221, 112,  24, 22, 0x16, 0, "U"
        key 247, 112,  24, 22, 0x17, 0, "I"
        key 273, 112,  24, 22, 0x18, 0, "O"
        key 299, 112,  24, 22, 0x19, 0, "P"
        key 325, 112,  24, 22, 0x1a, 0, "["
        key 351, 112,  24, 22, 0x1b, 0, "]"
        key 377, 112,  24, 22, 0x2b, 0, "\"
        key  24, 137,  48, 22, 0x00, PANEL_CAPS, "Caps"
        key  75, 137,  24, 22, 0x1e, 0, "A"
        key 101, 137,  24, 22, 0x1f, 0, "S"
        key 127, 137,  24, 22, 0x20, 0, "D"
        key 153, 137,  24, 22, 0x21, 0, "F"
        key 179, 137,  24, 22, 0x22, 0, "G"
        key 205, 137,  24, 22, 0x23, 0, "H"
        key 231, 137,  24, 22, 0x24, 0, "J"
        key 257, 137,  24, 22, 0x25, 0, "K"
        key 283, 137,  24, 22, 0x26, 0, "L"
        key 309, 137,  24, 22, 0x27, 0, ";"
        key 335, 137,  24, 22, 0x28, 0, "'"
        key 361, 137,  56, 22, 0x1c, 0, "Enter"
        key  24, 162,  61, 22, 0x00, PANEL_SHIFT, "Shift"
        key  87, 162,  24, 22, 0x2c, 0, "Z"
        key 113, 162,  24, 22, 0x2d, 0, "X"
        key 139, 162,  24, 22, 0x2e, 0, "C"
        key 165, 162,  24, 22, 0x2f, 0, "V"
        key 191, 162,  24, 22, 0x30, 0, "B"
        key 217, 162,  24, 22, 0x31, 0, "N"
        key 243, 162,  24, 22, 0x32, 0, "M"
        key 269, 162,  24, 22, 0x33, 0, ","
        key 295, 162,  24, 22, 0x34, 0, "."
        key 321, 162,  24, 22, 0x35, 0, "/"
        key 347, 162,  70, 22, 0x00, PANEL_SHIFT, "Shift"
        key  24, 187,  48, 22, 0x00, PANEL_CTRL, "Ctrl"
        key  75, 187,  48, 22, 0x00, PANEL_ALT, "Alt"
        key 126, 187, 189, 22, 0x39, 0, "Space"
        key 318, 187,  48, 22, 0x00, PANEL_ALT, "Alt"
        key 369, 187,  48, 22, 0x00, PANEL_CTRL, "Ctrl"
        key 428,  87,  24, 22, 0x152, 0, "Ins"
        key 454,  87,  24, 22, 0x147, 0, "Hm"
        key 480,  87,  24, 22, 0x149, 0, "Pu"
        key 428, 112,  24, 22, 0x153, 0, "Del"
        key 454, 112,  24, 22, 0x14f, 0, "End"
        key 480, 112,  24, 22, 0x151, 0, "Pd"
        key 454, 162,  24, 22, 0x148, 0, "^"
        key 428, 187,  24, 22, 0x14b, 0, "<"
        key 454, 187,  24, 22, 0x150, 0, "v"
        key 480, 187,  24, 22, 0x14d, 0, ">"
        key 513,  87,  24, 22, 0x135, 0, "/"
        key 539,  87,  24, 22, 0x37, 0, "*"
        key 565,  87,  24, 22, 0x4a, 0, "-"
        key 591,  87,  24, 22, 0x4e, 0, "+"
        key 513, 112,  24, 22, 0x47, 0, "7"
        key 539, 112,  24, 22, 0x48, 0, "8"
        key 565, 112,  24, 22, 0x49, 0, "9"
        key 513, 137,  24, 22, 0x4b, 0, "4"
        key 539, 137,  24, 22, 0x4c, 0, "5"
        key 565, 137,  24, 22, 0x4d, 0, "6"
        key 513, 162,  24, 22, 0x4f, 0, "1"
        key 539, 162,  24, 22, 0x50, 0, "2"
        key 565, 162,  24, 22, 0x51, 0, "3"
        key 513, 187,  50, 22, 0x52, 0, "0"
        key 565, 187,  24, 22, 0x53, 0, "."
        key 591, 112,  31, 97, 0x11c, 0, "Ent"
keys_end:
include '../common/canvas.inc'
