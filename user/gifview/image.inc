; Snapshot the candidate separately. A failed filename, short stream or
; bad first frame must leave the currently playing animation seekable.
read_gif:
        lea     rbp,[pending]
        mov     rbx,[rbp+image_offset]
        mov     rdi,rbp
        xor     eax,eax
        mov     ecx,IMAGE_RECORD_BYTES
        rep stosb
        mov     [rbp+image_offset],rbx
        lea     rdi,[fn_input]
        mov     rsi,rbx
        mov     edx,FILE_LIMIT
        call    load_bounded
        cmp     rax,-10
        je      .large
        test    rax,rax
        js      .missing
        cmp     eax,13
        jb      .bad
        cmp     dword [rbx],'GIF8'
        jne     .bad
        mov     [rbp+image_size],rax
        mov     rsi,rbx
        lea     rdi,[file_header]
        mov     ecx,13
        rep movsb
        lea     rsi,[file_header]
        call    parse_gif
        test    eax,eax
        jnz     .bad
        ; Existing GIFVIEW loops animations without an explicit loop
        ; count. Respect a NETSCAPE extension where present.
        mov     rax,[rbp+image_gif_cursor]
        cmp     rax,[rbp+image_size]
        jae     .install
        mov     rdi,[rbp+image_offset]
        cmp     byte [rdi+rax],3bh
        je      .install
        cmp     byte [rbp+image_gif_counted],0
        jne     .install
        mov     dword [rbp+image_gif_loops],-1
.install:
        mov     rbx,qword [current+image_offset]
        mov     rsi,rbp
        lea     rdi,[current]
        mov     ecx,IMAGE_RECORD_BYTES
        rep movsb
        mov     [rbp+image_offset],rbx
        lea     rbp,[current]
        call    gif_install
        mov     qword [status_text],0
        mov     dword [pan_x],0
        mov     dword [pan_y],0
        lea     rsi,[fn_input]
        lea     rdi,[filename]
        mov     ecx,PROCESS_PATH_BYTES-1
        jmp     copy_bounded_text
.missing:
        lea     rsi,[default_file]
        lea     rdi,[fn_input]
        mov     ecx,hint-default_file
        repe cmpsb
        jne     .bad
        lea     rax,[hint]
        jmp     .failed
.large:
        lea     rax,[size_error]
        jmp     .failed
.bad:
        lea     rax,[read_error]
.failed:
        lea     rbp,[current]
        mov     [status_text],rax
        ret

; KIV's GIF reader uses the byte/seek interface of its PNG stream.
; Here the entire bounded source is resident, so no cache is needed.
seek_image:
        mov     rax,rsi
        cmp     rax,[rbp+image_size]
        ja      gif_bad
        ret
png_file_byte:
        mov     rdx,[png_file_end]
        cmp     rdx,[rbp+image_size]
        jae     gif_bad
        mov     rcx,[rbp+image_offset]
        movzx   eax,byte [rcx+rdx]
        inc     qword [png_file_end]
        ret
include '../kiv/gif.inc'
include '../kiv/gif-lzw.inc'
