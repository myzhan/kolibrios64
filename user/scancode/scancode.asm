; Native port of KolibriOS Key SCAN-codes.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/process.inc'
include '../common/keyboard-layout.inc'
TEXT_CP866 = 1

HISTORY = 16
NEXT_SLOT = HISTORY * 4
USED = NEXT_SLOT + 4
RING_SIZE = USED + 4
RAW_EXTENDED = 0x100
RAW_RELEASE = 0x80
RAW_PAUSE = RAW_EXTENDED or 0x45       ; INPUT_SC_PAUSE in kernel/input/api.inc
; Only the byte history carries the following private display tags.
PREFIX_ROW = 0x200
PAUSE_PART = 0x400
SWITCH_X = 464
SWITCH_Y = 7
SWITCH_W = 152
SWITCH_H = 22

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
events          rb RING_SIZE
octets          rb RING_SIZE
keymap          rb KEYBOARD_MAP_BYTES
byte_view       rb 1
scan_text       rb 6
decimal_text    rb 7
ascii_text      rb 2
end virtual

start:
        cld
        set_native_caption caption
        ; The original extensionless command records every byte including
        ; Esc. Keep the desktop .BIN launcher's grouped view and Esc shortcut.
        mov     edi, PROCESS_EXEC_PATH
        lea     rsi, [frame]
        mov     edx, PROCESS_PATH_BYTES
        mov     eax, 10
        syscall
        cmp     eax, 4
        jl      .load_map
        lea     rsi, [frame]
        mov     ecx, [rsi + rax - 4]
        or      ecx, 0x20202000
        cmp     ecx, '.bin'
        setne   [byte_view]
.load_map:
        ; Use the same unshifted keyboard plane as the original. Live
        ; character events below still reflect Shift, locks and layout.
        mov     edi, SYSTEM_KEYBOARD_MAP
        mov     esi, KEYBOARD_MAP_GET
        mov     edx, KEYBOARD_MAP_NORMAL
        lea     r10, [keymap]
        mov     eax, SYS_SYSTEM
        syscall
.paint:
        call    paint_history
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        sub     ecx, SWITCH_X
        cmp     ecx, SWITCH_W
        jae     .wait
        shr     eax, 16
        sub     eax, SWITCH_Y
        cmp     eax, SWITCH_H
        jae     .wait
        xor     byte [byte_view], 1
        jmp     .paint
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, edx
        jz      .wait
        cmp     edx, 1
        jne     .record
        cmp     byte [byte_view], 0
        je      .exit
.record:
        ; USB HID events carry the E0 prefix as a bit. Keep both histories
        ; so switching views never drops, duplicates or reorders any input.
        shl     eax, 16
        or      eax, edx
        lea     rdi, [events]
        call    append
        lea     rdi, [octets]
        mov     ecx, edx
        and     ecx, not RAW_RELEASE
        cmp     ecx, RAW_PAUSE
        je      .pause
        test    edx, RAW_EXTENDED
        jz      .single
        push    rax
        mov     eax, PREFIX_ROW or 0xe0
        call    append
        pop     rax
.single:
        call    append
        jmp     .paint
.pause:
        ; Expand only in the viewer. One physical USB edge corresponds
        ; to three bytes in the original SCANCODE display.
        mov     eax, PREFIX_ROW or 0xe1
        call    append
        mov     eax, edx
        and     eax, RAW_RELEASE
        or      eax, PAUSE_PART or 0x1d
        call    append
        add     eax, 0x45 - 0x1d
        jmp     .single
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

; EAX packed event, RDI ring. Only ECX is destroyed.
append:
        mov     ecx, [rdi + NEXT_SLOT]
        mov     [rdi + rcx * 4], eax
        inc     ecx
        and     ecx, HISTORY - 1
        mov     [rdi + NEXT_SLOT], ecx
        cmp     dword [rdi + USED], HISTORY
        jae     .out
        inc     dword [rdi + USED]
.out:
        ret

paint_history:
        call    clear_canvas
        canvas_text 24, 12, COLOR_TITLE, heading
        canvas_box SWITCH_X, SWITCH_Y, SWITCH_W, SWITCH_H, COLOR_SELECTED
        cmp     byte [byte_view], 0
        jne     .bytes
        lea     r15, [events]
        canvas_text 160, 12, COLOR_MUTED, event_hint
        canvas_text SWITCH_X+8, 10, COLOR_TEXT, show_bytes
        jmp     .columns
