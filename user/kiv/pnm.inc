; Netpbm P1..P6. A staged scanline index lets plain images be read in
; either direction without retaining their full raster in memory.

; EBX = format digit minus '1'. The header starts at file offset 2.
parse_pnm:
        mov     esi, 2
        call    pnm_byte
        call    pnm_space
        jnc     image_invalid
        call    pnm_uint
        dec     eax
        cmp     eax, MAX_DIMENSION - 1
        ja      image_invalid
        inc     eax
        mov     [rbp + image_width], eax
        call    pnm_uint
        dec     eax
        cmp     eax, MAX_DIMENSION - 1
        ja      image_invalid
        inc     eax
        mov     [rbp + image_height], eax
        cmp     ebx, 3
        setb    [rbp + image_pnm_ascii]
        mov     eax, ebx
        cmp     eax, 3
        jb      .type
        sub     eax, 3
.type:
        cmp     eax, 0
        je      .bitmap
        lea     eax, [rax + rax - 1]
        shl     eax, 3
        mov     [rbp + image_bits], eax
        call    pnm_uint
        dec     eax
        cmp     eax, 65534
        ja      image_invalid
        inc     eax
        mov     [rbp + image_max], eax
        jmp     .stride
.bitmap:
        mov     dword [rbp + image_palette], 0xffffff
        mov     dword [rbp + image_bits], 8
        cmp     ebx, 3
        jne     .stride
        mov     dword [rbp + image_bits], 1
        mov     eax, [rbp + image_width]
        add     eax, 7
        shr     eax, 3
        mov     [rbp + image_stride], eax
        jmp     .raster
.stride:
        mov     ecx, [rbp + image_bits]
        shr     ecx, 3
        cmp     dword [rbp + image_max], 255
        jbe     .width
        add     ecx, ecx
.width:
        imul    ecx, [rbp + image_width]
        mov     [rbp + image_stride], ecx
.raster:
        cmp     byte [rbp + image_pnm_ascii], 0
        jne     pnm_index_rows
        ; Consume only the binary header separator, preserving raster
        ; bytes whose values also represent whitespace or a comment.
        call    pnm_byte
        cmp     eax, '#'
        jne     .separator
        call    pnm_comment
.separator:
        call    pnm_space
        jnc     image_invalid
        inc     esi
        cmp     eax, 13
        jne     .offset
        call    pnm_byte
        cmp     eax, 10
        jne     .offset
        inc     esi
.offset:
        mov     [rbp + image_offset], rsi
        jmp     image_valid

pnm_index_rows:
        call    stage_image_rows
        mov     r12, rax
        mov     ebx, [rbp + image_height]
        xor     r15d, r15d              ; validation without a destination
.row:
        mov     [r12], rsi
        add     r12, 8
        call    pnm_plain_row
        test    eax, eax
        jnz     image_invalid
        dec     ebx
        jnz     .row
        jmp     image_valid

; EAX output row index. A successful read fills the ordinary scanline.
pnm_scanline:
        push    rbx
        push    r13
        push    r14
        push    r15
        mov     ebx, eax
        mov     rsi, [rbp + image_rows]
        mov     esi, dword [rsi + rax*8]
        lea     r15, [scanline]
        call    pnm_plain_row
        test    eax, eax
        jnz     .invalid
        mov     [cache_y], ebx
        jmp     .out
.invalid:
        mov     dword [cache_y], -1
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     rbx
        ret

; ESI input cursor, R15 output pointer or zero when validating.
; P1 uses one character per sample. P2/P3 use decimal integers, stored
; in byte or big-endian word form for the existing scaled pixel reader.
pnm_plain_row:
        mov     r14d, [rbp + image_stride]
        xor     r13d, r13d
        cmp     dword [rbp + image_max], 255
        jbe     .sample
        inc     r13d
        shr     r14d, 1
.sample:
        cmp     dword [rbp + image_max], 0
        je      .bitmap
        call    pnm_uint
        cmp     eax, [rbp + image_max]
        ja      image_invalid
        jmp     .store
.bitmap:
        call    pnm_token
        sub     eax, '0'
        cmp     eax, 1
        ja      image_invalid
        inc     esi
.store:
        test    r15, r15
        jz      .next
        test    r13d, r13d
        jnz     .word
        mov     [r15], al
        inc     r15
        jmp     .next
.word:
        xchg    al, ah
        mov     [r15], ax
        add     r15, 2
.next:
        dec     r14d
        jnz     .sample
        jmp     image_valid

; Scan a 0..65535 decimal token. Leave its separator unconsumed.
pnm_uint:
        call    pnm_token
        xor     r8d, r8d
        sub     eax, '0'
        cmp     eax, 9
        ja      image_invalid
.digit:
        imul    r8d, 10
        add     r8d, eax
        cmp     r8d, 65535
        ja      image_invalid
        inc     esi
        call    pnm_byte
        sub     eax, '0'
        cmp     eax, 9
        jbe     .digit
        add     eax, '0'
        cmp     rsi, [rbp + image_size]
        je      .value
        cmp     eax, '#'
        je      .value
        call    pnm_space
        jnc     image_invalid
.value:
        mov     eax, r8d
        ret

; Peek at the next token after skipping whitespace and full comments.
pnm_token:
        call    pnm_byte
        cmp     eax, '#'
        jne     .space
        call    pnm_comment
.space:
        call    pnm_space
        jnc     .out
        inc     esi
        jmp     pnm_token
.out:
        ret

; ESI points to '#'. Leave the line terminator or EOF under the cursor.
pnm_comment:
        inc     esi
        call    pnm_byte
        cmp     eax, 13
        je      .out
        cmp     eax, 10
        je      .out
        test    eax, eax
        jns     pnm_comment
.out:
        ret

; Set carry for the six ASCII whitespace characters, preserving EAX.
pnm_space:
        cmp     eax, ' '
        je      .space
        lea     ecx, [rax - 9]
        cmp     ecx, 5
        ret
.space:
        stc
        ret

; Peek at ESI without advancing. A negative result indicates EOF or I/O.
pnm_byte:
        mov     edx, 1
        call    image_span
        test    rax, rax
        jz      image_invalid
        movzx   eax, byte [rax]
        ret
