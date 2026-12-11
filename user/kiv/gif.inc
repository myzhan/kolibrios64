; GIF87a/GIF89a image descriptors, local/global palettes and frame composition.
GIF_MAX_PIXELS = WORKSPACE_MAX_BYTES / 6

macro gif_storage
gif_control     rb 11
gif_local       rd 256
gif_active      rq 1
gif_canvas      rq 1
gif_active_size rd 1
gif_frame_x     rd 1
gif_frame_y     rd 1
gif_frame_w     rd 1
gif_frame_h     rd 1
gif_trans       rd 1
gif_delay       rd 1
gif_disposal    db 1
gif_interlace   db 1
if defined GIF_STILL_IMAGE
gif_indices     rq 1
else
gif_indices     rb GIF_MAX_PIXELS
end if
end macro

if ~ defined GIF_STILL_IMAGE
; The first frame is decoded into staging before replacing an open image.
; RSI header, RAX number of buffered header bytes.
parse_gif:
        call    gif_decode_first
        test    eax,eax
        jnz     gif_bad
        cmp     dword [gif_trans], -1
        je      .workspace
        mov     dword [rbp + image_gif_bg], 0
.workspace:
        mov     esi, [rbp + image_gif_bytes]
        add     esi, esi
        mov     edi, SYSTEM_WORKSPACE
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      gif_bad
        mov     [gif_canvas], rax
        xor     eax, eax
        ret
end if

; Decode the first graphic using the caller's input and palette workspace.
gif_decode_first:
        cmp     rax, 13
        jb      gif_bad
        cmp     word [rsi + 4], '7a'
        je      .size
        cmp     word [rsi + 4], '9a'
        jne     gif_bad
.size:
        movzx   eax, word [rsi + 6]
        test    eax, eax
        jz      gif_bad
        cmp     eax, MAX_DIMENSION
        ja      gif_bad
        mov     [rbp + image_width], eax
        lea     edx, [rax + rax*2]
        mov     [rbp + image_stride], edx
        movzx   edx, word [rsi + 8]
        test    edx, edx
        jz      gif_bad
        cmp     edx, MAX_DIMENSION
        ja      gif_bad
        mov     [rbp + image_height], edx
        imul    rax, rdx
        cmp     rax, GIF_MAX_PIXELS
        ja      gif_bad
        lea     eax, [rax + rax*2]
        mov     [rbp + image_gif_bytes], eax
        mov     dword [rbp + image_bits], 24
        mov     byte [rbp + image_gif], 1
        mov     eax, 13
        call    gif_seek
        test    eax, eax
        jnz     gif_bad
        lea     rsi, [file_header]
        movzx   eax, byte [rsi + 10]
        test    al, 128
        jz      .ready
        lea     rdi, [rbp + image_palette]
        call    gif_read_palette
        test    eax, eax
        jnz     gif_bad
        mov     eax, [gif_active_size]
        mov     [rbp + image_palette_size], eax
        lea     rsi, [file_header]
        movzx   edx, byte [rsi + 11]
        cmp     edx, eax
        jae     .ready
        mov     eax, [rbp + image_palette + rdx*4]
        mov     [rbp + image_gif_bg], eax
.ready:
        call    gif_position
        mov     [rbp + image_gif_begin], rax
        call    gif_read_frame
        cmp     eax, 1
        jne     gif_bad
        xor     eax, eax
        ret

gif_seek:
        mov     dword [png_active_fd], -1
        mov     qword [png_pos], 0
        mov     qword [png_end], 0
        mov     [png_file_end], rax
        mov     rsi, rax
        call    seek_image
        cmp     rax, [png_file_end]
        jne     gif_bad
        xor     eax, eax
        ret

gif_position:
        mov     rax, [png_file_end]
        add     rax, [png_pos]
        sub     rax, [png_end]
        ret

gif_bad:
        mov     eax, -1
        ret

; Return 1 for a fully decoded frame, 0 for the trailer, -1 for a bad stream.
gif_read_frame:
        mov     dword [gif_trans], -1
        mov     dword [gif_delay], 10
        mov     byte [gif_disposal], 0
.block:
        call    png_file_byte
        cmp     eax, 0x2c
        je      .image
        cmp     eax, 0x3b
        je      .end
        cmp     eax, 0x21
        jne     gif_bad
        call    png_file_byte
        test    eax, eax
        js      gif_bad
        cmp     eax, 0xf9
        je      .control
        cmp     eax, 0xff
        je      .application
        push    rax
        call    gif_skip_blocks
        pop     rdx
        test    eax, eax
        jnz     gif_bad
        cmp     edx, 1                  ; plain text consumes the control block
        je      gif_read_frame
        jmp     .block
.control:
        call    png_file_byte
        cmp     eax, 4
        jne     gif_bad
        mov     eax, 4
        call    gif_read_control
        test    eax, eax
        jnz     gif_bad
        call    png_file_byte
        test    eax, eax
        jnz     gif_bad
        movzx   eax, byte [gif_control]
        test    al, 1
        jz      .disposal
        movzx   edx, byte [gif_control + 3]
        mov     [gif_trans], edx
