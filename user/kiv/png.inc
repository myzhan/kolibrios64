; Streaming PNG container, filters and pixel conversion.
PNG_INPUT_BYTES = 4096
PNG_SIGNATURE = 0x0a1a0a0d474e5089
PNG_IHDR = 'IHDR'
PNG_IDAT = 'IDAT'
PNG_IEND = 'IEND'
PNG_PLTE = 'PLTE'
PNG_TRNS = 'tRNS'

macro png_storage
png_input     rb PNG_INPUT_BYTES
png_previous  rb MAX_DIMENSION * 8
png_small     rb 13
png_pos       rq 1
png_end       rq 1
png_file_end  rq 1
png_left      rd 1
png_crc       rd 1
png_type      rd 1
png_rows      rd 1
png_row_bytes rd 1
png_active_fd rd 1
png_active_start rq 1
end macro

parse_png:
        call    png_reset
        test    eax, eax
        jnz     png_bad
png_validate_rows:
        cmp     byte [rbp + image_png_interlace], 0
        jne     .interlaced
.loop:
        call    png_row
        test    eax, eax
        jnz     .out
        mov     eax, [png_rows]
        cmp     eax, [rbp + image_height]
        jb      .loop
        call    inflate_next
        cmp     eax, -2
        jne     png_bad
        call    png_finish
.out:
        ret
.interlaced:
        xor     edi, edi
        mov     esi, 1
        jmp     png_decode_raster

; Fetch a decoded logical row EAX, restarting the stream on backward seeks.
png_scanline:
        push    rbx
        mov     ebx, eax
        mov     eax, [rbp + image_fd]
        cmp     eax, [png_active_fd]
        jne     .reset
        mov     rax, [rbp + image_png_start]
        cmp     rax, [png_active_start]
        jne     .reset
        lea     eax, [rbx + 1]
        cmp     eax, [png_rows]
        jae     .advance
.reset:
        call    png_reset
        test    eax, eax
        jnz     .out
.advance:
        cmp     ebx, [png_rows]
        jb      .cached
        call    png_row
        test    eax, eax
        jz      .advance
        jmp     .out
.cached:
        mov     [cache_y], ebx
        xor     eax, eax
.out:
        pop     rbx
        ret

png_reset:
        push    rbx
        push    r12
        mov     dword [png_active_fd], -1
        mov     rbx, [rbp + image_png_start]
        lea     rsi, [rbx + 8]
        call    seek_image
        lea     rsi, [rbx + 8]
        cmp     rax, rsi
        jne     .bad
        mov     qword [png_pos], 0
        mov     qword [png_end], 0
        mov     [png_file_end], rsi
        mov     dword [png_rows], 0
        mov     dword [rbp + image_palette_size], 0
        mov     byte [rbp + image_trns], 0
        call    png_chunk_next
        test    eax, eax
        jnz     .bad
        cmp     dword [png_type], PNG_IHDR
        jne     .bad
        cmp     dword [png_left], 13
        jne     .bad
        lea     rbx, [png_small]
        xor     r12d, r12d
.header:
        call    png_chunk_byte
        test    eax, eax
        js      .bad
        mov     [rbx + r12], al
        inc     r12d
        cmp     r12d, 13
        jb      .header
        call    png_chunk_end
        test    eax, eax
        jnz     .bad
        call    png_geometry
        test    eax, eax
        jnz     .bad
.next:
        call    png_chunk_next
        test    eax, eax
        jnz     .bad
        mov     eax, [png_type]
        cmp     eax, PNG_IDAT
        je      .idat
        cmp     eax, PNG_PLTE
        je      .palette
        cmp     eax, PNG_TRNS
        je      .transparent
        test    al, 32
        jz      .bad
        call    png_skip_chunk
        test    eax, eax
        jnz     .bad
        jmp     .next
.palette:
        call    png_palette
        test    eax, eax
        jnz     .bad
        jmp     .next
.transparent:
        call    png_transparent
        test    eax, eax
        jnz     .bad
        jmp     .next
.idat:
        cmp     byte [rbp + image_png_type], 3
        jne     .inflate
        cmp     dword [rbp + image_palette_size], 0
        je      .bad