.bytes:
        lea     r15, [octets]
        canvas_text 160, 12, COLOR_MUTED, byte_hint
        canvas_text SWITCH_X+8, 10, COLOR_TEXT, show_events
.columns:
        mov     edi, SYSTEM_CONTROL_KEYS
        mov     eax, SYS_SYSTEM
        syscall
        mov     ebx, eax
        mov     edx, COLOR_MUTED
        mov     eax, COLOR_TITLE
        test    ebx, (1 shl 2) or (1 shl 3)
        cmovnz  edx, eax
        canvas_text 376, 12, edx, ctrl_label
        mov     edx, COLOR_MUTED
        mov     eax, COLOR_TITLE
        test    ebx, 1 shl 7
        cmovnz  edx, eax
        canvas_text 424, 12, edx, num_label
        canvas_text 24, 33, COLOR_MUTED, raw_header
        canvas_text 160, 33, COLOR_MUTED, state_header
        canvas_text 264, 33, COLOR_MUTED, key_header
        canvas_text 384, 33, COLOR_MUTED, name_header
        canvas_text 520, 33, COLOR_MUTED, decimal_header
        mov     ebx, [r15 + NEXT_SLOT]
        sub     ebx, [r15 + USED]
        and     ebx, HISTORY - 1
        xor     r12d, r12d
.row:
        cmp     r12d, [r15 + USED]
        jae     .present
        mov     r13d, [r15 + rbx * 4]
        imul    r14d, r12d, 16
        add     r14d, 55
        lea     rdi, [scan_text]
        cmp     byte [byte_view], 0
        jne     .raw
        mov     eax, r13d
        and     eax, RAW_EXTENDED or 0x7f
        cmp     eax, RAW_PAUSE
        je      .pause
        test    r13d, RAW_EXTENDED
        jz      .raw
        mov     word [rdi], 'E0'
        mov     byte [rdi + 2], ' '
        add     rdi, 3
.raw:
        lea     rdx, [hex_digits]
        movzx   eax, r13b
        mov     ecx, eax
        shr     eax, 4
        and     ecx, 15
        mov     al, [rdx + rax]
        mov     cl, [rdx + rcx]
        mov     [rdi], al
        mov     [rdi + 1], cl
        mov     byte [rdi + 2], 0
        canvas_text 24, r14d, COLOR_TEXT, scan_text
        jmp     .decimal
.pause:
        lea     rcx, [pause_down]
        lea     rax, [pause_up]
        test    r13d, RAW_RELEASE
        cmovnz  rcx, rax
        mov     edi, 24
        mov     esi, r14d
        mov     edx, COLOR_TEXT
        call    draw_text
.decimal:
        movzx   eax, r13b
        mov     ecx, 6
        lea     rdi, [decimal_text]
        mov     r8d, 10
.digit:
        xor     edx, edx
        div     r8d
        add     dl, '0'
        mov     [rdi + rcx - 1], dl
        loop    .digit
        canvas_text 520, r14d, COLOR_TEXT, decimal_text

        test    r13d, PREFIX_ROW
        jz      .state
        cmp     r13b, 0xe1
        je      .prefix2
        canvas_text 160, r14d, COLOR_TEXT, prefix
        jmp     .next
.prefix2:
        canvas_text 160, r14d, COLOR_TEXT, prefix2
        jmp     .next
.state:
        mov     edi, 160
        mov     esi, r14d
        mov     edx, COLOR_TEXT
        lea     rcx, [pressed]
        lea     rax, [released]
        test    r13d, RAW_RELEASE
        cmovnz  rcx, rax
        call    draw_text

        mov     eax, r13d
        and     eax, PAUSE_PART or RAW_EXTENDED or 0x7f
        lea     rcx, [names]
        lea     rdx, [names_end]
.lookup:
        cmp     rcx, rdx
        jae     .mapped
        cmp     [rcx], ax
        je      .named
        add     rcx, NAME_SIZE
        jmp     .lookup
.named:
        add     rcx, 2
        jmp     .base
.mapped:
        cmp     eax, KEYBOARD_MAP_BYTES
        jae     .character
        lea     rcx, [keymap]
        mov     al, [rcx + rax]
        cmp     al, 33
        jb      .character
        mov     [ascii_text], al
        lea     rcx, [ascii_text]
