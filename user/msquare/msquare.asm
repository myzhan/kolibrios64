; Magical square (2010, staper). Entries survive changes of board size.
WINDOW_CLIENT_WIDTH = 400
WINDOW_CLIENT_HEIGHT = 400
DEMO_X = 100
DEMO_Y = 100
include '../common/rgb-demo.inc'
MAX_SIDE = 10
virtual at RGB_DATA_END
cells rb MAX_SIDE*MAX_SIDE
size_n rd 1
column rd 1
row rd 1
pending rd 1
row_sum rd MAX_SIDE
col_sum rd MAX_SIDE
number_buf rb 8
end virtual

main:
        set_native_caption caption
        mov     dword [size_n], 3
.draw:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        sub     ecx, 4
        cmp     ecx, 78
        jae     .wait
        shr     eax, 16
        sub     eax, 4
        cmp     eax, 13
        jb      .clear
        jmp     .wait
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .wait
        cmp     dl, 1
        je      quit
        cmp     al, 'x'
        je      .clear
        cmp     al, 'X'
        je      .clear
        cmp     al, '+'
        je      .grow
        cmp     al, '='
        je      .grow
        cmp     al, '-'
        je      .shrink
        lea     rdi, [column]
        cmp     dl, 0x4b
        je      .previous
        cmp     dl, 0x4d
        je      .next
        lea     rdi, [row]
        cmp     dl, 0x48
        je      .previous
        cmp     dl, 0x50
        je      .next
        sub     al, '0'
        cmp     al, 9
        ja      .wait
        movzx   eax, al
        imul    edx, [row], MAX_SIDE
        add     edx, [column]
        lea     rdi, [cells]
        cmp     dword [pending], 0
        je      .digit
        movzx   ecx, byte [rdi+rdx]
        imul    ecx, 10
        add     eax, ecx
.digit:
        mov     [rdi+rdx], al
        xor     dword [pending], 1
        jmp     .draw
.previous:
        dec     dword [rdi]
        jns     .moved
        mov     eax, [size_n]
        dec     eax
        mov     [rdi], eax
        jmp     .moved
.next:
        inc     dword [rdi]
        mov     eax, [size_n]
        cmp     [rdi], eax
        jb      .moved
        mov     dword [rdi], 0
.moved:
        mov     dword [pending], 0
        jmp     .draw
.grow:
        cmp     dword [size_n], MAX_SIDE
        jae     .wait
        inc     dword [size_n]
        jmp     .moved
.shrink:
        cmp     dword [size_n], 2
        jbe     .wait
        dec     dword [size_n]
        mov     eax, [size_n]
        dec     eax
        cmp     [column], eax
        jbe     .row
        mov     [column], eax
.row:
        cmp     [row], eax
        jbe     .moved
        mov     [row], eax
        jmp     .moved
.clear:
        lea     rdi, [cells]
        mov     ecx, MAX_SIDE*MAX_SIDE
        xor     eax, eax
        rep     stosb
        jmp     .moved

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_box 4,4,78,13,0xbbbbbb
        lea     r8, [frame+7*STRIDE+8*4]
        lea     rsi, [clear_msg]
        xor     ebx, ebx
        call    draw_text6
        lea     r8, [frame+7*STRIDE+105*4]
        lea     rsi, [size_msg]
        call    draw_text6
        mov     eax, [size_n]
        lea     rdi, [number_buf]
        call    format_decimal
        canvas_text 205,5,0,number_buf
        lea     rdi, [row_sum]
        mov     ecx, MAX_SIDE*2
        xor     eax, eax
        rep     stosd
        imul    ebx, [size_n], 30
        inc     ebx
        mov     edi, 40
        mov     esi, 50
        mov     edx, ebx
        mov     r8d, ebx
        mov     ecx, 0xb0b0b0
        call    fill_box
        xor     r12d, r12d
.row:
        xor     r13d, r13d
.cell:
        imul    edi, r13d, 30
        add     edi, 41
        imul    esi, r12d, 30
        add     esi, 51
        mov     r14d, edi
        mov     r15d, esi
        mov     ecx, 0xffffff
        cmp     r12d, [row]
        jne     .box
        cmp     r13d, [column]
        mov     eax, 0xdddddd
        cmove   ecx, eax
.box:
        mov     edx, 29
        mov     r8d, 29
        call    fill_box
        imul    eax, r12d, MAX_SIDE
        add     eax, r13d
        lea     rdi, [cells]
        movzx   eax, byte [rdi+rax]
        test    eax, eax
        jz      .skip
        lea     rdi, [row_sum]
        add     [rdi+r12*4], eax
        lea     rdi, [col_sum]
        add     [rdi+r13*4], eax
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        push    rdx
        add     r14d, 6
        add     r15d, 7
        test    eax, eax
        jz      .ones
        call    digit
.ones:
        pop     rax
        add     r14d, 8
        call    digit
.skip:
        inc     r13d
        cmp     r13d, [size_n]
        jb      .cell
        inc     r12d
        cmp     r12d, [size_n]
        jb      .row
        xor     r12d, r12d
.totals:
        lea     rdi, [row_sum]
        mov     eax, [rdi+r12*4]
        call    sum_string
        imul    r13d, r12d, 30
        add     r13d, 60
        mov     edi, 10
        mov     esi, r13d
        call    draw_sum
        imul    edi, [size_n], 30
        add     edi, 50
        mov     esi, r13d
        call    draw_sum
        lea     rdi, [col_sum]
        mov     eax, [rdi+r12*4]
        call    sum_string
        imul    r13d, r12d, 30
        add     r13d, 45
        mov     edi, r13d
        mov     esi, 30
        call    draw_sum
        mov     edi, r13d
        imul    esi, [size_n], 30
        add     esi, 65
        call    draw_sum
        inc     r12d
        cmp     r12d, [size_n]
        jb      .totals
        jmp     present_canvas

sum_string:
        lea     rdi, [number_buf+3]
        mov     byte [rdi], 0
        mov     ecx, 3
        mov     esi, 10
.loop:
        xor     edx, edx
        div     esi
        add     dl, '0'
        dec     rdi
        mov     [rdi], dl
        loop    .loop
        ret

draw_sum:
        lea     rcx, [number_buf]
        mov     edx, 0x083459
        jmp     draw_text

; Stock 1-bit 8x16 MSquare.fnt, high bit at the left of each scanline.
digit:
        shl     eax, 4
        lea     rsi, [glyphs]
        add     rsi, rax
        imul    edi, r15d, STRIDE
        lea     rdx, [frame]
        add     rdi, rdx
        lea     rdi, [rdi+r14*4]
        mov     ecx, 16
.row:
        lodsb
        xor     edx, edx
.bit:
        shl     al, 1
        jnc     .blank
        mov     dword [rdi+rdx*4], 0
.blank:
        inc     edx
        cmp     edx, 8
        jb      .bit
        add     rdi, STRIDE
        loop    .row
        ret

include '../common/text6.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
glyphs file 'digits.fnt'
caption db 'Magical square'
.end:
clear_msg db 'Clear (x)',0
size_msg db 'Difficult (+/-)',0