.inflate:
        call    inflate_start
        test    eax, eax
        jnz     .bad
        lea     rdi, [png_previous]
        mov     ecx, [rbp + image_stride]
        rep stosb
        mov     eax, [rbp + image_fd]
        mov     [png_active_fd], eax
        mov     rax, [rbp + image_png_start]
        mov     [png_active_start], rax
        xor     eax, eax
        jmp     .out
.bad:
        mov     eax, -1
.out:
        pop     r12
        pop     rbx
        ret

png_geometry:
        lea     rdx, [png_small]
        mov     eax, [rdx]
        bswap   eax
        dec     eax
        cmp     eax, MAX_DIMENSION - 1
        ja      png_bad
        inc     eax
        mov     [rbp + image_width], eax
        mov     eax, [rdx + 4]
        bswap   eax
        dec     eax
        cmp     eax, MAX_DIMENSION - 1
        ja      png_bad
        inc     eax
        mov     [rbp + image_height], eax
        cmp     word [rdx + 10], 0
        jne     png_bad
        mov     al, [rdx + 12]
        cmp     al, 1
        ja      png_bad
        mov     [rbp + image_png_interlace], al
        movzx   ecx, byte [rdx + 8]
        cmp     ecx, 16
        ja      png_bad
        mov     [rbp + image_png_depth], cl
        movzx   eax, byte [rdx + 9]
        cmp     eax, 6
        ja      png_bad
        mov     [rbp + image_png_type], al
        lea     rdx, [png_color_rules]
        movzx   r8d, word [rdx + rax*4]
        bt      r8d, ecx
        jc      .channels
        cmp     ecx, 16
        jne     png_bad
        cmp     eax, 3
        je      png_bad
        cmp     byte [rdx + rax*4 + 2], 0
        je      png_bad
.channels:
        movzx   eax, byte [rdx + rax*4 + 2]
        imul    eax, ecx
        mov     [rbp + image_bits], eax
        lea     edx, [rax + 7]
        shr     edx, 3
        mov     [rbp + image_filter_bpp], dl
        imul    eax, [rbp + image_width]
        add     eax, 7
        shr     eax, 3
        mov     [rbp + image_stride], eax
        mov     [png_row_bytes], eax
        mov     byte [rbp + image_png], 1
        xor     eax, eax
        ret

; Flags for depths 1/2/4/8, then channel count. 16-bit validated separately.
png_color_rules:
        dw 0x116, 1
        dw 0, 0
        dw 0x100, 3
        dw 0x116, 1
        dw 0x100, 2
        dw 0, 0
        dw 0x100, 4

png_palette:
        push    rbx
        push    r12
        cmp     dword [rbp + image_palette_size], 0
        jne     .bad
        cmp     byte [rbp + image_png_type], 0
        je      .bad
        cmp     byte [rbp + image_png_type], 4
        je      .bad
        mov     eax, [png_left]
        cmp     eax, 768
        ja      .bad
        xor     edx, edx
        mov     ecx, 3
        div     ecx
        test    eax, eax
        jz      .bad
        test    edx, edx
        jnz     .bad
        cmp     byte [rbp + image_png_type], 3
        jne     .size
        movzx   ecx, byte [rbp + image_png_depth]
        mov     edx, 1
        shl     edx, cl
        cmp     eax, edx
        ja      .bad
.size:
        mov     [rbp + image_palette_size], eax
        lea     rbx, [rbp + image_palette]
        mov     r12d, eax
.entry:
        call    png_chunk_byte
        test    eax, eax
        js      .bad
        mov     [rbx + 2], al
        call    png_chunk_byte
        test    eax, eax
        js      .bad
        mov     [rbx + 1], al
        call    png_chunk_byte
        test    eax, eax
        js      .bad
        mov     [rbx], al
        mov     byte [rbx + 3], 255
        add     rbx, 4
        dec     r12d
        jnz     .entry
        call    png_chunk_end
        jmp     .out
.bad:
        mov     eax, -1
.out:
        pop     r12
        pop     rbx
        ret

