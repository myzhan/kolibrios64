; Native port of the original GenFiles directory fixture utility.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 360
WINDOW_CLIENT_HEIGHT = 70
include '../common/window.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/file-write.inc'
include '../common/volumes.inc'

SYS_STAT = 8
SYS_MUTATE = 11
PATH_CAPACITY = 1024
COUNT_CAPACITY = 10
NAME_CAPACITY = 7                      ; base-36 UINT32_MAX is 1Z141Z3
PROGRESS_WIDTH = 267
FILES_PER_BATCH = 8
PAPER = 0xffffff
INK = 0x000000
CONTROL = 0xdddddd
BORDER = 0x406175

macro set_status label
        lea     rdx, [label]
        mov     [status], rdx
end macro

virtual at 0x100600000
frame         rd CLIENT_W * CLIENT_H
status        rq 1
suffix        rq 1
media         rq 1
total         rd 1
completed     rd 1
remaining     rd 1
input_len     rd 1
cursor        rd 1
first_col     rd 1
select_all    db 1
active_field  db 1
control_down  db 1
path          rb PATH_CAPACITY + 1
count_text    rb COUNT_CAPACITY + 1
output_path   rb PATH_CAPACITY + 1 + NAME_CAPACITY + 1
file_stat     rb 64
field_view    rb 16
end virtual

