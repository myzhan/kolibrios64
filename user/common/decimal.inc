; Format RAX as an unsigned decimal NUL-terminated string at RDI.
format_decimal:
        sub     rsp, 24
        lea     r8, [rsp + 23]
        mov     byte [r8], 0
        mov     r9d, 10
.digit:
        xor     edx, edx
        div     r9
        dec     r8
        add     dl, '0'
        mov     [r8], dl
        test    rax, rax
        jnz     .digit
        lea     rcx, [rsp + 24]
        sub     rcx, r8
        mov     rsi, r8
        rep     movsb
        add     rsp, 24
        ret
