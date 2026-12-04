; WAP WBMP type 0. Dimensions are big-endian base-128 integers.
; Like the original format probe, require the complete packed raster
; to fit the file exactly, since the two-byte header is not unique.
parse_wbmp:
        cmp     rax, 5                 ; minimum header and one raster byte
        jb      image_invalid
        lea     rdi, [rsi + rax]
        add     rsi, 2
        call    wbmp_dimension
        test    eax, eax
        jle     image_invalid
        mov     r8d, eax
        call    wbmp_dimension
        test    eax, eax
        jle     image_invalid
        mov     ecx, eax
        lea     edx, [r8 + 7]
        shr     edx, 3
        imul    eax, edx
        lea     rdi, [file_header]
        sub     rsi, rdi
        add     rax, rsi
        cmp     rax, [rbp + image_size]
        jne     image_invalid
        mov     [rbp + image_width], r8d
        mov     [rbp + image_height], ecx
        mov     [rbp + image_stride], edx
        mov     [rbp + image_offset], rsi
        mov     dword [rbp + image_bits], 1
        mov     dword [rbp + image_palette + 4], 0xffffff
        jmp     image_valid

wbmp_dimension:
        cmp     rsi, rdi
        jae     image_invalid
        movzx   eax, byte [rsi]
        inc     rsi
        test    al, 0x80
        jz      .done
        and     eax, 0x7f
        shl     eax, 7
        cmp     rsi, rdi
        jae     image_invalid
        movzx   edx, byte [rsi]
        inc     rsi
        test    dl, 0x80
        jnz     image_invalid
        or      eax, edx
        cmp     eax, MAX_DIMENSION
        ja      image_invalid
.done:
        ret
