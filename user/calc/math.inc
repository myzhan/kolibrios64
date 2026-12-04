; Rebuild the numeric display from a result. Outside the supported
; integer magnitude, display a recoverable range error.
format_value:
        mov     rdx, [current]
        mov     rcx, rdx
        btr     rcx, 63
        movq    xmm0, rcx
        cvttsd2si rax, xmm0
        test    rax, rax
        js      .range
        lea     rdi, [value_text]
        test    rdx, rdx
        jns     .radix
        cmp     rcx, 0
        je      .radix
        mov     byte [rdi], '-'
        inc     rdi
.radix:
        cmp     dword [base], 10
        jne     .alternate
        mov     r12, rax
        cvtsi2sd xmm1, rax
        subsd   xmm0, xmm1
        mulsd   xmm0, [fraction_scale]
        cvtsd2si r13, xmm0
        cmp     r13, 1000000000
        jne     .whole
        inc     r12
        xor     r13d, r13d
.whole:
        mov     rax, r12
        call    format_decimal
        test    r13, r13
        jz      .out
        dec     rdi
        mov     byte [rdi], '.'
        inc     rdi
        lea     r8, [rdi + 9]
        mov     byte [r8], 0
        mov     eax, r13d
        mov     ecx, 10
.fraction:
        xor     edx, edx
        div     ecx
        dec     r8
        add     dl, '0'
        mov     [r8], dl
        cmp     r8, rdi
        ja      .fraction
        lea     r8, [rdi + 8]
.trim:
        cmp     byte [r8], '0'
        jne     .out
        mov     byte [r8], 0
        dec     r8
        jmp     .trim
.alternate:
        mov     ecx, [base]
        lea     r8, [digits]
        lea     r9, [conversion_end]
        mov     byte [r9], 0
.radix_digit:
        xor     edx, edx
        div     rcx
        dec     r9
        mov     dl, [r8 + rdx]
        mov     [r9], dl
        test    rax, rax
        jnz     .radix_digit
        mov     rsi, r9
        lea     rcx, [conversion_end + 1]
        sub     rcx, rsi
        rep movsb
.out:
        ret
.range:
        mov     byte [error_mode], ERROR_RANGE
        ret

; The entry buffer contains normalized digits and, in decimal mode, a dot.
parse_entry:
        lea     rsi, [entry]
        pxor    xmm0, xmm0
        movsd   xmm2, [one]
        mov     eax, [base]
        cvtsi2sd xmm1, eax
        xor     ecx, ecx
.next:
        lodsb
        test    al, al
        jz      .finish
        cmp     al, '.'
        je      .dot
        sub     al, '0'
        cmp     al, 9
        jbe     .digit
        sub     al, 'A' - '0' - 10
.digit:
        movzx   eax, al
        cvtsi2sd xmm3, eax
        mulsd   xmm0, xmm1
        addsd   xmm0, xmm3
        test    ecx, ecx
        jz      .next
        mulsd   xmm2, xmm1
        jmp     .next
.dot:
        mov     ecx, 1
        jmp     .next
.finish:
        divsd   xmm0, xmm2
        movq    rax, xmm0
        xor     ecx, ecx
        cmp     byte [entry_negative], 0
        je      .put
        bts     rax, 63
.put:
        mov     [current], rax
        ret

; Apply the saved binary operation to accumulator and current.
apply_pending:
        movzx   eax, byte [pending]
        test    eax, eax
        jz      .store
        movsd   xmm0, [accumulator]
        cmp     al, '+'
        je      .add
        cmp     al, '-'
        je      .subtract
        cmp     al, '*'
        je      .multiply
        pxor    xmm1, xmm1
        ucomisd xmm1, [current]
        je      .divide_zero
        divsd   xmm0, [current]
        jmp     .validate
.add:
        addsd   xmm0, [current]
        jmp     .validate
.subtract:
        subsd   xmm0, [current]
        jmp     .validate
.multiply:
        mulsd   xmm0, [current]
.validate:
        movsd   [current], xmm0
        call    finite
        jc      .out
.store:
        mov     rax, [current]
        mov     [accumulator], rax
        mov     byte [typing], 0
        clc
.out:
        ret
.divide_zero:
        mov     byte [error_mode], ERROR_DIVIDE
        stc
        ret

; EAX button code K_INT through K_SQRT.
apply_unary:
        fnclex
        sub     eax, K_INT
        lea     rdx, [unary_ops]
        jmp     qword [rdx + rax * 8]
.integer:
        fld     qword [current]
        frndint
        jmp     .finish
.sin:
        fld     qword [current]
        fsin
        jmp     .trig
.asin:
        call    .angle
        fpatan
        jmp     .finish
.inv:
        fld1
        fdiv    qword [current]
        jmp     .finish
.cos:
        fld     qword [current]
        fcos
        jmp     .trig
.acos:
        call    .angle
        fxch    st1
        fpatan
        jmp     .finish
.square:
        fld     qword [current]
        fmul    st0, st0
        jmp     .finish
.tan:
        fld     qword [current]
        fptan
        fnstsw  ax
        test    eax, 0x400
        jnz     .bad_trig
        fstp    st0
        jmp     .finish
.atan:
        fld     qword [current]
        fld1
        fpatan
        jmp     .finish
.pi:
        fldpi
        jmp     .finish
.sqrt:
        fld     qword [current]
        fsqrt
        jmp     .finish
.angle:
        fld     qword [current]
        fld     st0
        fmul    st0, st0
        fld1
        fsubrp  st1, st0
        fsqrt
        ret
.trig:
        fnstsw  ax
        test    eax, 0x400
        jnz     .bad_trig
.finish:
        fstp    qword [current]
        mov     byte [typing], 0
        jmp     finite
.bad_trig:
        fstp    st0
        mov     byte [error_mode], ERROR_RANGE
        stc
        ret

finite:
        mov     rax, [current]
        shl     rax, 1
        shr     rax, 53
        cmp     eax, 0x7ff
        je      .bad
        clc
        ret
.bad:
        mov     byte [error_mode], ERROR_DOMAIN
        stc
        ret

align 8
fraction_scale dq 1000000000.0
one            dq 1.0
unary_ops dq apply_unary.integer, apply_unary.sin, apply_unary.asin
          dq apply_unary.inv, apply_unary.cos, apply_unary.acos
          dq apply_unary.square, apply_unary.tan, apply_unary.atan
          dq apply_unary.pi, apply_unary.sqrt
