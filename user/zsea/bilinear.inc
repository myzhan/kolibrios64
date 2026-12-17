; Reset the converted scanline cache before rendering a new image or GIF frame.
zsea_reset_filter:
        mov     qword [zsea_row_keys], -1
        ret

; EAX = logical source row after flipping. Return the BGRX row in RAX,
; or a negative error. Adjacent rows occupy different cache entries.
zsea_filter_row:
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r13d, eax
        and     eax, 1
        lea     r12, [zsea_row_keys]
        lea     r12, [r12 + rax*4]
        imul    eax, MAX_DIMENSION * 4
        lea     r15, [zsea_rows]
        add     r15, rax
        cmp     r13d, [r12]
        je      .cached
        mov     eax, r13d
        add     eax, [crop_y]
        push    r12
        push    r13
        push    r15
        call    load_view_scanline
        pop     r15
        pop     r13
        pop     r12
        test    eax, eax
        jnz     .error
        lea     rsi, [scanline]
        xor     r14d, r14d
.pixel:
        mov     eax, r14d
        add     eax, [crop_x]
        call    read_view_pixel
        mov     [r15 + r14*4], eax
        inc     r14d
        cmp     r14d, [view_width]
        jb      .pixel
        mov     [r12], r13d
.cached:
        mov     rax, r15
        jmp     .out
.error:
        cdqe
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        ret

; Convert destination coordinate EAX into 8.8 fixed point. EDX is viewport
; source extent, ECX output extent, ESI pan, and EDI full view extent.
; If R8B is set, reverse the resulting coordinate around the full view.
zsea_filter_coordinate:
        ; 8192 source columns at 4K need 33 bits before division.
        imul    eax, edx
        shl     rax, 8
        dec     edx
        shl     edx, 8
        mov     r9d, edx
        mov     rdx, rax
        shr     rdx, 32
        div     ecx
        cmp     eax, r9d
        cmova   eax, r9d
        shl     esi, 8
        add     eax, esi
        test    r8b, r8b
        jz      .out
        dec     edi
        shl     edi, 8
        sub     edi, eax
        mov     eax, edi
.out:
        ret

; R12 points to the destination row. R13D is its position in the scaled view.
zsea_bilinear_row:
        push    rbx
        mov     eax, r13d
        mov     edx, [source_height]
        mov     ecx, [render_height]
        mov     esi, [source_y]
        mov     edi, [view_height]
        mov     r8b, [flip_y]
        call    zsea_filter_coordinate
        mov     ebx, eax
        shr     eax, 8
        call    zsea_filter_row
        test    rax, rax
        js      .out
        mov     r14, rax
        mov     r15, rax
        test    bl, bl
        jz      .blend_y
        mov     eax, ebx
        shr     eax, 8
        inc     eax
        call    zsea_filter_row
        test    rax, rax
        js      .out
        mov     r15, rax
.blend_y:
        movzx   eax, bl
        mov     edx, 256
        sub     edx, eax
        movd    xmm4, edx
        pshuflw xmm4, xmm4, 0
        movd    xmm5, eax
        pshuflw xmm5, xmm5, 0
        pxor    xmm7, xmm7
        xor     ebx, ebx
.pixel:
        mov     eax, ebx
        mov     edx, [source_width]
        mov     ecx, [render_width]
        mov     esi, [source_x]
        mov     edi, [view_width]
        mov     r8b, [flip_x]
        call    zsea_filter_coordinate
        movzx   ecx, al
        shr     eax, 8
        lea     edx, [rax + 1]
        test    ecx, ecx
        cmovz   edx, eax
        mov     esi, 256
        sub     esi, ecx
        movd    xmm2, esi
        pshuflw xmm2, xmm2, 0
        movd    xmm3, ecx
        pshuflw xmm3, xmm3, 0

        movd    xmm0, [r14 + rax*4]
        movd    xmm1, [r14 + rdx*4]
        call    .horizontal
        movdqa  xmm6, xmm0
        movd    xmm0, [r15 + rax*4]
        movd    xmm1, [r15 + rdx*4]
        call    .horizontal
        pmullw  xmm6, xmm4
        pmullw  xmm0, xmm5
        paddw   xmm0, xmm6
        psrlw   xmm0, 8
        packuswb xmm0, xmm7
        movd    [r12 + rbx*4], xmm0
        inc     ebx
        cmp     ebx, [render_width]
        jb      .pixel
        xor     eax, eax
.out:
        pop     rbx
        ret
.horizontal:
        punpcklbw xmm0, xmm7
        punpcklbw xmm1, xmm7
        pmullw  xmm0, xmm2
        pmullw  xmm1, xmm3
        paddw   xmm0, xmm1
        psrlw   xmm0, 8
        ret
