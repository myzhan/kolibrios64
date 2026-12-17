copy_label:
        lodsb
        test    al, al
        jz      .out
        stosb
        loop    copy_label
.out:
        ret

two_spaces:
        call    space
space:
        mov     al, ' '
        stosb
        ret

hex_word:
        push    rax
        shr     eax, 8
        call    hex_byte
        pop     rax
hex_byte:
        push    rax
        shr     eax, 4
        call    hex_digit
        pop     rax
hex_digit:
        and     eax, 15
        lea     r11, [digits]
        mov     al, [r11 + rax]
        stosb
        ret

digits db '0123456789ABCDEF'