png_transparent:
        push    rbx
        cmp     byte [rbp + image_trns], 0
        jne     .bad
        mov     byte [rbp + image_trns], 1
        cmp     byte [rbp + image_png_type], 3
        jne     .key
        mov     eax, [png_left]
        test    eax, eax
        jz      .bad
        cmp     eax, [rbp + image_palette_size]
        ja      .bad
        lea     rbx, [rbp + image_palette + 3]
.palette:
        cmp     dword [png_left], 0
        je      .check
        call    png_chunk_byte
        test    eax, eax
        js      .bad
        mov     [rbx], al
        add     rbx, 4
        jmp     .palette
.key:
        mov     eax, [png_left]
        cmp     byte [rbp + image_png_type], 0
        jne     .rgb
        cmp     eax, 2
        jne     .bad
        jmp     .key_data
.rgb:
        cmp     byte [rbp + image_png_type], 2
        jne     .bad
        cmp     eax, 6
        jne     .bad
.key_data:
        lea     rbx, [rbp + image_png_key]
.key_byte:
        cmp     dword [png_left], 0
        je      .check
        call    png_chunk_byte
        test    eax, eax
        js      .bad
        mov     [rbx], al
        inc     rbx
        jmp     .key_byte
.check:
        call    png_chunk_end
        pop     rbx
        ret
.bad:
        mov     eax, -1
        pop     rbx
        ret

inflate_source_byte:
png_zbyte:
        cmp     dword [png_left], 0
        jne     png_chunk_byte
        call    png_chunk_end
        test    eax, eax
        jnz     png_bad
        call    png_chunk_next
        test    eax, eax
        jnz     png_bad
        cmp     dword [png_type], PNG_IDAT
        jne     png_bad
        jmp     png_zbyte

png_finish:
        cmp     dword [png_left], 0
        jne     png_bad
        call    png_chunk_end
        test    eax, eax
        jnz     png_bad
.next:
        call    png_chunk_next
        test    eax, eax
        jnz     png_bad
        mov     eax, [png_type]
        cmp     eax, PNG_IEND
        je      .end
        cmp     eax, PNG_IDAT
        je      .empty_idat
        test    al, 32
        jz      png_bad
        call    png_skip_chunk
        test    eax, eax
        jnz     png_bad
        jmp     .next
.empty_idat:
        cmp     dword [png_left], 0
        jne     png_bad
        call    png_chunk_end
        test    eax, eax
        jnz     png_bad
        jmp     .next
.end:
        cmp     dword [png_left], 0
        jne     png_bad
        call    png_chunk_end
        test    eax, eax
        jnz     png_bad
        mov     rdx, [png_pos]
        sub     rdx, [png_end]
        add     rdx, [png_file_end]
        cmp     rdx, [rbp + image_size]
        jne     png_bad
        ret

png_skip_chunk:
        cmp     dword [png_left], 0
        je      png_chunk_end
        call    png_chunk_byte
        test    eax, eax
        js      png_bad
        jmp     png_skip_chunk

png_chunk_next:
        push    rbx
        push    r12
        call    png_file_be32
        jc      .bad
        test    eax, eax
        js      .bad
        mov     [png_left], eax
        mov     edx, eax
        add     rdx, 8
        add     rdx, [png_file_end]
        add     rdx, [png_pos]
        sub     rdx, [png_end]
        cmp     rdx, [rbp + image_size]
        ja      .bad
        xor     r12d, r12d
        xor     ebx, ebx
        mov     dword [png_crc], -1
.type:
        call    png_file_byte
        test    eax, eax
        js      .bad
        call    png_crc_byte
        mov     ecx, ebx
        shl     ecx, 3
        shl     eax, cl
        or      r12d, eax
        inc     ebx
        cmp     ebx, 4
        jb      .type
        mov     [png_type], r12d
        xor     eax, eax
        jmp     .out
.bad:
        mov     eax, -1
.out:
        pop     r12
        pop     rbx
        ret

png_chunk_end:
        call    png_file_be32
        jc      png_bad
        not     eax
        cmp     eax, [png_crc]
        jne     png_bad
        xor     eax, eax
        ret

