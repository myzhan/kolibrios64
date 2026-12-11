; Match the original Shell: echo has its own > and >> operators. A
; greater-than character inside a double-quoted span is ordinary text.
cmd_echo:
        mov     r12,rsi
        mov     r13,rsi
        xor     ebx,ebx
        mov     r14d,-1
.scan:
        mov     al,[r13]
        test    al,al
        jz      .end_text
        cmp     al,'"'
        jne     .operator
        xor     ebx,1
        jmp     .advance
.operator:
        cmp     al,'>'
        jne     .advance
        test    ebx,ebx
        jz      .destination
.advance:
        inc     r13
        jmp     .scan
.destination:
        mov     r14d,MUTATE_WRITE_FILE
        lea     rsi,[r13+1]
        cmp     byte [rsi],'>'
        jne     .name
        inc     rsi
        mov     r14d,MUTATE_APPEND_FILE
.name:
        call    next_arg
        test    rax,rax
        jz      command_usage
        cmp     byte [rsi],0
        jne     command_usage
        cmp     byte [rax],'>'
        je      command_usage
        mov     rsi,rax
        lea     rdi,[first_path]
        call    canonical_path
        jc      command_usage
.end_text:
        test    ebx,ebx
        jnz     command_usage
.trim:
        cmp     r13,r12
        je      .output
        mov     al,[r13-1]
        cmp     al,' '
        je      .remove
        cmp     al,9
        jne     .quoted
.remove:
        dec     r13
        jmp     .trim
.quoted:
        cmp     byte [r12],'"'
        jne     .output
        cmp     byte [r13-1],'"'
        jne     .output
        inc     r12
        dec     r13
.output:
        test    r14d,r14d
        jns     .file
        mov     rsi,r12
        mov     rdx,r13
        sub     rdx,r12
        call    write_bytes
        jmp     newline
.file:
        ; Destination is already in first_path. Reuse the delimiter
        ; and destination bytes for the original Shell file line ending.
        mov     word [r13],0x0d0a
        lea     r10,[r13+2]
        sub     r10,r12
        mov     edi,r14d
        lea     rsi,[first_path]
        mov     rdx,r12
        mov     eax,SYS_MUTATE
        syscall
        test    rax,rax
        jnz     file_error
        ret
