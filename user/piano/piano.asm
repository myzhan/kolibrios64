; SPDX-License-Identifier: GPL-2.0-only
; Toy Piano by Antonio and Leency. Native window and PIT speaker port.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 720
WINDOW_CLIENT_HEIGHT = 204
include '../common/system.inc'
include '../common/events.inc'
include '../common/window.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
keymap rb 256
help_pid rq 1
end virtual

start:
        cld
        cmp     dword [rdi], 'help'
        je      help
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 32 or (32 shl 16)
        call    place
        lea     rdi, [map_path]
        lea     rsi, [keymap]
        mov     edx, 256
        call    load_bounded
        cmp     eax, 256
        je      .draw
        lea     rsi, [default_keys]
        lea     rdi, [keymap]
        mov     ecx, 256
        rep movsb
.draw:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, 0xf5f5f5
        xor     ebp, ebp
.white:
        mov     eax, ebp
        shr     eax, 1
        imul    edi, eax, 48
        mov     esi, ebp
        and     esi, 1
        imul    esi, 100
        add     esi, 4
        mov     edx, 48
        mov     r8d, 100
        lea     rax, [white_button_colors]
        mov     ecx, [rax + rbp*4]
        call    key_face
        inc     ebp
        cmp     ebp, 30
        jb      .white
        lea     rbp, [black_buttons]
.black:
        movzx   edi, byte [rbp]
        imul    edi, 48
        add     edi, 33
        mov     ebx, edi
        mov     esi, 4
        call    black_key
        mov     edi, ebx
        mov     esi, 104
        call    black_key
        add     rbp, 2
        lea     rax, [black_buttons_end]
        cmp     rbp, rax
        jb      .black
        canvas_text 20, 183, 0xffffff, labels
        call    present_canvas
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .mouse
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x180               ; release or extended key
        jnz     .wait
        cmp     edx, 1
        je      .help
        lea     rsi, [keymap]
        movzx   ebx, byte [rsi + rdx]
        cmp     bl, 0xff
        je      .wait
        jmp     .play
.mouse:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebp, ax
        shr     eax, 16
        sub     eax, 4
        cmp     eax, 200
        jae     .wait
        xor     r12d, r12d
        cmp     eax, 100
        jb      .row
        inc     r12d
        sub     eax, 100
.row:
        cmp     eax, 50
        jae     .natural
        lea     rsi, [black_buttons]
.find_black:
        movzx   ecx, byte [rsi]
        imul    ecx, 48
        add     ecx, 33
        mov     eax, ebp
        sub     eax, ecx
        cmp     eax, 30
        jb      .accidental
        add     rsi, 2
        lea     rax, [black_buttons_end]
        cmp     rsi, rax
        jb      .find_black
.natural:
        mov     eax, ebp
        xor     edx, edx
        mov     ecx, 48
        div     ecx
        cmp     eax, 15
        jae     .wait
        lea     rsi, [white_button_ids]
        lea     eax, [r12 + rax*2]
        movzx   ebx, byte [rsi + rax]
        jmp     .button_note
.accidental:
        movzx   ebx, byte [rsi+1]
        test    r12d, r12d
        jnz     .button_note
        add     ebx, 0x20
.button_note:
        sub     ebx, 0x10
.play:
        mov     edi, SYSTEM_INPUT_ACTIVITY
        mov     eax, SYS_SYSTEM
        syscall
        test    edx, 3
        jz      .note
        add     ebx, 0x40
.note:
        mov     esi, ebx
        mov     edx, 15                 ; original melody duration byte 0x90
        mov     edi, SYSTEM_SPEAKER_NOTE
        mov     eax, SYS_SYSTEM
        syscall
        jmp     .wait
.help:
        mov     rsi, [help_pid]
        test    rsi, rsi
        jz      .open_help
        mov     edi, 5                  ; nonblocking child wait
        mov     eax, 10
        syscall
        cmp     rax, -12                ; child still live
        je      .wait
.open_help:
        lea     rsi, [self_path]
        lea     rdx, [help_arg]
        xor     edi, edi
        mov     eax, 10
        syscall
        test    rax, rax
        js      .wait
        mov     [help_pid], rax
        jmp     .wait

black_key:
        mov     edx, 30
        mov     r8d, 50
        mov     ecx, 0x221100
key_face:
        ; Preserve the key's bounds for the brighter top and left edges.
        mov     r10d, edi
        mov     r11d, esi
        mov     r12d, ecx
        mov     r13d, r8d
        call    fill_box
        mov     edi, r10d
        mov     esi, r11d
        mov     r8d, 1
        mov     ecx, r12d
        shr     ecx, 1
        and     ecx, 0x7f7f7f
        add     ecx, 0x808080
        mov     r12d, ecx
        call    fill_box
        mov     edi, r10d
        mov     esi, r11d
        mov     r8d, r13d
        mov     edx, 1
        mov     ecx, r12d
        jmp     fill_box

help:
        mov     esi, 585 or (178 shl 16)
        mov     edx, 46 or (69 shl 16)
        call    place
        lea     rsi, [help_title]
        mov     edx, help_title_end - help_title
        mov     edi, SYSTEM_WINDOW_TITLE
        mov     eax, SYS_SYSTEM
        syscall
        canvas_box 0, 0, 585, 178, 0xf5f5f5
        lea     rbx, [help_lines]
        mov     ebp, 8
.line:
        mov     rcx, [rbx]
        test    rcx, rcx
        jz      .present
        mov     edi, 8
        mov     esi, ebp
        mov     edx, 0x161616
        call    draw_text
        add     ebp, 24
        add     rbx, 8
        jmp     .line
.present:
        lea     rdi, [frame]
        mov     rsi, rdi
        mov     ebx, 178
.pack:
        mov     ecx, 585
        rep movsd
        add     rsi, (CLIENT_W - 585)*4
        dec     ebx
        jnz     .pack
        lea     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     r10d, 585
        mov     r8d, 178
        mov     eax, SYS_BLIT
        syscall
.wait:
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .wait
quit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
place:
        mov     edi, SYSTEM_WINDOW_PLACE
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jnz     quit
        ret

include '../common/canvas.inc'
include '../common/fileio.inc'
include 'keys.inc'
map_path db '/PROGRAMS/PIANO.MAP', 0
self_path db '/PROGRAMS/PIANO.BIN', 0
help_arg db 'help', 0
help_title db 'Toy Piano - Help'
help_title_end:
labels db 'C     D     E     F     G     A     B     C', 0
help_lines dq help1, help2, help3, help4, help5, help6, 0
help1 db 'Keys from 1 to = and from Q to ] - top row.', 0
help2 db 'Keys from A to Enter and from Z to /, \ and Backspace - bottom row.', 0
help3 db 'Hold Shift to raise the octave by 4.', 0
help4 db 'Keyboard layout can be changed via the piano.map file.', 0
help5 db 'It must contain 256 bytes - each index is scancode, and value is note.', 0
help6 db 'You should hear the built-in PC speaker (not external speakers).', 0
default_keys:
        file 'piano.map'
