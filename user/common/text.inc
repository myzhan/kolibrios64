if defined TEXT_CELL_ATTRIBUTES
; As draw_text, with R8 pointing to foreground and background RGB dwords per character.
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
if defined text_aa_state
        push    r8
        push    r9
        push    r10
        push    r11
end if
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r12, rcx
        mov     r14d, edx
if defined TEXT_DYNAMIC_STRIDE
        mov     r15d, [frame_w]
        imul    esi, r15d
        shl     esi, 2
else
        mov     r15d, CLIENT_W
end if
        sub     r15d, edi
        shr     r15d, 3
if ~ defined TEXT_DYNAMIC_STRIDE
        imul    esi, STRIDE
end if
if defined TEXT_FRAME_POINTER
        mov     r13, [frame]
else
        lea     r13, [frame]
end if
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
if defined text_aa_state
        mov     edx,8
if defined TEXT_CELL_ATTRIBUTES
        call    text_cell_base
end if
        call    text_coverage
        jc      .mono
if defined TEXT_CELL_ATTRIBUTES
        test    rbx,rbx
        jz      .advance
        add     rbx,8
end if
        jmp     .advance
.mono:
end if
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
if defined TEXT_CJK16
        lea     ecx,[rax-CJK16_FIRST]
        cmp     ecx,CJK16_COUNT
        jb      .wide
end if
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
if defined TEXT_DYNAMIC_STRIDE
        mov     edx, [frame_w]
        lea     rdi, [rdi + rdx*4 - 32]
else
        add     rdi, STRIDE - 8 * 4
end if
        loop    .glyph_row
if defined TEXT_CJK16
        jmp     .advance
.wide:
        cmp     r15d,2
        jb      .done
if defined text_aa_state
        sub     eax,CJK16_FIRST
        mov     edx,16
if defined TEXT_CELL_ATTRIBUTES
        call    text_cell_base
end if
        call    text_coverage
        jnc     .wide_advance
        add     eax,CJK16_FIRST
end if
        mov     edi,eax
        call    text_cjk_glyph
        test    rax,rax
        jz      .wide_missing
        mov     rsi,rax
        mov     rdi,r13
        mov     ecx,16
.wide_row:
        lodsw
        xchg    al,ah
        mov     edx,16
.wide_bit:
        shl     ax,1
        jnc     .wide_skip
        mov     [rdi],r14d
.wide_skip:
        add     rdi,4
        dec     edx
        jnz     .wide_bit
if defined TEXT_DYNAMIC_STRIDE
        mov     edx,[frame_w]
        lea     rdi,[rdi+rdx*4-64]
else
        add     rdi,STRIDE-64
end if
        loop    .wide_row
.wide_advance:
if defined TEXT_CELL_ATTRIBUTES
        test    rbx,rbx
        jz      .wide_plain
        add     rbx,16
.wide_plain:
end if
        add     r13,32
        dec     r15d
        jmp     .advance
.wide_missing:
if defined TEXT_CELL_ATTRIBUTES
        test    rbx,rbx
        jz      .wide_blank
        add     rbx,8
.wide_blank:
end if
        ; Keep the two-cell advance so the editor caret stays aligned.
        add     r13,32
        dec     r15d
        jmp     .unknown
end if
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
if defined text_aa_state
        pop     r11
        pop     r10
        pop     r9
        pop     r8
end if
if defined TEXT_CELL_ATTRIBUTES
        pop     rbx
end if
        ret

if defined TEXT_CELL_ATTRIBUTES
.styled_glyph:
        mov     r14d,[rbx]
        mov     r9d,[rbx+4]
        add     rbx,8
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
if defined TEXT_DYNAMIC_STRIDE
        mov     edx, [frame_w]
        lea     rdi, [rdi + rdx*4 - 32]
else
        add     rdi, STRIDE - 8 * 4
end if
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
        include 'font866.inc'
end if

if defined TEXT_CJK16
include 'cjk16-draw.inc'
end if

if defined text_aa_state
include 'text-coverage.inc'
end if
