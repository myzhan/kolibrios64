; Targa image data can be read in either vertical direction. RLE packets
; sometimes cross scanlines, so retain the packet offset and the pixel
; to resume at for each stored row. Keep separate indexes for pending
; and current images so a broken file cannot damage the current view.
; RSI header, RAX available bytes. Return zero for a validated image.
parse_tga:
        cmp     rax, 18
        jb      image_invalid
        movzx   eax, byte [rsi + 2]
        test    al, 8
        setnz   [rbp + image_tga_rle]
        and     al, not 8
        lea     edx, [rax - 1]
        cmp     edx, 2
        ja      image_invalid
        mov     [rbp + image_tga], al
        cmp     al, 1
        sete    dl
        cmp     [rsi + 1], dl
        jne     image_invalid

        movzx   eax, word [rsi + 12]
        dec     eax
        cmp     eax, MAX_DIMENSION - 1
        ja      image_invalid
        inc     eax
        mov     [rbp + image_width], eax
        movzx   edx, word [rsi + 14]
        dec     edx
        cmp     edx, MAX_DIMENSION - 1
        ja      image_invalid
        inc     edx
        mov     [rbp + image_height], edx
        movzx   ecx, byte [rsi + 17]
        test    ecx, 0xc0              ; interleaved rows have a different layout
        jnz     image_invalid
        test    ecx, 0x10
        setnz   [rbp + image_tga_right]
        test    ecx, 0x20
        setz    [rbp + image_bottom_up]
        and     ecx, 15
        mov     [rbp + image_tga_alpha], cl

        movzx   edx, byte [rsi + 16]
        mov     [rbp + image_bits], edx
        cmp     byte [rbp + image_tga], 2
        je      .truecolor
        cmp     edx, 8
        je      .depth
        cmp     edx, 16
        jne     image_invalid
        jmp     .depth
.truecolor:
        cmp     edx, 15
        je      .depth
        cmp     edx, 16
        je      .depth
        cmp     edx, 24
        je      .depth
        cmp     edx, 32
        jne     image_invalid
.depth:
        add     edx, 7
        shr     edx, 3
        mov     [rbp + image_tga_bytes], dl
        imul    eax, edx
        mov     [rbp + image_stride], eax
        movzx   eax, byte [rsi]
        add     eax, 18
        mov     [rbp + image_offset], rax
        cmp     byte [rbp + image_tga], 1
        jne     .raster
        call    tga_palette
        test    eax, eax
        jnz     image_invalid
.raster:
        mov     esi, dword [rbp + image_offset]
        cmp     byte [rbp + image_tga_rle], 0
        jne     tga_index_rows
        mov     eax, [rbp + image_stride]
        imul    eax, [rbp + image_height]
        add     eax, esi
        cmp     rax, [rbp + image_size]
        ja      image_invalid
        cmp     byte [rbp + image_tga], 1
        jne     image_valid

        mov     r13d, esi
        mov     r14d, eax
        movzx   r15d, byte [rbp + image_tga_bytes]
.validate_raw:
        mov     edx, r14d
        sub     edx, r13d
        mov     ecx, IMAGE_INPUT_BYTES
        cmp     edx, ecx
        cmova   edx, ecx
        mov     esi, r13d
        call    image_span
        test    rax, rax
        jz      image_invalid
        add     r13d, edx
        mov     ecx, edx
        cmp     r15d, 2
        jne     .check_raw
        shr     ecx, 1
.check_raw:
        call    tga_check_indices
        test    eax, eax
        jnz     image_invalid
        cmp     r13d, r14d
        jb      .validate_raw
        jmp     image_valid

tga_palette:
        movzx   r12d, word [rsi + 3]
        movzx   r13d, word [rsi + 5]
        lea     eax, [r13 - 1]
        cmp     eax, 255
        ja      image_invalid
        lea     eax, [r12 + r13]
        mov     ecx, 65536
        cmp     dword [rbp + image_bits], 16
        je      .limit
        mov     ecx, 256
