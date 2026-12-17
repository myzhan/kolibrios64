; ICO/CUR entries form one horizontal strip in directory order, as in
; the original viewer. DIB and PNG rows are composed on demand.
ICON_EDGE = 256
ICON_WHITE = 0xffffff
ICON_DIR_BYTES = 16
ICON_MASK_BYTES = ICON_EDGE / 8

virtual at 0
        icon_x          rd 1
        icon_width      rd 1
        icon_height     rd 1
        icon_start      rd 1
        icon_end        rd 1
        icon_xor        rd 1
        icon_and        rd 1
        icon_stride     rd 1
        icon_mask_size  rd 1
        icon_palette    rd 1
        icon_colors     rd 1
        icon_entry_size db 1
        icon_bits       db 1
        icon_top_down   db 1
        icon_png_interlace = icon_top_down
        icon_alpha      db 1
        icon_red_mask   rd 1
        icon_green_mask rd 1
        icon_blue_mask  rd 1
        icon_alpha_mask rd 1
        ICON_BYTES = $
end virtual

; The staging index is also used for Netpbm and TGA row offsets.
ICON_LIMIT = MAX_DIMENSION * 8 / ICON_BYTES
if ICON_BYTES <> 64
        err 'unexpected ICO/CUR directory index layout'
end if

macro icon_storage
icon_png        rb IMAGE_RECORD_BYTES
icon_pixels     rd MAX_DIMENSION
icon_mask       rb ICON_MASK_BYTES
icon_color_data rb 256 * 4 + 1
icon_adam_pixels rq 1
icon_adam_fd    rd 1
icon_adam_start rq 1
end macro

; RSI header with a recognized ICO or CUR signature and at least 6 bytes.
parse_icon:
        mov     dword [icon_adam_fd],-1
        movzx   ebx, word [rsi + 4]
        test    ebx, ebx
        jz      image_invalid
        mov     r12d, 6
        imul    r13d, ebx, ICON_DIR_BYTES
        add     r13d, r12d
        cmp     r13, [rbp + image_size]
        ja      image_invalid
        call    stage_image_rows
        mov     r14, rax
.entry:
        cmp     dword [rbp + image_icon_count], ICON_LIMIT
        jae     image_invalid
        push    rbx
        push    r12
        push    r13
        call    icon_validate_entry
        pop     r13
        pop     r12
        pop     rbx
        test    eax, eax
        jnz     .next
        mov     edx, [rbp + image_width]
        cmp     dword [rbp + image_icon_count], 0
        je      .position
        inc     edx
.position:
        mov     [r14 + icon_x], edx
        add     edx, [r14 + icon_width]
        cmp     edx, MAX_DIMENSION
        ja      image_invalid
        mov     [rbp + image_width], edx
        mov     edx, [r14 + icon_height]
        cmp     edx, [rbp + image_height]
        cmovb   edx, [rbp + image_height]
        mov     [rbp + image_height], edx
        inc     dword [rbp + image_icon_count]
        add     r14, ICON_BYTES
.next:
        add     r12d, ICON_DIR_BYTES
        dec     ebx
        jnz     .entry
        cmp     dword [rbp + image_icon_count], 0
        je      image_invalid
        jmp     image_valid

; R12D directory entry offset, R13D directory end, R14 staged metadata.
icon_validate_entry:
        mov     rdi, r14
        mov     ecx, ICON_BYTES / 4
        xor     eax, eax
        rep stosd
        mov     esi, r12d
        mov     edx, ICON_DIR_BYTES
        call    image_span
        test    rax, rax
        jz      image_invalid
        cmp     byte [rax + 3], 0
        jne     image_invalid
        movzx   ecx, byte [rax]
        movzx   edx, byte [rax + 1]
        mov     edi, ICON_EDGE
        test    ecx, ecx
        cmovz   ecx, edi
        test    edx, edx
        cmovz   edx, edi
        mov     [r14 + icon_width], ecx
        mov     [r14 + icon_height], edx

        mov     esi, [rax + 12]
        cmp     esi, r13d
        jb      image_invalid
        mov     edx, [rax + 8]
        cmp     edx, 12
        jb      image_invalid
        lea     rax, [rsi + rdx]
        cmp     rax, [rbp + image_size]
        ja      image_invalid
        mov     [r14 + icon_start], esi
        mov     [r14 + icon_end], eax
        mov     edx, 12
        call    image_span
        test    rax, rax
        jz      image_invalid
        mov     rdx, PNG_SIGNATURE
        cmp     [rax], rdx
        je      icon_validate_png
        jmp     icon_validate_dib

