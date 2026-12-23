; Graph 0.4. Read the original bounds + point-pairs or "=expression" format.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 592
WINDOW_CLIENT_HEIGHT = 442
include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/fileio.inc'
PLOT_L = 10
PLOT_R = CLIENT_W-20
PLOT_T = 20
PLOT_B = CLIENT_H-70
EDIT_Y = CLIENT_H-50
if defined TCC_GRAPH
PATH_MAX = 255
EDIT_WIDTH = 200
SERIES_MAX = 128
else
PATH_MAX = 127
EDIT_WIDTH = CLIENT_W-172
SERIES_MAX = 1
end if
PATH_COLUMNS = (EDIT_WIDTH-8)/8
FILE_MAX = 128*1024
POINT_MAX = 16384
OPS_MAX = 2048
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
input rb FILE_MAX+1
path rb PATH_MAX+1
path_len rd 1
path_cursor rd 1
path_left rd 1
path_view rb PATH_COLUMNS+1
replace_path rd 1
title_buf rb 64
note rq 1
bounds rq 4
xmin = bounds
xmax = bounds+8
ymin = bounds+16
ymax = bounds+24
xrange rq 1
yrange rq 1
xs rq 1
ys rq 1
points rq 2*POINT_MAX
num_points rd 1
ops rb OPS_MAX*16
num_ops rd 1
eval_stack rq OPS_MAX
expr_ptr rq 1
file_end rq 1
line_depth rd 1
plot_kind rd 1
sample_x rq 1
samples rd (PLOT_R-PLOT_L+1)*SERIES_MAX
if defined TCC_GRAPH
series_count rd 1
series_end rq 1
end if
point_idx rd 1
last_x rd 1
last_y rd 1
have_last rd 1
axis_x rd 1
axis_y rd 1
tick_delta rq 1
tick_val rq 1
tick_end rq 1
major_delta rq 1
label_buf rb 48
assert $ <= 0x1007fc000
end virtual
start:
        cld
        mov     rsi, rdi
        lea     rdi, [path]
        mov     ecx, PATH_MAX
        call    copy_bounded_text
        mov     [path_len], eax
        mov     [path_cursor], eax
        set_native_caption caption
        mov     eax, SYS_SYSTEM
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 100 or (80 shl 16)
        xor     r10d, r10d
        syscall
        test    rax, rax
        jnz     quit
        lea     rax, [empty_text]
        mov     [note], rax
        cmp     dword [path_len], 0
        je      .draw
if defined TCC_GRAPH
        cmp     word [path], '-h'
        jne     .long
        cmp     byte [path+2], 0
        je      show_help
.long:
        cmp     dword [path], '--he'
        jne     .load
        cmp     word [path+4], 'lp'
        jne     .load
        cmp     byte [path+6], 0
        je      show_help
end if
.load:
        lea     rdi, [path]
        lea     rsi, [input]
        mov     edx, FILE_MAX
        call    load_bounded
        mov     dword [plot_kind], 0
        mov     dword [replace_path], 1
        test    rax, rax
        js      .io
        lea     rsi, [input]
        lea     rdi, [rsi+rax]
        mov     byte [rdi], 0
        mov     [file_end], rdi
        call    load_plot
        jc      .syntax
if ~ defined TCC_GRAPH
        call    sample_plot
end if
        mov     qword [note], 0
        lea     rsi, [title_buf]
        mov     dword [rsi], 'Grap'
        mov     dword [rsi+4], 'h - '
        lea     rdi, [rsi+8]
        lea     rsi, [path]
        mov     ecx, 55
        call    copy_bounded_text
if defined TCC_GRAPH
        call    append_details
end if
        lea     edx, [rax+8]
        lea     rsi, [title_buf]
        mov     edi, SYSTEM_WINDOW_TITLE
        mov     eax, SYS_SYSTEM
        syscall
        jmp     .draw
.io:
        lea     rax, [io_error]
        jmp     .error
.syntax:
if defined TCC_GRAPH
        call    syntax_location
else
        lea     rax, [syntax_error]
end if
.error:
        mov     [note], rax
if defined TCC_GRAPH
        mov     dword [plot_kind], 0
        set_native_caption caption
