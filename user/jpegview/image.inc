; RDI = terminated path. Keep the previous raster live until decoding
; succeeds, including when a slideshow encounters a broken file.
read_jpeg:
        push    rdi
        xor     esi,esi
        mov     eax,SYS_OPEN
        syscall
        test    rax,rax
        js      .failed
        mov     r12d,eax
        mov     edi,eax
        lea     rsi,[decoded]
        mov     edx,2
        mov     eax,SYS_READ
        syscall
        cmp     rax,2
        jne     .close_bad
        cmp     word [decoded],0xd8ff
        jne     .close_bad
        mov     edi,r12d
        xor     esi,esi
        mov     edx,2
        mov     eax,SYS_SEEK
        syscall
        test    rax,rax
        jle     .close_bad
        mov     r15,rsp
        and     rsp,-16
        mov     edi,r12d
        mov     rsi,rax
        mov     rdx,[pixel_bytes]
        lea     rcx,[decoded]
        mov     r8d,MAX_DIMENSION
        mov     r9d,MAX_DIMENSION*MAX_DIMENSION
        call    k64_jpeg_file
        mov     rsp,r15
        test    eax,eax
        jnz     .close_bad
        mov     edi,r12d
        mov     eax,SYS_CLOSE
        syscall
        mov     eax,dword [decoded+16]
        mov     [image_width],eax
        mov     ecx,dword [decoded+20]
        mov     [image_height],ecx
        imul    ecx,eax
        mov     rdi,qword [decoded]
        mov     [pixels],rdi
        mov     rsi,qword [decoded+8]
        lea     rax,[rcx*4]
        mov     [pixel_bytes],rax
        rep movsd
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     rsi,[pixel_bytes]
        mov     eax,SYS_SYSTEM
        syscall
        mov     dword [pan_x],0
        mov     dword [pan_y],0
        mov     qword [message],0
        pop     rsi
        lea     rdi,[filename]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        clc
        ret
.close_bad:
        mov     edi,r12d
        mov     eax,SYS_CLOSE
        syscall
.failed:
        pop     rdi
        stc
        ret

slideshow:
        cmp     dword [dir_fd],-1
        je      .start
        call    stop_show
        jmp     red
.start:
        cmp     qword [pixels],0
        je      still
        lea     rsi,[filename]
        lea     rdi,[candidate]
        mov     rbx,rdi
.scan:
        lodsb
        test    al,al
        jz      .open
        stosb
        cmp     al,'/'
        jne     .scan
        mov     rbx,rdi
        jmp     .scan
.open:
        lea     rdi,[candidate]
        cmp     rbx,rdi
        jne     .prefix
        mov     byte [rbx],'/'
        inc     rbx
.prefix:
        mov     byte [rbx],0
        sub     rbx,rdi
        mov     [prefix_len],ebx
        xor     esi,esi
        mov     eax,SYS_OPEN
        syscall
        test    rax,rax
        js      still
        mov     [dir_fd],eax
        mov     byte [entered],0
        call    display_next
        jmp     red

; Read a bounded batch per wake to keep STOP responsive on large volumes.
display_next:
        mov     ebp,16
.entry:
        mov     edi,SYSTEM_READDIR_UTF8_LONG
        mov     esi,[dir_fd]
        lea     rdx,[record]
        mov     r10d,UTF8_DIRENT_LONG_SIZE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,UTF8_DIRENT_LONG_SIZE
        jne     stop_show
        test    byte [record],0x10
        jnz     .skip
        lea     rsi,[record+UTF8_DIRENT_NAME]
        cmp     byte [rsi],0
        jne     .name
        call    format_alias
        lea     rsi,[alias_name]
.name:
        lea     rdi,[candidate]
        mov     ecx,[prefix_len]
        add     rdi,rcx
        neg     ecx
        add     ecx,PROCESS_PATH_BYTES
.copy:
        lodsb
        stosb
        test    al,al
        jz      .try
        loop    .copy
        jmp     .skip
.try:
        lea     rdi,[candidate]
        call    read_jpeg
        jnc     .install
.skip:
        dec     ebp
        jnz     .entry
        mov     ebx,1
        jmp     .delay
.install:
        lea     rsi,[filename]
        lea     rdi,[fn_input]
        mov     ecx,PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        lea     rsi,[fn_input]
        call    field_from_string
        mov     ebx,EVENT_TICKS_PER_SECOND
.delay:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        add     rdx,rbx
        mov     [deadline],rdx
        ret

stop_show:
        mov     edi,[dir_fd]
        cmp     edi,-1
        je      .done
        mov     dword [dir_fd],-1
        mov     eax,SYS_CLOSE
        syscall
.done:
        ret

; Same FAT fallback as KIV's browse.inc.
format_alias:
        lea     rsi, [record + 16]
        lea     rdi, [alias_name]
        mov     ecx, 8
.base:
        lodsb
        cmp     al, ' '
        je      .next_base
        stosb
.next_base:
        loop    .base
        cmp     byte [rsi], ' '
        je      .end
        mov     al, '.'
        stosb
        mov     ecx, 3
.extension:
        lodsb
        cmp     al, ' '
        je      .end
        stosb
        loop    .extension
.end:
        mov     byte [rdi], 0
        ret