icon_validate_png:
        push    rbp
        call    icon_png_view
        call    parse_png
        test    eax, eax
        jnz     .out
        mov     al,[rbp+image_png_interlace]
        mov     [r14+icon_png_interlace],al
        xor     eax,eax
        mov     ecx, [rbp + image_width]
        cmp     ecx, [r14 + icon_width]
        jne     .bad
        mov     ecx, [rbp + image_height]
        cmp     ecx, [r14 + icon_height]
        je      .out
.bad:
        mov     eax, -1
.out:
        pop     rbp
        ret

; Borrow the PNG decoder with a subfile extent and an independent image
; record, so the strip's geometry and palette stay separate.
icon_png_view:
        mov     eax, [rbp + image_fd]
        lea     rbp, [icon_png]
        mov     [rbp + image_fd], eax
        mov     eax, [r14 + icon_start]
        mov     [rbp + image_png_start], rax
        mov     eax, [r14 + icon_end]
        mov     [rbp + image_size], rax
        mov     dword [rbp + image_png_matte], ICON_WHITE
        ret

; Check a BITMAPCOREHEADER or an uncompressed/bitfield Windows DIB.
; Both XOR pixels and the 1-bit AND mask have dword-aligned rows.
icon_validate_dib:
        mov     rbx, rax
        mov     r12d, [rax]
        mov     r13d, [r14 + icon_end]
        mov     esi, [r14 + icon_start]
        lea     rax, [rsi + r12]
        cmp     rax, r13
        ja      image_invalid
        mov     r13d, eax
        xor     r15d, r15d               ; declared palette size
        xor     r11d, r11d               ; core header uses BI_RGB
        cmp     r12d, 12
        je      .core
        cmp     r12d, 40
        jb      image_invalid
        mov     edx, 40
        call    image_span
        test    rax, rax
        jz      image_invalid
        mov     r11d, [rax + 16]         ; compression
        cmp     word [rax + 12], 1
        jne     image_invalid
        mov     ecx, [rax + 4]
        mov     edx, [rax + 8]
        movzx   ebx, word [rax + 14]
        mov     r15d, [rax + 32]
        mov     byte [r14 + icon_entry_size], 4
        jmp     .geometry
.core:
        cmp     word [rbx + 8], 1
        jne     image_invalid
        movzx   ecx, word [rbx + 4]
        movsx   edx, word [rbx + 6]
        movzx   ebx, word [rbx + 10]
        mov     byte [r14 + icon_entry_size], 3
.geometry:
        cmp     ecx, [r14 + icon_width]
        jne     image_invalid
        test    edx, edx
        sets    [r14 + icon_top_down]
        jns     .height
        neg     edx
.height:
        mov     eax, [r14 + icon_height]
        add     eax, eax
        cmp     edx, eax
        jne     image_invalid
        mov     [r14 + icon_bits], bl
        test    r11d, r11d
        jz      .depth
        call    icon_bitfields
        test    eax, eax
        jnz     image_invalid
.depth:
        cmp     ebx, 32
        je      .offsets
        cmp     ebx, 24
        je      .offsets
        cmp     ebx, 16
        je      .offsets
        cmp     ebx, 8
        je      .indexed
        cmp     ebx, 4
        je      .indexed
        cmp     ebx, 1
        jne     image_invalid
.indexed:
        mov     ecx, ebx
        mov     eax, 1
        shl     eax, cl
        test    r15d, r15d
        cmovz   r15d, eax
        cmp     r15d, eax
        ja      image_invalid
        mov     [r14 + icon_colors], r15d