.disposal:
        shr     eax, 2
        and     eax, 7
        mov     [gif_disposal], al
        movzx   eax, word [gif_control + 1]
        test    eax, eax
        jz      .block
        mov     [gif_delay], eax
        jmp     .block
.application:
        call    png_file_byte
        test    eax, eax
        js      gif_bad
        cmp     eax, 11
        je      .identifier
        test    eax, eax
        jz      .block
        call    gif_skip_bytes
        jmp     .skip_application
.identifier:
        call    gif_read_control
        test    eax, eax
        jnz     gif_bad
        mov     rax, 'NETSCAPE'
        cmp     qword [gif_control], rax
        jne     .ignore_application
        cmp     word [gif_control + 8], '2.'
        jne     .ignore_application
        cmp     byte [gif_control + 10], '0'
        jne     .ignore_application
        call    png_file_byte
        cmp     eax, 3
        jne     gif_bad
        call    gif_read_control
        test    eax, eax
        jnz     gif_bad
        cmp     byte [gif_control], 1
        jne     gif_bad
        cmp     byte [rbp + image_gif_counted], 0
        jne     .ignore_application
        mov     byte [rbp + image_gif_counted], 1
        movzx   eax, word [gif_control + 1]
        test    eax, eax
        jnz     .loop_value
        mov     eax, -1
.loop_value:
        mov     [rbp + image_gif_loops], eax
.ignore_application:
        xor     eax, eax
.skip_application:
        test    eax, eax
        jnz     gif_bad
        call    gif_skip_blocks
        test    eax, eax
        jnz     gif_bad
        jmp     .block
.image:
        mov     eax, 9
        call    gif_read_control
        test    eax, eax
        jnz     gif_bad
        movzx   ecx, word [gif_control]
        movzx   edx, word [gif_control + 4]
        test    edx, edx
        jz      gif_bad
        lea     eax, [rcx + rdx]
        cmp     eax, [rbp + image_width]
        ja      gif_bad
        mov     [gif_frame_x], ecx
        mov     [gif_frame_w], edx
        movzx   ecx, word [gif_control + 2]
        movzx   edx, word [gif_control + 6]
        test    edx, edx
        jz      gif_bad
        lea     eax, [rcx + rdx]
        cmp     eax, [rbp + image_height]
        ja      gif_bad
        mov     [gif_frame_y], ecx
        mov     [gif_frame_h], edx
        movzx   eax, byte [gif_control + 8]
        test    al, 64
        setnz   [gif_interlace]
        test    al, 128
        jz      .global
        lea     rdi, [gif_local]
        call    gif_read_palette
        test    eax, eax
        jnz     gif_bad
        jmp     .decode
.global:
        lea     rax, [rbp + image_palette]
        mov     [gif_active], rax
        mov     eax, [rbp + image_palette_size]
        mov     [gif_active_size], eax
.decode:
        cmp     dword [gif_active_size], 0
        je      gif_bad
        call    gif_decode
        test    eax, eax
        jnz     gif_bad
        call    gif_position
        mov     [rbp + image_gif_cursor], rax
        mov     eax, 1
        ret
.end:
        xor     eax, eax
        ret

gif_read_control:
        push    rbx
        push    r12
        mov     r12d, eax
        lea     rbx, [gif_control]
.next:
        call    png_file_byte
        test    eax, eax
        js      .out
        mov     [rbx], al
        inc     rbx
        dec     r12d
        jnz     .next
        xor     eax, eax
.out:
        pop     r12
        pop     rbx
        ret

gif_read_palette:
        push    rbx
        push    r12
        mov     rbx, rdi
        mov     [gif_active], rdi
        and     eax, 7
        lea     ecx, [rax + 1]
        mov     r12d, 1
        shl     r12d, cl
        mov     [gif_active_size], r12d
.next:
        call    png_file_byte
        test    eax, eax
        js      .out
        mov     [rbx + 2], al
        call    png_file_byte
        test    eax, eax
        js      .out
        mov     [rbx + 1], al
        call    png_file_byte
        test    eax, eax
        js      .out
        mov     [rbx], al
        mov     byte [rbx + 3], 0
        add     rbx, 4
        dec     r12d
        jnz     .next
        xor     eax, eax
.out:
        pop     r12
        pop     rbx
        ret

gif_skip_blocks:
        call    png_file_byte
        test    eax, eax
        jle     .out
        call    gif_skip_bytes
        test    eax, eax
        jz      gif_skip_blocks
.out:
        ret

; Skip EAX bytes, including bytes which only occupy the input buffer.
gif_skip_bytes:
        push    rbx
        mov     ebx, eax
.next:
        test    ebx, ebx
        jz      .done
        call    png_file_byte
        test    eax, eax
        js      .out
        dec     ebx
        jmp     .next
.done:
        xor     eax, eax
.out:
        pop     rbx
        ret

if ~ defined GIF_STILL_IMAGE
gif_install:
        mov     rdi, [gif_canvas]
        mov     ecx, [rbp + image_width]
        imul    ecx, [rbp + image_height]
        mov     eax, [rbp + image_gif_bg]
        call    gif_fill_pixels
        jmp     gif_draw_frame

