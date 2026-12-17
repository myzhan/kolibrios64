include '../common/image-record.inc'

; Open and validate request. Preserve the old image on failure.
open_image:
        lea     rdi, [request]
        xor     esi, esi
        mov     eax, SYS_OPEN
        syscall
        test    rax, rax
        js      .failure
        mov     r12d, eax
        lea     rbp, [pending]
        mov     rdi, rbp
        mov     ecx, IMAGE_RECORD_BYTES / 4
        xor     eax, eax
        rep stosd
        mov     [rbp + image_fd], r12d
        mov     dword [image_input.end], 0
        mov     edi, r12d
        xor     esi, esi
        mov     edx, 2
        mov     eax, SYS_SEEK
        syscall
        test    rax, rax
        jle     .bad
        mov     [rbp + image_size], rax
        xor     esi, esi
        call    seek_image
        test    rax, rax
        js      .bad
        mov     edi, [rbp + image_fd]
        lea     rsi, [file_header]
        mov     edx, HEADER_BYTES
        mov     eax, SYS_READ
        syscall
        cmp     rax, 3
        jl      .bad
        lea     rsi, [file_header]
        push    rax
        push    rsi
        call    request_extension
        cmp     edx,'.z80'
        pop     rsi
        pop     rax
        je      .spectrum
        cmp     word [rsi], 'BM'
        jne     .anymap
if defined ZSEA_VIEWER
        cmp     rax,54
        jb      .bad
        cmp     dword [rsi+30],0        ; RLE4, RLE8 or BI_BITFIELDS
        jne     .bmp_plugin
        cmp     word [rsi+28],16        ; uncompressed RGB555
        jne     .bmp_stream
.bmp_plugin:
        ; Cap geometry before the plugin allocates the expanded RAW image.
        mov     eax,[rsi+18]
        dec     eax
        cmp     eax,MAX_DIMENSION-1
        ja      .bad
        mov     eax,[rsi+22]
        cdq
        xor     eax,edx
        sub     eax,edx
        dec     eax
        cmp     eax,MAX_DIMENSION-1
        ja      .bad
        lea     rax,[zsea_bmp_file]
        call    kiv_parse_raster
        test    eax,eax
        jnz     .bad
        jmp     .install
.bmp_stream:
end if
        call    parse_bmp
        test    eax, eax
        jnz     .bad
        jmp     .raster_bounds
.anymap:
        cmp     word [rsi],0xd8ff
        jne     .tiff
        mov     dword [cache_y],-1
        call    kiv_parse_jpeg
        test    eax,eax
        jnz     .bad
        jmp     .install
.tiff:
        cmp     rax,8
        jb      .gif
        cmp     dword [rsi],0x002a4949
        je      .decode_tiff
        cmp     dword [rsi],0x2a004d4d
        jne     .xcf
.decode_tiff:
        call    kiv_parse_tiff
        test    eax,eax
        jnz     .bad
        jmp     .install
.xcf:
        cmp     dword [rsi],'gimp'
        jne     .gif
        cmp     dword [rsi+4],' xcf'
        jne     .gif
        call    kiv_parse_xcf
        test    eax,eax
        jnz     .bad
        jmp     .install
.gif:
        cmp     rax, 13
        jb      .check_png
        cmp     dword [rsi], 'GIF8'
        jne     .check_png
        mov     dword [cache_y], -1
        call    parse_gif
        test    eax, eax
        jnz     .bad
        jmp     .install
.check_png:
        cmp     rax, 8
        jb      .pnm
        mov     rdx, PNG_SIGNATURE
        cmp     [rsi], rdx
        jne     .pnm
        mov     dword [cache_y], -1
        call    kiv_parse_png
        test    eax, eax
        jnz     .bad
        jmp     .install
.pnm:
        cmp     byte [rsi], 'P'
        jne     .legacy
        movzx   ebx, byte [rsi + 1]
        sub     ebx, '1'
        cmp     ebx, 5
        ja      .legacy
        mov     dword [cache_y], -1
        call    parse_pnm
        test    eax, eax
        jnz     .bad
        cmp     byte [rbp + image_pnm_ascii], 0
        jne     .install
.raster_bounds:
        mov     eax, [rbp + image_stride]
        mul     dword [rbp + image_height]
        shl     rdx, 32
        or      rax, rdx
        add     rax, [rbp + image_offset]
        jc      .bad
        cmp     rax, [rbp + image_size]
        ja      .bad
        jmp     .install
