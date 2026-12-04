; Each layout record contains x, Unicode glyph, y, ink, paper, style and
; link index. Link and anchor strings refer to slices of the original page.
layout_document:
        mov     rsi, [raw]
        mov     [html_cursor], rsi
        mov     eax, [raw_size]
        add     rax, rsi
        mov     [html_end], rax
        mov     dword [total_glyphs], 0
        mov     dword [link_count], 0
        mov     dword [anchor_count], 0
        mov     dword [depth], 0
        mov     dword [style], 0
        mov     dword [link_id], 0
        mov     dword [foreground], 0
        mov     dword [background], -1
        mov     dword [paper_color], 0xffffff
        mov     dword [margin], 8
        mov     dword [right_margin], RIGHT_X-4
        mov     dword [layout_x], 8
        mov     dword [layout_y], 8
        mov     dword [line_height], 19
        mov     dword [title_len], 0
        mov     byte [doc_title], 0
        mov     byte [title_mode], 0
        mov     dword [skip_tag], 0
        mov     byte [table_mode], 0
        mov     byte [need_space], 0
        mov     dword [word_start], 0
        mov     dword [line_start], 0
        mov     byte [wrap_word], 0
        mov     byte [overflowed], 0
.loop:
        mov     rsi, [html_cursor]
        cmp     rsi, [html_end]
        jae     .done
        movzx   eax, byte [rsi]
        inc     rsi
        mov     [html_cursor], rsi
        cmp     al, '<'
        jne     .character
        call    read_tag
        jmp     .loop
.character:
        cmp     dword [skip_tag], 0
        jne     .loop
        cmp     al, '&'
        jne     .utf8
        call    read_entity
        jmp     .scalar
.utf8:
        cmp     al, 0x80
        jb      .scalar
        call    read_scalar
.scalar:
        cmp     byte [title_mode], 0
        je      .visible
        cmp     eax, 32
        jb      .loop
        cmp     eax, 126
        jbe     .title_char
        mov     eax, '?'
.title_char:
        mov     ecx, [title_len]
        cmp     ecx, 63
        jae     .loop
        lea     rdi, [doc_title]
        mov     [rdi+rcx], al
        inc     ecx
        mov     byte [rdi+rcx], 0
        mov     [title_len], ecx
        jmp     .loop
.visible:
        cmp     eax, 32
        ja      .word
        test    dword [style], STYLE_PRE
        jz      .space
        cmp     al, 13
        je      .loop
        cmp     al, 10
        je      .newline
        cmp     al, 9
        jne     .pre_space
        mov     ecx, [layout_x]
        sub     ecx, [margin]
        shr     ecx, 3
        and     ecx, 3
        neg     ecx
        add     ecx, 4
.tab:
        push    rcx
        mov     eax, 32
        call    emit_character
        pop     rcx
        loop    .tab
        jmp     .loop
.pre_space:
        cmp     al, 32
        jne     .loop
        call    emit_character
        jmp     .loop
.newline:
        call    newline
        jmp     .loop
.space:
        mov     byte [need_space], 1
        jmp     .loop
.word:
        cmp     byte [need_space], 0
        je      .write
        mov     byte [need_space], 0
        mov     ecx, [layout_x]
        cmp     ecx, [margin]
        je      .write
        push    rax
        mov     eax, 32
        call    emit_character
        pop     rax
.write:
        call    emit_character
        cmp     byte [overflowed], 0
        je      .loop
.done:
        mov     eax, [layout_y]
        add     eax, [line_height]
        cmp     byte [table_mode], 0
        je      .bottom
        cmp     eax, [table_bottom]
        cmovb   eax, [table_bottom]
.bottom:
        add     eax, 8
        mov     [page_height], eax
        ret

newline:
        mov     eax, [line_height]
        add     [layout_y], eax
        mov     eax, [margin]
        mov     [layout_x], eax
        mov     eax, [total_glyphs]
        mov     [line_start], eax
        mov     [word_start], eax
        mov     dword [line_height], 19
        mov     byte [need_space], 0
        ret
block_break:
        mov     eax, [layout_x]
        cmp     eax, [margin]
        jne     newline
        ret

; Move the current word to the next line when it fits on a fresh line.
emit_character:
        mov     r10d, eax
        mov     ecx, [total_glyphs]
        cmp     ecx, RECORD_MAX
        jae     .limit
        mov     r8d, 8
        mov     r9d, 19
        mov     edx, [style]
        test    edx, STYLE_MEDIUM
        jz      .big
        mov     r8d, 12
        mov     r9d, 22
.big:
        test    edx, STYLE_BIG
        jz      .icon
        mov     r8d, 16
        mov     r9d, 32
.icon:
        cmp     r10d, 0xf000
        jb      .width
        cmp     r10d, 0xf04b
        jae     .width
        mov     r8d, 18
        mov     r9d, 22
.width:
        mov     edi, [layout_x]
        lea     eax, [rdi+r8]
        cmp     eax, [right_margin]
        jbe     .place
        mov     esi, [word_start]
        cmp     esi, [line_start]
        jbe     .break
        cmp     esi, ecx
        jae     .break
        imul    eax, esi, RECORD_SIZE
        mov     rbx, [records]
        add     rbx, rax
        movzx   eax, word [rbx]
        sub     eax, [margin]
        mov     r11d, eax
        mov     eax, edi
        sub     eax, r11d
        add     eax, r8d
        cmp     eax, [right_margin]
        ja      .break
        mov     eax, [line_height]
        add     [layout_y], eax
        mov     edx, [layout_y]
        mov     [line_start], esi
.shift:
        sub     [rbx], r11w
        mov     [rbx+4], edx
        add     rbx, RECORD_SIZE
        inc     esi
        cmp     esi, ecx
        jb      .shift
        sub     edi, r11d
        mov     [layout_x], edi
        jmp     .place
.break:
        call    newline
        mov     edi, [layout_x]
        cmp     r10d, ' '
        je      .done
.place:
        cmp     r9d, [line_height]
        jbe     .store
        mov     [line_height], r9d
.store:
        imul    eax, ecx, RECORD_SIZE
        mov     rbx, [records]
        add     rbx, rax
        mov     [rbx], di
        mov     [rbx+2], r10w
        mov     eax, [layout_y]
        mov     [rbx+4], eax
        mov     eax, [foreground]
        mov     [rbx+8], eax
        mov     eax, [background]
        mov     [rbx+12], eax
        mov     eax, [style]
        mov     [rbx+16], ax
        mov     eax, [link_id]
        mov     [rbx+18], ax
        add     [layout_x], r8d
        inc     ecx
        mov     [total_glyphs], ecx
        cmp     r10d, ' '
        jne     .done
        mov     [word_start], ecx
.done:
        ret
.limit:
        mov     byte [overflowed], 1
        ret

read_scalar:
        mov     edx, 1
        mov     edi, 0x80
        cmp     al, 0xc2
        jb      .bad
        cmp     al, 0xe0
        jb      .two
        inc     edx
        mov     edi, 0x800
        cmp     al, 0xf0
        jb      .three
        cmp     al, 0xf4
        ja      .bad
        inc     edx
        mov     edi, 0x10000
        and     eax, 7
        jmp     .decode
.three:
        and     eax, 15
        jmp     .decode
.two:
        and     eax, 31
.decode:
        cmp     rsi, [html_end]
        jae     .bad
        movzx   ecx, byte [rsi]
        xor     ecx, 0x80
        cmp     ecx, 63
        ja      .bad
        shl     eax, 6
        or      eax, ecx
        inc     rsi
        dec     edx
        jnz     .decode
        mov     [html_cursor], rsi
        cmp     eax, edi
        jb      .bad
        cmp     eax, 0x10000
        jae     .bad
        lea     ecx, [rax-0xd800]
        cmp     ecx, 0x800
        jae     .done
.bad:
        mov     eax, '?'
.done:
        ret

; RSI is the first character following '&'. Only consume a valid entity.
read_entity:
        mov     r8, rsi
        cmp     byte [rsi], '#'
        jne     .named
        inc     rsi
        mov     edi, 10
        mov     al, [rsi]
        or      al, 32
        cmp     al, 'x'
        jne     .digits
        inc     rsi
        mov     edi, 16
.digits:
        mov     r9, rsi
        xor     edx, edx
.number:
        movzx   eax, byte [rsi]
        cmp     al, ';'
        je      .number_end
        call    hex_digit
        jc      .unknown
        cmp     eax, edi
        jae     .unknown
        imul    edx, edi
        add     edx, eax
        cmp     edx, 0xffff
        ja      .unknown
        inc     rsi
        jmp     .number
.number_end:
        cmp     rsi, r9
        je      .unknown
        mov     eax, edx
        jmp     .found
.named:
        lea     r9, [entities]
.next:
        mov     edx, [r9]
        test    edx, edx
        jz      .unknown
        lea     rdi, [r9+4]
        mov     rsi, r8
.compare:
        lodsb
        cmp     al, [rdi]
        jne     .skip
        inc     rdi
        cmp     al, ';'
        jne     .compare
        dec     rsi
        mov     eax, edx
.found:
        inc     rsi
        mov     [html_cursor], rsi
        ret
.skip:
        cmp     byte [rdi], ';'
        lea     rdi, [rdi+1]
        jne     .skip
        mov     r9, rdi
        jmp     .next
.unknown:
        mov     eax, '&'
        ret
hex_digit:
        sub     eax, '0'
        cmp     eax, 9
        jbe     .ok
        or      eax, 32
        sub     eax, 'a'-'0'-10
        cmp     eax, 10
        jb      .bad
        cmp     eax, 15
        ja      .bad
.ok:
        clc
        ret
.bad:
        stc
        ret
entities:
        dd 160
        db 'nbsp;'
        dd '<'
        db 'lt;'
        dd '>'
        db 'gt;'
        dd '"'
        db 'quot;'
        dd '&'
        db 'amp;'
        dd 39
        db 'apos;'
        dd 0x2022
        db 'bull;'
        dd 0x2014
        db 'mdash;'
        dd 0x2013
        db 'ndash;'
        dd 0
include 'tags.inc'