png_chunk_byte:
        cmp     dword [png_left], 0
        je      png_bad
        dec     dword [png_left]
        call    png_file_byte
        test    eax, eax
        js      png_bad
png_crc_byte:
        mov     edx, [png_crc]
        mov     ecx, edx
        xor     ecx, eax
        and     ecx, 255
        lea     r8, [crc32_table]
        shr     edx, 8
        xor     edx, [r8 + rcx*4]
        mov     [png_crc], edx
        ret

png_file_be32:
        push    rbx
        push    r12
        xor     ebx, ebx
        mov     r12d, 4
.byte:
        call    png_file_byte
        test    eax, eax
        js      .bad
        shl     ebx, 8
        or      ebx, eax
        dec     r12d
        jnz     .byte
        mov     eax, ebx
        clc
        jmp     .out
.bad:
        stc
.out:
        pop     r12
        pop     rbx
        ret

png_file_byte:
        mov     rdx, [png_pos]
        cmp     rdx, [png_end]
        jb      .cached
        mov     edi, [rbp + image_fd]
        lea     rsi, [png_input]
        mov     rdx, [rbp + image_size]
        sub     rdx, [png_file_end]
        jbe     png_bad
        mov     eax, PNG_INPUT_BYTES
        cmp     rdx, rax
        cmova   rdx, rax
if defined PNG_MEMORY_SOURCE
        call    png_read_input
else
        mov     eax, SYS_READ
        syscall
end if
        test    eax, eax
        jle     png_bad
        add     [png_file_end], rax
        mov     [png_end], rax
        xor     edx, edx
.cached:
        lea     rcx, [png_input]
        movzx   eax, byte [rcx + rdx]
        inc     rdx
        mov     [png_pos], rdx
        ret

png_bad:
        mov     dword [png_active_fd], -1
        mov     eax, -1
        ret

include '../common/crc32-table.inc'

; Decode the stream opened by png_reset. RDI is a packed BGRX destination
; or zero for validation only. ESI is a power-of-two sampling step.
png_decode_raster:
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,24
        mov     r13,rdi
        lea     r14d,[rsi-1]
        bsf     ecx,esi
        mov     [rsp],ecx               ; log2(sample step)
        mov     ebx,[rbp+image_width]
        add     ebx,r14d
        shr     ebx,cl                  ; destination width
        lea     r12,[png_passes]
        mov     dword [rsp+4],1
        cmp     byte [rbp+image_png_interlace],0
        je      .pass
        add     r12,4
        mov     dword [rsp+4],7
.pass:
        movzx   eax,byte [r12]
        movzx   r15d,byte [r12+1]
        cmp     r15d,[rbp+image_height]
        jae     .next_pass
        mov     ecx,[rbp+image_width]
        sub     ecx,eax
        jbe     .next_pass
        mov     eax,ecx
        dec     eax
        xor     edx,edx
        movzx   ecx,byte [r12+2]
        div     ecx
        inc     eax
        imul    eax,[rbp+image_bits]
        add     eax,7
        shr     eax,3
        mov     [png_row_bytes],eax
        mov     ecx,eax
        lea     rdi,[png_previous]
        xor     eax,eax
        rep stosb                      ; filters restart at each pass
.row:
        call    png_row
        test    eax,eax
        jnz     .bad
        test    r13,r13
        jz      .next_row
if defined PNG_RAW_OUTPUT
        call    png_raw_row
else
        test    r15d,r14d
        jnz     .next_row
        mov     ecx,[rsp]
        mov     eax,r15d
        shr     eax,cl
        imul    eax,ebx
        lea     rdx,[r13+rax*4]
        mov     [rsp+16],rdx
        movzx   eax,byte [r12]
        mov     [rsp+8],eax             ; full-image column
        mov     dword [rsp+12],0        ; sample index within this pass row
.pixel:
        test    [rsp+8],r14d
        jnz     .next_pixel
        mov     eax,[rsp+12]
        lea     rsi,[scanline]
        call    read_png_pixel
        mov     edx,[rsp+8]
        mov     ecx,[rsp]
        shr     edx,cl
        mov     rcx,[rsp+16]
        mov     [rcx+rdx*4],eax