.limit:
        cmp     eax, ecx
        ja      image_invalid
        mov     [rbp + image_tga_first], r12d
        mov     [rbp + image_palette_size], r13d
        movzx   r14d, byte [rsi + 7]
        cmp     r14d, 15
        je      .depth
        cmp     r14d, 16
        je      .depth
        cmp     r14d, 24
        je      .depth
        cmp     r14d, 32
        jne     image_invalid
.depth:
        lea     r15d, [r14 + 7]
        shr     r15d, 3
        mov     edx, r13d
        imul    edx, r15d
        mov     esi, dword [rbp + image_offset]
        call    image_span
        test    rax, rax
        jz      image_invalid
        add     [rbp + image_offset], rdx
        mov     rsi, rax
        xor     ebx, ebx
.entry:
        mov     eax, [rsi]
        cmp     r15d, 2
        je      .packed
        and     eax, 0xffffff
        jmp     .store
.packed:
        call    tga_bgr555
.store:
        mov     [rbp + image_palette + rbx*4], eax
        add     rsi, r15
        inc     ebx
        cmp     ebx, r13d
        jb      .entry
        jmp     image_valid

; ESI packet offset. Return RAX payload, ECX pixel count, EDX next
; packet offset and R11D repeat flag. Zero RAX means broken input.
tga_packet:
        mov     edx, 1
        call    image_span
        test    rax, rax
        jz      .out
        movzx   r8d, byte [rax]
        mov     r9d, r8d
        and     r8d, 127
        inc     r8d
        mov     edx, 1
        test    r9d, 128
        cmovz   edx, r8d
        movzx   eax, byte [rbp + image_tga_bytes]
        imul    edx, eax
        inc     esi
        call    image_span
        mov     ecx, r8d
        add     edx, esi
        shr     r9d, 7
        mov     r11d, r9d
.out:
        ret

; RAX palette index stream, ECX index count. Check the palette origin
; and length before installing a new image.
tga_check_indices:
        mov     rsi, rax
.next:
        movzx   eax, byte [rsi]
        inc     rsi
        cmp     byte [rbp + image_tga_bytes], 1
        je      .check
        movzx   eax, word [rsi - 1]
        inc     rsi
.check:
        sub     eax, [rbp + image_tga_first]
        cmp     eax, [rbp + image_palette_size]
        jae     image_invalid
        dec     ecx
        jnz     .next
        jmp     image_valid

tga_index_rows:
        call    stage_image_rows
        mov     r12, rax
        mov     r13d, esi
        xor     r14d, r14d              ; consumed pixels in current packet
        mov     ebx, [rbp + image_height]
.row:
        mov     [r12], r13d
        mov     [r12 + 4], r14d
        add     r12, 8
        mov     r15d, [rbp + image_width]
.packet:
        mov     esi, r13d
        call    tga_packet
        test    rax, rax
        jz      image_invalid
        mov     r10d, ecx
        cmp     byte [rbp + image_tga], 1
        jne     .consume
        mov     edi, 1
        test    r11d, r11d
        cmovnz  ecx, edi
        call    tga_check_indices
        test    eax, eax
        jnz     image_invalid
.consume:
        sub     r10d, r14d
        cmp     r15d, r10d
        jb      .partial
        mov     r13d, edx
        xor     r14d, r14d
        sub     r15d, r10d
        jnz     .packet
        jmp     .next_row
.partial:
        add     r14d, r15d
.next_row:
        dec     ebx
        jnz     .row
        test    r14d, r14d
        jnz     image_invalid
        jmp     image_valid

; RLE path of load_scanline. Raw file-order samples are unpacked here;
; read_tga_pixel applies horizontal orientation and color conversion.
tga_scanline:
        push    rbx
        push    r13
        push    r14
        push    r15
        mov     ebx, eax
        cmp     byte [rbp + image_bottom_up], 0
        je      .row
        not     eax
        add     eax, [rbp + image_height]
