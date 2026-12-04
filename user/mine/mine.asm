; SPDX-License-Identifier: GPL-2.0-or-later
; Native port of KolibriOS MineSweeper by Ivan Poddubny and Leency.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
; A 1-cell border on all four sides makes neighbour walks independent of mode.
PITCH = 32
SLOTS = PITCH*18
WALL = 254
MINE = 255
OPEN = 3
virtual at 0x100600000
frame rd 640*373
values rb SLOTS
states rb SLOTS
queue rw 480
mode rd 1
cols rd 1
rows rd 1
width_px rd 1
height_px rd 1
mines rd 1
remaining rd 1
counter rd 1
playing rd 1                  ; 0 ready, 1 running, 2 lost, 3 won
seed rd 1
seconds rd 1
previous_buttons rd 1
now_tick rq 1
start_tick rq 1
tail rd 1
head rd 1
selected rd 1
mode_text rb 4
digits rb 8
end virtual

start:
        cld
        set_native_caption own_caption
        mov     dword [mode], 1
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_TIME
        syscall
        mov     [seed], eax
.resize:
        mov     eax, [mode]
        lea     rdi, [modes]
        movzx   ebx, byte [rdi+rax*4]
        movzx   ebp, byte [rdi+rax*4+1]
        movzx   r12d, byte [rdi+rax*4+2]
        imul    esi, ebp, 21
        add     esi, 37
        shl     esi, 16
        imul    eax, ebx, 21
        add     eax, 10
        or      esi, eax
        mov     r13d, esi
        mov     edx, 100 or (100 shl 16)
        cmp     dword [cols], 0
        je      .place
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_GEOMETRY
        syscall
        mov     edx, eax
        sub     edx, 24 shl 16
        ; A wider board may no longer fit at the old X coordinate.
        movzx   eax, r13w
        mov     ecx, 1024
        sub     ecx, eax
        movzx   eax, dx
        cmp     eax, ecx
        cmova   eax, ecx
        mov     dx, ax
        mov     eax, r13d
        shr     eax, 16
        mov     ecx, 740-24
        sub     ecx, eax
        mov     eax, edx
        shr     eax, 16
        cmp     eax, ecx
        cmova   eax, ecx
        shl     eax, 16
        movzx   edx, dx
        or      edx, eax
.place:
        mov     esi, r13d
        mov     edi, SYSTEM_WINDOW_PLACE
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jnz     .place_failed
        mov     [cols], ebx
        mov     [rows], ebp
        mov     [mines], r12d
        movzx   eax, r13w
        mov     [width_px], eax
        shr     r13d, 16
        mov     [height_px], r13d
.new:
        call    reset_game
.paint:
        call    paint
.wait:
        mov     edi, EVENT_MASK or EVENT_AUX_POINTER
        mov     esi, 3
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     [now_tick], rdx
        test    eax, EVENT_KEY
        jz      .timer
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      quit
.timer:
        cmp     dword [playing], 1
        jne     .pointer
        mov     rax, [now_tick]
        sub     rax, [start_tick]
        xor     edx, edx
        mov     ecx, 100
        div     rcx
        inc     eax
        mov     ecx, 999
        cmp     eax, ecx
        cmova   eax, ecx
        cmp     eax, [seconds]
        je      .pointer
        mov     [seconds], eax
        call    paint
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        mov     ebp, edx
        and     ebp, 3
        mov     ecx, [previous_buttons]
        mov     [previous_buttons], ebp
        test    ebp, ebp
        jz      .wait
        test    edx, POLL_PRESS or POLL_RIGHT_PRESS
        jnz     .click
        ; Act once per newly pressed button. Releasing half a chord does nothing.
        not     ecx
        test    ebp, ecx
        jz      .wait
.click:
        cmp     eax, -1
        je      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 32
        jae     .board
        cmp     ebp, 1
        jne     .wait
        sub     eax, 5
        cmp     eax, 22
        jae     .wait
        lea     eax, [rbx-5]
        cmp     eax, 33
        jb      .cycle
        mov     eax, [width_px]
        shr     eax, 1
        sub     eax, 10
        sub     ebx, eax
        cmp     ebx, 22
        jb      .new
        jmp     .wait
.cycle:
        inc     dword [mode]
        cmp     dword [mode], 3
        jb      .resize
        mov     dword [mode], 0
        jmp     .resize
.place_failed:
        cmp     dword [cols], 0
        je      quit
        add     dword [mode], 2
        cmp     dword [mode], 3
        jb      .wait
        sub     dword [mode], 3
        jmp     .wait
.board:
        cmp     dword [playing], 2
        jae     .wait
        sub     eax, 32
        xor     edx, edx
        mov     ecx, 21
        div     ecx
        cmp     eax, [rows]
        jae     .wait
        shl     eax, 5
        lea     esi, [rax+PITCH+1]
        lea     eax, [rbx-5]
        xor     edx, edx
        div     ecx
        cmp     eax, [cols]
        jae     .wait
        add     esi, eax
        mov     [selected], esi
        lea     rdi, [states]
        cmp     ebp, 2
        je      .mark
        cmp     ebp, 3
        je      .chord
        cmp     byte [rdi+rsi], OPEN
        je      .wait
        cmp     byte [rdi+rsi], 1
        je      .wait
        cmp     dword [playing], 0
        jne     .reveal
        call    lay_mines
        mov     dword [playing], 1
        mov     dword [seconds], 1
        mov     rax, [now_tick]
        mov     [start_tick], rax
