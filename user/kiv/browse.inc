; Locate the next or previous name without a fixed-count directory list.
navigate_image:
        cmp     dword [rbp + image_fd], 0
        jl      .none
        mov     [direction], edi
if defined ZSEA_VIEWER
        call    zsea_current_sort_key
end if
        lea     rsi, [path]
        mov     r13, rsi
.find_slash:
        lodsb
        test    al, al
        jz      .directory
        cmp     al, '/'
        jne     .find_slash
        mov     r13, rsi
        jmp     .find_slash
.directory:
        lea     rsi, [path]
        mov     rcx, r13
        sub     rcx, rsi
        lea     rdi, [directory]
        rep movsb
        lea     rax, [path]
        cmp     r13, rax
        jne     .terminate
        mov     al, '/'
        stosb
.terminate:
        mov     byte [rdi], 0
        lea     rdi, [directory]
        xor     esi, esi
        mov     eax, SYS_OPEN
        syscall
        test    rax, rax
        js      .none
        mov     [dir_fd], eax
        mov     byte [best_name], 0
        mov     byte [end_name], 0
.entry:
        mov     edi, SYSTEM_READDIR_UTF8_LONG
        mov     esi, [dir_fd]
        lea     rdx, [record]
        mov     r10d, UTF8_DIRENT_LONG_SIZE
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, UTF8_DIRENT_LONG_SIZE
        jne     .close
        test    byte [record], 0x10
        jnz     .entry
        lea     r12, [record + UTF8_DIRENT_NAME]
        cmp     byte [r12], 0
        jne     .filter
        call    format_alias
        lea     r12, [alias_name]
.filter:
        mov     rsi, r12
        xor     ecx, ecx
        lea     rdx, [directory]
.prefix:
        cmp     byte [rdx + rcx], 0
        je      .length
        inc     ecx
        jmp     .prefix
.length:
        xor     eax, eax
.name_byte:
        cmp     byte [rsi + rax], 0
        je      .extension
        inc     eax
        inc     ecx
        cmp     ecx, PATH_BYTES
        jb      .name_byte
        jmp     .entry
.extension:
        cmp     eax, 6
        jb      .short_extension
        mov     edx, [rsi + rax - 5]
        or      edx, 0x20202020
        cmp     edx, '.jpe'
        jne     .long_wbmp
        mov     dl,[rsi+rax-1]
        or      dl,0x20
        cmp     dl,'g'
        je      .compare
        jmp     .short_extension
.long_wbmp:
        cmp     edx,'.tif'
        jne     .wbmp
        mov     dl,[rsi+rax-1]
        or      dl,0x20
        cmp     dl,'f'
        je      .compare
        jmp     .short_extension
.wbmp:
        cmp     edx, '.wbm'
        jne     .short_extension
        mov     dl, [rsi + rax - 1]
        or      dl, 0x20
        cmp     dl, 'p'
        je      .compare
.short_extension:
        cmp     eax, 5
        jb      .entry
        mov     edx, [rsi + rax - 4]
        or      edx, 0x20202020
        cmp     edx, '.jpg'
        je      .compare
        cmp     edx, '.jpe'
        je      .compare
        cmp     edx, '.xbm'
        je      .compare
        cmp     edx, '.z80'
        je      .compare
        cmp     edx, '.tif'
        je      .compare
        cmp     edx, '.xcf'
        je      .compare
        cmp     edx, '.bmp'
        je      .compare
        cmp     edx, '.ppm'
        je      .compare
        cmp     edx, '.pbm'
        je      .compare
        cmp     edx, '.pgm'
        je      .compare
        cmp     edx, '.png'
        je      .compare
        cmp     edx, '.pcx'
        je      .compare
        cmp     edx, '.ico'
        je      .compare
        cmp     edx, '.cur'
        je      .compare
        cmp     edx, '.tga'
        je      .compare
        cmp     edx, '.gif'
        je      .compare
        cmp     edx, '.pnm'
        jne     .entry
.compare:
if defined ZSEA_VIEWER
        mov     rax,qword [record+8]
        cmp     byte [sort_mode],ZSEA_SORT_DATE
        jne     .save_key
        mov     eax,dword [record+UTF8_DIRENT_MODIFIED]
.save_key:
        mov     [candidate_key],rax
        mov     eax, [direction]
        imul    eax, eax
        cmp     eax, 1
        ja      .wrap_candidate
end if
        mov     rdi, r13
if defined ZSEA_VIEWER
        mov     rax,[current_key]
        call    zsea_compare_sort
else
        call    compare_names
end if
        test    eax, eax
        jz      .entry
        imul    eax, [direction]
        jle     .wrap_candidate
        lea     rdi, [best_name]
        call    remember_name
.wrap_candidate:
        mov     rsi, r12
        lea     rdi, [end_name]
        call    remember_name
        jmp     .entry
.close:
        mov     edi, [dir_fd]
        mov     eax, SYS_CLOSE
        syscall
        lea     r12, [best_name]
        cmp     byte [r12], 0
        jne     .join
if defined ZSEA_VIEWER
        mov     eax, [direction]
        imul    eax, eax
        cmp     eax, 1
        je      .none
end if
        lea     r12, [end_name]
        cmp     byte [r12], 0
        je      .none
.join:
        lea     rsi, [directory]
        lea     rdi, [request]
        call    copy_name
        dec     rdi
        mov     rsi, r12
        call    copy_name
        jmp     open_image
.none:
        mov     byte [slideshow], 0
        lea     rax, [no_neighbor]
        mov     [status_text], rax
        ret

; RSI candidate, RDI target. Keep the earliest forward or latest backward name.
remember_name:
if defined ZSEA_VIEWER
        cmp     byte [rdi],0
        je      .remember
        mov     rax,[rdi+PATH_BYTES]
        call    zsea_compare_sort
        imul    eax,[direction]
        test    eax,eax
        jns     .out
.remember:
        mov     rax,[candidate_key]
        mov     [rdi+PATH_BYTES],rax
        jmp     copy_name
.out:
        ret
else
        cmp     byte [rdi], 0
        je      copy_name
        call    compare_names
        imul    eax, [direction]
        test    eax, eax
        js      copy_name
        ret
end if

copy_name:
        lodsb
        stosb
        test    al, al
        jnz     copy_name
        ret

; Compare just two names while streaming the directory. Keep the full
; UTF-8 paths and the caller's candidate and reference pointers intact.
if defined ZSEA_VIEWER
zsea_compare_sort:
        mov     rcx,rax
        mov     rdx,[candidate_key]
        movzx   r8d,byte [sort_mode]
        add     r8d,r8d
else
compare_names:
        xor     ecx,ecx
        xor     edx,edx
        xor     r8d,r8d
end if
        push    rsi
        push    rdi
        push    rbx
        xchg    rdi,rsi
        mov     rbx,rsp
        and     rsp,-16
        call    [sort_compare_fn]
        mov     rsp,rbx
        pop     rbx
        pop     rdi
        pop     rsi
        ret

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
