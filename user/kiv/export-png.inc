; One zlib stream with an unfiltered, stored block per RGB scanline.
; PNG dimensions are bounded by MAX_DIMENSION, so a row fits one block.
if MAX_DIMENSION * 3 + 1 > 65535
        err 'PNG scanline exceeds a stored block'
end if

export_png_header:
        mov     dword [save_png_a], 1
        mov     dword [save_png_b], 0
        lea     rdi, [file_header]
        lea     rsi, [save_png_header]
        mov     ecx, 29
        rep movsb
        lea     rsi, [file_header]
        mov     eax, [view_width]
        bswap   eax
        mov     [rsi + 16], eax
        mov     eax, [view_height]
        bswap   eax
        mov     [rsi + 20], eax
        add     rsi, 12
        mov     ecx, 17
        call    export_png_crc
        mov     [rsi], eax
        lea     rsi, [file_header]
        mov     edx, 33
        jmp     edit_append

; R12 BGRX row, R13D output row number.
export_png_row:
        lea     rdi, [save_png_data + 8]
        test    r13d, r13d
        jnz     .block
        mov     ax, 0x0178
        stosw
.block:
        lea     r14d, [r13 + 1]
        cmp     r14d, [render_height]
        sete    al
        stosb
        mov     ecx, [render_width]
        lea     eax, [rcx + rcx*2 + 1]
        stosw
        not     ax
        stosw
        mov     rbx, rdi
        xor     eax, eax
        stosb
        mov     rsi, r12
        call    export_rgb_row
        mov     rsi, rbx
        mov     rcx, rdi
        sub     rcx, rbx
        call    export_png_adler
        cmp     r14d, [render_height]
        jne     .chunk
        mov     eax, [save_png_b]
        shl     eax, 16
        or      eax, [save_png_a]
        bswap   eax
        stosd
.chunk:
        lea     rsi, [save_png_data]
        mov     rdx, rdi
        sub     rdx, rsi
        sub     edx, 8
        mov     eax, edx
        bswap   eax
        mov     [rsi], eax
        mov     dword [rsi + 4], 'IDAT'
        add     rsi, 4
        lea     ecx, [rdx + 4]
        call    export_png_crc
        mov     [rsi], eax
        lea     rsi, [save_png_data]
        add     edx, 12
        jmp     edit_append

; ECX bytes at RSI, which advances to the CRC field. Return big-endian CRC.
export_png_crc:
        mov     eax, -1
        lea     r8, [crc32_table]
.next:
        movzx   r9d, byte [rsi]
        inc     rsi
        xor     r9b, al
        shr     eax, 8
        xor     eax, [r8 + r9*4]
        dec     ecx
        jnz     .next
        not     eax
        bswap   eax
        ret

export_png_adler:
        mov     r8d, [save_png_a]
        mov     r9d, [save_png_b]
.next:
        lodsb
        movzx   eax, al
        add     r8d, eax
        lea     eax, [r8 - 65521]
        cmp     r8d, 65521
        cmovae  r8d, eax
        add     r9d, r8d
        lea     eax, [r9 - 65521]
        cmp     r9d, 65521
        cmovae  r9d, eax
        dec     ecx
        jnz     .next
        mov     [save_png_a], r8d
        mov     [save_png_b], r9d
        ret

save_png_header:
        db 137, 'PNG', 13, 10, 26, 10
        db 0, 0, 0, 13, 'IHDR'
        dd 0, 0
        db 8, 2, 0, 0, 0
save_png_end:
        db 0, 0, 0, 0, 'IEND', 0xae, 0x42, 0x60, 0x82
