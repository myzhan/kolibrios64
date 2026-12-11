if defined TEXT_CELL_ATTRIBUTES
; As draw_text, with R8 pointing to two palette indices per character.
draw_styled_text:
        push    rbx
        mov     rbx,r8
        jmp     draw_text.init
end if

; Draw a clipped sequence of 8x16 glyphs, leaving the background intact.
; edi = x, esi = y, edx = color, rcx = terminated string.
draw_text:
if defined TEXT_CELL_ATTRIBUTES
        push    rbx
        xor     ebx,ebx
.init:
end if
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r12, rcx
        mov     r14d, edx
        mov     r15d, CLIENT_W
        sub     r15d, edi
        shr     r15d, 3
        imul    esi, STRIDE
        lea     r13, [frame]
        add     r13, rsi
        lea     r13, [r13 + rdi*4]
.glyph:
        test    r15d, r15d
        jz      .done
        movzx   eax, byte [r12]
        test    al, al
        jz      .done
if defined TEXT_CP866
        cmp     al, 0x80
        jb      .ascii
        shl     eax, 4
        lea     rsi, [text_cp866_font - 128 * 16]
        add     rsi, rax
        jmp     .draw_glyph
.ascii:
end if
if defined TEXT_CYRILLIC_UTF8 | defined TEXT_UNICODE_UTF8
        cmp     al, 0x80
        jae     .utf8
end if
        cmp     al, 0x20
        jb      .unknown
        cmp     al, 0x7E
        jbe     .font
.unknown:
        mov     eax, '?'
.font:
        sub     eax, 0x20
        shl     eax, 4
        lea     rsi, [video_font]
        add     rsi, rax
if defined TEXT_CYRILLIC_UTF8 | defined TEXT_UNICODE_UTF8
        jmp     .render
.utf8:
        mov     ecx, 1
        cmp     al, 0xc2
        jb      .unknown
        cmp     al, 0xe0
        jb      .two
        inc     ecx
        cmp     al, 0xf0
        jb      .three
        inc     ecx
        cmp     al, 0xf4
        ja      .unknown
        and     eax, 7
        jmp     .continuations
.three:
        and     eax, 15
        jmp     .continuations
.two:
        and     eax, 31
.continuations:
        mov     r10, r12
.decode:
        inc     r10
        movzx   edx, byte [r10]
        xor     edx, 0x80
        cmp     edx, 0x40
        jae     .unknown
        shl     eax, 6
        or      eax, edx
        dec     ecx
        jnz     .decode
        mov     r12, r10
if defined TEXT_UNICODE_UTF8
        cmp     eax, (text_unicode_font_end - text_unicode_font) / 16
if defined TEXT_UNICODE_EXTRA
        jae     .extra
else
        jae     .unknown
end if
        shl     eax, 4
        lea     rsi, [text_unicode_font]
        add     rsi, rax
if defined TEXT_UNICODE_EXTRA
        jmp     .render
.extra:
        call    TEXT_UNICODE_EXTRA
        jc      .unknown
end if
else
        sub     eax, 0x400
        cmp     eax, 0x60
        jae     .unknown
        shl     eax, 4
        lea     rsi, [text_cyrillic_font]
        add     rsi, rax
end if
.render:
end if
.draw_glyph:
if defined TEXT_CELL_ATTRIBUTES
        test    rbx,rbx
        jnz     .styled_glyph
end if
        mov     rdi, r13
        mov     ecx, 16
.glyph_row:
        lodsb
        mov     edx, 8
.bit:
        test    al, 1
        jz      .transparent
        mov     [rdi], r14d
.transparent:
        add     rdi, 4
        shr     al, 1
        dec     edx
        jnz     .bit
        add     rdi, STRIDE - 8 * 4
        loop    .glyph_row
.advance:
        inc     r12
        add     r13, 8 * 4
        dec     r15d
        jmp     .glyph
.done:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
if defined TEXT_CELL_ATTRIBUTES
        pop     rbx
end if
        ret

if defined TEXT_CELL_ATTRIBUTES
.styled_glyph:
        movzx   eax,byte [rbx]
        lea     rdx,[console_colors]
        mov     r14d,[rdx+rax*4]
        movzx   eax,byte [rbx+1]
        mov     r9d,[rdx+rax*4]
        add     rbx,2
        mov     rdi,r13
        mov     ecx,16
.styled_row:
        lodsb
        mov     edx,8
.styled_bit:
        mov     r10d,r9d
        shr     al,1
        cmovc   r10d,r14d
        mov     [rdi],r10d
        add     rdi,4
        dec     edx
        jnz     .styled_bit
        add     rdi,STRIDE-32
        loop    .styled_row
        jmp     .advance
end if

VIDEO_FONT_BYTES = 1520
include '../../kernel/video/font.inc'
if defined TEXT_CYRILLIC_UTF8
text_cyrillic_font:
        file '../charsets/fonts/Unicode-8x16.raw':0x400 * 16, 0x60 * 16
end if

if defined TEXT_UNICODE_UTF8
text_unicode_font:
        file '../charsets/fonts/Unicode-8x16.raw'
text_unicode_font_end:
end if

if defined TEXT_CP866
; Convert the original MSB-first rows once at assembly time.
text_cp866_font:
        file '../charsets/fonts/cp866-8x16.raw':128 * 16, 128 * 16
        repeat 128 * 16
                load glyph_row_value byte from text_cp866_font + % - 1
                glyph_row_value = ((glyph_row_value and 0x55) shl 1) or ((glyph_row_value shr 1) and 0x55)
                glyph_row_value = ((glyph_row_value and 0x33) shl 2) or ((glyph_row_value shr 2) and 0x33)
                store byte ((glyph_row_value shl 4) and 0xff) or (glyph_row_value shr 4) at text_cp866_font + % - 1
        end repeat
end if
