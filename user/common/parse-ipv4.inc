; RSI points to exactly four decimal octets. The first occupies the low byte.
parse_ipv4_text:
        xor     r8d, r8d
        xor     r9d, r9d
.octet:
        xor     ebx, ebx
        xor     edi, edi
.digit:
        movzx   eax, byte [rsi]
        sub     eax, '0'
        cmp     eax, 9
        ja      .separator
        imul    ebx, 10
        add     ebx, eax
        cmp     ebx, 255
        ja      .invalid
        inc     edi
        inc     rsi
        jmp     .digit
.separator:
        test    edi, edi
        jz      .invalid
        mov     ecx, r8d
        shl     ebx, cl
        or      r9d, ebx
        cmp     r8d, 24
        je      .last
        cmp     byte [rsi], '.'
        jne     .invalid
        inc     rsi
        add     r8d, 8
        jmp     .octet
.last:
        cmp     byte [rsi], 0
        jne     .invalid
        mov     eax, r9d
        clc
        ret
.invalid:
        stc
        ret