.next_pixel:
        inc     dword [rsp+12]
        movzx   eax,byte [r12+2]
        add     eax,[rsp+8]
        mov     [rsp+8],eax
        cmp     eax,[rbp+image_width]
        jb      .pixel
end if
.next_row:
        movzx   eax,byte [r12+3]
        add     r15d,eax
        cmp     r15d,[rbp+image_height]
        jb      .row
.next_pass:
        add     r12,4
        dec     dword [rsp+4]
        jnz     .pass
        call    inflate_next
        cmp     eax,-2
        jne     .bad
        call    png_finish
        jmp     .out
.bad:
        call    png_bad
.out:
        mov     dword [png_active_fd],-1
        add     rsp,24
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        ret

png_passes:                            ; x origin, y origin, x step, y step
        db 0,0,1,1                     ; noninterlaced
        db 0,0,8,8
        db 4,0,8,8
        db 0,4,4,8
        db 2,0,4,4
        db 0,2,2,4
        db 1,0,2,2
        db 0,1,1,2

; Inflate one scanline and reconstruct it from the previous logical row.
png_row:
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        call    inflate_next
        cmp     eax, 4
        ja      .bad
        mov     ebx, eax
        lea     r12, [scanline]
        lea     r13, [png_previous]
        xor     r14d, r14d
.inflate:
        call    inflate_next
        test    eax, eax
        js      .bad
        mov     [r12 + r14], al
        inc     r14d
        cmp     r14d, [png_row_bytes]
        jb      .inflate
        test    ebx, ebx
        jz      .save
        movzx   r15d, byte [rbp + image_filter_bpp]
        neg     r15
        xor     r14d, r14d
.filter:
        xor     eax, eax
        xor     ecx, ecx
        movzx   edx, byte [r13 + r14]
        lea     r8, [r14 + r15]
        test    r8, r8
        js      .neighbor
        movzx   eax, byte [r12 + r8]
        movzx   ecx, byte [r13 + r8]
.neighbor:
        cmp     ebx, 1
        je      .apply
        cmp     ebx, 2
        jne     .average
        mov     eax, edx
        jmp     .apply
.average:
        cmp     ebx, 3
        jne     .paeth
        add     eax, edx
        shr     eax, 1
        jmp     .apply
.paeth:
        call    png_paeth
.apply:
        add     [r12 + r14], al
        inc     r14d
        cmp     r14d, [png_row_bytes]
        jb      .filter
.save:
        mov     rsi, r12
        mov     rdi, r13
        mov     ecx, [png_row_bytes]
        rep movsb
        inc     dword [png_rows]
        xor     eax, eax
        jmp     .out
.bad:
        call    png_bad
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        ret

; EAX = left, EDX = above, ECX = upper-left. Return the Paeth predictor.
png_paeth:
        mov     r8d, edx
        sub     r8d, ecx
        mov     r9d, eax
        sub     r9d, ecx
        lea     r10d, [r8 + r9]
        mov     r11d, r8d
        neg     r11d
        cmovns  r8d, r11d
        mov     r11d, r9d
        neg     r11d
        cmovns  r9d, r11d
        mov     r11d, r10d
        neg     r11d
        cmovns  r10d, r11d
        cmp     r8d, r9d
        ja      .above
        cmp     r8d, r10d
        jbe     .out
.above:
        mov     eax, edx
        cmp     r9d, r10d
        cmova   eax, ecx
.out:
        ret

; EAX logical x, RSI reconstructed scanline. Viewers composite against
; the selected matte. Shared image sheets retain straight BGRA.
read_png_pixel:
        movzx   r8d, byte [rbp + image_png_depth]
        cmp     r8d, 8
        jb      .packed
        movzx   edx, byte [rbp + image_filter_bpp]
        imul    eax, edx
        lea     r9, [rsi + rax]
        cmp     byte [rbp + image_png_type], 3
        je      .indexed_byte
        cmp     byte [rbp + image_png_type], 2
        je      .rgb
        cmp     byte [rbp + image_png_type], 6
        je      .rgb
        call    png_sample
        jmp     .gray
.packed:
        imul    eax, r8d
        mov     ecx, eax
        and     ecx, 7
        neg     ecx
        add     ecx, 8
        sub     ecx, r8d
        shr     eax, 3
        movzx   eax, byte [rsi + rax]
        shr     eax, cl
        mov     ecx, r8d
        mov     edx, 1
        shl     edx, cl
        dec     edx
        and     eax, edx
        cmp     byte [rbp + image_png_type], 3
        jne     .gray
        jmp     .palette
.indexed_byte:
        movzx   eax, byte [r9]
.palette:
        cmp     eax, [rbp + image_palette_size]
        jae     .transparent
        mov     eax, [rbp + image_palette + rax*4]
        mov     edx, eax
        shr     edx, 24
        and     eax, 0xffffff
        jmp     png_pixel_alpha
.gray:
        cmp     byte [rbp + image_trns], 0
        je      .scale_gray
        movzx   edx, word [rbp + image_png_key]
        xchg    dl, dh
        cmp     eax, edx
        je      .transparent
.scale_gray:
        cmp     r8d, 8
        ja      .gray16
        je      .gray_color
        mov     ecx, r8d
        mov     edx, 1
        shl     edx, cl
        lea     ecx, [rdx - 1]
        imul    eax, 255
        xor     edx, edx
        div     ecx
        jmp     .gray_color
.gray16:
        shr     eax, 8
.gray_color:
        imul    eax, 0x010101
        cmp     byte [rbp + image_png_type], 4
        jne     .out
        mov     r10d, eax
        call    png_sample
        cmp     r8d, 16
        jne     .gray_alpha
        shr     eax, 8
.gray_alpha:
        mov     edx, eax
        mov     eax, r10d
        jmp     png_pixel_alpha
.rgb:
        xor     r10d, r10d
        xor     r11d, r11d
        xor     edi, edi
.channel:
        call    png_sample
        movzx   edx, word [rbp + image_png_key + rdi*2]
        xchg    dl, dh
        xor     edx, eax
        or      r11d, edx
        cmp     r8d, 16
        jne     .pack
        shr     eax, 8
.pack:
        shl     r10d, 8
        or      r10d, eax
        inc     edi
        cmp     edi, 3
        jb      .channel
        cmp     byte [rbp + image_png_type], 6
        je      .rgba
        cmp     byte [rbp + image_trns], 0
        je      .opaque
        test    r11d, r11d
        jz      .transparent
.opaque:
        mov     eax, r10d
.out:
if defined PNG_KEEP_ALPHA
        or      eax, 0xff000000
end if
        ret
.rgba:
        call    png_sample
        cmp     r8d, 16
        jne     .rgb_alpha
        shr     eax, 8
.rgb_alpha:
        mov     edx, eax
        mov     eax, r10d
        jmp     png_pixel_alpha
.transparent:
        mov     eax, [rbp + image_png_matte]
        ret

png_sample:
        movzx   eax, byte [r9]
        inc     r9
        cmp     r8d, 16
        jne     .out
        shl     eax, 8
        mov     al, [r9]
        inc     r9
.out:
        ret

; The normal viewer composites PNG on black. Icon strips use white.
png_pixel_alpha:
if defined PNG_KEEP_ALPHA
        shl     edx, 24
        or      eax, edx
        ret
end if
        cmp     dword [rbp + image_png_matte], 0
        je      png_alpha
blend_white:
        xor     eax, 0xffffff
        call    png_alpha
        xor     eax, 0xffffff
        ret

; EAX = color and EDX = opacity (0..255).
png_alpha:
        cmp     edx, 255
        je      .out
        mov     r8d, eax
        mov     r9d, edx
        xor     r10d, r10d
        xor     edi, edi
        mov     r11d, 255
.channel:
        movzx   eax, r8b
        imul    eax, r9d
        add     eax, 127
        xor     edx, edx
        div     r11d
        mov     ecx, edi
        shl     eax, cl
        or      r10d, eax
        shr     r8d, 8
        add     edi, 8
        cmp     edi, 24
        jb      .channel
        mov     eax, r10d
.out:
        ret
