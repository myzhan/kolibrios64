; Local text uses LF. Wire CR LF means newline and CR NUL means literal
; carriage return. Only decode an accepted DATA packet, never a retry.
; RSI = payload, EDX = wire length. Return RSI and decoded EDX or CF.
decode_netascii:
        mov     rdi, rsi
        mov     ecx, edx
        mov     r8b, [pending_cr]
        jecxz   .end
.next:
        lodsb
        test    r8b, r8b
        jnz     .escape
        cmp     al, 13
        jne     .emit
        mov     r8b, 1
        jmp     .advance
.escape:
        xor     r8d, r8d
        cmp     al, 10
        je      .emit
        test    al, al
        jnz     .bad
        mov     al, 13
.emit:
        stosb
.advance:
        dec     ecx
        jnz     .next
.end:
        sub     rsi, rdx
        cmp     edx, BLOCK_BYTES
        je      .save
        test    r8b, r8b
        jnz     .bad
.save:
        mov     [pending_cr], r8b
        sub     rdi, rsi
        mov     edx, edi
        clc
        ret
.bad:
        stc
        ret

; Build exactly one outgoing DATA payload after an ACK. The unsent
; suffix is independent of outgoing, which stays intact for retries.
; On entry to a read, <512 bytes remain, and 512 input bytes can add
; at most 1024 bytes. The consumed ACK buffer doubles as read storage.
read_netascii:
        cmp     dword [encoded_size], BLOCK_BYTES
        jae     .full
        mov     edi, [file_fd]
        lea     rsi, [incoming]
        mov     edx, BLOCK_BYTES
        mov     eax, SYS_READ
        syscall
        test    rax, rax
        js      .error
        jz      .eof
        mov     ecx, eax
        lea     rsi, [incoming]
        lea     rdi, [encoded]
        mov     eax, [encoded_size]
        add     rdi, rax
.next:
        lodsb
        cmp     al, 10
        je      .newline
        cmp     al, 13
        jne     .emit
        xor     eax, eax
.newline:
        mov     byte [rdi], 13
        inc     rdi
.emit:
        stosb
        dec     ecx
        jnz     .next
        lea     rax, [encoded]
        sub     rdi, rax
        mov     [encoded_size], edi
        jmp     read_netascii
.full:
        mov     eax, BLOCK_BYTES
        jmp     .copy
.eof:
        mov     eax, [encoded_size]    ; zero-length final DATA if exact
.copy:
        lea     rsi, [encoded]
        lea     rdi, [outgoing + 4]
        mov     ecx, eax
        rep movsb
        sub     [encoded_size], eax
        mov     ecx, [encoded_size]
        lea     rdi, [encoded]
        rep movsb
.error:
        ret
