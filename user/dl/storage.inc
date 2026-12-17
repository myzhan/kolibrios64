; The speed test consumes the same validated body spans as file mode,
; without reserving disk space or opening an archive on completion.
http_output_write:
        mov     edi,7
        jmp     output_mutate
http_output_abort:
        mov     edi,9
output_mutate:
        cmp     byte [speed_test],0
        jne     output_discard
        mov     eax,11
        syscall
        ret
output_discard:
        xor     eax,eax
        ret

http_output_begin:
        cmp     byte [speed_test],0
        je      .file
        call    refresh_deadline
        mov     [start_ticks],rdx
        jmp     output_discard
.file:
        mov     dword [attempt], 0
        cmp     byte [explicit_path], 0
        je      .automatic
        lea     rsi, [explicit_path]
        lea     rdi, [destination]
        mov     ecx, PROCESS_PATH_BYTES-1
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
        mov     ecx, HTTP_LEAF_BYTES-1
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
        cmp     byte [speed_test],0
        je      .file
        call    refresh_deadline
        mov     [speed_ticks],rdx
        jmp     output_discard
.file:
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
        mov     ecx, PROCESS_PATH_BYTES-1
        call    copy_bounded_text
        test    eax,eax
        jz      .full
        add     rdi, rax
        cmp     byte [rdi-1], '/'
        je      .prefix
        mov     al, '/'
        stosb
.prefix:
        mov     eax, [attempt]
        test    eax, eax
        jz      .leaf
        lea     rcx,[destination+PROCESS_PATH_BYTES-3]
        cmp     rdi,rcx
        jae     .full
        add     al, '0'
        stosb
        mov     al, '_'
        stosb
.leaf:
        lea     rcx, [destination+PROCESS_PATH_BYTES-1]
        sub     rcx, rdi
        jbe     .full
        lea     rsi, [leaf_name]
        cmp     dword [attempt],0
        je      .copy
        call    numbered_name
        jc      .full
.copy:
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

include 'numbered-name.inc'
