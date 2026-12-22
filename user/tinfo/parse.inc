skip_space:
        cmp     byte [rsi],' '
        je      .advance
        cmp     byte [rsi],9
        jne     .done
.advance:
        inc     rsi
        jmp     skip_space
.done:
        ret

; Parse a nonempty unsigned decimal token at RSI, with overflow checking.
read_number:
        movzx   ecx,byte [rsi]
        sub     ecx,'0'
        cmp     ecx,9
        ja      .invalid
        xor     eax,eax
        mov     r8d,10
.digit:
        mul     r8
        test    rdx,rdx
        jnz     .invalid
        add     rax,rcx
        jc      .invalid
        inc     rsi
        movzx   ecx,byte [rsi]
        sub     ecx,'0'
        cmp     ecx,9
        jbe     .digit
        cmp     byte [rsi],0
        je      .done
        cmp     byte [rsi],' '
        je      .done
        cmp     byte [rsi],9
        jne     .invalid
.done:
        clc
        ret
.invalid:
        stc
        ret
