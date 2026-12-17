; _atof.inc: EAX=1 on success, 0 on malformed or out-of-range input.
; RDI -> TBYTE destination, RSI -> signed decimal ASCIIZ, optional e/E.
; Keep precision in x87 and adjust the power of ten for fractional digits
; instead of reparsing the fraction backwards with the direction flag set.
atof:
        sub     rsp,32
        fnstcw  [rsp]
        mov     word [rsp+2],0x037f
        fldcw   [rsp+2]
        mov     dword [rsp+4],10
        xor     r8d,r8d               ; decimal power
        xor     r9d,r9d               ; saw dot
        xor     r10d,r10d             ; significant digits
        xor     r11d,r11d             ; saw a digit
        mov     dl,[rsi]
        cmp     dl,'-'
        je      @f
        cmp     dl,'+'
        jne     .start
@@:
        inc     rsi
.start:
        fldz
.mantissa:
        lodsb
        test    al,al
        jz      .scale
        cmp     al,'e'
        je      .exponent
        cmp     al,'E'
        je      .exponent
        cmp     al,'.'
        jne     .digit
        inc     r9d
        cmp     r9d,1
        jne     .bad
        jmp     .mantissa
.digit:
        sub     al,'0'
        cmp     al,9
        ja      .bad
        inc     r11d
        cmp     r11d,65535
        ja      .bad
        sub     r8d,r9d
        test    r10d,r10d
        jnz     .append
        test    al,al
        jz      .mantissa
.append:
        ; 19 decimal digits fit in the 64-bit x87 significand. Beyond
        ; this point hold the magnitude in the exponent, avoiding overflow.
        cmp     r10d,19
        jb      @f
        inc     r8d
        jmp     .mantissa
@@:
        inc     r10d
        movzx   eax,al
        mov     [rsp+8],eax
        fimul   dword [rsp+4]
        fiadd   dword [rsp+8]
        jmp     .mantissa
.exponent:
        xor     ecx,ecx
        mov     dh,[rsi]
        cmp     dh,'-'
        je      @f
        cmp     dh,'+'
        jne     .exp_digit
@@:
        inc     rsi
.exp_digit:
        lodsb
        sub     al,'0'
        cmp     al,9
        ja      .bad
        movzx   eax,al
        imul    ecx,10
        add     ecx,eax
        cmp     ecx,100000
        ja      .bad
        cmp     byte [rsi],0
        jne     .exp_digit
        cmp     dh,'-'
        jne     @f
        neg     ecx
@@:
        add     r8d,ecx
.scale:
        test    r11d,r11d
        jz      .bad
        test    r10d,r10d
        jz      .sign
        mov     ecx,r8d
        test    ecx,ecx
        jz      .sign
        js      .negative
        cmp     ecx,4932
        ja      .bad
.multiply:
        fimul   dword [rsp+4]
        loop    .multiply
        jmp     .sign
.negative:
        neg     ecx
        cmp     ecx,4970
        ja      .bad
.divide:
        fidiv   dword [rsp+4]
        loop    .divide
.sign:
        cmp     dl,'-'
        jne     @f
        fchs
@@:
        fstp    tword [rsp+16]
        movzx   eax,word [rsp+24]
        and     eax,0x7fff
        cmp     eax,0x7fff
        je      .error
        mov     rcx,[rsp+16]
        test    r10d,r10d
        jz      .copy
        test    rcx,rcx
        jz      .error
.copy:
        mov     [rdi],rcx
        mov     ax,[rsp+24]
        mov     [rdi+8],ax
        mov     eax,1
        jmp     .out
.bad:
        fstp    st0
.error:
        xor     eax,eax
.out:
        fnclex
        fldcw   [rsp]
        add     rsp,32
        ret
