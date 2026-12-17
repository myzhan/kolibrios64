; x86-64 port of programs/develop/mtdbg/parser.inc. Retains the original
; recursive-descent precedence and unsigned division. Values are 64 bits.
token_end       equ     1

token_hex       equ     3
token_add       equ     4
token_sub       equ     5
token_mul       equ     6
token_div       equ     7
token_lp        equ     8
token_rp        equ     9
token_err       equ     -1

is_hex_digit:
        cmp     al, '0'
        jb      .no
        cmp     al, '9'
        jbe     .09
        cmp     al, 'A'
        jb      .no
        cmp     al, 'F'
        jbe     .AF
        cmp     al, 'a'
        jb      .no
        cmp     al, 'f'
        jbe     .af

    .no:
        stc
        ret

    .09:
        sub     al, '0'
        ret

    .AF:
        sub     al, 'A'-10
        ret

    .af:
        sub     al, 'a'-10
        ret

expr_get_token:
        lodsb
        cmp     al, 0
        jz      .end_token
        cmp     al, ' '
        jbe     expr_get_token
        cmp     al, '+'
        jz      .add
        cmp     al, '-'
        jz      .sub
        cmp     al, '*'
        jz      .mul
        cmp     al, '/'
        jz      .div
        cmp     al, '('
        jz      .lp
        cmp     al, ')'
        jnz     .notsign

    .rp:
        mov     al, token_rp
        ret

    .div:
        mov     al, token_div
        ret

    .end_token:
        mov     al, token_end
        ret

    .add:
        mov     al, token_add
        ret

    .sub:
        mov     al, token_sub
        ret

    .mul:
        mov     al, token_mul
        ret

    .lp:
        mov     al, token_lp
        ret

    .notsign:
        dec     rsi
        ; Names are exact tokens so arithmetic can follow without spaces.
        mov     rdx, rsi
.name:
        mov     al,[rdx]
        cmp     al,' '
        jbe     .lookup
        cmp     al,'+'
        je      .lookup
        cmp     al,'-'
        je      .lookup
        cmp     al,'*'
        je      .lookup
        cmp     al,'/'
        je      .lookup
        cmp     al,'('
        je      .lookup
        cmp     al,')'
        je      .lookup
        inc     rdx
        jmp     .name
.lookup:
        mov     r11,r8
.search:
        mov     rdi,[r11]
        test    rdi,rdi
        jz      .number
        mov     rcx,rdx
        sub     rcx,rsi
        push    rsi
        repe    cmpsb
        pop     rsi
        jne     .next
        cmp     byte [rdi],0
        jne     .next
        mov     rdi,[r11+8]
        mov     rsi,rdx
        mov     al,token_hex
        ret
.next:
        add     r11,16
        jmp     .search
.number:
        xor     ecx,ecx
        xor     edi,edi
        xor     eax,eax
        cmp     word [rsi],'0x'
        jne     .digit
        add     rsi,2
.digit:
        lodsb
        call    is_hex_digit
        jc      .done
        shl     rdi,4
        or      rdi,rax
        inc     ecx
        cmp     ecx,16
        jbe     .digit
        jmp     bad_expression
.done:
        dec     rsi
        test    ecx,ecx
        jz      bad_expression
        mov     al,token_hex
        ret

expr_read2:
        cmp     al,token_hex
        je      .hex
        cmp     al,token_lp
        jne     bad_expression
        inc     r9d
        cmp     r9d,32
        ja      bad_expression
        call    expr_get_token
        call    expr_read0
        dec     r9d
        cmp     al,token_rp
        jne     bad_expression
        jmp     expr_get_token
.hex:
        mov     rbp,rdi
        jmp     expr_get_token
bad_expression:
        mov     al,token_err
        ret
expr_read1:
        call    expr_read2

    .1:
        cmp     al, token_mul
        jz      .mul
        cmp     al, token_div
        jz      .div
        ret

    .mul:
        push    rbp
        call    expr_get_token
        call    expr_read2
        pop     rdx
    ; rbp := rdx*rbp
        imul    rbp, rdx
        jmp     .1

    .div:
        push    rbp
        call    expr_get_token
        call    expr_read2
        pop     rdx
    ; rbp := rdx/rbp
        cmp     al, token_err
        je      .failed
        test    rbp, rbp
        jz      .div0
        push    rax
        xor     rax, rax
        xchg    rax, rdx
        div     rbp
        xchg    rax, rbp
        pop     rax
        jmp     .1

    .failed:
        ret
    .div0:
        mov     al, token_err
        mov     r11d, 2
        ret

expr_read0:
        xor     rbp, rbp
        cmp     al, token_add
        jz      .add
        cmp     al, token_sub
        jz      .sub
        call    expr_read1

    .1:
        cmp     al, token_add
        jz      .add
        cmp     al, token_sub
        jz      .sub
        ret

    .add:
        push    rbp
        call    expr_get_token
        call    expr_read1
        pop     rdx
    ; rbp := rdx+rbp
        add     rbp, rdx
        jmp     .1

    .sub:
        push    rbp
        call    expr_get_token
        call    expr_read1
        pop     rdx
    ; rbp := rdx-rbp
        xchg    rdx, rbp
        sub     rbp, rdx
        jmp     .1

; SysV evaluate(char *expression, Symbol *terminated_table, uint64_t *result).
; 0 success, 1 syntax error, 2 divide by zero.
evaluate:
        push    rbp
        mov     r10,rdx
        mov     r8,rsi
        mov     rsi,rdi
        xor     r9d,r9d
        xor     r11d,r11d
        call    expr_get_token
        call    expr_read0
        cmp     al,token_end
        jne     .bad
        mov     [r10],rbp
        xor     eax,eax
        pop     rbp
        ret
.bad:
        mov     eax,1
        cmp     r11d,2
        jne     .out
        inc     eax
.out:
        pop     rbp
        ret
