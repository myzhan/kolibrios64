; Share KIV's PNG, JPEG and GIF decoders. The browser
; keeps downsampled pixels in its private heap while preserving the
; layout dimensions of the source. Failed decodes leave no visible record.
layout_image:
        cmp     byte [images_hidden],0
        jne     image_alt_text
        call    image_source
        jc      .alt
        test    ecx, ecx
        jz      .alt
        mov     rax, rsi
        sub     rax, [raw]
        mov     [img_key], eax
        mov     [img_src_length],ecx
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
        cmp     ecx,5
        jb      .file_or_remote
        mov     eax,[rsi]
        or      eax,0x20202020
        cmp     eax,'data'
        jne     .file_or_remote
        cmp     byte [rsi+4],':'
        jne     .file_or_remote
        call    decode_image_data
        test    eax,eax
        jnz     .alt
        jmp     place_image
.file_or_remote:
        cmp     byte [page_network],0
        jne     .remote
        push    rcx
        lea     rdi,[reference]
        mov     eax,URL_MAX
        call    decode_attribute_text
        pop     rcx
        test    eax,eax
        jle     .alt
        lea     rsi,[reference]
        cmp     word [rsi],'//'
        je      .remote
        call    link_http_scheme
        test    eax,eax
        jz      .local
.remote:
        call    queue_image
        jmp     .alt
.local:
        call    resolve_link_target
        jc      .alt
        call    load_local_image
        test    eax,eax
        jz      place_image
.alt:
        jmp     image_alt_text

include 'background-source.inc'
load_local_image:
        call    local_image_path
        jc      .alt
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
        call    decode_image
        push    rax
        mov     edi, [rbp+image_fd]
        mov     eax, 6
        syscall
        pop     rax
        ret
.close_error:
        mov     edi, [rbp+image_fd]
        mov     eax, 6
        syscall
.alt:
        mov     eax,-1
        ret

decode_image:
        mov     rax, PNG_SIGNATURE
        cmp     [img_sig], rax
        je      .png
        cmp     word [img_sig], 0xd8ff
        je      decode_jpeg
        cmp     dword [img_sig],'GIF8'
        je      decode_gif
        mov     eax, -1
        ret
.png:
        call    png_reset
        test    eax, eax
        jnz     .close_error
        call    image_sample_dimensions
        jc      .close_error
        mov     rdi,[r15+img_pointer]
        mov     esi,ebx
        call    png_decode_raster
        test    eax, eax
        jnz     .close_error
        mov     eax, [rbp+image_width]
        mov     [r15+img_original_w], eax
        mov     eax, [rbp+image_height]
        mov     [r15+img_original_h], eax
        jmp     image_cache_commit
.close_error:
        mov     eax, -1
        ret

decode_jpeg:
        call    image_cache_reserve
        test    ecx,ecx
        jz      .failed
        mov     r9d,ecx
        mov     edi,[rbp+image_fd]
        mov     rsi,[rbp+image_size]
        xor     edx,edx
        cmp     edi,-2
        cmove   rdx,[img_memory]
        lea     rcx,[jpeg_thumb]
        mov     r8d,WEBVIEW_HEAP_BYTES
        push    r14
        mov     r14,rsp
        and     rsp,-16
        call    k64_jpeg_preview
        mov     rsp,r14
        pop     r14
        test    eax,eax
        jnz     .failed
        mov     eax,dword [jpeg_thumb+jpeg_original_w]
        mov     [r15+img_original_w],eax
        mov     eax,dword [jpeg_thumb+jpeg_original_h]
        mov     [r15+img_original_h],eax
        mov     ecx,dword [jpeg_thumb+jpeg_w]
        mov     [r15+img_w],ecx
        mov     eax,dword [jpeg_thumb+jpeg_h]
        mov     [r15+img_h],eax
        imul    ecx,eax
        mov     rsi,qword [jpeg_thumb+jpeg_pixels]
        mov     rdi,[r15+img_pointer]
        rep movsd
        mov     edi,WEBVIEW_HEAP_BYTES
        call    k64_image_resize
        jmp     image_cache_commit
.failed:
        mov     eax,-1
        ret

; Choose a power-of-two sample step (EBX) that fits the image cache.
image_sample_dimensions:
        call    image_cache_reserve
        test    ecx,ecx
        jz      .full
        mov     ebx,1
.budget:
        mov     eax,[rbp+image_width]
        lea     eax,[rax+rbx-1]
        xor     edx,edx
        div     ebx
        mov     [r15+img_w],eax
        mov     eax,[rbp+image_height]
        lea     eax,[rax+rbx-1]
        xor     edx,edx
        div     ebx
        mov     [r15+img_h],eax
        imul    eax,[r15+img_w]
        cmp     eax,ecx
        jbe     .fit
        shl     ebx,1
        jmp     .budget
.fit:
        clc
        ret
.full:
        stc
        ret

; Shared by layout and KIV so URI escapes and WebP fallbacks resolve identically.
local_image_path:
        cmp     dword [rsi],'file'
        jne     .copy
        cmp     dword [rsi+4],':///'
        jne     .copy
        add     rsi,7
.copy:
        lea     rdi,[img_path]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        cmp     byte [rsi+rax],0
        jne     .bad
        lea     rsi,[img_path]
        call    image_webp_twin
        mov     rdi,rsi
        jmp     local_file_path
.bad:
        stc
        ret

