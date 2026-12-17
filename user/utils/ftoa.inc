; _ftoa.inc: RDI -> ASCIIZ output (64 bytes), RSI -> TBYTE input.
; EAX returns byte length, zero for NaN, infinity or an invalid encoding.
; Original decimal range [-15,16] and 11-digit scientific notation.
ftoa:
        cld
        mov     r11,rdi
        mov     byte [rdi],0
        movzx   ecx,word [rsi+8]
        and     ecx,0x7fff
        cmp     ecx,0x7fff
        je      .error
        mov     rax,[rsi]
        test    ecx,ecx
        jz      .small
        test    rax,rax
        jns     .error
        jmp     .nonzero
.small:
        test    rax,rax
        js      .error
        jnz     .nonzero
        mov     word [rdi],'0'
        mov     eax,1
        ret
.error:
        xor     eax,eax
        ret
.nonzero:
        test    byte [rsi+9],0x80
        jz      @f
        mov     al,'-'
        stosb
@@:
        sub     rsp,48
        fnstcw  [rsp]
        mov     word [rsp+2],0x037f
        fldcw   [rsp+2]
        lea     r8,[rip+float1-.here]
.here:
        fld     tword [rsi]
        fabs
        ; Estimate the decimal exponent from log10(2)*binary exponent.
        fld     st0
        fxtract
        fstp    st0
        fldlg2
        fmulp   st1,st0
        fistp   dword [rsp+4]
        mov     r9d,[rsp+4]
        mov     ecx,16
        sub     ecx,r9d
        jz      .adjust
        js      .divide
.multiply:
        fmul    qword [r8+8]
        loop    .multiply
        jmp     .adjust
.divide:
        neg     ecx
@@:
        fdiv    qword [r8+8]
        loop    @b
.adjust:
        ; Scale the number itself. Building 10^n separately overflows
        ; for subnormal TBYTE values even when the final BCD is small.
        fcom    qword [r8]
        fnstsw  ax
        test    ah,1
        jz      .high
        fmul    qword [r8+8]
        dec     r9d
        jmp     .adjust
.high:
        fcom    qword [r8+16]
        fnstsw  ax
        test    ah,1
        jnz     .ready
        fdiv    qword [r8+8]
        inc     r9d
        jmp     .high
.ready:
        xor     r10d,r10d
        lea     eax,[r9+15]
        cmp     eax,31
        jbe     .bcd
        fidiv   dword [r8+24]
        mov     r10d,6
.bcd:
        fbstp   tword [rsp+8]
        fnclex
        fldcw   [rsp]
        ; Unpack nine decimal byte pairs as in FloatToString.
        mov     r8,rdi
        lea     rsi,[rsp+16]
        lea     rdi,[rsp+24]
        mov     ecx,9
@@:
        std
        xor     eax,eax
        lodsb
        cld
        rol     ax,12
        rol     ah,4
        add     ax,'00'
        stosw
        loop    @b
        mov     rdi,r8
        lea     rsi,[rsp+r10+24]
        cmp     byte [rsi],'0'
        je      @f
        inc     r9d                   ; rounding carried into another decade
        jmp     .digits
@@:
        inc     rsi
.digits:
        test    r10d,r10d
        jnz     .scientific
        mov     ecx,r9d
        inc     ecx
        jg      .positive
        mov     ax,'0.'
        stosw
        neg     ecx
        mov     al,'0'
        rep stosb
        mov     ecx,17
        jmp     .fraction
.positive:
        rep movsb
        cmp     r9d,17
        je      .done
        mov     al,'.'
        stosb
        mov     ecx,16
        sub     ecx,r9d
.fraction:
        rep movsb
@@:
        cmp     byte [rdi-1],'0'
        jne     @f
        dec     rdi
        jmp     @b
@@:
        cmp     byte [rdi-1],'.'
        jne     .done
        dec     rdi
        jmp     .done
.scientific:
        movsb
        mov     al,'.'
        stosb
        movsd
        movsd
        movsw
@@:
        cmp     byte [rdi-1],'0'
        jne     @f
        cmp     byte [rdi-2],'.'
        je      @f
        dec     rdi
        jmp     @b
@@:
        mov     ax,'e+'
        test    r9d,r9d
        jns     @f
        mov     ah,'-'
        neg     r9d
@@:
        stosw
        mov     eax,r9d
        mov     ecx,10
        lea     rsi,[rsp+12]
@@:
        xor     edx,edx
        div     ecx
        add     dl,'0'
        dec     rsi
        mov     [rsi],dl
        test    eax,eax
        jnz     @b
        lea     rcx,[rsp+12]
        sub     rcx,rsi
        rep movsb
.done:
        mov     byte [rdi],0
        mov     rax,rdi
        sub     rax,r11
        add     rsp,48
        ret
float1 dq 1.0e16
float2 dq 10.0
       dq 1.0e17
       dd 1000000