.base:
        mov     edi, 384
        mov     esi, r14d
        mov     edx, COLOR_TEXT
        call    draw_text
.character:
        shr     r13d, 16
        cmp     r13b, 33
        jb      .next
        mov     [ascii_text], r13b
        canvas_text 264, r14d, COLOR_TEXT, ascii_text
.next:
        inc     ebx
        and     ebx, HISTORY - 1
        inc     r12d
        jmp     .row
.present:
        jmp     present_canvas

; Set 1 make codes, with the native extended-key flag for USB navigation,
; right-side modifiers and the separate numeric keypad Enter and divide.
NAME_SIZE = 2 + 8 + 1
macro named_key code, label
        local entry
entry:  dw code
        db label, 0
        rb NAME_SIZE - ($ - entry)
end macro
names:
        named_key 0x01, 'Esc'
        named_key 0x0e, 'Bksp'
        named_key 0x0f, 'Tab'
        named_key 0x1c, 'Enter'
        named_key 0x1d, 'L-Ctrl'
        named_key 0x29, '1/2'
        named_key 0x2a, 'L-Shift'
        named_key 0x36, 'R-Shift'
        named_key 0x37, 'Num *'
        named_key 0x38, 'Alt'
        named_key 0x39, 'Space'
        named_key 0x3a, 'CapsLck'
        named_key 0x3b, 'F1'
        named_key 0x3c, 'F2'
        named_key 0x3d, 'F3'
        named_key 0x3e, 'F4'
        named_key 0x3f, 'F5'
        named_key 0x40, 'F6'
        named_key 0x41, 'F7'
        named_key 0x42, 'F8'
        named_key 0x43, 'F9'
        named_key 0x44, 'F10'
        named_key 0x45, 'NumLock'
        named_key 0x46, 'SclLock'
        named_key 0x47, 'Num 7'
        named_key 0x48, 'Num 8'
        named_key 0x49, 'Num 9'
        named_key 0x4a, 'Num -'
        named_key 0x4b, 'Num 4'
        named_key 0x4c, 'Num 5'
        named_key 0x4d, 'Num 6'
        named_key 0x4e, 'Num +'
        named_key 0x4f, 'Num 1'
        named_key 0x50, 'Num 2'
        named_key 0x51, 'Num 3'
        named_key 0x52, 'Num 0'
        named_key 0x53, 'Num ,'
        named_key 0x57, 'F11'
        named_key 0x58, 'F12'
        named_key 0x11c, 'Num Ent'
        named_key 0x11d, 'R-Ctrl'
        named_key 0x135, 'Num /'
        named_key 0x137, 'PrScr'
        named_key 0x138, 'Alt Gr'
        named_key 0x147, 'Home'
        named_key 0x148, 'Up-A'
        named_key 0x149, 'PgUp'
        named_key 0x14b, 'Left-A'
        named_key 0x14d, 'Right-A'
        named_key 0x14f, 'End'
        named_key 0x150, 'Down-A'
        named_key 0x151, 'PgDown'
        named_key 0x152, 'Insert'
        named_key 0x153, 'Delete'
        named_key 0x15b, 'Menu-1'
        named_key 0x15c, 'Menu-2'
        named_key 0x15d, 'Menu-3'
        named_key RAW_PAUSE, 'Pause'
        named_key PAUSE_PART or 0x1d, 'Break'
        named_key PAUSE_PART or 0x45, '--------'
names_end:
caption      db 'Keyboard scancodes'
.end:
heading      db 'Key SCAN-codes', 0
event_hint   db 'Events  /  Esc closes', 0
byte_hint    db 'Bytes  /  Esc is recorded', 0
show_events  db 'Show key events', 0
show_bytes   db 'Show raw bytes', 0
raw_header   db 'Raw Set 1', 0
state_header db 'State', 0
key_header   db 'Character', 0
name_header  db 'Base key', 0
decimal_header db 'Byte (dec)', 0
pressed      db 'Down', 0
released     db 'Up', 0
prefix       db 'Ext', 0
prefix2      db 'Ext2', 0
pause_down   db 'E1 1D 45', 0
pause_up     db 'E1 9D C5', 0
ctrl_label   db 'Ctrl', 0
num_label    db 'Num', 0
hex_digits   db '0123456789ABCDEF'
include '../common/canvas.inc'