.legacy:
        mov     dword [cache_y], -1
        push    rax
        push    rsi
        call    request_extension
        cmp     edx,'.xbm'
        pop     rsi
        pop     rax
        jne     .pcx
        call    kiv_parse_xbm
        test    eax,eax
        jnz     .bad
        jmp     .install
.pcx:
        cmp     byte [rsi], 0x0a
        jne     .check_icon
        cmp     byte [rsi + 1], 1       ; this value would be a TGA palette flag
        je      .check_icon
        cmp     byte [rsi + 2], 1
        ja      .check_icon
        call    parse_pcx
        test    eax, eax
        jnz     .bad
        jmp     .install
.check_icon:
        cmp     rax, 6
        jb      .check_wbmp
        cmp     dword [rsi], 0x10000
        je      .icon
        cmp     dword [rsi], 0x20000
        jne     .check_wbmp
        ; A raw TGA can also start with the CUR signature.
        push    rax
        push    rsi
        call    request_extension
        cmp     edx, '.cur'
        pop     rsi
        pop     rax
        je      .icon
.check_wbmp:
        cmp     word [rsi], 0
        jne     .decode_tga
        push    rax
        push    rsi
        call    parse_wbmp
        test    eax, eax
        pop     rsi
        pop     rax
        jz      .install
.decode_tga:
        call    parse_tga
        test    eax, eax
        jnz     .bad
        jmp     .install
.icon:
        call    parse_icon
        test    eax, eax
        jnz     .bad
        jmp     .install
.spectrum:
        call    parse_spectrum
        test    eax,eax
        jnz     .bad
.install:
        mov     rsi,[rbp+image_decoded_pixels]
        or      rsi,[kiv_raster_bytes]
        jz      .close_old
        xor     esi,esi
        cmp     qword [rbp+image_decoded_pixels],0
        je      .trim
        mov     esi,[rbp+image_width]
        imul    esi,[rbp+image_height]
        shl     esi,2
.trim:
        mov     [kiv_raster_bytes],rsi
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
.close_old:
        lea     rdi, [current]
        mov     edi, [rdi + image_fd]
        test    edi, edi
        js      .keep
        mov     eax, SYS_CLOSE
        syscall
.keep:
        mov     dword [icon_adam_fd],-1
        lea     rdi, [current]
        mov     rsi, rbp
        mov     ecx, IMAGE_RECORD_BYTES / 4
        rep movsd
        lea     rbp, [current]
        lea     rsi, [request]
        lea     rdi, [path]
        mov     ecx, PATH_BYTES
        rep movsb
        mov     dword [cache_y], -1
        mov     dword [pan_x], 0
        mov     dword [pan_y], 0
        mov     byte [flip_x], 0
        mov     byte [flip_y], 0
        mov     byte [turn], 0
        call    reset_view
        mov     qword [status_text], 0
        mov     qword [slide_deadline], 0
        mov     qword [gif_deadline], 0
        cmp     byte [rbp + image_gif], 0
        je      .opened
        call    gif_install
.opened:
        xor     eax, eax
        ret
.bad:
        mov     edi, [rbp + image_fd]
        mov     eax, SYS_CLOSE
        syscall
.failure:
        lea     rbp, [current]
        lea     rax, [open_error]
        mov     [status_text], rax
        mov     eax, -1
        ret

; Keep the installed image at the heap base while decoding its replacement
; after it. Commit only after the complete PNG stream and checksums pass.
kiv_parse_png:
        call    png_reset
        test    eax,eax
        jnz     .failed
        cmp     byte [rbp+image_png_interlace],0
        je      png_validate_rows
        push    rbx
        push    r13
        push    r14
        mov     ebx,[rbp+image_width]
        imul    ebx,[rbp+image_height]
        shl     ebx,2
        mov     r13,[kiv_raster_bytes]
        lea     rsi,[r13+rbx]
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .out
        mov     r14,rax
        lea     rdi,[r14+r13]
        mov     esi,1
        call    png_decode_raster
        test    eax,eax
        jnz     .rollback
        lea     rsi,[r14+r13]
        mov     rdi,r14
        mov     ecx,ebx
        shr     ecx,2
        rep movsd
        mov     [rbp+image_decoded_pixels],r14
        xor     eax,eax
        jmp     .out
.rollback:
        mov     rsi,r13
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,-1
.out:
        pop     r14
        pop     r13
        pop     rbx
        ret
.failed:
        ret

