http_output_begin:
        mov     dword [attempt], 0
        cmp     byte [explicit_path], 0
        je      .automatic
        lea     rsi, [explicit_path]
        lea     rdi, [destination]
        mov     ecx, 127
        call    copy_bounded_text
        xor     edx, edx
        jmp     .begin
.automatic:
        mov     edi, 1                  ; mkdir; an existing directory is fine
        lea     rsi, [save_dir]
        mov     eax, 11
        syscall
        lea     rsi, [content_name]
        cmp     byte [rsi], 0
        jne     .name
        lea     rsi, [suggested_path+1]
.name:
        lea     rdi, [leaf_name]
        mov     ecx, 127
        call    copy_bounded_text
        call    choose_free_name
        test    eax, eax
        jnz     .out
        mov     edx, 1                  ; create-only at publication
.begin:
        lea     rsi, [destination]
        mov     edi, 6
        mov     eax, 11
        syscall
.out:
        ret

http_output_commit:
        mov     edi, 8
.commit:
        lea     rsi, [destination]
        mov     eax, 11
        syscall
        cmp     rax, -4
        jne     .out
        cmp     byte [explicit_path], 0
        jne     .out
        ; Another process published the same name after our initial probe.
        ; Reuse the completed chain on the same volume, without rereading HTTP.
        inc     dword [attempt]
        call    choose_free_name
        test    eax, eax
        jnz     .out
        mov     edi, 11                 ; commit-as
        jmp     .commit
.out:
        ret

choose_free_name:
.next:
        cmp     dword [attempt], 9
        ja      .full
        lea     rsi, [save_dir]
        lea     rdi, [destination]
        mov     ecx, 127
        call    copy_bounded_text
        cmp     eax, 124
        ja      .full
        add     rdi, rax
        cmp     byte [rdi-1], '/'
        je      .prefix
        mov     al, '/'
        stosb
.prefix:
        mov     eax, [attempt]
        test    eax, eax
        jz      .leaf
        add     al, '0'
        stosb
        mov     al, '_'
        stosb
.leaf:
        lea     rcx, [destination+127]
        sub     rcx, rdi
        lea     rsi, [leaf_name]
        call    copy_bounded_text
        cmp     byte [rsi+rax], 0
        jne     .full
        lea     rdi, [destination]
        lea     rsi, [stat_buf]
        mov     eax, 8
        syscall
        cmp     rax, -3
        je      .free
        test    rax, rax
        jnz     .out
        inc     dword [attempt]
        jmp     .next
.free:
        xor     eax, eax
.out:
        ret
.full:
        mov     rax, -4
        ret
