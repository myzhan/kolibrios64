; Native port of Just Clicks v2.2, using its five stock 21x21 tile bitmaps.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 336
WINDOW_CLIENT_HEIGHT = 371
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
PITCH = 18
EMPTY = 6
BOUNDARY = 255
WORK = 0xf0f0f0
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
packed rd CLIENT_W*CLIENT_H
board rb PITCH*PITCH
queue rw 16*16
dim_cells rd 1
side rd 1
mode rd 1
remaining rd 1
ended rd 1
seed rd 1
result_text rb 24
digits rb 8
end virtual

start:
        cld
        set_native_caption caption
        mov     dword [mode], 1
.resize:
        mov     eax, [mode]
        lea     rsi, [sizes]
        movzx   ebp, byte [rsi+rax]
        imul    ebx, ebp, 21
        lea     esi, [rbx+35]
        shl     esi, 16
        or      esi, ebx
        mov     edx, 300 or (176 shl 16)
        cmp     dword [side], 0
        je      .place
        push    rsi
        mov     edi, SYSTEM_WINDOW_GEOMETRY
        mov     eax, SYS_SYSTEM
        syscall
        movzx   edx, ax
        mov     ecx, 1024
        sub     ecx, ebx
        cmp     edx, ecx
        cmova   edx, ecx
        shr     eax, 16
        sub     eax, 24
        mov     ecx, 740-24-35
        sub     ecx, ebx
        cmp     eax, ecx
        cmova   eax, ecx
        shl     eax, 16
        or      edx, eax
        pop     rsi
.place:
        mov     edi, SYSTEM_WINDOW_PLACE
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jnz     .failed
        mov     [dim_cells], ebp
        mov     [side], ebx
.new:
        call    new_game
.paint:
        call    paint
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
        cmp     edx, 60
        je      .new
        jmp     .wait
.mouse:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        mov     ecx, [side]
        cmp     ebx, ecx
        jae     .wait
        cmp     eax, ecx
        jae     .panel
        cmp     dword [ended], 0
        je      .select
        shr     ecx, 1
        sub     eax, ecx
        add     eax, 20
        cmp     eax, 40
        jae     .wait
        sub     ebx, ecx
        add     ebx, 70
        cmp     ebx, 140
        jb      .new
        jmp     .wait
.select:
        xor     edx, edx
        mov     ecx, 21
        div     ecx
        imul    esi, eax, PITCH
        mov     eax, ebx
        xor     edx, edx
        div     ecx
        lea     esi, [rsi+rax+PITCH+1]
        call    remove_group
        jmp     .paint
.panel:
        sub     eax, ecx
        sub     eax, 7
        cmp     eax, 20
        jae     .wait
        lea     eax, [rbx-10]
        cmp     eax, 90
        jb      .new
        sub     ebx, 105
        cmp     ebx, 20
        jae     .wait
        inc     dword [mode]
        cmp     dword [mode], 3
        jb      .resize
        mov     dword [mode], 0
        jmp     .resize
.failed:
        cmp     dword [side], 0
        je      quit
        add     dword [mode], 2
        cmp     dword [mode], 3
        jb      .wait
        sub     dword [mode], 3
        jmp     .wait
quit:
        xor     eax, eax
        syscall

new_game:
        lea     rdi, [board]
        mov     ecx, PITCH*PITCH
        mov     al, BOUNDARY
        rep stosb
        lea     rdi, [board+PITCH+1]
        mov     ebp, [dim_cells]
.row:
        mov     ebx, [dim_cells]
.cell:
        mov     ecx, 5
        call    random_below
        stosb
        dec     ebx
        jnz     .cell
        add     rdi, PITCH
        mov     eax, [dim_cells]
        sub     rdi, rax
        dec     ebp
        jnz     .row
        mov     eax, [dim_cells]
        imul    eax, eax
        mov     [remaining], eax
        mov     dword [ended], 0
        jmp     check_end

; Clear a four-connected group. A singleton is restored unchanged.
remove_group:
        lea     rdi, [board]
        mov     bl, [rdi+rsi]
        cmp     bl, EMPTY
        jae     .done
        lea     r8, [queue]
        mov     [r8], si
        mov     byte [rdi+rsi], EMPTY
        mov     r9d, 1
        xor     r10d, r10d
        lea     r11, [neighbours]
.walk:
        movzx   edx, word [r8+r10*2]
        inc     r10d
        mov     ecx, 4
.near:
        movsx   eax, byte [r11+rcx-1]
        add     eax, edx
        cmp     [rdi+rax], bl
        jne     .next
        mov     byte [rdi+rax], EMPTY
        mov     [r8+r9*2], ax
        inc     r9d
.next:
        loop    .near
        cmp     r10d, r9d
        jb      .walk
        cmp     r9d, 1
        ja      .collapse
        mov     [rdi+rsi], bl
.done:
        ret
.collapse:
        sub     [remaining], r9d
        mov     ebp, [dim_cells]
        imul    eax, ebp, PITCH
        lea     r8, [rdi+rax+1]      ; bottom left
        xor     r9d, r9d              ; source column
        xor     r10d, r10d            ; leftmost unfilled column
.column:
        lea     rsi, [r8+r9]
        lea     rdi, [r8+r10]
        mov     ecx, ebp
        xor     edx, edx
.fall:
        mov     al, [rsi]
        mov     byte [rsi], EMPTY
        sub     rsi, PITCH
        cmp     al, EMPTY
        je      .skip
        mov     [rdi], al
        sub     rdi, PITCH
        inc     edx
.skip:
        loop    .fall
        test    edx, edx
        jz      .empty
        inc     r10d
.empty:
        inc     r9d
        cmp     r9d, ebp
        jb      .column
check_end:
        mov     dword [ended], 1
        lea     rsi, [board+PITCH+1]
        mov     ebp, [dim_cells]
.row:
        mov     ecx, [dim_cells]
.cell:
        mov     al, [rsi]
        cmp     al, EMPTY
        je      .next
        cmp     [rsi+1], al
        je      .live
        cmp     [rsi+PITCH], al
        je      .live
.next:
        inc     rsi
        loop    .cell
        add     rsi, PITCH
        mov     eax, [dim_cells]
        sub     rsi, rax
        dec     ebp
        jnz     .row
        ret
.live:
        mov     dword [ended], 0
        ret

include '../common/kolibri-random.inc'
include '../common/canvas.inc'
include '../common/text6.inc'
include 'draw.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
neighbours db -PITCH,-1,1,PITCH
sizes db 9,12,16
caption db 'Just Clicks v2.2'
.end:
