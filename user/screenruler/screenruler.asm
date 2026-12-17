; Native port of the ScreenRuler desktop measuring tool.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

SAMPLE_W = 48
SAMPLE_H = 30
ZOOM = 4
WINDOW_CLIENT_WIDTH = 201
WINDOW_CLIENT_HEIGHT = 248
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
sample      rd SAMPLE_W * SAMPLE_H
screen_w    rd 1
screen_h    rd 1
mouse_x     rd 1
mouse_y     rd 1
first_x     rd 1
first_y     rd 1
left_pad    rd 1
top_pad     rd 1
right_col   rd 1
bottom_row  rd 1
line        rb 32
end virtual

start:
        cld
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 100 or (100 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
refresh:
        mov     edi, SYSTEM_SCREEN_INFO
        mov     eax, SYS_SYSTEM
        syscall
        movzx   edx, ax
        mov     [screen_w], edx
        shr     eax, 16
        mov     [screen_h], eax
        call    read_pointer
        call    read_sample
        call    clear_canvas
        call    draw_zoom
        call    draw_measurements
        call    present_canvas
.wait:
        mov     edi, EVENT_KEY
        mov     esi, 20
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      refresh
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      exit
        cmp     edx, 0x39
        jne     .wait
        call    read_pointer
        mov     eax, [mouse_x]
        mov     [first_x], eax
        mov     eax, [mouse_y]
        mov     [first_y], eax
        jmp     refresh

exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

read_pointer:
        mov     edi, SYSTEM_SCREEN_POINTER
        mov     eax, SYS_SYSTEM
        syscall
        movzx   ecx, ax
        mov     [mouse_x], ecx
        shr     eax, 16
        mov     [mouse_y], eax
        ret

; Read the intersection of the centered sample with the logical screen.
; Clipping leaves black padding at the same offset as the missing pixels.
read_sample:
        mov     eax, [mouse_x]
        mov     ecx, [screen_w]
        mov     edx, SAMPLE_W
        call    clip_axis
        mov     [left_pad], edx
        mov     [right_col], r8d
        mov     r12d, eax
        mov     r13d, r8d
        sub     r13d, edx
        mov     eax, [mouse_y]
        mov     ecx, [screen_h]
        mov     edx, SAMPLE_H
        call    clip_axis
        mov     [top_pad], edx
        mov     [bottom_row], r8d
        sub     r8d, edx
        mov     edx, eax
        shl     edx, 16
        or      edx, r12d
        mov     r12d, r8d
        imul    r12d, r13d
        shl     r12d, 2
        shl     r8d, 16
        or      r8d, r13d
        mov     r10d, r8d
        lea     rsi, [sample]
        mov     edi, SYSTEM_SCREEN_READ_CLEAN
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, r12d
        je      .out
        mov     dword [right_col], 0
.out:
        ret

; EAX center, ECX screen extent, EDX sample extent. Return screen start
; in EAX and exclusive sample interval [EDX, R8D).
clip_axis:
        mov     r8d, edx
        shr     edx, 1
        sub     eax, edx
        sub     ecx, eax
        cmp     r8d, ecx
        cmova   r8d, ecx
        xor     edx, edx
        test    eax, eax
        jns     .out
        neg     eax
        mov     edx, eax
        xor     eax, eax
.out:
        ret

draw_zoom:
        lea     r15, [sample]
        xor     r12d, r12d
.row:
        xor     r13d, r13d
.pixel:
        xor     ecx, ecx
        cmp     r12d, [top_pad]
        jb      .draw
        cmp     r12d, [bottom_row]
        jae     .draw
        cmp     r13d, [left_pad]
        jb      .draw
        cmp     r13d, [right_col]
        jae     .draw
        mov     ecx, [r15]
        add     r15, 4
        mov     eax, r12d
        sub     eax, SAMPLE_H / 2 - 1
        test    eax, not 2
        jnz     .draw
        mov     eax, r13d
        sub     eax, SAMPLE_W / 2 - 1
        test    eax, not 2
        jnz     .draw
        xor     ecx, ecx
.draw:
        lea     edi, [r13 * ZOOM]
        lea     esi, [r12 * ZOOM]
        mov     edx, ZOOM
        mov     r8d, ZOOM
        call    fill_box
        inc     r13d
        cmp     r13d, SAMPLE_W
        jb      .pixel
        inc     r12d
        cmp     r12d, SAMPLE_H
        jb      .row
        ret

draw_measurements:
        lea     rsi, [first_label]
        mov     eax, [first_x]
        mov     r12d, [first_y]
        call    coordinates
        canvas_text 8, 124, COLOR_TEXT, line
        lea     rsi, [second_label]
        mov     eax, [mouse_x]
        mov     r12d, [mouse_y]
        call    coordinates
        canvas_text 8, 144, COLOR_TEXT, line

        mov     r12d, [mouse_x]
        sub     r12d, [first_x]
        mov     eax, r12d
        neg     eax
        cmovs   eax, r12d
        lea     rsi, [dx_label]
        call    measurement
        canvas_text 8, 164, COLOR_TEXT, line
        mov     r13d, [mouse_y]
        sub     r13d, [first_y]
        mov     eax, r13d
        neg     eax
        cmovs   eax, r13d
        lea     rsi, [dy_label]
        call    measurement
        canvas_text 8, 184, COLOR_TEXT, line
        imul    r12d, r12d
        imul    r13d, r13d
        add     r12d, r13d
        cvtsi2sd xmm0, r12d
        sqrtsd  xmm0, xmm0
        cvtsd2si eax, xmm0
        lea     rsi, [diagonal_label]
        call    measurement
        canvas_text 8, 204, COLOR_TEXT, line
        canvas_text 8, 224, COLOR_MUTED, hint
        ret

coordinates:
        call    begin_line
        mov     word [rdi - 1], ', '
        inc     rdi
        mov     eax, r12d
        call    format_decimal
        jmp     end_line
measurement:
        call    begin_line
end_line:
        mov     word [rdi - 1], ')'
        ret

begin_line:
        lea     rdi, [line]
        mov     edx, eax
.prefix:
        lodsb
        stosb
        test    al, al
        jnz     .prefix
        dec     rdi
        mov     eax, edx
        jmp     format_decimal

caption db 'Ruler'
.end:
first_label db 'Pixel 1 (', 0
second_label db 'Pixel 2 (', 0
dx_label db 'Distance x (', 0
dy_label db 'Distance y (', 0
diagonal_label db 'Diagonal (', 0
hint db 'Press Space', 0
include '../common/canvas.inc'