; RSI is the header, RAX is the number of bytes read. Return 0 on success.
parse_bmp:
        cmp     rax, 54
        jb      image_invalid
        mov     eax, [rsi + 14]
        cmp     eax, 40
        jb      image_invalid
        mov     r9d, [rsi + 10]
        add     rax, 14
        cmp     rax, r9
        ja      image_invalid
        mov     [rbp + image_offset], r9
        cmp     word [rsi + 26], 1
        jne     image_invalid
        cmp     dword [rsi + 30], 0
        jne     image_invalid
        mov     edx, [rsi + 18]
        cmp     edx, 1
        jb      image_invalid
        cmp     edx, MAX_DIMENSION
        ja      image_invalid
        mov     [rbp + image_width], edx
        mov     ecx, [rsi + 22]
        test    ecx, ecx
        sets    [rbp + image_bottom_up]
        jns     .height
        neg     ecx
.height:
        xor     byte [rbp + image_bottom_up], 1
        cmp     ecx, 1
        jb      image_invalid
        cmp     ecx, MAX_DIMENSION
        ja      image_invalid
        mov     [rbp + image_height], ecx
        movzx   ecx, word [rsi + 28]
        mov     [rbp + image_bits], ecx
        imul    edx, ecx
        add     edx, 31
        shr     edx, 5
        shl     edx, 2
        mov     [rbp + image_stride], edx
        cmp     ecx, 24
        je      image_valid
        cmp     ecx, 32
        je      image_valid
        cmp     ecx, 8
        je      .palette
        cmp     ecx, 4
        je      .palette
        cmp     ecx, 1
        jne     image_invalid
.palette:
        mov     edx, 1
        shl     edx, cl
        mov     ecx, [rsi + 46]
        test    ecx, ecx
        cmovz   ecx, edx
        cmp     ecx, edx
        ja      image_invalid
        lea     r13d, [rcx * 4]
        lea     rdx, [rax + r13]
        cmp     rdx, r9
        ja      image_invalid
        mov     rsi, rax
        call    seek_image
        test    rax, rax
        js      image_invalid
        mov     edi, [rbp + image_fd]
        lea     rsi, [rbp + image_palette]
        mov     edx, r13d
        mov     eax, SYS_READ
        syscall
        cmp     rax, r13
        jne     image_invalid
image_valid:
        xor     eax, eax
        ret
image_invalid:
        mov     eax, -1
        ret

seek_image:
        mov     edi, [rbp + image_fd]
        xor     edx, edx
        mov     eax, SYS_SEEK
        syscall
        ret

; Fetch logical source row EAX. The scanline stays cached across repeated rows.
load_scanline:
        cmp     eax, [cache_y]
        je      .ok
        cmp     dword [rbp + image_icon_count], 0
        jne     icon_scanline
        cmp     byte [rbp + image_gif], 0
        jne     gif_scanline
        cmp     byte [rbp + image_spectrum],0
        jne     spectrum_scanline
        cmp     qword [rbp+image_decoded_pixels],0
        jne     .decoded
        cmp     byte [rbp + image_png], 0
        jne     png_scanline
        cmp     byte [rbp + image_pnm_ascii], 0
        jne     pnm_scanline
        cmp     byte [rbp + image_pcx_rle], 0
        jne     pcx_scanline
        cmp     byte [rbp + image_tga_rle], 0
        jne     tga_scanline
        mov     r14d, eax
        cmp     byte [rbp + image_bottom_up], 0
        je      .offset
        not     eax
        add     eax, [rbp + image_height]
.offset:
        mov     esi, eax
        imul    esi, [rbp + image_stride] ; stride and row are bounded below 2 GiB
        add     rsi, [rbp + image_offset]
        call    seek_image
        test    rax, rax
        js      .out
        mov     edi, [rbp + image_fd]
        lea     rsi, [scanline]
        mov     edx, [rbp + image_stride]
        mov     eax, SYS_READ
        syscall
        cmp     eax, [rbp + image_stride]
        jne     .bad
        mov     [cache_y], r14d
.ok:
        xor     eax, eax
.out:
        ret
.bad:
        mov     eax, -1
        ret
.decoded:
        mov     [cache_y],eax
        mov     ecx,[rbp+image_width]
        imul    eax,ecx
        mov     rsi,[rbp+image_decoded_pixels]
        lea     rsi,[rsi+rax*4]
        lea     rdi,[scanline]
        rep movsd
        jmp     .ok