; R15 = next unpublished image record, ECX = remaining cache pixels.
image_cache_reserve:
        mov     eax,[img_count]
        imul    eax,IMG_BYTES
        lea     r15,[images]
        add     r15,rax
        mov     eax,[img_used]
        mov     rcx,[image_pixels]
        lea     rcx,[rcx+rax*4]
        mov     [r15+img_pointer],rcx
        mov     ecx,IMAGE_CAPACITY
        sub     ecx,eax
        ret

image_cache_commit:
        mov     eax,[img_key]
        mov     [r15+img_tag],eax
        mov     dword [r15+img_view_h],0
        mov     dword [r15+img_link],0
        mov     byte [r15+img_fitted],0
        mov     eax, [r15+img_w]
        imul    eax, [r15+img_h]
        add     [img_used], eax
        inc     dword [img_count]
        xor     eax, eax
        ret

include 'image-size.inc'
place_image:
        xor     eax,eax
        cmp     qword [form_label_open],0
        cmovne  eax,[form_label_count]
        mov     [r15+img_label],al
        mov     word [r15+img_clip_h],0
        mov     dword [r15+img_viewport],0
        mov     eax,[img_src_length]
        mov     [r15+img_src_len],eax
        call    image_dimensions
        jc      .empty
        mov     rdx,[table_stack]
        cmp     dword [rdx+POS_TEMP+ps_mode],2
        jae     position_image
        jmp     place_image_box
.empty:
        ret

clear_image_links:
        lea     rax,[images]
        mov     ecx,[img_count]
.next:
        test    ecx,ecx
        jz      .done
        mov     dword [rax+img_link],0
        mov     dword [rax+img_view_h],0
        mov     dword [rax+img_viewport],0
        add     rax,IMG_BYTES
        dec     ecx
        jmp     .next
.done:
        ret

image_alt_text:
        lea     rsi, [attr_alt]
        call    attribute
        jnc     .alt
        lea     rsi,[image_title]
        call    attribute
        jc      .done
.alt:
        test    ecx,ecx
        jnz     emit_text_span
        ; Empty alt suppresses text, but a fully sized placeholder still
        ; reserves space while loading, on failure or with images hidden.
        call    read_image_box
        jc      .done
        mov     ecx,[image_box_width]
        mov     eax,[image_box_height]
        test    ecx,ecx
        jz      .done
        test    eax,eax
        jz      .done
        cmp     ecx,[image_box_limit]
        jbe     .reserve
        mul     dword [image_box_limit]
        div     ecx
        mov     ecx,[image_box_limit]
        test    eax,eax
        jnz     .reserve
        inc     eax
.reserve:
        xor     r15d,r15d
        jmp     place_image_box
.done:
        ret
image_title db 'title',0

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

include 'image-paint.inc'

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
        mov     rsi, [img_memory]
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
        test    eax,eax
        jns     .inline
        lea     rdi,[asset_sizes]
        mov     eax,[asset_count]
        mov     qword [rdi+rax*8],0
        inc     dword [asset_count]
        ret
.inline:
        call    read_image_box
        jc      .out
        mov     edx,[asset_count]
        lea     rdi,[asset_sizes]
        mov     eax,[image_box_width]
        cmp     eax,[image_box_limit]
        cmova   eax,[image_box_limit]
        mov     [rdi+rdx*8],eax
        mov     eax,[image_box_height]
        mov     [rdi+rdx*8+4],eax
        inc     dword [asset_count]
.out:
        ret

include 'image-converter.inc'
include 'sheet-loader.inc'
pump_images:
        cmp     byte [asset_mode], 0
        je      .idle
        cmp     dword [phase], FAILED
        je      .finished
        cmp     dword [phase], COMPLETE
        jne     .out
        cmp     byte [asset_mode],ASSET_SHEET
        jne     .image
        call    finish_sheet
        jmp     .finished
.image:
        cmp     dword [wire_size], 8
        jb      .finished
        mov     rsi, [wire]
        mov     edx,[wire_size]
        call    setup_memory_image
        mov     eax, [asset_next]
        dec     eax
        lea     rdi, [asset_list]
        mov     eax, [rdi+rax*8]
        mov     [img_key], eax
        call    decode_image
        test    eax, eax
        jnz     .finished
        cmp     byte [asset_mode],3
        sete    [r15+img_fitted]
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
        call    start_sheet
        jc      .out
.next:
        mov     eax, [asset_next]
        cmp     eax, [asset_count]
        jae     .out
        inc     dword [asset_next]
        lea     rdi, [asset_list]
        mov     esi, [rdi+rax*8]
        test    esi,esi
        jns     .html
        btr     esi,31
        imul    esi,URL_MAX+1
        add     rsi,[bg_names]
        lea     rdi,[next_url]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        jmp     .resolved
.html:
        add     rsi, [raw]
        mov     ecx, [rdi+rax*8+4]
        lea     rdi, [reference]
        mov     eax,URL_MAX
        call    decode_attribute_text
        test    eax,eax
        jle     .next
        lea     rsi, [reference]
        lea     rdx, [page_base]
        call    resolve_http_against
        jc      .next
.resolved:
        mov     eax,[asset_next]
        dec     eax
        lea     rdi,[asset_sizes]
        mov     r12d,[rdi+rax*8]
        mov     r13d,[rdi+rax*8+4]
        call    image_request_url
        jc      .next
        call    parse_url
        jnc     .download
        mov     byte [asset_mode],0
        jmp     .next
.download:
        call    cache_lookup
        jc      .image
        call    begin_download
        cmp     dword [phase], FAILED
        je      .finished
.out:
        ret
