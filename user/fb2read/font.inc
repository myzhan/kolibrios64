; KF stores fixed-size character bitmaps as consecutive little-endian bits.
; Validate the size record before looking at any glyph in a disk-loaded font.
prepare_font:
        mov     rsi, [font_ptr]
        mov     ecx, [font_size]
        sub     ecx, 8
        cmp     ecx, 39
        jae     .bad
        mov     eax, [rsi+rcx*4]
        add     rax, 156
        mov     edx, [font_bytes]
        lea     rcx, [rax+6]
        cmp     rcx, rdx
        ja      .bad
        add     rsi, rax
        mov     ecx, [rsi]
        cmp     ecx, 6
        jb      .bad
        add     rax, rcx
        cmp     rax, rdx
        ja      .bad
        movzx   r8d, byte [rsi+rcx-2]
        movzx   r9d, byte [rsi+rcx-1]
        lea     eax, [r8-1]
        cmp     eax, 31
        ja      .bad
        lea     eax, [r9-1]
        cmp     eax, 31
        ja      .bad
        sub     ecx, 6
        test    ecx, 255
        jnz     .bad
        shr     ecx, 8
        mov     ebp, ecx                 ; input bytes per glyph
        imul    r8d, r9d
        lea     eax, [r8+7]
        shr     eax, 3
        cmp     eax, ebp
        ja      .bad
        mov     ecx, [rsi]
        movzx   eax, byte [rsi+rcx-2]
        mov     [font_width], eax
        mov     [font_height], r9d
        mov     ecx, [font_size]
        shr     ecx, 2
        lea     eax, [r9+rcx*2]
        mov     [line_h], eax
        mov     ecx, eax
        mov     eax, BOTTOM_Y-TOP_Y
        xor     edx, edx
        div     ecx
        mov     [visible], eax
        add     rsi, 4
        lea     rdi, [glyph_rows]
        mov     ecx, 256*32*2
        xor     eax, eax
        rep     stosd
        lea     r12, [glyph_rows]
        lea     r13, [smooth_rows]
        lea     r14, [widths]
        mov     r15d, 256
.char:
        xor     ebx, ebx                 ; bit index in source
        xor     r10d, r10d               ; rightmost black pixel
        xor     r8d, r8d                 ; row
.row:
        xor     ecx, ecx
        xor     edx, edx                 ; foreground row mask
.pixel:
        mov     edi, ebx
        shr     edi, 3
        movzx   eax, byte [rsi+rdi]
        mov     edi, ebx
        and     edi, 7
        bt      eax, edi
        jnc     .next
        bts     edx, ecx
        cmp     ecx, r10d
        cmova   r10d, ecx
.next:
        inc     ebx
        inc     ecx
        cmp     ecx, [font_width]
        jb      .pixel
        mov     [r12+r8*4], edx
        inc     r8d
        cmp     r8d, [font_height]
        jb      .row
        test    r10d, r10d
        jnz     .width
        mov     eax, [font_width]
        xor     edx, edx
        mov     ecx, 3
        div     ecx
        mov     r10d, eax
.width:
        mov     [r14], r10b
        inc     r14
        xor     ebx, ebx
.smooth:
        mov     ecx, [r12+rbx*4]
        mov     edx, [r12+rbx*4+4]
        ; Distinct upper/lower pixels on opposite corners of an empty 2x2.
        mov     r8d, edx
        not     r8d
        and     r8d, ecx
        not     ecx
        and     ecx, edx
        mov     edx, ecx
        shr     edx, 1
        and     edx, r8d
        shl     ecx, 1
        and     ecx, r8d
        mov     eax, edx
        or      eax, ecx
        or      [r13+rbx*4+4], eax
        shl     edx, 1
        shr     ecx, 1
        or      edx, ecx
        or      [r13+rbx*4], edx
        inc     ebx
        lea     eax, [rbx+1]
        cmp     eax, [font_height]
        jb      .smooth
        add     rsi, rbp
        add     r12, 128
        add     r13, 128
        dec     r15d
        jnz     .char
        mov     eax, 1
        ret
.bad:
        xor     eax, eax
        ret

; EAX character, RDI destination. The caller bounds X+font_width and Y+height.
; Ink colours are prepared for the current run, including the KF 2/9 smoothing.
draw_glyph:
        shl     eax, 7
        lea     rsi, [glyph_rows]
        add     rsi, rax
        lea     r8, [smooth_rows]
        add     r8, rax
        mov     r9d, [font_height]
.row:
        mov     edx, [r8]
        mov     r10d, [gray_ink]
        call    .bits
        mov     edx, [rsi]
        mov     r10d, [ink]
        call    .bits
        add     rsi, 4
        add     r8, 4
        add     rdi, STRIDE
        dec     r9d
        jnz     .row
        ret
.bits:
        test    edx, edx
        jz      .end
        test    dword [current_style], BOLD
        jz      .set
        lea     eax, [rdx+rdx]
        or      edx, eax
.set:
        bsf     ecx, edx
        mov     [rdi+rcx*4], r10d
        btr     edx, ecx
        test    edx, edx
        jnz     .set
.end:
        ret

set_ink:
        mov     [current_style], eax
        mov     edx, [main_ink]
        test    eax, ITALIC
        cmovnz  edx, [tone]
        test    eax, LINK
        cmovnz  edx, [url_ink]
        test    eax, VISITED
        jz      .color_set
        mov     edx, [day_colors+16]
        cmp     dword [night], 0
        mov     ecx, 0xc000c0
        cmovne  edx, ecx
.color_set:
        mov     [ink], edx
        mov     edi, [paper]
        xor     r8d, r8d
        mov     esi, 3
.color:
        movzx   eax, dil
        imul    eax, 7
        movzx   ecx, dl
        lea     eax, [rax+rcx*2]
        mov     r10d, edx
        xor     edx, edx
        mov     ecx, 9
        div     ecx
        mov     edx, r10d
        or      r8d, eax
        ror     r8d, 8
        shr     edi, 8
        shr     edx, 8
        dec     esi
        jnz     .color
        ror     r8d, 8
        mov     [gray_ink], r8d
        ret
