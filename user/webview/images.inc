; Share KIV's PNG chunk/CRC, filter and DEFLATE implementation. The browser
; keeps downsampled pixels in its per-process workspace while preserving the
; layout dimensions of the source. Failed decodes leave no visible record.
layout_image:
        lea     rsi, [attr_src]
        call    attribute
        jc      .alt
        test    ecx, ecx
        jz      .alt
        mov     rax, rsi
        sub     rax, [raw]
        mov     [img_key], eax
        lea     r15, [images]
        mov     edx, [img_count]
.lookup:
        test    edx, edx
        jz      .uncached
        cmp     [r15+img_tag], eax
        je      place_image
        add     r15, IMG_BYTES
        dec     edx
        jmp     .lookup
.uncached:
        cmp     dword [img_count], IMAGE_LIMIT
        jae     .alt
        cmp     byte [page_path], 0
        je      .remote
        cmp     word [rsi], '//'
        je      .remote
        mov     edx, [rsi]
        or      edx, 0x20202020
        cmp     edx, 'http'
        jne     .local
.remote:
        call    queue_image
        jmp     .alt
.local:
        cmp     ecx, 127
        ja      .alt
        mov     r9, rsi
        mov     r10d, ecx
        lea     rdi, [img_path]
        cmp     word [rsi], '//'
        je      .alt
        cmp     byte [rsi], '/'
        jne     .relative
        cmp     ecx, 11
        jb      .copy
        mov     rax, '/kolibri'
        cmp     [rsi], rax
        jne     .copy
        cmp     word [rsi+8], 'os'
        jne     .copy
        cmp     byte [rsi+10], '/'
        jne     .copy
        add     r9, 10
        sub     r10d, 10
        jmp     .copy
.relative:
        lea     rsi, [page_path]
        mov     ecx, 127
        call    copy_bounded_text
        add     rdi, rax
        lea     rdx, [img_path]
.parent:
        cmp     rdi, rdx
        jbe     .copy
        cmp     byte [rdi-1], '/'
        je      .copy
        dec     rdi
        jmp     .parent
.copy:
        lea     rax, [rdi+r10]
        lea     rdx, [img_path+127]
        cmp     rax, rdx
        ja      .alt
        mov     ecx, r10d
        mov     rsi, r9
        rep movsb
        mov     byte [rdi], 0
        lea     rdi, [img_path]
        lea     rsi, [img_stat]
        mov     eax, 8
        syscall
        test    rax, rax
        jnz     .alt
        cmp     qword [img_stat], 4*1024*1024
        ja      .alt
        lea     rdi, [img_path]
        xor     esi, esi
        mov     eax, 4
        syscall
        test    rax, rax
        js      .alt
        lea     rbp, [img_temp]
        mov     [rbp+image_fd], eax
        mov     rcx, qword [img_stat]
        mov     [rbp+image_size], rcx
        mov     qword [rbp+image_png_start], 0
        mov     dword [rbp+image_png_matte], 0xffffff
        mov     edi, eax
        lea     rsi, [img_sig]
        mov     edx, 8
        mov     eax, SYS_READ
        syscall
        cmp     rax, 8
        jne     .close_error
        mov     rax, PNG_SIGNATURE
        cmp     [img_sig], rax
        jne     .close_error
        call    decode_image
        push    rax
        mov     edi, [rbp+image_fd]
        mov     eax, 6
        syscall
        pop     rax
        test    eax, eax
        jnz     .alt
        jmp     place_image
.close_error:
        mov     edi, [rbp+image_fd]
        mov     eax, 6
        syscall
.alt:
        jmp     image_alt_text

decode_image:
        call    png_reset
        test    eax, eax
        jnz     .close_error
        mov     eax, [img_count]
        imul    eax, IMG_BYTES
        lea     r15, [images]
        add     r15, rax
        mov     eax, [img_used]
        mov     rcx, [image_pixels]
        lea     rcx, [rcx+rax*4]
        mov     [r15+img_pointer], rcx
        mov     ecx, IMAGE_CAPACITY
        sub     ecx, eax
        jz      .close_error
        mov     ebx, 1
.budget:
        mov     eax, [rbp+image_width]
        lea     eax, [rax+rbx-1]
        xor     edx, edx
        div     ebx
        mov     [r15+img_w], eax
        mov     eax, [rbp+image_height]
        lea     eax, [rax+rbx-1]
        xor     edx, edx
        div     ebx
        mov     [r15+img_h], eax
        imul    eax, [r15+img_w]
        cmp     eax, ecx
        jbe     .decode
        shl     ebx, 1
        jmp     .budget
.decode:
        mov     rdi,[r15+img_pointer]
        mov     esi,ebx
        call    png_decode_raster
        test    eax, eax
        jnz     .close_error
        mov     eax, [img_key]
        mov     [r15+img_tag], eax
        mov     eax, [rbp+image_width]
        mov     [r15+img_original_w], eax
        mov     eax, [rbp+image_height]
        mov     [r15+img_original_h], eax
        mov     eax, [r15+img_w]
        imul    eax, [r15+img_h]
        add     [img_used], eax
        inc     dword [img_count]
        xor     eax, eax
        ret
.close_error:
        mov     eax, -1
        ret

