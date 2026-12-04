; Native side-by-side Diff Tool, based on the original visual text comparer.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'

FILE_MAX = 128 * 1024
LINE_MAX = 4096
PATH_MAX = 127
LOOKAHEAD = 16
ROWS = 12
ROW_Y = 96
ROW_H = 16
COLS = 32
COLOR_CHANGED = 0x2e344a
COLOR_GAINED = 0x204c3e
COLOR_LOST = 0x4a3037

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
data_a      rb FILE_MAX
data_b      rb FILE_MAX
candidate   rb FILE_MAX
lines_a     rq LINE_MAX
lines_b     rq LINE_MAX
scan_lines  rq LINE_MAX
pairs       rq LINE_MAX * 2
path_a      rb PATH_MAX + 1
path_b      rb PATH_MAX + 1
input_text  rb PATH_MAX + 1
line_text   rb COLS + 1
number      rb 21
count_a     rd 1
count_b     rd 1
pair_count  rd 1
cursor      rd 1
page        rd 1
input_size  rd 1
message     rq 1
prompt      db 1
end virtual

start:
        cld
        cmp     byte [rdi], '"'
        jne     .paint
        mov     r15, rdi
        mov     r14d, 1
        call    command_path
        jc      .paint
        mov     r14d, 2
.argument_space:
        cmp     byte [r15], ' '
        jne     .argument_right
        inc     r15
        jmp     .argument_space
.argument_right:
        cmp     byte [r15], '"'
        jne     .paint
        call    command_path
.paint:
        call    adjust_page
        call    paint_diff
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
        shr     eax, 16
        cmp     byte [prompt], 0
        jne     .wait
        sub     eax, 35
        cmp     eax, 20
        jb      .left_path
        cmp     eax, 40
        jb      .right_path
        sub     eax, ROW_Y - 35
        cmp     eax, ROWS * ROW_H
        jae     .wait
        shr     eax, 4
        add     eax, [page]
        jmp     .set_cursor
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     byte [prompt], 0
        jne     .prompt_key
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x3d
        je      .left_path
        cmp     edx, 0x3e
        je      .right_path
        cmp     edx, 0x41
        je      .next_difference
        cmp     edx, 0x42
        je      .previous_difference
        cmp     edx, 0x147
        je      .home
        cmp     edx, 0x14f
        je      .end
        mov     edi, -1
        cmp     edx, 0x148
        je      .move
        mov     edi, 1
        cmp     edx, 0x150
        je      .move
        mov     edi, -ROWS
        cmp     edx, 0x149
        je      .move
        mov     edi, ROWS
        cmp     edx, 0x151
        jne     .wait
.move:
        lea     eax, [rdi]
        add     eax, [cursor]
        jmp     .set_cursor
.home:
        xor     eax, eax
        jmp     .set_cursor
.end:
        mov     eax, [pair_count]
        dec     eax
.set_cursor:
        xor     edx, edx
        test    eax, eax
        cmovs   eax, edx
        cmp     eax, [pair_count]
        jae     .wait
        mov     [cursor], eax
        jmp     .paint
.next_difference:
        mov     edi, 1
        jmp     .find_difference
.previous_difference:
        mov     edi, -1
.find_difference:
        mov     ebx, [cursor]
        mov     r12d, edi
.next_pair:
        add     ebx, r12d
        cmp     ebx, [pair_count]
        jae     .wait
        lea     rax, [pairs]
        mov     edi, [rax + rbx * 8]
        mov     esi, [rax + rbx * 8 + 4]
        call    same_line
        test    eax, eax
        jnz     .next_pair
        mov     eax, ebx
        jmp     .set_cursor
.left_path:
        mov     eax, 1
        jmp     .begin
.right_path:
        mov     eax, 2
.begin:
        mov     [prompt], al
        mov     dword [input_size], 0
        mov     byte [input_text], 0
        jmp     .paint
.prompt_key:
        cmp     edx, 1
        je      .cancel
        mov     ecx, [input_size]
        cmp     edx, 0x1c
        je      .load
        lea     rdi, [input_text]
        cmp     edx, 0x0e
        je      .backspace
        cmp     ecx, PATH_MAX
        jae     .wait
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        mov     [rdi + rcx], al
        inc     ecx
        jmp     .typed
.backspace:
        test    ecx, ecx
        jz      .wait
        dec     ecx
.typed:
        mov     byte [rdi + rcx], 0
        mov     [input_size], ecx
        jmp     .paint
.load:
        test    ecx, ecx
        jz      .wait
        movzx   r14d, byte [prompt]
        call    load_side
.cancel:
        mov     byte [prompt], 0
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

; Consume a quoted file name using R15. R14D selects left or right.
command_path:
        inc     r15
        lea     rdi, [input_text]
        xor     ecx, ecx
.next:
        mov     al, [r15]
        test    al, al
        jz      .invalid
        cmp     al, '"'
        je      .done
        cmp     ecx, PATH_MAX
        jae     .invalid
        inc     r15
        stosb
        inc     ecx
        jmp     .next
.done:
        test    ecx, ecx
        jz      .invalid
        mov     byte [rdi], 0
        push    r15
        call    load_side
        pop     r15
        inc     r15
        clc
        ret
.invalid:
        stc
        ret

load_side:
        lea     rdi, [input_text]
        lea     rsi, [candidate]
        mov     edx, FILE_MAX
        call    load_bounded
        test    rax, rax
        js      .error
        mov     r13d, eax
        call    index_candidate
        jc      .error
        mov     r12d, eax
        cmp     r14d, 2
        je      .right
        lea     rdi, [data_a]
        lea     rdx, [lines_a]
        lea     r8, [path_a]
        mov     [count_a], r12d
        jmp     .copy
.right:
        lea     rdi, [data_b]
        lea     rdx, [lines_b]
        lea     r8, [path_b]
        mov     [count_b], r12d
.copy:
        mov     ecx, r13d
        lea     rsi, [candidate]
        rep movsb
        mov     rdi, rdx
        lea     rsi, [scan_lines]
        mov     ecx, r12d
        rep movsq
        lea     rsi, [input_text]
        mov     rdi, r8
        mov     ecx, PATH_MAX
        call    copy_bounded_text
        mov     qword [message], 0
        jmp     align_lines
.error:
        lea     rax, [too_large]
        mov     [message], rax
        ret

; EAX byte count. Publish the line index only after the whole file fits.
index_candidate:
        mov     r8d, eax
        lea     rsi, [candidate]
        lea     rdi, [scan_lines]
        xor     ecx, ecx
        xor     r9d, r9d
.line:
        cmp     ecx, r8d
        jae     .done
        cmp     r9d, LINE_MAX
        jae     .full
        mov     edx, ecx
        mov     [rdi], edx
.scan:
        mov     al, [rsi + rcx]
        cmp     al, 10
        je      .terminator
        cmp     al, 13
        je      .terminator
        inc     ecx
        cmp     ecx, r8d
        jb      .scan
        mov     eax, ecx
        jmp     .store
.terminator:
        mov     eax, ecx
        inc     ecx
        cmp     ecx, r8d
        jae     .store
        cmp     byte [rsi + rax], 13
        jne     .store
        cmp     byte [rsi + rcx], 10
        jne     .store
        inc     ecx
.store:
        sub     eax, edx
        mov     [rdi + 4], eax
        add     rdi, 8
        inc     r9d
        jmp     .line
.done:
        mov     eax, r9d
        clc
        ret
.full:
        stc
        ret

; EDI left line and ESI right line. Missing indices are -1.
same_line:
        xor     eax, eax
        cmp     edi, [count_a]
        jae     .out
        cmp     esi, [count_b]
        jae     .out
        lea     r8, [lines_a]
        lea     r9, [lines_b]
        mov     ecx, [r8 + rdi * 8 + 4]
        cmp     ecx, [r9 + rsi * 8 + 4]
        jne     .out
        mov     edx, [r8 + rdi * 8]
        mov     r9d, [r9 + rsi * 8]
        lea     rdi, [data_a]
        add     rdi, rdx
        lea     rsi, [data_b]
        add     rsi, r9
        test    ecx, ecx
        jz      .equal
        repe cmpsb
        jne     .out
.equal:
        mov     eax, 1
.out:
        ret

; Keep nearby insertions and deletions aligned, one change at a time.
align_lines:
        xor     r12d, r12d
        xor     r13d, r13d
        xor     r14d, r14d
.line:
        cmp     r12d, [count_a]
        jae     .only_right
        cmp     r13d, [count_b]
        jae     .only_left
        mov     edi, r12d
        mov     esi, r13d
        call    same_line
        test    eax, eax
        jnz     .both
        mov     ebx, 1
.look:
        lea     edi, [r12 + rbx]
        mov     esi, r13d
        call    same_line
        test    eax, eax
        jnz     .only_left
        mov     edi, r12d
        lea     esi, [r13 + rbx]
        call    same_line
        test    eax, eax
        jnz     .right_missing_left
        inc     ebx
        cmp     ebx, LOOKAHEAD
        jbe     .look
.both:
        mov     ecx, r12d
        mov     edx, r13d
        inc     r12d
        inc     r13d
        jmp     .put
.only_right:
        cmp     r13d, [count_b]
        jae     .done
.right_missing_left:
        mov     ecx, -1
        mov     edx, r13d
        inc     r13d
        jmp     .put
.only_left:
        mov     ecx, r12d
        mov     edx, -1
        inc     r12d