start:
        cld
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 50 or (50 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        set_native_caption caption
        set_status empty
        lea     rsi, [path]
        call    field_from_string
.paint:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     dword [remaining], 0
        je      .poll
        mov     esi, 1
.poll:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .pointer
        cmp     dword [remaining], 0
        je      .wait
        call    generate_batch
        jmp     .paint
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, edx
        jz      .wait
        mov     ecx, edx
        and     ecx, 0x7f
        cmp     ecx, 0x1d
        jne     .pressed
        test    dl, 0x80
        setz    [control_down]
        jmp     .wait
.pressed:
        test    dl, 0x80
        jnz     .wait
        cmp     dl, 1
        je      .cancel_or_exit
        cmp     dword [remaining], 0
        jne     .wait
        cmp     dl, 0x1c
        je      .generate
        cmp     dl, 0x0f
        je      .switch
        cmp     byte [control_down], 0
        je      .input
        cmp     dl, 0x1e
        jne     .wait
        mov     byte [select_all], 1
        mov     eax, [input_len]
        mov     [cursor], eax
        jmp     .paint
.input:
        lea     rdi, [path]
        mov     r9d, PATH_CAPACITY
        cmp     byte [active_field], 0
        je      .edit
        lea     rdi, [count_text]
        mov     r9d, COUNT_CAPACITY
        cmp     al, 32
        jb      .edit
        sub     al, '0'
        cmp     al, 9
        ja      .wait
        add     al, '0'
.edit:
        call    line_edit_key
        jmp     .paint
.switch:
        xor     byte [active_field], 1
.focus:
        lea     rsi, [path]
        cmp     byte [active_field], 0
        je      .set_field
        lea     rsi, [count_text]
.set_field:
        call    field_from_string
        jmp     .paint
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        cmp     dword [remaining], 0
        jne     .wait
        movzx   ecx, ax
        shr     eax, 16
        sub     eax, 8
        cmp     eax, 26
        jae     .wait
        cmp     ecx, 48
        jb      .wait
        cmp     ecx, 164
        jb      .path_field
        cmp     ecx, 216
        jb      .wait
        cmp     ecx, 280
        jb      .count_field
        sub     ecx, 288
        cmp     ecx, 53
        jb      .generate
        jmp     .wait
.path_field:
        mov     byte [active_field], 0
        jmp     .focus
.count_field:
        mov     byte [active_field], 1
        jmp     .focus
.generate:
        call    prepare_batch
        jmp     .paint
.cancel_or_exit:
        cmp     dword [remaining], 0
        je      .exit
        mov     dword [remaining], 0
        set_status cancelled
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

prepare_batch:
        mov     dword [total], 0
        mov     dword [completed], 0
        cmp     byte [count_text], 0
        je      .bad_count
        xor     eax, eax
        lea     rsi, [count_text]
.digit:
        movzx   edx, byte [rsi]
        test    dl, dl
        jz      .count_ready
        imul    rax, 10
        lea     rax, [rax + rdx - '0']
        mov     ecx, eax
        cmp     rcx, rax
        jne     .bad_count
        inc     rsi
        jmp     .digit
.count_ready:
        mov     [total], eax
        set_status done
        test    eax, eax
        jz      .out
        set_status bad_folder
        cmp     byte [path], 0
        je      .out
        mov     edi, VOLUMES_SNAPSHOT
        mov     eax, SYS_VOLUMES
        syscall
        mov     [media], r9
        lea     rdi, [path]
        lea     rsi, [file_stat]
        mov     eax, SYS_STAT
        syscall
        test    eax, eax
        jnz     .out
        test    byte [file_stat + 8], 0x10   ; directory attribute
        jz      .out
        lea     rsi, [path]
        lea     rdi, [output_path]
        call    copy_z
        dec     rdi
        cmp     byte [rdi-1], '/'
        je      .suffix
        mov     al, '/'
        stosb
.suffix:
        mov     [suffix], rdi
        mov     eax, [total]
        mov     [remaining], eax
        set_status working
.out:
        ret
.bad_count:
        set_status bad_count
        ret

generate_batch:
        mov     ebx, FILES_PER_BATCH
.next:
        ; Match the original countdown: N, N-1, ... 1 in uppercase base 36.
        mov     eax, [remaining]
        sub     rsp, 8
        lea     rsi, [rsp + NAME_CAPACITY]
        mov     byte [rsi], 0
        mov     ecx, 36
        lea     r9, [digits]
.digit:
        xor     edx, edx
        div     ecx
        dec     rsi
        mov     dl, [r9 + rdx]
        mov     [rsi], dl
        test    eax, eax
        jnz     .digit
        mov     rdi, [suffix]
        call    copy_z
        add     rsp, 8
        ; Match Create/Rewrite in the 32-bit utility, including zero length.
        mov     rdi, (1 shl MUTATE_CHECK_MEDIA_BIT) or MUTATE_REWRITE_FILE
        lea     rsi, [output_path]
        xor     edx, edx
        xor     r10d, r10d
        mov     r8, [media]
        mov     eax, SYS_MUTATE
        syscall
        test    eax, eax
        jnz     .error
        inc     dword [completed]
        dec     dword [remaining]
        jz      .done
        dec     ebx
        jnz     .next
        ret
.done:
        set_status done
        ret
.error:
        mov     dword [remaining], 0
        set_status write_failed
        ret

; RSI source and RDI destination. Copy the terminator as well.
copy_z:
        lodsb
        stosb
        test    al, al
        jnz     copy_z
        ret

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, PAPER
        canvas_text 8, 13, INK, path_label
        canvas_text 168, 13, INK, count_label
        canvas_box 288, 8, 53, 26, CONTROL
        canvas_text 295, 13, INK, start_label
        lea     r12, [path]
        mov     r13d, 48
        mov     r14d, 116
        mov     r15d, 13
        xor     ebp, ebp
        call    draw_field
        lea     r12, [count_text]
        mov     r13d, 216
        mov     r14d, 64
        mov     r15d, 7
        mov     ebp, 1
        call    draw_field

        canvas_box 8, 39, 269, 15, BORDER
        canvas_box 9, 40, PROGRESS_WIDTH, 13, 0xc8d0d4
        mov     ecx, [total]
        test    ecx, ecx
        jz      .status
        mov     eax, [completed]
        imul    rax, PROGRESS_WIDTH
        xor     edx, edx
        div     rcx
        mov     edx, eax
        test    edx, edx
        jz      .status
        mov     edi, 9
        mov     esi, 40
        mov     r8d, 13
        mov     ecx, 0x72b7eb
        call    fill_box
.status:
        mov     rcx, [status]
        mov     edi, 8
        mov     esi, 54
        xor     edx, edx
        call    draw_text
        jmp     present_canvas

; R12 text, R13 x, R14 field width, R15 visible cells, EBP field index.
draw_field:
        mov     edi, r13d
        mov     esi, 9
        mov     edx, r14d
        mov     r8d, 22
        mov     ecx, BORDER
        call    fill_box
        lea     edi, [r13+1]
        mov     esi, 10
        lea     edx, [r14-2]
        mov     r8d, 20
        mov     ecx, PAPER
        cmp     dword [remaining], 0
        je      .fill
        mov     ecx, CONTROL
.fill:
        call    fill_box
        mov     rsi, r12
        mov     ecx, r15d
        movzx   eax, byte [active_field]
        cmp     eax, ebp
        jne     .copy
        mov     eax, [cursor]
        mov     edx, [first_col]
        cmp     edx, eax
        cmova   edx, eax
        mov     r8d, eax
        sub     r8d, edx
        cmp     r8d, r15d
        jbe     .visible
        mov     edx, eax
        sub     edx, r15d
.visible:
        mov     [first_col], edx
        add     rsi, rdx
.copy:
        lea     rdi, [field_view]
        call    copy_bounded_text
        lea     edi, [r13+3]
        mov     esi, 12
        xor     edx, edx
        lea     rcx, [field_view]
        call    draw_text
        cmp     dword [remaining], 0
        jne     .out
        movzx   eax, byte [active_field]
        cmp     eax, ebp
        jne     .out
        mov     edi, [cursor]
        sub     edi, [first_col]
        lea     edi, [r13+rdi*8+3]
        mov     esi, 12
        mov     edx, 1
        mov     r8d, 16
        xor     ecx, ecx
        jmp     fill_box
.out:
        ret

caption     db 'Generate files', 0
.end:
path_label  db 'Path:', 0
count_label db 'Count:', 0
start_label db 'Start', 0
empty       db 0
working     db 'Generating...', 0
done        db 'Done', 0
cancelled   db 'Cancelled', 0
bad_count   db 'Invalid count', 0
bad_folder  db 'Invalid folder', 0
write_failed db 'Could not write the next file', 0
digits      db '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ'

include '../common/line-edit.inc'
include '../common/fileio.inc'
include '../common/canvas.inc'
