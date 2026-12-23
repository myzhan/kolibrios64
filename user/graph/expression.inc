; Compile a bounded expression once to postfix before sampling plot columns.
OP_LITERAL = 0
OP_X = 1
OP_ADD = 2
OP_SUB = 3
OP_MUL = 4
OP_DIV = 5
OP_MOD = 6
OP_POW = 7
OP_NEG = 8
OP_SIN = 9
OP_COS = 10
OP_TAN = 11
OP_COT = 12
OP_LOG = 13
OP_EXP = 14
OP_SQRT = 15
OP_ABS = 16
OP_ATAN = 17
OP_ASIN = 18
OP_ACOS = 19
if defined TCC_GRAPH
OP_SGN = 20
OP_ACOT = 21
OP_SEC = 22
OP_COSEC = 23
OP_LOG2 = 24
OP_LOG10 = 25
OP_LOG3 = 26
end if
parse_expr:
        push    r12
        push    r13
        mov     r12d, edi
        inc     dword [line_depth]
        cmp     dword [line_depth], 64
        ja      .bad
        call    skip_space
        movzx   eax, byte [rsi]
        cmp     al, '+'
        je      .unary
        cmp     al, '-'
        je      .unary
        cmp     al, '('
        je      .group
        or      al, 0x20
        cmp     al, 'x'
        je      .variable
        cmp     al, 'a'
        jb      .literal
        cmp     al, 'z'
        ja      .bad
        lea     r8, [function_names]
.name:
        movzx   ecx, byte [r8]
        test    ecx, ecx
        jz      .bad
        lea     rdi, [r8+2]
        push    rsi
        repe cmpsb
        pop     rsi
        je      .function
        movzx   ecx, byte [r8]
        lea     r8, [r8+rcx+2]
        jmp     .name
.function:
        movzx   r13d, byte [r8+1]
        movzx   ecx, byte [r8]
        add     rsi, rcx
        call    skip_space
        cmp     byte [rsi], '('
        jne     .bad
        jmp     .nested
.group:
        mov     r13d, -1
.nested:
        inc     rsi
        xor     edi, edi
        call    parse_expr
        jc      .bad
        call    skip_space
        cmp     byte [rsi], ')'
        jne     .bad
        inc     rsi
        test    r13d, r13d
        js      .operators
        mov     eax, r13d
        jmp     .record
.unary:
        mov     r13d, eax
        inc     rsi
if defined TCC_GRAPH
        ; In parser.c level4 consumes a signed level5 operand before '^'.
        mov     edi, 5
else
        mov     edi, 4
end if
        call    parse_expr
        jc      .bad
        cmp     r13b, '+'
        je      .operators
        mov     eax, OP_NEG
        jmp     .record
.variable:
        inc     rsi
        mov     eax, OP_X
        jmp     .record
.literal:
        call    decimal_value
        jc      .bad
        xor     eax, eax
.record:
        call    add_op
        jc      .bad
.operators:
        call    skip_space
        movzx   eax, byte [rsi]
        lea     rdi, [op_chars]
        mov     ecx, 6
        repne scasb
        jne     .ok
        mov     r13d, 5+OP_ADD
        sub     r13d, ecx
        lea     rdi, [priorities-OP_ADD]
        movzx   edi, byte [rdi+r13]
        cmp     edi, r12d
        jb      .ok
        cmp     r13d, OP_POW
        je      .rhs
        inc     edi
.rhs:
        inc     rsi
        call    parse_expr
        jc      .bad
        mov     eax, r13d
        jmp     .record
.ok:
        xor     eax, eax
        jmp     .out
.bad:
        mov     eax, 1
.out:
        dec     dword [line_depth]
        pop     r13
        pop     r12
        bt      eax, 0
        ret

add_op:
        mov     ecx, [num_ops]
        cmp     ecx, OPS_MAX
        jae     load_plot.bad
        inc     dword [num_ops]
        shl     ecx, 4
        lea     rdi, [ops]
        mov     [rdi+rcx], al
        movsd   [rdi+rcx+8], xmm0
        clc
        ret

