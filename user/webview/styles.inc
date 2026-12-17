include 'css.inc'

include 'list-layout.inc'

layout_quote:
        mov     eax,'"'
        jmp     emit_character

layout_rule:
        call    block_break
        mov     eax,11                 ; two five-pixel insets and one pixel of ink
        call    float_room
        lea     rsi,[attr_color]
        call    attribute
        jc      .default
        call    read_color
        jnc     .record
.default:
        mov     eax,0x777777
.record:
        mov     r8d,[total_glyphs]
        cmp     r8d,RECORD_MAX
        jae     .out
        mov     r9d,[line_right]
        sub     r9d,[line_left]
        sub     r9d,10
        jle     .out
        imul    edx,r8d,RECORD_SIZE
        add     rdx,[records]
        mov     ecx,[line_left]
        add     ecx,5
        mov     [rdx],cx
        mov     word [rdx+2],HTML_RULE_GLYPH
        mov     ecx,[layout_y]
        mov     [rdx+4],ecx
        mov     [rdx+8],eax
        mov     eax,[line_right]
        mov     [layout_x],eax
        mov     [rdx+12],r9d
        mov     dword [rdx+16],0
        inc     dword [total_glyphs]
        jmp     newline
.out:
        ret