.row:
        mov     rdx, [rbp + image_rows]
        mov     r13d, [rdx + rax*8]
        mov     r14d, [rdx + rax*8 + 4]
        mov     r15d, [rbp + image_width]
        lea     rdi, [scanline]
        push    rdi
.packet:
        mov     esi, r13d
        call    tga_packet
        test    rax, rax
        jz      .failure
        mov     r13d, edx
        cmp     ecx, r14d
        jbe     .failure
        sub     ecx, r14d
        cmp     ecx, r15d
        cmova   ecx, r15d
        sub     r15d, ecx
        movzx   edx, byte [rbp + image_tga_bytes]
        mov     rdi, [rsp]
        test    r11d, r11d
        jnz     .repeat
        imul    r14d, edx
        lea     rsi, [rax + r14]
        imul    ecx, edx
        rep movsb
        jmp     .advance
.repeat:
        mov     eax, [rax]
.copy_pixel:
        mov     [rdi], eax
        add     rdi, rdx
        dec     ecx
        jnz     .copy_pixel
.advance:
        mov     [rsp], rdi
        xor     r14d, r14d
        test    r15d, r15d
        jnz     .packet
        mov     [cache_y], ebx
        xor     eax, eax
        jmp     .done
.failure:
        mov     dword [cache_y], -1
        mov     eax, -1
.done:
        add     rsp, 8
        pop     r15
        pop     r14
        pop     r13
        pop     rbx
        ret

read_tga_pixel:
        cmp     byte [rbp + image_tga_right], 0
        je      .sample
        not     eax
        add     eax, [rbp + image_width]
.sample:
        movzx   edx, byte [rbp + image_tga_bytes]
        imul    eax, edx
        mov     eax, [rsi + rax]
        cmp     byte [rbp + image_tga], 1
        je      .indexed
        cmp     byte [rbp + image_tga], 3
        je      .gray
        cmp     edx, 2
        je      .packed
        mov     ecx, eax
        and     eax, 0xffffff
        cmp     edx, 4
        jne     .out
        cmp     byte [rbp + image_tga_alpha], 8
        jne     .out
        mov     edx, ecx
        shr     edx, 24
        jmp     png_alpha
.indexed:
        cmp     edx, 1
        jne     .index_word
        movzx   eax, al
        jmp     .lookup
.index_word:
        movzx   eax, ax
.lookup:
        sub     eax, [rbp + image_tga_first]
        cmp     eax, [rbp + image_palette_size]
        jae     .black
        mov     eax, [rbp + image_palette + rax*4]
        ret
.gray:
        mov     ecx, eax
        movzx   eax, al
        imul    eax, 0x010101
        cmp     edx, 2
        jne     .out
        cmp     byte [rbp + image_tga_alpha], 8
        jne     .out
        movzx   edx, ch
        jmp     png_alpha
.packed:
        cmp     dword [rbp + image_bits], 16
        jne     tga_bgr555
        cmp     byte [rbp + image_tga_alpha], 1
        jne     tga_bgr555
        test    eax, 0x8000
        jnz     tga_bgr555
.black:
        xor     eax, eax
.out:
        ret

; Convert BGR555 to 8 bits per channel by replicating each high bit group.
tga_bgr555:
        mov     ecx, eax
        and     eax, 31
        lea     edx, [rax*8]
        shr     eax, 2
        or      edx, eax
        mov     eax, ecx
        shr     eax, 5
        and     eax, 31
        mov     edi, eax
        shl     eax, 11
        and     edi, 28
        shl     edi, 6
        or      edx, eax
        or      edx, edi
        shr     ecx, 10
        and     ecx, 31
        mov     eax, ecx
        shl     eax, 19
        and     ecx, 28
        shl     ecx, 14
        or      eax, ecx
        or      eax, edx
        ret