; XMM0 = result. An undefined or nonfinite sample returns CF and breaks the
; polyline. Every operator consumes validated operands from a private stack.
evaluate:
        lea     rsi, [ops]
        lea     rdi, [eval_stack]
        lea     r8, [handlers]
        mov     ecx, [num_ops]
.step:
        movzx   eax, byte [rsi]
        jmp     qword [r8+rax*8]
.literal:
        movsd   xmm0, [rsi+8]
        jmp     .push
.variable:
        movsd   xmm0, [sample_x]
.push:
        add     rdi, 8
        jmp     .store
.add:
        sub     rdi, 8
        movsd   xmm0, [rdi-8]
        addsd   xmm0, [rdi]
        jmp     .result
.sub:
        sub     rdi, 8
        movsd   xmm0, [rdi-8]
        subsd   xmm0, [rdi]
        jmp     .result
.mul:
        sub     rdi, 8
        movsd   xmm0, [rdi-8]
        mulsd   xmm0, [rdi]
        jmp     .result
.div:
        sub     rdi, 8
        movsd   xmm0, [rdi-8]
        divsd   xmm0, [rdi]
        jmp     .result
.mod:
        sub     rdi, 8
        xorpd   xmm0, xmm0
        ucomisd xmm0, [rdi]
        je      .bad
        fld     qword [rdi]
        fld     qword [rdi-8]
.remainder:
        fprem
        fstsw   ax
        test    ah, 4
        jnz     .remainder
        fstp    st1
        jmp     .fp
.pow:
        sub     rdi, 8
        xorpd   xmm1, xmm1
        movsd   xmm0, [rdi]
        ucomisd xmm0, xmm1
        je      .one
        movsd   xmm0, [rdi-8]
        ucomisd xmm0, xmm1
        ja      .logpow
        jb      .negative_base
        ucomisd xmm1, [rdi]
        ja      .bad
        movapd  xmm0, xmm1
        jmp     .store
.one:
        movsd   xmm0, [one]
        jmp     .store
.negative_base:
        ; An integral exponent determines the sign. Values >= 2^53 are even.
        fld     qword [rdi]
        fld     st0
        frndint
        fucomip st1
        fstp    st0
        jne     .bad
        movsd   xmm1, [rdi]
        movq    rax, xmm1
        btr     rax, 63
        mov     rdx, 0x4340000000000000
        cmp     rax, rdx
        jae     .logpow
        cvttsd2si rdx, xmm1
        and     edx, 1
        jmp     .power_sign
.logpow:
        xor     edx, edx
.power_sign:
        fld     qword [rdi]
        fld     qword [rdi-8]
        fabs
        fyl2x
        call    exponent2
        test    edx, edx
        jz      .fp
        fchs
        jmp     .fp
.neg:
        movsd   xmm1, [rdi-8]
        xorpd   xmm0, xmm0
        subsd   xmm0, xmm1
        jmp     .store
.sin:
        fld     qword [rdi-8]
        fsin
        jmp     .range
.cos:
        fld     qword [rdi-8]
        fcos
        jmp     .range
.tan:
        fld     qword [rdi-8]
        fptan
        fstsw   ax
        test    ah, 4
        jnz     .discard
        fstp    st0
        jmp     .fp
.cot:
        fld     qword [rdi-8]
        fptan
        fstsw   ax
        test    ah, 4
        jnz     .discard
        fdivrp  st1,st0
        jmp     .fp
.range:
        fstsw   ax
        test    ah, 4
        jz      .fp
.discard:
        fstp    st0
        jmp     .bad
if defined TCC_GRAPH
; Preserve tcc_current/parser.c semantics, including sgn(0) and the
; original sec and cosec assignments.
.sgn:
        xorpd   xmm0, xmm0
        ucomisd xmm0, [rdi-8]
        movsd   xmm0, [one]
        jbe     .store
        movsd   xmm0, [negative_one]
        jmp     .store
