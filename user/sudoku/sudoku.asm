; Native port of KolibriOS Sudoku, including its keyboard commands,
; bitmap digits, exported nine-line file format and separate file dialog.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 292
WINDOW_CLIENT_HEIGHT = 320
MAIN_W = 220
SHORT_H = 279
LONG_H = 320
include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/console.inc'
PROC_SELF = 1
PROC_SEND = 6
PROC_RECEIVE = 7
SYS_MUTATE = 11
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
packed rd CLIENT_W*CLIENT_H
board rb 81
solution rb 81
work_board rb 81
file_data rb 100
path_text rb 128
reply_path rb 128
dialog_arg rb 32
seed1 rw 1
seed2 rw 1
align 4
masks rd 27
level rd 1
selected rd 1
show_solution rd 1
expanded rd 1
client_h rd 1
paused rd 1
elapsed rd 1
drawn_second rd 1
now_tick rq 1
last_tick rq 1
message rq 1
child_pid rq 1
parent_pid rq 1
dialog_mode rd 1
await_reply rd 1
path_len rd 1
file_reply db ?
pending_ack db ?
clock_text rb 16
end virtual

start:
        cld
        cmp     byte [rdi], '@'
        je      dialog
        mov     rsi, rdi
        lea     rdi, [path_text]
        mov     ecx, 127
        call    copy_bounded_text
        set_native_caption caption
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_TIME
        syscall
        mov     [seed1], ax
        shr     eax, 16
        mov     [seed2], ax
        mov     dword [client_h], SHORT_H
        mov     edx, 100 or (100 shl 16)
        call    place_board
        test    rax, rax
        jnz     quit
        cmp     byte [path_text], 0
        je      .new
        lea     rdi, [path_text]
        call    load_game
        test    eax, eax
        jnz     .draw
.new:
        call    generate
        call    reset_time
.draw:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     esi, 10
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     [now_tick], rdx
        mov     ebx, eax
        mov     rax, rdx
        xchg    rax, [last_tick]
        test    rax, rax
        jz      .messages
        cmp     dword [paused], 0
        jne     .messages
        sub     rdx, rax
        add     [elapsed], edx
.messages:
        cmp     qword [child_pid], 0
        je      .input
        push    rbx
        call    service_dialog
        pop     rbx
        test    eax, eax
        jnz     .draw
.input:
        test    ebx, EVENT_KEY
        jnz     .key
        test    ebx, EVENT_POINTER
        jnz     .mouse
        mov     eax, [elapsed]
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        cmp     eax, [drawn_second]
        jne     .draw
        jmp     .wait
.mouse:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 257
        jb      .cell
        cmp     eax, 266
        jae     .wait
        sub     ebx, 208
        cmp     ebx, 9
        jae     .wait
        mov     edi, SYSTEM_WINDOW_GEOMETRY
        mov     eax, SYS_SYSTEM
        syscall
        movzx   edx, ax
        shr     eax, 16
        sub     eax, 24
        xor     dword [expanded], 1
        mov     ecx, SHORT_H
        cmp     dword [expanded], 0
        je      .height
        mov     ecx, LONG_H
.height:
        mov     [client_h], ecx
        mov     esi, 740-24
        sub     esi, ecx
        cmp     eax, esi
        cmova   eax, esi
        shl     eax, 16
        or      edx, eax
        call    place_board
        test    rax, rax
        jz      .draw
        xor     dword [expanded], 1
        mov     eax, SHORT_H
        cmp     dword [expanded], 0
        je      .restore
        mov     eax, LONG_H
.restore:
        mov     [client_h], eax
        jmp     .wait
.cell:
        sub     eax, 21
        cmp     eax, 216
        jae     .wait
        sub     ebx, 1
        cmp     ebx, 216
        jae     .wait
        xor     edx, edx
        mov     ecx, 24
        div     ecx
        imul    esi, eax, 9
        mov     eax, ebx
        xor     edx, edx
        div     ecx
        add     eax, esi
        mov     [selected], eax
        jmp     .draw
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     al, ' '
        jne     .command
        xor     dword [show_solution], 1
        jmp     .draw
