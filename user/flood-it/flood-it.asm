; SPDX-License-Identifier: GPL-2.0-only
; Flood-it! by Leency, native x86-64 adaptation.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 612            ; help dialog and scratch canvas stride
WINDOW_CLIENT_HEIGHT = 253
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/console.inc'

PANEL_W = 144
MAX_SIDE = 672
WORK = 0xf0f0f0
INK = 0x121212
BUTTON = 0xdce0e7
virtual at 0x100600000
frame rd CLIENT_W * (MAX_SIDE + 10)
strip rd (MAX_SIDE + 4) * 28
board rb 28*28
queue rw 28*28
dim_cells rd 1
cell_size rd 1
side rd 1
turn_limit rd 1
turns rd 1
finished rd 1
generator rd 1
help_pid rq 1
digits rb 24
end virtual

start:
        cld
        cmp     dword [rdi], 'help'
        je      help
        mov     edi, SYSTEM_TIME
        mov     eax, SYS_SYSTEM
        syscall
        ror     eax, 16
        mov     [generator], eax
.small:
        cmp     dword [dim_cells], 14
        je      .wait
        mov     ebx, 14
        mov     ebp, 28
        mov     ecx, 25
        mov     edx, 300 or (176 shl 16)
        jmp     .place
.large:
        cmp     dword [dim_cells], 28
        je      .wait
        mov     ebx, 28
        mov     ebp, 24
        mov     ecx, 50
        mov     edx, (1024 - PANEL_W - MAX_SIDE - 4) or (32 shl 16)
.place:
        mov     r12d, ecx
        mov     esi, ebx
        imul    esi, ebp
        mov     r13d, esi
        lea     eax, [rsi + 10]
        shl     eax, 16
        add     esi, PANEL_W + 4
        or      esi, eax
        mov     edi, SYSTEM_WINDOW_PLACE
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jz      .placed
        cmp     dword [dim_cells], 0
        jne     .wait
        jmp     quit
.placed:
        mov     [dim_cells], ebx
        mov     [cell_size], ebp
        mov     [turn_limit], r12d
        mov     [side], r13d
.new:
        call    random_board
        mov     dword [turns], 0
        mov     dword [finished], 0
.paint:
        call    panel
        call    field
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .mouse
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
        cmp     edx, 59
        je      .help
        cmp     edx, 60
        je      .new
        lea     eax, [rdx - 16]
        cmp     eax, 3
        jb      .play
        lea     eax, [rdx - 30]
        cmp     eax, 3
        jae     .wait
        add     eax, 3
        jmp     .play
.mouse:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        lea     edx, [rbx - 17]
        cmp     edx, 108
        jae     .size
        lea     ecx, [rax - 15]
        cmp     ecx, 72
        jae     .action
        mov     eax, edx
        xor     edx, edx
        mov     esi, 36
        div     esi
        cmp     ecx, 36
        jb      .play
        add     eax, 3
.play:
        cmp     dword [finished], 0
        jne     .wait
        cmp     al, [board]
        je      .wait
        call    flood
        inc     dword [turns]
        mov     ecx, [dim_cells]
        imul    ecx, ecx
        lea     rdi, [board]
        mov     al, [rdi]
        repe scasb
        je      .won
        mov     eax, [turns]
        cmp     eax, [turn_limit]
        jb      .paint
        lea     rsi, [loss_matrix]
        jmp     .result
.won:
        mov     ebp, 25
.celebrate:
        push    rbp
        call    random_board
        call    field
        pop     rbp
        mov     edi, 4
        mov     esi, 7
        mov     eax, SYS_PROCESS
        syscall
        dec     ebp
        jnz     .celebrate
        lea     rsi, [win_matrix]
.result:
        call    result_board
        mov     dword [finished], 1
        jmp     .paint
.action:
        cmp     eax, 140
        jb      .size
        cmp     eax, 165
        jb      .new
        cmp     eax, 171
        jb      .wait
        cmp     eax, 196
        jb      .help
        cmp     eax, 202
        jb      .wait
        cmp     eax, 227
        jb      quit
.size:
        sub     eax, [side]
        add     eax, 24
        cmp     eax, 25
        jae     .wait
        sub     ebx, 69
        cmp     ebx, 26
        jb      .small
        sub     ebx, 32
        cmp     ebx, 26
        jb      .large
        jmp     .wait
.help:
        mov     rsi, [help_pid]
        test    rsi, rsi
        jz      .spawn
        mov     edi, PROC_WAIT
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, -12
        je      .wait
.spawn:
        lea     rsi, [self_path]
        lea     rdx, [help_arg]
        mov     edi, PROC_SPAWN
        mov     eax, SYS_PROCESS
        syscall
        mov     [help_pid], rax
        jmp     .wait

random_board:
        mov     ecx, [dim_cells]
        imul    ecx, ecx
        lea     rdi, [board]
        mov     ebx, [generator]
        mov     esi, 6
.next:
        rdtsc
        xor     eax, edx
        not     eax
        ror     ebx, 3
        xor     ebx, 0xdeadbeef
        add     ebx, eax
        add     eax, ebx
        xor     edx, edx
        div     esi
        mov     al, dl
        stosb
        loop    .next
        mov     [generator], ebx
        ret

; Recolor the connected component from the top-left cell. Mark cells when
; enqueuing so a board-sized queue suffices, even for a solid board.
flood:
        lea     rdi, [board]
        lea     rsi, [queue]
        mov     r9b, [rdi]
        mov     r10b, al
        mov     [rdi], al
        mov     word [rsi], 0
        mov     r8d, [dim_cells]
        mov     r11d, r8d
        imul    r11d, r11d
        xor     ebx, ebx
        mov     ebp, 1
.pop:
        movzx   r12d, word [rsi + rbx*2]
        mov     eax, r12d
        xor     edx, edx
        div     r8d
        test    edx, edx
        jz      .right
        lea     eax, [r12 - 1]
        call    .push
.right:
        inc     edx
        cmp     edx, r8d
        jae     .up
        lea     eax, [r12 + 1]
        call    .push
.up:
        mov     eax, r12d
        sub     eax, r8d
        jc      .down
        call    .push
.down:
        lea     eax, [r12 + r8]
        cmp     eax, r11d
        jae     .next
        call    .push
.next:
        inc     ebx
        cmp     ebx, ebp
        jb      .pop
        ret
.push:
        cmp     [rdi + rax], r9b
        jne     .done
        mov     [rdi + rax], r10b
        mov     [rsi + rbp*2], ax
        inc     ebp
.done:
        ret

result_board:
        lea     rdi, [board]
        cmp     dword [dim_cells], 14
        jne     .scale
        mov     ecx, 196
        rep movsb
        ret
.scale:
        mov     ebx, 14
.row:
        mov     ecx, 14
.cell:
        lodsb
        mov     ah, al
        mov     [rdi+28], ax
        stosw
        loop    .cell
        add     rdi, 28
        dec     ebx
        jnz     .row
        ret

quit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
include 'gui.inc'
include 'results.inc'
include '../common/canvas.inc'