; Fetch next complete frame before disposing the previous canvas state.
gif_advance:
        mov     rax, [rbp + image_gif_cursor]
        call    gif_seek
        test    eax, eax
        jnz     .broken
        call    gif_read_frame
        test    eax, eax
        js      .broken
        jz      .trailer
        call    gif_dispose_frame
        jmp     gif_draw_frame
.trailer:
        cmp     dword [rbp + image_gif_loops], 0
        je      .stop
        cmp     dword [rbp + image_gif_loops], -1
        je      .rewind
        dec     dword [rbp + image_gif_loops]
.rewind:
        mov     rax, [rbp + image_gif_begin]
        call    gif_seek
        test    eax, eax
        jnz     .broken
        call    gif_read_frame
        cmp     eax, 1
        jne     .broken
        jmp     gif_install
.broken:
        lea     rax, [read_error]
        mov     [status_text], rax
.stop:
        mov     dword [rbp + image_gif_delay], 0
        ret

gif_dispose_frame:
        cmp     byte [rbp + image_gif_disposal], 2
        je      .background
        cmp     byte [rbp + image_gif_disposal], 3
        jne     .done
        mov     ecx, [rbp + image_gif_bytes]
        mov     rdi, [gif_canvas]
        lea     rsi, [rdi + rcx]
        rep movsb
        ret
.background:
        mov     eax, [rbp + image_gif_y]
        imul    eax, [rbp + image_stride]
        mov     ecx, [rbp + image_gif_x]
        lea     eax, [rax + rcx*2]
        add     eax, ecx
        mov     rdx, [gif_canvas]
        add     rdx, rax
        mov     ecx, [rbp + image_gif_h]
.row:
        push    rcx
        mov     rdi, rdx
        mov     eax, [rbp + image_gif_bg]
        mov     ecx, [rbp + image_gif_w]
        call    gif_fill_pixels
        mov     eax, [rbp + image_stride]
        add     rdx, rax
        pop     rcx
        loop    .row
.done:
        ret
end if

gif_fill_pixels:
        mov     r8d, eax
        shr     r8d, 16
.pixel:
        stosw
        mov     [rdi], r8b
        inc     rdi
        loop    .pixel
        ret

if ~ defined GIF_STILL_IMAGE
gif_draw_frame:
        mov     al, [gif_disposal]
        mov     [rbp + image_gif_disposal], al
        cmp     al, 3
        jne     .rectangle
        mov     ecx, [rbp + image_gif_bytes]
        mov     rsi, [gif_canvas]
        lea     rdi, [rsi + rcx]
        rep movsb
.rectangle:
        mov     eax, [gif_frame_x]
        mov     [rbp + image_gif_x], eax
        mov     eax, [gif_frame_y]
        mov     [rbp + image_gif_y], eax
        mov     eax, [gif_frame_w]
        mov     [rbp + image_gif_w], eax
        mov     eax, [gif_frame_h]
        mov     [rbp + image_gif_h], eax
        mov     eax, [gif_delay]
        mov     [rbp + image_gif_delay], eax
        mov     qword [gif_deadline], 0
        mov     dword [cache_y], -1
end if
gif_render_frame:
if defined GIF_STILL_IMAGE
        mov     rsi,[gif_indices]
else
        lea     rsi, [gif_indices]
end if
        mov     rbx, [gif_active]
        xor     r14d, r14d
        xor     r15d, r15d
.row:
        mov     eax, [gif_frame_y]
        add     eax, r14d
        imul    eax, [rbp + image_stride]
        mov     ecx, [gif_frame_x]
        lea     eax, [rax + rcx*2]
        add     eax, ecx
        mov     rdi, [gif_canvas]
        add     rdi, rax
        mov     ecx, [gif_frame_w]
.pixel:
        lodsb
        movzx   eax, al
        cmp     eax, [gif_trans]
        je      .next_pixel
        mov     eax, [rbx + rax*4]
        mov     [rdi], ax
        shr     eax, 16
        mov     [rdi + 2], al
.next_pixel:
        add     rdi, 3
        loop    .pixel
        cmp     byte [gif_interlace], 0
        je      .linear
        lea     rax, [gif_steps]
        movzx   eax, byte [rax + r15]
        add     r14d, eax
        cmp     r14d, [gif_frame_h]
        jb      .row
.pass:
        inc     r15d
        cmp     r15d, 4
        jae     .done
        lea     rax, [gif_starts]
        movzx   r14d, byte [rax + r15]
        cmp     r14d, [gif_frame_h]
        jae     .pass
        jmp     .row
.linear:
        inc     r14d
        cmp     r14d, [gif_frame_h]
        jb      .row
.done:
        ret

if ~ defined GIF_STILL_IMAGE
gif_scanline:
        mov     [cache_y], eax
        imul    eax, [rbp + image_stride]
        mov     rsi, [gif_canvas]
        add     rsi, rax
        lea     rdi, [scanline]
        mov     ecx, [rbp + image_stride]
        rep movsb
        xor     eax, eax
        ret
end if

gif_steps  db 8, 8, 4, 2
gif_starts db 0, 4, 2, 1