.offsets:
        mov     [r14 + icon_palette], r13d
        movzx   eax, byte [r14 + icon_entry_size]
        imul    rax, r15
        add     rax, r13
        mov     edx, [r14 + icon_end]
        cmp     rax, rdx
        ja      image_invalid
        mov     [r14 + icon_xor], eax

        mov     ecx, [r14 + icon_width]
        imul    ecx, ebx
        add     ecx, 31
        shr     ecx, 5
        shl     ecx, 2
        mov     [r14 + icon_stride], ecx
        imul    ecx, [r14 + icon_height]
        add     rax, rcx
        cmp     rax, rdx
        ja      image_invalid
        mov     r13d, eax
        mov     ecx, [r14 + icon_width]
        add     ecx, 31
        shr     ecx, 5
        shl     ecx, 2
        mov     r12d, ecx
        imul    ecx, [r14 + icon_height]
        add     rax, rcx
        cmp     rax, rdx
        ja      .no_mask
        mov     [r14 + icon_mask_size], r12d
        mov     [r14 + icon_and], r13d
        jmp     .alpha
.no_mask:
        cmp     r13d, edx
        jne     image_invalid
        cmp     dword [r14 + icon_alpha_mask], 0
        jne     image_valid
        cmp     ebx, 32
        jne     image_invalid
        cmp     dword [r14 + icon_red_mask], 0
        jne     image_invalid
.alpha:
        cmp     ebx, 32
        jne     image_valid
        cmp     dword [r14 + icon_red_mask], 0
        jne     image_valid
        call    icon_find_alpha
        test    eax, eax
        js      image_invalid
        mov     [r14 + icon_alpha], al
        or      eax, [r14 + icon_mask_size]
        jz      image_invalid
        jmp     image_valid

; R11D compression, EBX depth, R12D header size, R13D table offset.
; A 40-byte header stores masks immediately before the palette.
icon_bitfields:
        cmp     r11d, 3                  ; BI_BITFIELDS
        je      .depth
        cmp     r11d, 6                  ; BI_ALPHABITFIELDS
        jne     image_invalid
.depth:
        cmp     ebx, 16
        je      .width
        cmp     ebx, 32
        jne     image_invalid
.width:
        mov     edx, 12
        cmp     r11d, 6
        je      .rgba
        cmp     r12d, 56
        jb      .location
.rgba:
        mov     edx, 16
.location:
        mov     esi, [r14 + icon_start]
        add     esi, 40
        lea     rax, [rsi + rdx]
        mov     ecx, [r14 + icon_end]
        cmp     rax, rcx
        ja      image_invalid
        cmp     r12d, 40
        je      .external
        cmp     rax, r13
        ja      image_invalid
        jmp     .read
.external:
        mov     r13d, eax
.read:
        push    r11
        call    image_span
        pop     r11
        test    rax, rax
        jz      image_invalid
        mov     rdi, rax
        mov     r8d, 0xffffffff
        cmp     ebx, 16
        jne     .masks
        mov     r8d, 0xffff
.masks:
        lea     rsi, [r14 + icon_red_mask]
        xor     r9d, r9d
        mov     r10d, 3
        cmp     edx, 16
        jne     .channel
        cmp     dword [rdi + 12], 0
        jne     .alpha
        cmp     r11d, 6
        je      image_invalid
        jmp     .channel
.alpha:
        inc     r10d
.channel:
        mov     eax, [rdi]
        test    eax, eax
        jz      image_invalid
        test    r9d, eax
        jnz     image_invalid
        mov     ecx, r8d
        and     ecx, eax
        cmp     ecx, eax
        jne     image_invalid
        bsf     ecx, eax
        shr     eax, cl
        lea     ecx, [rax + 1]
        test    ecx, eax
        jnz     image_invalid
        mov     eax, [rdi]
        mov     [rsi], eax
        or      r9d, eax
        add     rdi, 4
        add     rsi, 4
        dec     r10d
        jnz     .channel
        jmp     image_valid

; Treat an all-zero 32-bit alpha channel as the legacy mask-only encoding.
icon_find_alpha:
        mov     r12d, [r14 + icon_xor]
        mov     r13d, [r14 + icon_height]
.row:
        mov     esi, r12d
        mov     edx, [r14 + icon_stride]
        call    image_span
        test    rax, rax
        jz      image_invalid
        lea     rdx, [rax + rdx]