; EAX = logical x of the cached scanline. Return 0x00RRGGBB.
read_pixel:
        cmp     dword [rbp + image_icon_count], 0
        jne     read_icon_pixel
        cmp     byte [rbp + image_pcx_planes], 0
        jne     read_pcx_pixel
        cmp     byte [rbp + image_tga], 0
        jne     read_tga_pixel
        cmp     byte [rbp + image_spectrum],0
        jne     .bgrx
        cmp     qword [rbp+image_decoded_pixels],0
        jne     .bgrx
        cmp     byte [rbp + image_png], 0
        jne     read_png_pixel
        cmp     dword [rbp + image_max], 0
        jne     .pnm
        mov     edx, [rbp + image_bits]
        cmp     edx, 24
        je      .bmp24
        cmp     edx, 32
        je      .bmp32
        cmp     edx, 8
        je      .index8
        cmp     edx, 4
        je      .index4
        mov     ecx, eax
        not     ecx
        and     ecx, 7
        shr     eax, 3
        movzx   eax, byte [rsi + rax]
        shr     eax, cl
        and     eax, 1
        jmp     .lookup
.bgrx:
        mov     eax,[rsi+rax*4]
        ret
.index4:
        mov     ecx, eax
        not     ecx
        and     ecx, 1
        shl     ecx, 2
        shr     eax, 1
        movzx   eax, byte [rsi + rax]
        shr     eax, cl
        and     eax, 15
        jmp     .lookup
.index8:
        movzx   eax, byte [rsi + rax]
.lookup:
        mov     eax, [rbp + image_palette + rax*4]
        jmp     .color
.bmp24:
        lea     eax, [rax + rax*2]
        mov     eax, [rsi + rax]
        jmp     .color
.bmp32:
        mov     eax, [rsi + rax*4]
.color:
        and     eax, 0xffffff
        ret
.pnm:
        mov     r8d, [rbp + image_bits]
        shr     r8d, 3
        imul    eax, r8d
        xor     r9d, r9d
        mov     r10d, 1
        cmp     dword [rbp + image_max], 255
        jbe     .scan
        add     eax, eax
        mov     r10d, 2
.scan:
        lea     r11, [rsi + rax]
.component:
        movzx   eax, byte [r11]
        cmp     r10d, 1
        je      .scale
        movzx   eax, word [r11]
        xchg    al, ah
.scale:
        mov     ecx, [rbp + image_max]
        cmp     eax, ecx
        cmova   eax, ecx
        imul    eax, 255
        xor     edx, edx
        div     ecx
        shl     r9d, 8
        or      r9d, eax
        add     r11, r10
        dec     r8d
        jnz     .component
        cmp     byte [rbp + image_bits], 8
        jne     .rgb
        imul    r9d, 0x010101
.rgb:
        mov     eax, r9d
        ret

; EDX case-folded four-byte suffix, zero for no dot in the basename,
; or -1 for a suffix whose length differs from the supported types.
request_extension:
        lea     rsi, [request]
        xor     edx, edx
.next:
        lodsb
        cmp     al, '/'
        jne     .dot
        xor     edx, edx
.dot:
        cmp     al, '.'
        cmove   rdx, rsi
        test    al, al
        jnz     .next
        xor     eax, eax
        test    rdx, rdx
        jz      .out
        sub     rsi, rdx
        cmp     rsi, 4
        jne     .other
        mov     edx, [rdx - 1]
        or      edx, 0x20202020
        ret
.other:
        mov     edx, -1
.out:
        ret

; A validated staged image may replace the current index only at install.
stage_image_rows:
        lea     rax, [image_rows_a]
        lea     rdx, [image_rows_b]
        cmp     rax, qword [current + image_rows]
        cmove   rax, rdx
        mov     [rbp + image_rows], rax
        ret

; RSI absolute offset and EDX requested bytes (1..IMAGE_INPUT_BYTES). Return a
; contiguous pointer or zero, preserving RSI and RDX.
image_span:
        mov     eax, esi
        add     eax, edx
        jc      .bad
        cmp     rax, [rbp + image_size]
        ja      .bad
        mov     edi, [rbp + image_fd]
        cmp     edi, [image_input.fd]
        jne     .fill
        cmp     esi, [image_input.start]
        jb      .fill
        cmp     eax, [image_input.end]
        jbe     .cached
.fill:
        push    rsi
        push    rdx
        mov     [image_input.fd], edi
        mov     [image_input.start], esi
        mov     dword [image_input.end], 0
        call    seek_image
        test    rax, rax
        js      .filled
        mov     edi, [rbp + image_fd]
        lea     rsi, [image_input.data]
        mov     edx, IMAGE_INPUT_BYTES
        mov     eax, SYS_READ
        syscall
.filled:
        pop     rdx
        pop     rsi
        cmp     rax, rdx
        jl      .bad
        add     eax, esi
        mov     [image_input.end], eax
.cached:
        mov     eax, esi
        sub     eax, [image_input.start]
        lea     rdi, [image_input.data]
        add     rax, rdi
        ret
.bad:
        xor     eax, eax
        ret