.reveal:
        mov     esi, [selected]
        call    open_region
        jmp     .result
.mark:
        mov     al, [rdi+rsi]
        cmp     al, OPEN
        je      .wait
        inc     al
        cmp     al, 3
        jb      .change
        xor     eax, eax
.change:
        mov     [rdi+rsi], al
        cmp     al, 1
        jne     .unflag
        dec     dword [counter]
        jmp     .paint
.unflag:
        cmp     al, 2
        jne     .paint
        inc     dword [counter]
        jmp     .paint
.chord:
        cmp     byte [rdi+rsi], OPEN
        jne     .wait
        call    chord
.result:
        cmp     dword [playing], 2
        je      .paint
        cmp     dword [remaining], 0
        jne     .paint
        mov     dword [playing], 3
        mov     dword [counter], 0
        lea     rdi, [states]
        lea     rsi, [values]
        mov     ecx, SLOTS
.win:
        lodsb
        cmp     al, MINE
        jne     .skip
        mov     byte [rdi], 1
.skip:
        inc     rdi
        loop    .win
        jmp     .paint

quit:
        xor     eax, eax
        syscall

reset_game:
        mov     eax, WALL*0x01010101
        lea     rdi, [values]
        mov     ecx, SLOTS/4
        rep stosd
        lea     rdi, [states]
        xor     eax, eax
        mov     ecx, SLOTS/4
        rep stosd
        lea     rdx, [values+PITCH+1]
        mov     ebp, [rows]
.row:
        mov     rdi, rdx
        mov     ecx, [cols]
        rep stosb
        add     rdx, PITCH
        dec     ebp
        jnz     .row
        mov     dword [playing], 0
        mov     dword [seconds], 0
        mov     eax, [cols]
        imul    eax, [rows]
        sub     eax, [mines]
        mov     [remaining], eax
        mov     eax, [mines]
        mov     [counter], eax
        ret

include '../common/kolibri-random.inc'

lay_mines:
        lea     rdi, [values]
        lea     r10, [neighbours]
        mov     ebp, [mines]
.next:
        mov     ecx, [rows]
        call    random_below
        shl     eax, 5
        lea     esi, [rax+PITCH+1]
        mov     ecx, [cols]
        call    random_below
        add     esi, eax
        cmp     esi, [selected]
        je      .next
        cmp     byte [rdi+rsi], MINE
        je      .next
        mov     byte [rdi+rsi], MINE
        mov     ecx, 8
.around:
        movsx   eax, byte [r10+rcx-1]
        add     eax, esi
        cmp     byte [rdi+rax], WALL
        jae     .skip
        inc     byte [rdi+rax]
.skip:
        loop    .around
        dec     ebp
        jnz     .next
        ret

; One enqueue per opened cell, independent of the size of an empty area.
open_region:
        mov     dword [head], 0
        mov     dword [tail], 0
        lea     r8, [states]
        lea     r9, [values]
        lea     r10, [queue]
        lea     r11, [neighbours]
        mov     eax, esi
        call    open_cell
.next:
        mov     eax, [head]
        cmp     eax, [tail]
        jae     .done
        inc     dword [head]
        movzx   esi, word [r10+rax*2]
        mov     ecx, 8
.near:
        movsx   eax, byte [r11+rcx-1]
        add     eax, esi
        call    open_cell
        loop    .near
        jmp     .next
.done:
        ret
open_cell:
        cmp     byte [r9+rax], WALL
        je      .done
        cmp     byte [r8+rax], OPEN
        je      .done
        cmp     byte [r8+rax], 1
        je      .done
        mov     byte [r8+rax], OPEN
        cmp     byte [r9+rax], MINE
        je      .lost
        dec     dword [remaining]
        cmp     byte [r9+rax], 0
        jne     .done
        mov     edx, [tail]
        mov     [r10+rdx*2], ax
        inc     dword [tail]
.done:
        ret
.lost:
        mov     dword [playing], 2
        ret

chord:
        lea     rbx, [neighbours]
        lea     r8, [states]
        xor     edx, edx
        mov     ecx, 8
.count:
        movsx   eax, byte [rbx+rcx-1]
        add     eax, esi
        cmp     byte [r8+rax], 1
        jne     .skip
        inc     edx
.skip:
        loop    .count
        lea     r8, [values]
        cmp     dl, [r8+rsi]
        jne     .done
        xor     ebp, ebp
.open:
        movsx   esi, byte [rbx+rbp]
        add     esi, [selected]
        call    open_region
        inc     ebp
        cmp     ebp, 8
        jb      .open
.done:
        ret

modes db 9,9,10,0, 16,16,40,0, 30,16,99,0
neighbours db -33,-32,-31,-1,1,31,32,33
include 'draw.inc'

own_caption db 'MineSweeper'
.end:
