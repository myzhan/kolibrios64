; SPDX-License-Identifier: NOASSERTION
; Native port of programs/develop/str_double/str_double.asm.
WINDOW_CLIENT_WIDTH = 300
WINDOW_CLIENT_HEIGHT = 151
DEMO_X = 200
DEMO_Y = 200
include '../common/rgb-demo.inc'
include '../common/text6.inc'
include '../common/line-edit.inc'

virtual at RGB_DATA_END
bits rq 1
input_len rd 1
cursor rd 1
first_col rd 1
select_all rb 1
mode rb 1
invalid rb 1
input rb 33
decimal_text rb 33
digits rb 9
view rb 30
end virtual

macro label6 x,y,s
        lea     rsi, [s]
        lea     r8, [frame+(y)*STRIDE+(x)*4]
        xor     ebx, ebx
        call    draw_text6
end macro

main:
        set_native_caption title
        mov     byte [mode], 0
        mov     byte [invalid], 0
        lea     rsi, [input]
        mov     byte [rsi], 0
        call    field_from_string
.paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xddd7cf
        label6 15,6,binstr
        label6 15,34,decstr
        label6 15,48,hexstr
        label6 15,126,numstr
        label6 30,66,opt1
        label6 30,82,opt2
        label6 30,98,opt3
        canvas_box 15,113,270,1,0x85817a
        canvas_box 247,121,39,16,0x877e74
        canvas_box 248,122,37,14,0xf7f1e9
        label6 260,125,okstr
        mov     r12d, 0
.options:
        imul    r13d, r12d, 16
        add     r13d, 65
        canvas_box 15,r13d,10,11,0x807870
        inc     r13d
        canvas_box 16,r13d,8,9,0xffffff
        cmp     [mode], r12b
        jne     .next_option
        add     r13d, 2
        canvas_box 18,r13d,4,5,0x0080ff
.next_option:
        inc     r12d
        cmp     r12d, 3
        jb      .options
        cmp     byte [invalid], 0
        je      .valid
        label6 72,34,bad_number
        jmp     .field
.valid:
        label6 72,34,decimal_text
        mov     r14d, 4
        cmp     byte [mode], 1
        jne     .show
        mov     r14d, 8
.show:
        xor     r12d, r12d
.byte:
        lea     rax, [bits]
        movzx   edx, byte [rax+r12]
        mov     ecx, 8
        lea     rdi, [digits]
.binary:
        shl     dl, 1
        mov     al, '0'
        adc     al, 0
        stosb
        loop    .binary
        mov     byte [rdi], 0
        mov     eax, r12d
        and     eax, 3
        imul    eax, -56*4
        lea     r8, [frame + 20*STRIDE + 240*4]
        cdqe
        add     r8, rax
        cmp     r12d, 4
        jb      .low
        sub     r8, 14*STRIDE
.low:
        lea     rsi, [digits]
        xor     ebx, ebx
        call    draw_text6
        inc     r12d
        cmp     r12d, r14d
        jb      .byte
        xor     r12d, r12d
.word:
        lea     rax, [bits]
        mov     edx, [rax+r12]
        mov     ecx, 8
        lea     rdi, [digits]
        lea     rsi, [alphabet]
.hex:
        rol     edx, 4
        mov     eax, edx
        and     eax, 15
        mov     al, [rsi+rax]
        stosb
        loop    .hex
        lea     rsi, [digits]
        lea     r8, [frame+48*STRIDE+240*4]
        test    r12d, r12d
        jz      .hex_low
        sub     r8, 55*4
.hex_low:
        xor     ebx, ebx
        call    draw_text6
        add     r12d, 4
        cmp     r12d, r14d
        jb      .word
.field:
        canvas_box 59,122,182,16,0x0080ff
        canvas_box 60,123,180,14,0xffffff
        mov     eax, [cursor]
        mov     ecx, [first_col]
        cmp     eax, ecx
        cmovb   ecx, eax
        mov     edx, eax
        sub     edx, ecx
        cmp     edx, 29
        jbe     .visible
        lea     ecx, [rax-29]
.visible:
        mov     [first_col], ecx
        lea     rsi, [input]
        add     rsi, rcx
        lea     rdi, [view]
        mov     ecx, 29
        rep     movsb
        mov     byte [rdi], 0
        label6 62,126,view
        mov     eax, [cursor]
        sub     eax, [first_col]
        imul    eax, 6
        add     eax, 62
        canvas_box eax,124,1,12,0x000000
        call    present_canvas
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY or EVENT_POINTER
        mov     rsi, EVENT_FOREVER
        syscall
        test    eax, EVENT_POINTER
        jnz     .click
        test    eax, EVENT_KEY
        jz      .wait
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .wait
        cmp     dl, 1
        je      quit
        cmp     dl, 0x1c
        je      .convert
        cmp     dl, 0x48
        je      .up
        cmp     dl, 0x50
        je      .down
        cmp     dl, 0x0f
        je      .down
        lea     rdi, [input]
        mov     r9d, 32
        call    line_edit_key
        jmp     .paint
.up:
        movzx   eax, byte [mode]
        add     eax, 2
        jmp     .cycle
.down:
        movzx   eax, byte [mode]
        inc     eax
.cycle:
        cmp     eax, 3
        jb      .choose
        sub     eax, 3
        jmp     .choose
.click:
        mov     eax, SYS_POLL
        mov     edi, POLL_CLIENT
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        shr     eax, 16
        sub     eax, 63
        cmp     eax, 48
        jae     .controls
        sub     ecx, 12
        cmp     ecx, 156
        jae     .wait
        shr     eax, 4
.choose:
        mov     [mode], al
        cmp     dword [input_len], 0
        jne     .convert
        mov     byte [invalid], 0
        mov     qword [bits], 0
        mov     byte [decimal_text], 0
        jmp     .paint
.controls:
        sub     eax, 58
        cmp     eax, 17
        jae     .wait
        cmp     ecx, 247
        jb      .position
        cmp     ecx, 286
        jb      .convert
        jmp     .wait
.position:
        sub     ecx, 59
        cmp     ecx, 182
        jae     .wait
        mov     eax, ecx
        xor     edx, edx
        mov     ecx, 6
        div     ecx
        add     eax, [first_col]
        cmp     eax, [input_len]
        cmova   eax, [input_len]
        mov     [cursor], eax
        mov     byte [select_all], 0
        jmp     .paint
.convert:
        lea     rdi, [input]
        movzx   esi, byte [mode]
        lea     rdx, [bits]
        lea     rcx, [decimal_text]
        call    convert
        mov     [invalid], al
        jmp     .paint

include 'convert.inc'
font6 file '../charsets/fonts/cp866-6x9.raw'
title db 'string to double 03.01.21'
.end:
hexstr db 'hex:',0
decstr db 'dec:',0
binstr db 'bin:',0
numstr db 'Number:',0
okstr db 'Ok',0
opt1 db 'str(dec) -> float',0
opt2 db 'str(dec) -> double',0
opt3 db 'float(dec,hex) -> str',0
alphabet db '0123456789ABCDEF'
bad_number db 'Invalid number or too many digits',0