place_image:
        call    block_break
        mov     eax, [margin]
        mov     [r15+img_x], eax
        mov     ecx, [right_margin]
        sub     ecx, eax
        cmp     ecx, [r15+img_original_w]
        cmova   ecx, [r15+img_original_w]
        mov     eax, [layout_y]
        mov     [r15+img_y], eax
        mov     eax, [r15+img_original_h]
        imul    eax, ecx
        xor     edx, edx
        div     dword [r15+img_original_w]
        mov     [r15+img_view_w], ecx
        test    eax, eax
        mov     ecx, 1
        cmovz   eax, ecx
        mov     [r15+img_view_h], eax
        add     [layout_y], eax
        ret

image_alt_text:
        lea     rsi, [attr_alt]
        call    attribute
        jc      .done
        mov     r12, rsi
        mov     r13d, ecx
.alt_char:
        test    r13d, r13d
        jz      .done
        movzx   eax, byte [r12]
        call    emit_character
        inc     r12
        dec     r13d
        jmp     .alt_char
.done:
        ret

seek_image:
        cmp     dword [rbp+image_fd], -2
        jne     .file
        mov     rax, rsi
        ret
.file:
        mov     edi, [rbp+image_fd]
        xor     edx, edx
        mov     eax, SYS_SEEK
        syscall
        ret

paint_images:
        lea     r15, [images]
        xor     r14d, r14d
.image:
        cmp     r14d, [img_count]
        jae     .done
        mov     r12d, [r15+img_y]
        sub     r12d, [scroll_y]
        add     r12d, TOP_Y
        mov     r13d, TOP_Y
        cmp     r13d, r12d
        cmovl   r13d, r12d
.row:
        cmp     r13d, BOTTOM_Y
        jge     .next
        mov     eax, r13d
        sub     eax, r12d
        cmp     eax, [r15+img_view_h]
        jae     .next
        imul    eax, [r15+img_h]
        xor     edx, edx
        div     dword [r15+img_view_h]
        imul    eax, [r15+img_w]
        mov     rsi, [r15+img_pointer]
        lea     rsi, [rsi+rax*4]
        imul    eax, r13d, CLIENT_W
        add     eax, [r15+img_x]
        lea     rdi, [frame]
        lea     rdi, [rdi+rax*4]
        xor     ebx, ebx
.column:
        mov     eax, ebx
        imul    eax, [r15+img_w]
        xor     edx, edx
        div     dword [r15+img_view_w]
        mov     eax, [rsi+rax*4]
        stosd
        inc     ebx
        cmp     ebx, [r15+img_view_w]
        jb      .column
        inc     r13d
        jmp     .row
.next:
        add     r15, IMG_BYTES
        inc     r14d
        jmp     .image
.done:
        ret

; The shared streaming decoder requests at most the remaining bytes in the
; validated source. A memory image uses the same offset accounting as a file.
png_read_input:
        cmp     edi, -2
        je      .memory
        mov     eax, SYS_READ
        syscall
        ret
.memory:
        mov     rdi, rsi
        mov     rsi, [wire]
        add     rsi, [png_file_end]
        mov     rcx, rdx
        mov     rax, rdx
        rep movsb
        ret

; Entries reference offsets in the page, which stays immutable during image
; transfers. Reserve one request per element, including unsupported images.
queue_image:
        cmp     ecx, URL_MAX
        ja      .out
        mov     edx, [asset_count]
        lea     rdi, [asset_list]
        mov     eax, [img_key]
.scan:
        test    edx, edx
        jz      .new
        cmp     [rdi], eax
        je      .out
        add     rdi, 8
        dec     edx
        jmp     .scan
.new:
        cmp     dword [asset_count], IMAGE_LIMIT
        jae     .out
        mov     [rdi], eax
        mov     [rdi+4], ecx
        inc     dword [asset_count]
.out:
        ret

pump_images:
        cmp     byte [asset_mode], 0
        je      .idle
        cmp     dword [phase], FAILED
        je      .finished
        cmp     dword [phase], COMPLETE
        jne     .out
        cmp     dword [wire_size], 8
        jb      .finished
        mov     rsi, [wire]
        mov     rax, PNG_SIGNATURE
        cmp     [rsi], rax
        jne     .finished
        lea     rbp, [img_temp]
        mov     dword [rbp+image_fd], -2
        mov     eax, [wire_size]
        mov     [rbp+image_size], rax
        mov     qword [rbp+image_png_start], 0
        mov     dword [rbp+image_png_matte], 0xffffff
        mov     eax, [asset_next]
        dec     eax
        lea     rdi, [asset_list]
        mov     eax, [rdi+rax*8]
        mov     [img_key], eax
        call    decode_image
        test    eax, eax
        jnz     .finished
        call    layout_document
        mov     eax, [scroll_y]
        call    set_scroll
.finished:
        mov     byte [asset_mode], 0
        mov     dword [phase], IDLE
        lea     rax, [ready_text]
        mov     [message], rax
.idle:
        cmp     dword [phase], IDLE
        jne     .out
        cmp     byte [assets_paused], 0
        jne     .out
.next:
        mov     eax, [asset_next]
        cmp     eax, [asset_count]
        jae     .out
        inc     dword [asset_next]
        lea     rdi, [asset_list]
        mov     esi, [rdi+rax*8]
        add     rsi, [raw]
        mov     ecx, [rdi+rax*8+4]
        lea     rdi, [reference]
        rep movsb
        mov     byte [rdi], 0
        lea     rsi, [reference]
        lea     rdx, [doc_url]
        call    resolve_http_against
        jc      .next
        lea     rsi, [next_url]
        lea     rdi, [url]
        mov     ecx, URL_MAX
        call    copy_bounded_text
        call    parse_url
        jc      .next
        mov     byte [asset_mode], 1
        call    begin_download
        cmp     dword [phase], FAILED
        je      .finished
.out:
        ret