end if
.draw:
        call    paint
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        shr     eax, 16
        sub     eax, EDIT_Y
        cmp     eax, 21
        jae     .wait
        lea     eax, [rcx-CLIENT_W+70]
        cmp     eax, 50
        jb      .edit
        sub     ecx, 92
        cmp     ecx, EDIT_WIDTH
        jae     .wait
        ; Four pixels between the border and the first character. Round
        ; the click to the nearest insertion boundary.
        shr     ecx, 3
        add     ecx, [path_left]
        cmp     ecx, [path_len]
        cmova   ecx, [path_len]
        jmp     .position
.edit:
        cmp     byte [path], 0
        je      .wait
        mov     eax, 10
        xor     edi, edi
        lea     rsi, [editor]
        lea     rdx, [path]
        syscall
        test    rax, rax
        js      .io
        jmp     .wait
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .wait
        cmp     dl, 1
        je      quit
        cmp     al, 13
        je      .load
        cmp     dl, 0x3f
        je      .load
        mov     ecx, [path_cursor]
        cmp     dl, 0x47
        je      .home
        cmp     dl, 0x4f
        je      .end
        cmp     dl, 0x4b
        je      .left
        cmp     dl, 0x4d
        je      .right
        cmp     dl, 0x53
        je      .delete
        cmp     al, 8
        je      .change
        cmp     al, 32
        jb      .wait
        cmp     al, 127
        jae     .wait
.change:
        cmp     dword [replace_path], 0
        je      .insert
        xor     ecx, ecx
        mov     [path_len], ecx
        mov     byte [path], 0
.insert:
        cmp     al, 8
        jne     .letter
        test    ecx, ecx
        jz      .position
        dec     ecx
.delete:
        cmp     ecx, [path_len]
        jae     .position
        lea     rdi, [path]
        add     rdi, rcx
        lea     rsi, [rdi+1]
        mov     edx, ecx
        mov     ecx, [path_len]
        sub     ecx, edx
        rep movsb
        dec     dword [path_len]
        mov     ecx, edx
        jmp     .position
.letter:
        mov     edx, [path_len]
        cmp     edx, PATH_MAX
        jae     .position
        lea     rsi, [path]
        add     rsi, rdx
        lea     rdi, [rsi+1]
        mov     r8d, ecx
        lea     ecx, [rdx+1]
        sub     ecx, r8d
        std
        rep movsb
        cld
        mov     [rdi], al
        inc     dword [path_len]
        lea     ecx, [r8+1]
        jmp     .position
.home:
        xor     ecx, ecx
        jmp     .position
.end:
        mov     ecx, [path_len]
        jmp     .position
.left:
        test    ecx, ecx
        jz      .position
        dec     ecx
        jmp     .position
.right:
        cmp     ecx, [path_len]
        jae     .position
        inc     ecx
.position:
        mov     [path_cursor], ecx
        mov     dword [replace_path], 0
        jmp     .draw
quit:
        xor     eax, eax
        syscall

load_plot:
        mov     dword [num_ops], 0
        mov     dword [num_points], 0
        mov     dword [line_depth], 0
        lea     r12, [bounds]
        mov     r13d, 4
.bounds:
        call    read_coordinate
        jc      .bad
        movsd   [r12], xmm0
        add     r12, 8
        dec     r13d
        jnz     .bounds
        movsd   xmm0, [xmax]
        subsd   xmm0, [xmin]
        call    positive_extent
        jc      .bad
        movsd   [xrange], xmm0
        movsd   xmm1, [pixels_x]
        divsd   xmm1, xmm0
        movsd   [xs], xmm1
        movsd   xmm0, [ymax]
        subsd   xmm0, [ymin]
        call    positive_extent
        jc      .bad
        movsd   [yrange], xmm0
        movsd   xmm1, [pixels_y]
        divsd   xmm1, xmm0
        movsd   [ys], xmm1
if defined TCC_GRAPH
        jmp     load_series
.bad:
        stc
        ret
read_series:
end if
        call    skip_space
        cmp     byte [rsi], '='
        je      .formula
        lea     r12, [points]