.pixel:
        cmp     byte [rax + 3], 0
        jne     .present
        add     rax, 4
        cmp     rax, rdx
        jb      .pixel
        add     r12d, [r14 + icon_stride]
        dec     r13d
        jnz     .row
        jmp     image_valid
.present:
        mov     eax, 1
        ret

; EAX row of the composite image. Keep rendering-loop registers intact.
icon_scanline:
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        mov     ebx, eax
        mov     r14, [rbp + image_rows]
        mov     r13d, [rbp + image_icon_count]
        lea     rdi, [icon_pixels]
        mov     ecx, [rbp + image_width]
        mov     eax, ICON_WHITE
        rep stosd
.entry:
        cmp     ebx, [r14 + icon_height]
        jae     .next
        lea     r12, [icon_pixels]
        mov     eax, [r14 + icon_x]
        lea     r12, [r12 + rax*4]
        cmp     byte [r14 + icon_bits], 0
        jne     .dib
        call    icon_png_row
        jmp     .check
.dib:
        call    icon_dib_row
.check:
        test    eax, eax
        jnz     .failed
.next:
        add     r14, ICON_BYTES
        dec     r13d
        jnz     .entry
        mov     [cache_y], ebx
        xor     eax, eax
        jmp     .out
.failed:
        mov     dword [cache_y], -1
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        ret

icon_png_row:
        push    rbp
        call    icon_png_view
        cmp     byte [r14+icon_png_interlace],0
        jne     .adam
        mov     eax, ebx
        call    png_scanline
        test    eax, eax
        jnz     .out
        lea     rsi, [scanline]
        xor     r15d, r15d
.pixel:
        mov     eax, r15d
        call    read_png_pixel
        mov     [r12 + r15*4], eax
        inc     r15d
        cmp     r15d, [r14 + icon_width]
        jb      .pixel
        xor     eax, eax
.out:
        pop     rbp
        ret
.adam:
        call    icon_adam_row
        jmp     .out

icon_adam_row:
        mov     eax,[rbp+image_fd]
        cmp     eax,[icon_adam_fd]
        jne     .decode
        mov     rax,[rbp+image_png_start]
        cmp     rax,[icon_adam_start]
        je      .copy
.decode:
        mov     dword [icon_adam_fd],-1
        call    png_reset
        test    eax,eax
        jnz     .out
        mov     eax,[rbp+image_width]
        cmp     eax,[r14+icon_width]
        jne     image_invalid
        mov     eax,[rbp+image_height]
        cmp     eax,[r14+icon_height]
        jne     image_invalid
        mov     esi,[r14+icon_width]
        imul    esi,[r14+icon_height]
        shl     esi,2
        ; Reuse a large enough slot without trimming a live wallpaper.
        cmp     rsi,[kiv_raster_bytes]
        jbe     .reuse
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .out
        mov     [icon_adam_pixels],rax
        mov     [kiv_raster_bytes],rsi
.reuse:
        mov     rdi,[icon_adam_pixels]
        mov     esi,1
        call    png_decode_raster
        test    eax,eax
        jnz     .out
        mov     eax,[rbp+image_fd]
        mov     [icon_adam_fd],eax
        mov     rax,[rbp+image_png_start]
        mov     [icon_adam_start],rax
.copy:
        mov     ecx,[r14+icon_width]
        mov     eax,ebx
        imul    eax,ecx
        mov     rsi,[icon_adam_pixels]
        lea     rsi,[rsi+rax*4]
        mov     rdi,r12
        rep movsd
        xor     eax,eax
.out:
        ret

icon_dib_row:
        mov     r15d, ebx
        cmp     byte [r14 + icon_top_down], 0
        jne     .palette
        not     r15d
        add     r15d, [r14 + icon_height]
.palette:
        mov     edx, [r14 + icon_colors]
        test    edx, edx
        jz      .mask
        movzx   eax, byte [r14 + icon_entry_size]
        imul    edx, eax
        mov     esi, [r14 + icon_palette]
        call    image_span
        test    rax, rax
        jz      image_invalid
        mov     rsi, rax
        mov     ecx, edx
        lea     rdi, [icon_color_data]
        rep movsb