.acot:
        fld1
        fdiv    qword [rdi-8]
        fld1
        fpatan
        jmp     .fp
.sec:
        fld     qword [rdi-8]
        fsin
        jmp     .reciprocal
.cosec:
        fld     qword [rdi-8]
        fcos
.reciprocal:
        fstsw   ax
        test    ah, 4
        jnz     .discard
        fld1
        fdivrp  st1,st0
        jmp     .fp
.log2:
        fld1
        jmp     .scaled_log
.log10:
        fldlg2
        jmp     .scaled_log
.log3:
        fld     qword [log3_of_two]
        jmp     .scaled_log
end if
.log:
        fldln2
.scaled_log:
        fld     qword [rdi-8]
        fyl2x
        jmp     .fp
.exp:
        fld     qword [rdi-8]
        fldl2e
        fmulp   st1,st0
        call    exponent2
        jmp     .fp
.sqrt:
        sqrtsd  xmm0, qword [rdi-8]
        jmp     .result
.abs:
        mov     rax, [rdi-8]
        btr     rax, 63
        movq    xmm0, rax
        jmp     .store
.atan:
        fld     qword [rdi-8]
        fld1
        fpatan
        jmp     .fp
.asin:
        fld     qword [rdi-8]
        call    inverse_component
        fpatan
        jmp     .fp
.acos:
        fld     qword [rdi-8]
        call    inverse_component
        fxch    st1
        fpatan
.fp:
        fstp    qword [rdi-8]
        movsd   xmm0, [rdi-8]
.result:
        movq    rax, xmm0
        shl     rax, 1
        shr     rax, 53
        cmp     eax, 0x7ff
        je      .bad
.store:
        movsd   [rdi-8], xmm0
        add     rsi, 16
        dec     ecx
        jnz     .step
        clc
        ret
.bad:
        stc
        ret

include '../common/x87-math.inc'

handlers dq evaluate.literal,evaluate.variable,evaluate.add,evaluate.sub,evaluate.mul,evaluate.div
         dq evaluate.mod,evaluate.pow,evaluate.neg,evaluate.sin,evaluate.cos,evaluate.tan
         dq evaluate.cot,evaluate.log,evaluate.exp,evaluate.sqrt,evaluate.abs,evaluate.atan
         dq evaluate.asin,evaluate.acos
if defined TCC_GRAPH
         dq evaluate.sgn,evaluate.acot,evaluate.sec,evaluate.cosec
         dq evaluate.log2,evaluate.log10,evaluate.log3
negative_one dq -1.0
log3_of_two dq 0.6309297535714574
end if
op_chars db '+-*/%^'
priorities db 1,1,2,2,2,4
function_names:
if defined TCC_GRAPH
        db 6,OP_ACOT,'arcctg'
        db 6,OP_ACOT,'arccot'
        db 5,OP_COSEC,'cosec'
        db 5,OP_LOG10,'log10'
        db 4,OP_LOG2,'log2'
        db 4,OP_LOG3,'log3'
        db 3,OP_COT,'cot'
        db 3,OP_SGN,'sgn'
        db 3,OP_SEC,'sec'
        db 2,OP_LOG2,'lb'
        db 2,OP_LOG10,'lg'
        db 2,OP_LOG,'ln'
end if
        db 6,OP_ASIN,'arcsin'
        db 6,OP_ACOS,'arccos'
        db 6,OP_ATAN,'arctan'
        db 5,OP_ATAN,'arctg'
        db 4,OP_SQRT,'sqrt'
        db 3,OP_SIN,'sin'
        db 3,OP_COS,'cos'
        db 3,OP_TAN,'tan'
        db 2,OP_TAN,'tg'
        db 3,OP_COT,'ctg'
        db 3,OP_LOG,'log'
        db 3,OP_EXP,'exp'
        db 3,OP_ABS,'abs'
        db 0
