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
        div     ecx
        mov     [visible_cols], eax
        xor     edx, edx
        mov     eax, VSCROLL_H
        div     dword [line_height]
        mov     [visible_rows], eax
        ret

; EDI/ESI = client x/y, RCX = NUL-terminated OEM text. The caller has
; already clipped the number of cells to the visible document width.
draw_editor_text:
        mov     edx, COLOR_TEXT
        cmp     dword [zoom], 1
        je      draw_text
        push    rbx
        push    rbp
        push    r12
        push    r13
        push    r14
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
        shl     eax, 4
        lea     rbp, [text_cp866_font - 128 * 16]
        add     rbp, rax
        jmp     .draw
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
        mov     eax, COLOR_TEXT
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
        inc     r12
        mov     eax, [cell_width]
        lea     r13, [r13 + rax * 4]
        jmp     .glyph
.done:
        pop     r14
        pop     r13
        pop     r12
        pop     rbp
        pop     rbx
        ret