.mask:
        mov     edx, [r14 + icon_mask_size]
        test    edx, edx
        jz      .xor_row
        mov     esi, r15d
        imul    esi, edx
        add     esi, [r14 + icon_and]
        call    image_span
        test    rax, rax
        jz      image_invalid
        mov     rsi, rax
        mov     ecx, edx
        lea     rdi, [icon_mask]
        rep movsb
.xor_row:
        mov     esi, r15d
        mov     edx, [r14 + icon_stride]
        imul    esi, edx
        add     esi, [r14 + icon_xor]
        call    image_span
        test    rax, rax
        jz      image_invalid
        mov     rsi, rax
        xor     r15d, r15d
.pixel:
        cmp     dword [r14 + icon_mask_size], 0
        je      .color
        lea     rdx, [icon_mask]
        mov     eax, r15d
        shr     eax, 3
        mov     ecx, r15d
        not     ecx
        and     ecx, 7
        movzx   edx, byte [rdx + rax]
        bt      edx, ecx
        jc      .next
.color:
        call    icon_dib_pixel
        mov     [r12 + r15*4], eax
.next:
        inc     r15d
        cmp     r15d, [r14 + icon_width]
        jb      .pixel
        jmp     image_valid

; R15D pixel index, RSI XOR row, R14 entry metadata.
icon_dib_pixel:
        movzx   edi, byte [r14 + icon_bits]
        cmp     edi, 16
        jae     .direct
        mov     eax, r15d
        imul    eax, edi
        mov     ecx, eax
        and     ecx, 7
        shr     eax, 3
        movzx   eax, byte [rsi + rax]
        neg     ecx
        add     ecx, 8
        sub     ecx, edi
        shr     eax, cl
        mov     ecx, edi
        mov     edx, 1
        shl     edx, cl
        dec     edx
        and     eax, edx
        cmp     eax, [r14 + icon_colors]
        jae     .missing
        movzx   edx, byte [r14 + icon_entry_size]
        imul    eax, edx
        lea     rdx, [icon_color_data]
        mov     eax, [rdx + rax]
        and     eax, 0xffffff
        ret
.missing:
        mov     eax, ICON_WHITE
        ret
.direct:
        cmp     dword [r14 + icon_red_mask], 0
        jne     .bitfields
        cmp     edi, 16
        je      .packed
        shr     edi, 3
        imul    edi, r15d
        mov     eax, [rsi + rdi]
        mov     edx, eax
        and     eax, 0xffffff
        cmp     byte [r14 + icon_alpha], 0
        je      .out
        shr     edx, 24
        jmp     blend_white
.packed:
        movzx   eax, word [rsi + r15*2]
        jmp     tga_bgr555
.bitfields:
        movzx   r10d, word [rsi + r15*2]
        cmp     edi, 16
        je      .channels
        mov     r10d, [rsi + r15*4]
.channels:
        mov     edx, [r14 + icon_red_mask]
        call    icon_mask_channel
        mov     r11d, eax
        shl     r11d, 16
        mov     edx, [r14 + icon_green_mask]
        call    icon_mask_channel
        shl     eax, 8
        or      r11d, eax
        mov     edx, [r14 + icon_blue_mask]
        call    icon_mask_channel
        or      r11d, eax
        mov     edx, [r14 + icon_alpha_mask]
        mov     eax, r11d
        test    edx, edx
        jz      .out
        call    icon_mask_channel
        mov     edx, eax
        mov     eax, r11d
        jmp     blend_white
.out:
        ret

; Normalize one contiguous positive mask to 8 bits, rounding to nearest.
; R10D contains the stored pixel, EDX the mask.
icon_mask_channel:
        mov     eax, r10d
        and     eax, edx
        bsf     ecx, edx
        shr     eax, cl
        shr     edx, cl
        mov     ecx, edx
        imul    rax, 255
        shr     edx, 1
        add     rax, rdx
        xor     edx, edx
        div     rcx
        ret

read_icon_pixel:
        lea     rdx, [icon_pixels]
        mov     eax, [rdx + rax*4]
        ret
