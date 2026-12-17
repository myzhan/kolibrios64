; EAX = integer magnification. Keep the normal client's line pitch,
; adding the original 17 pixels of line height at every larger step.
set_zoom:
        mov     [zoom], eax
        lea     ecx, [rax * 8]
        mov     [cell_width], ecx
        imul    edx, eax, 17
        dec     edx
        mov     [line_height], edx
        xor     edx, edx
        mov     eax, HSCROLL_W
        mov     dword [text_left], EDIT_X
        cmp     byte [line_nums], 0
        je      .columns
        sub     eax, GUTTER_W
        add     dword [text_left], GUTTER_W
.columns:
        div     ecx
        mov     [visible_cols], eax
        xor     edx, edx
        mov     eax, VSCROLL_H
        div     dword [line_height]
        mov     [visible_rows], eax
        ret

; EDI/ESI = client x/y, RCX = terminated text in the active code page. The caller has
; already clipped the number of cells to the visible document width.
draw_editor_text:
        cmp     byte [asm_mode],0
        jne     .custom
        mov     edx,[syntax_text]
        cmp     edx,[syntax_selected_text]
        jne     .custom
        cmp     byte [doc_codec], CLIP_CP866
        jne     .custom
        cmp     dword [zoom], 1
        je      draw_text
.custom:
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
        push    r15
        lea     r15,[syntax_ink]
        mov     r12, rcx
        mov     r14d, [zoom]
        imul    esi, STRIDE
        lea     r13, [frame]
        add     r13, rsi
        lea     r13, [r13 + rdi * 4]
.glyph:
        movzx   eax, byte [r12]
        test    eax, eax
        jz      .done
        cmp     eax, 0x80
        jb      .ascii
        call    display_byte
        test    al, al
        jz      .unicode
        movzx   eax, al
        shl     eax, 4
        lea     rbp, [text_cp866_font - 128 * 16]
        add     rbp, rax
        jmp     .draw
.unicode:
        ; Cyrillic letters outside CP866 use the Unicode font at every zoom.
        movzx   eax, byte [doc_codec]
        shl     eax, 8
        lea     rbp, [clip_cp866_map-256]
        add     rbp, rax
        movzx   eax, byte [r12]
        movzx   eax, word [rbp+rax*2-256]
        test    eax, eax
        jz      .missing
        cmp     eax, (editor_unicode_end-editor_unicode)/16
        jae     .missing
        shl     eax, 4
        lea     rbp, [editor_unicode]
        add     rbp, rax
        jmp     .draw
.missing:
        mov     eax, '?'
.ascii:
        lea     ecx, [rax - 32]
        cmp     ecx, 94
        jbe     .lookup
        mov     ecx, '?' - 32
.lookup:
        shl     ecx, 4
        lea     rbp, [video_font]
        add     rbp, rcx
.draw:
        mov     r8, r13
        mov     ebx, 16
.source_row:
        mov     r9d, r14d
.destination_row:
        mov     rdi, r8
        movzx   r10d, byte [rbp]
        mov     r11d, 8
.bit:
        mov     ecx, r14d
        test    r10b, 1
        jz      .transparent
        mov     eax, [r15]
        rep     stosd
        jmp     .advance
.transparent:
        lea     rdi, [rdi + rcx * 4]
.advance:
        shr     r10d, 1
        dec     r11d
        jnz     .bit
        add     r8, STRIDE
        dec     r9d
        jnz     .destination_row
        inc     rbp
        dec     ebx
        jnz     .source_row
        add     r15,4
        inc     r12
        mov     eax, [cell_width]
        lea     r13, [r13 + rax * 4]
        jmp     .glyph
.done:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
        ret

editor_unicode file '../charsets/fonts/Unicode-8x16.raw'
editor_unicode_end:
