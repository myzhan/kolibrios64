; Follow the original WebView's source precedence for lazy-loaded images.
image_source:
        lea     rsi,[attr_data_large]
        call    attribute
        jc      .lazy
        test    ecx,ecx
        jnz     .found
.lazy:
        lea     rsi,[attr_data_src]
        call    attribute
        jc      .normal
        test    ecx,ecx
        jnz     .found
.normal:
        lea     rsi,[attr_src]
        jmp     attribute
.found:
        clc
        ret

attr_data_large db 'data-large-image',0
attr_data_src   db 'data-src',0

; RSI/ECX = a bounded data URL. Use a separate buffer so rendering an
; embedded image can never overwrite the bytes of an in-flight HTTP image.
decode_image_data:
        cmp     ecx,22
        jb      .bad
        mov     eax,[rsi+5]
        or      eax,0x20202020
        cmp     eax,'imag'
        jne     .bad
        movzx   eax,word [rsi+9]
        or      eax,0x2020
        cmp     eax,'e/'
        jne     .bad
        lea     r8,[rsi+rcx]
        lea     rdx,[rsi+11]
        mov     rsi,rdx
.comma:
        cmp     rsi,r8
        jae     .bad
        lodsb
        cmp     al,','
        jne     .comma
        cmp     rsi,rdx
        jbe     .bad
        lea     rax,[rdx+9]
        cmp     rsi,rax                  ; nonempty subtype before ;base64,
        jb      .bad
        mov     rax,[rsi-8]
        mov     rdx,0x2020202020202020
        or      rax,rdx
        mov     rdx,';base64,'
        cmp     rax,rdx
        jne     .bad
        call    image_base64
        jc      .bad
        cmp     eax,8
        jb      .bad
        mov     edx,eax
        mov     rsi,[data_image]
        call    setup_memory_image
        jmp     decode_image
.bad:
        mov     eax,-1
        ret

; RSI..R8 = base64 payload. Return the decoded length or CF set.
; Whitespace may appear between digits. Padding is allowed only at the end.
image_base64:
        mov     rdi,[data_image]
        lea     r9,[rdi+DATA_IMAGE_BYTES]
        xor     r10d,r10d                ; collected digits
        xor     r11d,r11d                ; remaining bits after the last byte
        xor     edx,edx                  ; padding characters
.next:
        cmp     rsi,r8
        jae     .end
        lodsb
        cmp     al,' '
        je      .next
        cmp     al,9
        jb      .bad
        cmp     al,13
        jbe     .next
        cmp     al,'='
        je      .padding
        test    edx,edx
        jnz     .bad
        cmp     al,'A'
        jb      .digit
        cmp     al,'Z'
        jbe     .upper
        cmp     al,'a'
        jb      .bad
        cmp     al,'z'
        ja      .bad
        sub     al,'a'-26
        jmp     .collect
.upper:
        sub     al,'A'
        jmp     .collect
.digit:
        cmp     al,'+'
        je      .plus
        cmp     al,'/'
        je      .slash
        sub     al,'0'
        cmp     al,9
        ja      .bad
        add     al,52
        jmp     .collect
.plus:
        mov     al,62
        jmp     .collect
.slash:
        mov     al,63
.collect:
        movzx   eax,al
        shl     r10d,6
        or      r10d,eax
        add     r11d,6
        cmp     r11d,8
        jb      .next
        sub     r11d,8
        cmp     rdi,r9
        jae     .bad
        mov     ecx,r11d
        mov     eax,r10d
        shr     eax,cl
        stosb
        jmp     .next
.padding:
        inc     edx
        cmp     edx,2
        jbe     .next
        jmp     .bad
.end:
        cmp     r11d,6                  ; one final base64 digit is incomplete
        je      .bad
        test    edx,edx
        jz      .tail
        lea     eax,[rdx*2]
        cmp     eax,r11d
        jne     .bad
.tail:
        mov     ecx,r11d
        mov     eax,1
        shl     eax,cl
        dec     eax
        test    r10d,eax
        jnz     .bad
        mov     rax,rdi
        sub     rax,[data_image]
        clc
        ret
.bad:
        stc
        ret

; RSI = resident compressed bytes, EDX = length (at least eight bytes).
setup_memory_image:
        mov     [img_memory],rsi
        mov     rax,[rsi]
        mov     [img_sig],rax
        lea     rbp,[img_temp]
        mov     dword [rbp+image_fd],-2
        mov     [rbp+image_size],rdx
        mov     qword [rbp+image_png_start],0
        mov     dword [rbp+image_png_matte],0xffffff
        ret

; Compose one complete GIF frame with KIV's palette, LZW and interlace
; decoder. Publish only the bounded sample, then return the scratch pages.
decode_gif:
        cmp     qword [rbp+image_size],13
        jb      .bad
        cmp     dword [rbp+image_fd],-2
        je      .memory
        xor     esi,esi
        call    seek_image
        test    rax,rax
        jnz     .bad
        mov     edi,[rbp+image_fd]
        lea     rsi,[file_header]
        mov     edx,13
        mov     eax,SYS_READ
        syscall
        cmp     rax,13
        jne     .bad
        jmp     .scratch
.memory:
        mov     rsi,[img_memory]
        lea     rdi,[file_header]
        mov     ecx,13
        rep movsb
.scratch:
        mov     edi,WEBVIEW_HEAP_BYTES+GIF_MAX_PIXELS*4
        call    k64_image_resize
        test    rax,rax
        js      .bad
        add     rax,WEBVIEW_HEAP_BYTES
        mov     [gif_indices],rax
        add     rax,GIF_MAX_PIXELS
        mov     [gif_canvas],rax
        mov     dword [rbp+image_palette_size],0
        mov     byte [rbp+image_gif_counted],0
        mov     eax,[paper_color]
        mov     [rbp+image_gif_bg],eax
        lea     rsi,[file_header]
        mov     eax,13
        call    gif_decode_first
        test    eax,eax
        jnz     .release_bad
        mov     ecx,[rbp+image_width]
        imul    ecx,[rbp+image_height]
        mov     eax,[rbp+image_gif_bg]
        cmp     dword [gif_trans],-1
        cmovne  eax,[paper_color]
        mov     rdi,[gif_canvas]
        call    gif_fill_pixels
        call    gif_render_frame
        call    image_sample_dimensions
        jc      .release_bad
        mov     eax,[rbp+image_width]
        mov     [r15+img_original_w],eax
        mov     eax,[rbp+image_height]
        mov     [r15+img_original_h],eax
        mov     rdi,[r15+img_pointer]
        mov     r8,[gif_canvas]
        lea     r9,[rbx+rbx*2]            ; sampled column stride in BGR24
        mov     r10d,[rbp+image_stride]
        imul    r10d,ebx                  ; sampled row stride
        mov     r11d,[r15+img_h]
.row:
        mov     rsi,r8
        mov     ecx,[r15+img_w]
.pixel:
        movzx   eax,word [rsi]
        movzx   edx,byte [rsi+2]
        shl     edx,16
        or      eax,edx
        stosd
        add     rsi,r9
        dec     ecx
        jnz     .pixel
        add     r8,r10
        dec     r11d
        jnz     .row
        mov     edi,WEBVIEW_HEAP_BYTES
        call    k64_image_resize
        jmp     image_cache_commit
.release_bad:
        mov     edi,WEBVIEW_HEAP_BYTES
        call    k64_image_resize
.bad:
        mov     eax,-1
        ret
