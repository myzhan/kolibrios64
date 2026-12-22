decimal_text:
        mov     eax, esi
        jmp     format_decimal

; EDX = square side, RSI/RDI source and destination pointers. The last
; byte of icon pixels is alpha. The original checkbox is always opaque.
draw_sprite:
        mov     r8d, edx
        mov     r9d, STRIDE
        lea     eax, [rdx*4]
        sub     r9d, eax
        pxor    xmm4, xmm4
        mov     eax, COLOR_BACK
        movd    xmm3, eax
        punpcklbw xmm3, xmm4
.row:
        mov     ecx, edx
.pixel:
        lodsd
        cmp     edx, 13
        je      .opaque
        mov     r10d, eax
        shr     r10d, 24
        jz      .advance
        cmp     r10d, 255
        je      .opaque
        movd    xmm0, eax
        punpcklbw xmm0, xmm4
        movd    xmm1, r10d
        pshuflw xmm1, xmm1, 0
        mov     eax, 256
        sub     eax, r10d
        movd    xmm2, eax
        pshuflw xmm2, xmm2, 0
        pmullw  xmm0, xmm1
        pmullw  xmm2, xmm3
        paddw   xmm0, xmm2
        psrlw   xmm0, 8
        packuswb xmm0, xmm4
        movd    eax, xmm0
.opaque:
        mov     [rdi], eax
.advance:
        add     rdi, 4
        loop    .pixel
        add     rdi, r9
        dec     r8d
        jnz     .row
        ret
