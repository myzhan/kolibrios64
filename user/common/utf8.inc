; RSI/ECX is a UTF-8 byte span without NUL. Return zero for valid
; scalars or -1 for malformed text. Preserve RBX, RBP and R9–R15.
utf8_validate:
        lea     r8, [rsi + rcx]
.next:
        cmp     rsi, r8
        jae     .done
        movzx   eax, byte [rsi]
        inc     rsi
        test    al, al
        jz      .invalid
        cmp     eax, 0x80
        jb      .next
        cmp     eax, 0xc2
        jb      .invalid
        cmp     eax, 0xe0
        jb      .two
        cmp     eax, 0xf0
        jb      .three
        cmp     eax, 0xf4
        ja      .invalid
        and     eax, 7
        mov     edi, 0x10000
        mov     ecx, 3
        jmp     .span
.three:
        and     eax, 15
        mov     edi, 0x800
        mov     ecx, 2
        jmp     .span
.two:
        and     eax, 31
        mov     edi, 0x80
        mov     ecx, 1
.span:
        lea     rdx, [rsi + rcx]
        cmp     rdx, r8
        ja      .invalid
.decode:
        movzx   edx, byte [rsi]
        inc     rsi
        xor     edx, 0x80
        cmp     edx, 0x40
        jae     .invalid
        shl     eax, 6
        or      eax, edx
        dec     ecx
        jnz     .decode
        cmp     eax, edi
        jb      .invalid
        cmp     eax, 0x10ffff
        ja      .invalid
        lea     edx, [rax - 0xd800]
        cmp     edx, 0x800
        jb      .invalid
        jmp     .next
.done:
        xor     eax, eax
        ret
.invalid:
        mov     eax, -1
        ret
