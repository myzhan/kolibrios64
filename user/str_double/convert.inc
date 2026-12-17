; Native port of the BCD conversions in programs/develop/info3ds/info_fun_float.inc
; and conv_str_to_int in programs/develop/str_double/str_double.asm.
; Original conversion examples by Vladimir Kulakov, adapted to FASM by ChE.
;
; SysV: RDI NUL-terminated input (up to 32 bytes), ESI mode (0/1/2),
; RDX output bits, RCX output text (at least 33 bytes). EAX=0 on success.
convert:
        push    rbx
        sub     rsp, 16
        mov     r8, rdx
        mov     r9, rcx
        mov     r10d, esi
        mov     rsi, rdi
        mov     r11, rdi
        xor     eax, eax
        mov     [rsp], rax
        mov     [rsp+8], rax
        xor     ecx, ecx
.length:
        cmp     byte [rsi+rcx], 0
        je      .skip
        inc     ecx
        cmp     ecx, 32
        jbe     .length
        jmp     .error
.skip:
        lodsb
        cmp     al, ' '
        je      .skip
        cmp     al, '-'
        jne     .plus
        mov     byte [rsp+15], 0x80
        lodsb
        jmp     .sign
.plus:
        cmp     al, '+'
        jne     .sign
        lodsb
.sign:
        cmp     r10d, 2
        je      .conv_str_to_int
        ja      .error

        ; String_to_DoubleFloat: append digits into the packed BCD register.
        ; EDX tracks the decimal shift; ECX counts significant digits only.
        xor     edx, edx
        xor     ecx, ecx
        xor     ebx, ebx
.digit:
        cmp     al, '.'
        jne     .not_dot
        bts     ebx, 0
        jc      .error
        jmp     .next
.not_dot:
        cmp     al, '0'
        jb      .suffix
        cmp     al, '9'
        ja      .suffix
        or      ebx, 2
        test    bl, 1
        jz      .integer
        dec     edx
.integer:
        and     eax, 15
        test    ecx, ecx
        jnz     .append
        test    eax, eax
        jz      .next
.append:
        inc     ecx
        cmp     ecx, 18
        ja      .error
        mov     di, [rsp+6]
        shld    word [rsp+8], di, 4
        mov     rdi, [rsp]
        shl     rdi, 4
        or      rdi, rax
        mov     [rsp], rdi
.next:
        lodsb
        jmp     .digit
.suffix:
        test    bl, 2
        jz      .error
        cmp     al, 'e'
        je      .exp
        cmp     al, 'E'
        jne     .tail
.exp:
        lodsb
        xor     edi, edi
        cmp     al, '-'
        jne     .exp_plus
        inc     edi
        lodsb
        jmp     .exp_first
.exp_plus:
        cmp     al, '+'
        jne     .exp_first
        lodsb
.exp_first:
        xor     ecx, ecx
.exp_digit:
        sub     al, '0'
        cmp     al, 9
        ja      .error
        movzx   eax, al
        imul    ecx, 10
        add     ecx, eax
        cmp     ecx, 999
        ja      .error
        lodsb
        cmp     al, '0'
        jb      .exp_done
        cmp     al, '9'
        jbe     .exp_digit
.exp_done:
        test    edi, edi
        jz      .exp_add
        neg     ecx
.exp_add:
        add     edx, ecx
.tail:
        cmp     al, ' '
        jne     .end
        lodsb
        jmp     .tail
.end:
        test    al, al
        jnz     .error
        fninit
        mov     al, [rsp+15]
        mov     [rsp+9], al
        fbld    tword [rsp]
        test    edx, edx
        jz      .store
        js      .divide
.multiply:
        fmul    dword [ten]
        dec     edx
        jnz     .multiply
        jmp     .store
.divide:
        fdiv    dword [ten]
        inc     edx
        jnz     .divide
.store:
        mov     qword [r8], 0
        test    r10d, r10d
        jnz     .double
        fstp    dword [r8]
        jmp     .copy
.double:
        fstp    qword [r8]
.copy:
        mov     rsi, r11
        mov     rdi, r9
.copy_byte:
        lodsb
        stosb
        test    al, al
        jnz     .copy_byte
        jmp     .ok

