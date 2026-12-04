; PC Paintbrush scanlines are stored plane by plane with independent
; padding per plane. RLE packets can span planes, but end at the row.
PCX_HEADER_BYTES = 128
PCX_COLORS = 256

; RSI header and RAX available bytes.
parse_pcx:
        cmp     rax, PCX_HEADER_BYTES
        jb      image_invalid
        mov     rbx, rsi
        movzx   eax, byte [rbx + 1]
        cmp     eax, 5
        ja      image_invalid
        cmp     eax, 1
        je      image_invalid
        cmp     byte [rbx + 64], 0
        jne     image_invalid
        mov     al, [rbx + 2]
        mov     [rbp + image_pcx_rle], al
        movzx   eax, word [rbx + 8]
        movzx   ecx, word [rbx + 4]
        sub     eax, ecx
        cmp     eax, MAX_DIMENSION - 1
        ja      image_invalid
        inc     eax
        mov     [rbp + image_width], eax
        movzx   eax, word [rbx + 10]
        movzx   ecx, word [rbx + 6]
        sub     eax, ecx
        cmp     eax, MAX_DIMENSION - 1
        ja      image_invalid
        inc     eax
        mov     [rbp + image_height], eax

        movzx   ecx, byte [rbx + 3]
        movzx   r12d, byte [rbx + 65]
        lea     eax, [r12 - 1]
        cmp     eax, 3
        ja      image_invalid
        cmp     ecx, 1
        je      .layout
        cmp     ecx, 8
        je      .eight
        cmp     r12d, 1
        jne     image_invalid
        cmp     ecx, 2
        je      .layout
        cmp     ecx, 4
        jne     image_invalid
        jmp     .layout
.eight:
        cmp     r12d, 3
        je      .layout
        cmp     r12d, 1
        jne     image_invalid
.layout:
        mov     [rbp + image_bits], ecx
        mov     [rbp + image_pcx_planes], r12b
        movzx   edx, word [rbx + 66]
        mov     eax, [rbp + image_width]
        imul    eax, ecx
        add     eax, 7
        shr     eax, 3
        cmp     edx, eax
        jb      image_invalid
        mov     [rbp + image_pcx_pitch], edx
        imul    edx, r12d
        cmp     edx, MAX_DIMENSION * 8
        ja      image_invalid
        mov     [rbp + image_stride], edx
        mov     qword [rbp + image_offset], PCX_HEADER_BYTES
        mov     eax, dword [rbp + image_size]
        mov     [rbp + image_pcx_end], eax
        call    pcx_palette
        test    eax, eax
        jnz     image_invalid

        mov     esi, PCX_HEADER_BYTES
        cmp     byte [rbp + image_pcx_rle], 0
        jne     pcx_index_rows
        mov     eax, [rbp + image_stride]
        imul    eax, [rbp + image_height]
        add     eax, PCX_HEADER_BYTES
        cmp     eax, [rbp + image_pcx_end]
        ja      image_invalid
        jmp     image_valid

pcx_palette:
        cmp     dword [rbp + image_bits], 8
        je      .vga
        cmp     dword [rbp + image_bits], 1
        jne     .header
        cmp     r12d, 1
        jne     .header
        mov     dword [rbp + image_palette + 4], 0xffffff
        jmp     image_valid
.header:
        cmp     byte [rbx + 1], 0
        je      .ega
        cmp     byte [rbx + 1], 3
        je      .ega
        lea     rsi, [rbx + 16]
        mov     ecx, 16
        jmp     .convert
.ega:
        lea     rsi, [pcx_ega]
        lea     rdi, [rbp + image_palette]
        mov     ecx, 16
        rep movsd
        jmp     image_valid
.vga:
        cmp     r12d, 3
        je      image_valid
        mov     esi, [rbp + image_pcx_end]
        sub     esi, PCX_COLORS * 3 + 1
        jc      .gray
        cmp     esi, PCX_HEADER_BYTES
        jb      .gray
        mov     edx, PCX_COLORS * 3 + 1
        call    image_span
        test    rax, rax
        jz      image_invalid
        cmp     byte [rax], 0x0c
        jne     .gray
        mov     [rbp + image_pcx_end], esi
        lea     rsi, [rax + 1]
        mov     ecx, PCX_COLORS
.convert:
        lea     rdi, [rbp + image_palette]
