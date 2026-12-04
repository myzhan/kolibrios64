; RSI four wire-order address octets, RDI buffer of at least 16 bytes.
format_ipv4_text:
        push    rbx
        push    r12
        mov     r12, rsi
        mov     ebx, 4
.next:
        movzx   eax, byte [r12]
        inc     r12
        call    format_decimal
        dec     ebx
        jz      .out
        mov     byte [rdi - 1], '.'
        jmp     .next
.out:
        pop     r12
        pop     rbx
        ret
