; Recursive-descent evaluator. RSI advances through the expression.
; Returns a signed 64-bit value in RAX, or CF set and an error in memory.
evaluate:
        mov     byte [eval_error], 0
        call    parse_sum
        jc      .done
        call    skip_spaces
        cmp     byte [rsi], 0
        jne     syntax_error
        clc
.done:
        ret

parse_sum:
        call    parse_product
        jc      .out
.next:
        call    skip_spaces
        movzx   ecx, byte [rsi]
        cmp     cl, '+'
        je      .rhs
        cmp     cl, '-'
        jne     .success
.rhs:
        inc     rsi
        push    rax
        push    rcx
        call    parse_product
        pop     rcx
        pop     rdx
        jc      .out
        cmp     cl, '+'
        jne     .subtract
        add     rax, rdx
        jo      range_error
        jmp     .next
.subtract:
        sub     rdx, rax
        jo      range_error
        mov     rax, rdx
        jmp     .next
.success:
        clc
.out:
        ret

parse_product:
        call    parse_unary
        jc      .out
.next:
        call    skip_spaces
        movzx   ecx, byte [rsi]
        cmp     cl, '*'
        je      .rhs
        cmp     cl, '/'
        je      .rhs
        cmp     cl, '%'
        jne     .success
.rhs:
        inc     rsi
        push    rax
        push    rcx
        call    parse_unary
        pop     rcx
        pop     rdx
        jc      .out
        cmp     cl, '*'
        jne     .divide
        imul    rax, rdx
        jo      range_error
        jmp     .next
.divide:
        test    rax, rax
        jz      divide_error
        mov     r8, -0x8000000000000000
        cmp     rdx, r8
        jne     .div
        cmp     rax, -1
        je      range_error
.div:
        xchg    rax, rdx
        mov     r8, rdx
        cqo
        idiv    r8
        cmp     cl, '%'
        cmove   rax, rdx
        jmp     .next
.success:
        clc
.out:
        ret

parse_unary:
        call    skip_spaces
        cmp     byte [rsi], '+'
        je      .plus
        cmp     byte [rsi], '-'
        jne     parse_power
        inc     rsi
        call    parse_unary
        jc      .out
        neg     rax
        jo      range_error
        clc
.out:
        ret
.plus:
        inc     rsi
        jmp     parse_unary

parse_power:
        call    parse_atom
        jc      .out
        call    skip_spaces
        cmp     byte [rsi], '^'
        jne     .success
        inc     rsi
        push    rax
        call    parse_unary
        pop     rcx
        jc      .out
        test    rax, rax
        js      range_error
        mov     rdx, rax
        mov     eax, 1
.multiply:
        test    dl, 1
        jz      .advance
        imul    rax, rcx
        jo      range_error
.advance:
        shr     rdx, 1
        jz      .success
        imul    rcx, rcx
        jo      range_error
        jmp     .multiply
.success:
        clc
.out:
        ret

parse_atom:
        call    skip_spaces
        movzx   ecx, byte [rsi]
        mov     edx, ecx
        sub     edx, '0'
        cmp     edx, 9
        jbe     .number
        cmp     cl, '('
        je      .group
        cmp     cl, '|'
        je      .bars
        cmp     cl, 'a'
        jb      syntax_error
        cmp     cl, 'z'
        ja      syntax_error
        jmp     parse_function
.number:
        xor     eax, eax
.digit:
        imul    rax, 10
        jo      range_error
        add     rax, rdx
        jo      range_error
        inc     rsi
        movzx   edx, byte [rsi]
        sub     edx, '0'
        cmp     edx, 9
        jbe     .digit
        clc
        ret
.group:
        mov     ecx, ')'
        jmp     .nested
.bars:
        mov     ecx, '|'
.nested:
        push    rcx
        inc     rsi
        call    parse_sum
        pop     rcx
        jc      .out
        call    skip_spaces
        cmp     [rsi], cl
        jne     syntax_error
        inc     rsi
        cmp     cl, '|'
        jne     .success
        jmp     absolute_value
.success:
        clc
.out:
        ret

parse_function:
        mov     edx, [rsi]
        and     edx, 0xffffff
        cmp     edx, 'inc'
        je      .call
        cmp     edx, 'dec'
        je      .call
        cmp     edx, 'abs'
        je      .call
        cmp     edx, 'sqr'
        jne     syntax_error
.call:
        add     rsi, 3
        call    skip_spaces
        cmp     byte [rsi], '('
        jne     syntax_error
        push    rdx
        call    parse_atom
        pop     rdx
        jc      .out
        cmp     edx, 'abs'
        je      absolute_value
        cmp     edx, 'sqr'
        je      .square
        cmp     edx, 'inc'
        je      .increment
        dec     rax
        jmp     .range
.increment:
        inc     rax
        jmp     .range
.square:
        imul    rax, rax
.range:
        jo      range_error
        clc
.out:
        ret

absolute_value:
        test    rax, rax
        jns     .out
        neg     rax
        jo      range_error
.out:
        clc
        ret

skip_spaces:
        cmp     byte [rsi], ' '
        jne     .out
        inc     rsi
        jmp     skip_spaces
.out:
        ret

syntax_error:
        mov     byte [eval_error], 1
        stc
        ret
divide_error:
        mov     byte [eval_error], 2
        stc
        ret
range_error:
        mov     byte [eval_error], 3
        stc
        ret