.put:
        lea     rax, [pairs]
        mov     [rax + r14 * 8], ecx
        mov     [rax + r14 * 8 + 4], edx
        inc     r14d
        jmp     .line
.done:
        mov     [pair_count], r14d
        mov     dword [cursor], 0
        mov     dword [page], 0
        ret

adjust_page:
        mov     eax, [cursor]
        cmp     eax, [page]
        jb      .set
        mov     edx, [page]
        add     edx, ROWS
        cmp     eax, edx
        jb      .out
        sub     eax, ROWS - 1
.set:
        mov     [page], eax
.out:
        ret

paint_diff:
        call    clear_canvas
        canvas_text 20, 14, COLOR_TITLE, heading
        canvas_box 16, 34, 608, 18, COLOR_PANEL
        canvas_box 16, 54, 608, 18, COLOR_PANEL
        canvas_text 24, 35, COLOR_MUTED, left_label
        canvas_text 24, 55, COLOR_MUTED, right_label
        canvas_text 112, 35, COLOR_TEXT, path_a
        canvas_text 112, 55, COLOR_TEXT, path_b
        canvas_box 318, ROW_Y - 5, 3, ROWS * ROW_H + 5, COLOR_PANEL
        mov     r12d, [page]
        mov     r13d, ROW_Y
.row:
        cmp     r12d, [pair_count]
        jae     .footer
        lea     rax, [pairs]
        mov     r14d, [rax + r12 * 8]
        mov     r15d, [rax + r12 * 8 + 4]
        mov     edi, r14d
        mov     esi, r15d
        call    same_line
        test    eax, eax
        jnz     .selected
        test    r14d, r14d
        js      .addition
        test    r15d, r15d
        js      .deletion
        canvas_box 14, r13d, 302, ROW_H, COLOR_CHANGED
        canvas_box 323, r13d, 302, ROW_H, COLOR_CHANGED
        jmp     .selected
.addition:
        canvas_box 323, r13d, 302, ROW_H, COLOR_GAINED
        jmp     .selected
.deletion:
        canvas_box 14, r13d, 302, ROW_H, COLOR_LOST
.selected:
        cmp     r12d, [cursor]
        jne     .draw
        canvas_box 6, r13d, 4, ROW_H, COLOR_TITLE
.draw:
        mov     ebx, 20
        mov     edi, r14d
        lea     r8, [lines_a]
        lea     r9, [data_a]
        call    draw_line
        mov     ebx, 328
        mov     edi, r15d
        lea     r8, [lines_b]
        lea     r9, [data_b]
        call    draw_line
        inc     r12d
        add     r13d, ROW_H
        cmp     r13d, ROW_Y + ROWS * ROW_H
        jb      .row
.footer:
        cmp     byte [prompt], 0
        jne     .prompt
        mov     rcx, [message]
        test    rcx, rcx
        jne     .status
        lea     rcx, [controls]
.status:
        mov     edi, 20
        mov     esi, 299
        mov     edx, COLOR_MUTED
        call    draw_text
        jmp     .present
.prompt:
        canvas_box 16, 261, 608, 53, COLOR_PANEL
        canvas_text 24, 267, COLOR_TITLE, path_prompt
        canvas_text 24, 289, COLOR_TEXT, input_text
.present:
        jmp     present_canvas

; EDI line index, EBX column x, R8 the index and R9 the corresponding bytes.
draw_line:
        test    edi, edi
        js      .out
        mov     r10d, [r8 + rdi * 8]
        add     r10, r9
        mov     r11d, [r8 + rdi * 8 + 4]
        mov     eax, COLS
        cmp     r11d, eax
        cmova   r11d, eax
        lea     eax, [rdi + 1]
        lea     rdi, [number]
        call    format_decimal
        canvas_text ebx, r13d, COLOR_MUTED, number
        lea     rdi, [line_text]
        mov     rsi, r10
        mov     ecx, r11d
        test    ecx, ecx
        jz      .terminate
.next:
        lodsb
        lea     edx, [rax - 32]
        cmp     dl, 94
        jbe     .copy
        mov     al, '.'
.copy:
        stosb
        loop    .next
.terminate:
        mov     byte [rdi], 0
        lea     eax, [rbx + 38]
        canvas_text eax, r13d, COLOR_TEXT, line_text
.out:
        ret

heading     db 'Diff Tool', 0
left_label  db 'Left F3', 0
right_label db 'Right F4', 0
controls    db 'Arrows / Page keys scroll. F7 next / F8 previous difference.', 0
path_prompt db 'File path. Enter opens, Esc cancels.', 0
too_large   db 'Cannot open file, or exceeds 128 KiB / 4096 lines.', 0
include '../common/fileio.inc'
include '../common/canvas.inc'