.command:
        mov     dword [show_solution], 0
        cmp     al, 'n'
        je      .new
        cmp     al, 'i'
        je      .own
        cmp     al, 'r'
        je      .solve
        cmp     al, 'c'
        je      .check
        cmp     al, 't'
        je      .timer
        cmp     al, '+'
        je      .harder
        cmp     al, '='
        je      .harder
        cmp     al, '-'
        je      .easier
        cmp     al, 'l'
        je      .dialog
        cmp     al, 's'
        je      .dialog
        cmp     al, 'a'
        je      .dialog
        cmp     al, '0'
        jb      .arrow
        cmp     al, '9'
        ja      .arrow
        sub     al, '0'
        mov     ecx, [selected]
        lea     rdi, [board]
        cmp     byte [rdi+rcx], 9
        ja      .draw
        mov     [rdi+rcx], al
        mov     qword [message], 0
        jmp     .draw
.arrow:
        and     edx, 0x7f
        mov     ebx, edx
        mov     eax, [selected]
        xor     edx, edx
        mov     ecx, 9
        div     ecx
        cmp     ebx, 75
        je      .left
        cmp     ebx, 77
        je      .right
        cmp     ebx, 72
        je      .up
        cmp     ebx, 80
        jne     .draw
        inc     eax
        cmp     eax, 9
        jb      .select
        xor     eax, eax
        jmp     .select
.up:
        dec     eax
        jns     .select
        mov     eax, 8
        jmp     .select
.left:
        dec     edx
        jns     .select
        mov     edx, 8
        jmp     .select
.right:
        inc     edx
        cmp     edx, 9
        jb      .select
        xor     edx, edx
.select:
        imul    eax, 9
        add     eax, edx
        mov     [selected], eax
        jmp     .draw
.own:
        lea     rdi, [board]
        xor     eax, eax
        mov     ecx, 2*81
        rep stosb
        call    reset_time
        jmp     .draw
.solve:
        call    copy_board
        call    solve
        test    eax, eax
        jz      .unsolved
        lea     rsi, [work_board]
        lea     rdi, [solution]
        mov     ecx, 81
        rep movsb
        jmp     .right_answer
.unsolved:
        lea     rdi, [solution]
        xor     eax, eax
        mov     ecx, 81
        rep stosb
        lea     rax, [no_solution]
        jmp     .report
.check:
        call    copy_board
        call    init_masks
        test    eax, eax
        jz      .wrong
        lea     rdi, [work_board]
        xor     eax, eax
        mov     ecx, 81
        repne scasb
        jne     .right_answer
.wrong:
        lea     rax, [wrong_answer]
        jmp     .report
.right_answer:
        lea     rax, [right_answer]
.report:
        mov     [message], rax
        jmp     .draw
.timer:
        xor     dword [paused], 1
        jmp     .draw
.harder:
        cmp     dword [level], 9
        je      .draw
        inc     dword [level]
        jmp     .draw
.easier:
        cmp     dword [level], 0
        je      .draw
        dec     dword [level]
        jmp     .draw
.dialog:
        cmp     qword [child_pid], 0
        jne     .wait
        call    spawn_dialog
        jmp     .draw

reset_time:
        xor     eax, eax
        mov     [elapsed], eax
        mov     [show_solution], eax
        mov     [paused], eax
        mov     [selected], eax
        mov     [last_tick], rax
        mov     [message], rax
        ret
place_board:
        mov     esi, [client_h]
        shl     esi, 16
        or      esi, MAIN_W
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     eax, SYS_SYSTEM
        xor     r10d, r10d
        syscall
        ret
quit:
        xor     eax, eax
        syscall

include '../common/ascl-random.inc'
include '../common/canvas.inc'
include '../common/text6.inc'
include '../common/present-region.inc'
include '../common/fileio.inc'
include 'solver.inc'
include 'draw.inc'
include 'files.inc'
caption db 'Sudoku'
.end:
font6 file '../charsets/fonts/cp866-6x9.raw'
digits_font file 'sudoku.fnt'
