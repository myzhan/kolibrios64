include '../common/cjk16-range.inc'
; EAX, EDX and the record cursor stay live during link and selection tests.
; R8D in = style, R8D/R9D out = advance and line height.
page_font_size:
        test    r8b,STYLE_SMALL
        jnz     .classic
        test    r8b,STYLE_BIG
        jnz     .big
        test    r8b,STYLE_MEDIUM
        jnz     .medium
        cmp     byte [font_compact],0
        je      .normal
.classic:
        mov     r8d,6
        mov     r9d,14
        ret
.big:
        cmp     byte [font_compact],0
        jne     .double_classic
        mov     r8d,16
        mov     r9d,32
        ret
.medium:
        cmp     byte [font_compact],0
        jne     .normal
.double_classic:
        mov     r8d,12
        mov     r9d,22
        ret
.normal:
        mov     r8d,8
        mov     r9d,19
        ret

glyph_cell_size:
        movzx   r8d,word [rbx+2]
        sub     r8d,0xf000
        cmp     r8d,75
        jae     .text
        mov     r8d,18
        mov     r9d,22
        ret
.text:
        movzx   r8d,byte [rbx+16]
        jmp     page_font_size