.pair:
        cmp     rsi, [file_end]
        jae     .table
        cmp     dword [num_points], POINT_MAX
        jae     .bad
        call    read_coordinate
        jc      .bad
if ~ defined TCC_GRAPH
        cmp     dword [num_points], 0
        je      .x
        ucomisd xmm0, [r12-16]
        jbe     .bad
.x:
end if
        movsd   [r12], xmm0
        call    read_coordinate
        jc      .bad
        movsd   [r12+8], xmm0
        add     r12, 16
        inc     dword [num_points]
        call    skip_space
        jmp     .pair
.table:
        cmp     dword [num_points], 0
        je      .bad
if defined TCC_GRAPH
        call    sort_points
end if
        mov     dword [plot_kind], 1
        clc
        ret
.formula:
        inc     rsi
        mov     [expr_ptr], rsi
        xor     edi, edi
        call    parse_expr
        jc      .bad
        call    skip_space
        cmp     rsi, [file_end]
        jne     .bad
        mov     dword [plot_kind], 2
        clc
        ret
.bad:
        stc
        ret

positive_extent:
        ; Finite positive scale with room for pixel conversion in both directions.
        ucomisd xmm0, [min_extent]
        jb      load_plot.bad
        ucomisd xmm0, [max_extent]
        ja      load_plot.bad
        clc
        ret

read_coordinate:
        call    skip_space
        xor     r10d, r10d
        cmp     byte [rsi], '-'
        jne     .unsigned
        inc     rsi
        inc     r10d
.unsigned:
        call    decimal_value
        jc      .out
        test    r10d, r10d
        jz      .end
        xorpd   xmm1, xmm1
        subsd   xmm1, xmm0
        movapd  xmm0, xmm1
.end:
        cmp     rsi, [file_end]
        jae     .ok
if defined TCC_GRAPH
        cmp     byte [rsi], ';'
        je      .ok
end if
        cmp     byte [rsi], 32
        ja      load_plot.bad
.ok:
        clc
.out:
        ret

skip_space:
        cmp     rsi, [file_end]
        jae     .done
        cmp     byte [rsi], 32
        ja      .done
        inc     rsi
        jmp     skip_space
.done:
        ret

; Unsigned decimal, dot or comma separator, at least one digit.
decimal_value:
        xorpd   xmm0, xmm0
        movsd   xmm1, [one]
        xor     ecx, ecx
.next:
        movzx   eax, byte [rsi]
        cmp     al, '.'
        je      .dot
        cmp     al, ','
        je      .dot
        sub     eax, '0'
        cmp     eax, 9
        ja      .end
        or      ecx, 1
        cvtsi2sd xmm2, eax
        test    cl, 2
        jnz     .fraction
        mulsd   xmm0, [ten]
        jmp     .add
.fraction:
        mulsd   xmm1, [tenth]
        mulsd   xmm2, xmm1
.add:
        addsd   xmm0, xmm2
        inc     rsi
        jmp     .next
.dot:
        test    cl, 2
        jnz     load_plot.bad
        or      ecx, 2
        inc     rsi
        jmp     .next
.end:
        test    cl, 1
        jz      load_plot.bad
        ucomisd xmm0, [max_extent]
        ja      load_plot.bad
        clc
        ret

include '../common/canvas.inc'
include '../common/text6.inc'
include 'expression.inc'
include 'plot.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
caption db 'Graph'
.end:
if defined TCC_GRAPH
io_error db "Couldn't open file.",0
else
io_error db 'Cannot open file.',0
syntax_error db 'Invalid graph bounds, coordinate or expression.',0
end if
empty_text db 'No function loaded. Type file name and press Enter.',0
filename_label db 'Filename:',0
edit_label db 'Edit',0
if defined TCC_GRAPH
editor db '/SYS/DEVELOP/CEDIT',0
include 'series.inc'
else
editor db '/PROGRAMS/TINYPAD.BIN',0
end if
align 8
one dq 1.0
ten dq 10.0
tenth dq 0.1
min_extent dq 1.0e-200
max_extent dq 1.0e200
pixels_x dq PLOT_R-PLOT_L+0.0
pixels_y dq PLOT_B-PLOT_T+0.0