.conv_str_to_int:
        ; Signed decimal or 0x-prefixed IEEE-754 binary32 bit pattern.
        test    al, al
        jz      .error
        dec     rsi
        mov     edi, 10
        mov     ax, [rsi]
        or      ah, 0x20
        cmp     ax, '0x'
        jne     .bits
        add     rsi, 2
        mov     edi, 16
.bits:
        xor     edx, edx
        xor     ecx, ecx
.bits_digit:
        lodsb
        test    al, al
        jz      .bits_end
        cmp     al, ' '
        je      .bits_tail
        cmp     al, '0'
        jb      .error
        cmp     al, '9'
        jbe     .decimal
        or      al, 0x20
        sub     al, 'a'
        cmp     al, 5
        ja      .error
        add     al, 10
        jmp     .combine
.decimal:
        sub     al, '0'
.combine:
        movzx   eax, al
        cmp     eax, edi
        jae     .error
        imul    rdx, rdi
        add     rdx, rax
        mov     rbx, rdx
        shr     rbx, 32
        jnz     .error
        inc     ecx
        jmp     .bits_digit
.bits_tail:
        lodsb
        cmp     al, ' '
        je      .bits_tail
        test    al, al
        jnz     .error
.bits_end:
        test    ecx, ecx
        jz      .error
        cmp     byte [rsp+15], 0
        je      .unsigned
        cmp     edx, 0x80000000
        ja      .error
        neg     edx
.unsigned:
        mov     [r8], rdx
        mov     rdi, r9
        test    edx, edx
        jns     .magnitude
        mov     al, '-'
        stosb
.magnitude:
        and     edx, 0x7fffffff
        cmp     edx, 0x7f800000
        jb      .finite
        mov     eax, 'Inf'
        je      .special
        mov     eax, 'NaN'
.special:
        mov     [rdi], eax
        jmp     .ok
.finite:
        ; DoubleFloat_to_String: use 8 digits after the decimal point.
        ; Outside the fixed format use a normalized mantissa with exponent.
        fninit
        mov     [rsp], edx
        fld     dword [rsp]
        xor     r10d, r10d
        test    edx, edx
        jz      .fixed
        cmp     edx, 0x322bcc77       ; 1e-8f
        jb      .small
        cmp     edx, 0x501502f9       ; 1e10f
        jb      .fixed
.large:
        fdiv    dword [ten]
        inc     r10d
        fld     dword [ten]
        fcomip  st1
        jbe     .large
        jmp     .fixed
.small:
        fmul    dword [ten]
        dec     r10d
        fld1
        fcomip  st1
        ja      .small
.fixed:
        fmul    dword [hundred_million]
        fbstp   tword [rsp]
        mov     ecx, 18
        xor     ebx, ebx
.unpack:
        dec     ecx
        mov     edx, ecx
        shr     edx, 1
        mov     al, [rsp+rdx]
        test    cl, 1
        jz      .low
        shr     al, 4
.low:
        and     al, 15
        jnz     .emit
        test    ebx, ebx
        jnz     .emit
        cmp     ecx, 8
        ja      .continue
.emit:
        inc     ebx
        add     al, '0'
        stosb
        cmp     ecx, 8
        jne     .continue
        mov     al, '.'
        stosb
.continue:
        test    ecx, ecx
        jnz     .unpack
.crop_0:
        cmp     byte [rdi-1], '0'
        jne     .dot
        dec     rdi
        jmp     .crop_0
.dot:
        cmp     byte [rdi-1], '.'
        jne     .exponent
        dec     rdi
.exponent:
        test    r10d, r10d
        jz      .terminate
        mov     ax, 'e+'
        jns     .exp_sign
        mov     ah, '-'
        neg     r10d
.exp_sign:
        stosw
        mov     eax, r10d
        mov     bl, 10
        div     bl
        add     ax, '00'
        stosw
.terminate:
        mov     byte [rdi], 0
.ok:
        xor     eax, eax
        jmp     .return
.error:
        mov     eax, 1
.return:
        add     rsp, 16
        pop     rbx
        ret

ten dd 10.0
hundred_million dd 100000000.0
