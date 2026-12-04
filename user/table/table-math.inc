; SysV arguments: EDI selects the operation and XMM0 holds its operand.
table_math:
        sub     rsp, 8
        movsd   [rsp], xmm0
        fld     qword [rsp]
        lea     rax, [table_math_ops]
        jmp     qword [rax+rdi*8]
.sin:
        fsin
        jmp     .result
.cos:
        fcos
        jmp     .result
.tan:
        fptan
        fstp    st0
        jmp     .result
.cot:
        fptan
        fdivrp  st1,st0
        jmp     .result
.asin:
        call    inverse_component
        fpatan
        jmp     .result
.acos:
        call    inverse_component
        fxch    st1
        fpatan
        jmp     .result
.atan:
        fld1
        fpatan
        jmp     .result
.log:
        fldln2
        fxch    st1
        fyl2x
        jmp     .result
.exp:
        fldl2e
        fmulp   st1,st0
        call    exponent2
        jmp     .result
.sqrt:
        fsqrt
.result:
        fstp    qword [rsp]
        movsd   xmm0, [rsp]
        add     rsp, 8
        ret
align 8
table_math_ops dq table_math.sin, table_math.cos, table_math.tan, table_math.cot
               dq table_math.asin, table_math.acos, table_math.atan
               dq table_math.log, table_math.exp, table_math.sqrt
include '../common/x87-math.inc'