.color:
        mov     eax, [rsi]
        bswap   eax
        shr     eax, 8
        stosd
        add     rsi, 3
        dec     ecx
        jnz     .color
        jmp     image_valid
.gray:
        cmp     word [rbx + 68], 2
        jne     image_invalid
        lea     rdi, [rbp + image_palette]
        xor     eax, eax
        mov     ecx, PCX_COLORS
.level:
        stosd
        add     eax, 0x010101
        loop    .level
        jmp     image_valid

pcx_index_rows:
        call    stage_image_rows
        mov     r12, rax
        mov     ebx, [rbp + image_height]
        xor     r15d, r15d              ; validate without writing pixels
.row:
        mov     [r12], rsi
        add     r12, 8
        call    pcx_rle_row
        test    eax, eax
        jnz     image_invalid
        dec     ebx
        jnz     .row
        jmp     image_valid

pcx_scanline:
        push    rbx
        push    r14
        push    r15
        mov     ebx, eax
        mov     rsi, [rbp + image_rows]
        mov     esi, dword [rsi + rax*8]
        lea     r15, [scanline]
        call    pcx_rle_row
        test    eax, eax
        jnz     .bad
        mov     [cache_y], ebx
        jmp     .done
.bad:
        mov     dword [cache_y], -1
.done:
        pop     r15
        pop     r14
        pop     rbx
        ret

; ESI encoded row position and R15 destination, or zero during validation.
; Advance the file cursor by one complete row.
pcx_rle_row:
        mov     r14d, [rbp + image_stride]
        mov     r8, r15
.packet:
        cmp     esi, [rbp + image_pcx_end]
        jae     image_invalid
        mov     edx, 1
        call    image_span
        test    rax, rax
        jz      image_invalid
        movzx   eax, byte [rax]
        inc     esi
        mov     ecx, 1
        cmp     eax, 0xc0
        jb      .count
        mov     r9d, eax
        and     r9d, 63
        jz      image_invalid
        cmp     esi, [rbp + image_pcx_end]
        jae     image_invalid
        call    image_span
        test    rax, rax
        jz      image_invalid
        mov     al, [rax]
        inc     esi
        mov     ecx, r9d
.count:
        sub     r14d, ecx
        jc      image_invalid
        test    r8, r8
        jz      .next
        mov     rdi, r8
        rep stosb
        mov     r8, rdi
.next:
        test    r14d, r14d
        jnz     .packet
        jmp     image_valid

; EAX logical x and RSI decoded row. The last indexed plane supplies
; the high bit; an RGB image stores red, green and blue planes in order.
read_pcx_pixel:
        mov     r8d, [rbp + image_bits]
        movzx   edx, byte [rbp + image_pcx_planes]
        cmp     r8d, 8
        jne     .packed
        cmp     edx, 3
        je      .rgb
        movzx   eax, byte [rsi + rax]
        jmp     .palette
.packed:
        imul    eax, r8d
        mov     ecx, eax
        and     ecx, 7
        neg     ecx
        add     ecx, 8
        sub     ecx, r8d
        shr     eax, 3
        mov     r9d, ecx
        mov     edi, edx
        dec     edx
        imul    edx, [rbp + image_pcx_pitch]
        add     rdx, rsi
        add     rdx, rax
        mov     ecx, r8d
        mov     r11d, 1
        shl     r11d, cl
        dec     r11d
        xor     eax, eax
.plane:
        movzx   r10d, byte [rdx]
        mov     ecx, r9d
        shr     r10d, cl
        and     r10d, r11d
        mov     ecx, r8d
        shl     eax, cl
        or      eax, r10d
        mov     ecx, [rbp + image_pcx_pitch]
        sub     rdx, rcx
        dec     edi
        jnz     .plane
.palette:
        mov     eax, [rbp + image_palette + rax*4]
        ret
.rgb:
        mov     edx, [rbp + image_pcx_pitch]
        lea     rdi, [rsi + rax]
        movzx   eax, byte [rdi]
        shl     eax, 8
        mov     al, [rdi + rdx]
        shl     eax, 8
        mov     al, [rdi + rdx*2]
        ret

pcx_ega:
        dd 0x000000, 0x0000aa, 0x00aa00, 0x00aaaa
        dd 0xaa0000, 0xaa00aa, 0xaa5500, 0xaaaaaa
        dd 0x555555, 0x5555ff, 0x55ff55, 0x55ffff
        dd 0xff5555, 0xff55ff, 0xffff55, 0xffffff
