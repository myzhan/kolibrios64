; Locate the next or previous name without a fixed-count directory list.
navigate_image:
        cmp     dword [rbp + image_fd], 0
        jl      .none
        mov     [direction], edi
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
        mov     edi, SYSTEM_READDIR_UTF8
        mov     esi, [dir_fd]
        lea     rdx, [record]
        mov     r10d, UTF8_DIRENT_SIZE
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, UTF8_DIRENT_SIZE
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
        mov     rdi, r13
        call    compare_names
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
        cmp     byte [rdi], 0
        je      copy_name
        call    compare_names
        imul    eax, [direction]
        test    eax, eax
        js      copy_name
        ret

copy_name:
        lodsb
        stosb
        test    al, al
        jnz     copy_name
        ret

; Compare ASCII case-insensitively, keeping the pointers unchanged.
compare_names:
        xor     ecx, ecx
.next:
        movzx   eax, byte [rsi + rcx]
        movzx   edx, byte [rdi + rcx]
        lea     r8d, [rax - 'A']
        cmp     r8d, 25
        ja      .right
        add     eax, 32
.right:
        lea     r8d, [rdx - 'A']
        cmp     r8d, 25
        ja      .order
        add     edx, 32
.order:
        inc     ecx
        cmp     eax, edx
        jne     .difference
        test    eax, eax
        jnz     .next
.difference:
        sub     eax, edx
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
