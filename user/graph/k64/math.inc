; SysV x87 primitives used in addition to TABLE's unary operations.
; C++ validates the arguments and handles negative bases and zero.
graph_power:
        sub     rsp, 8
        movsd   [rsp], xmm1
        fld     qword [rsp]
        movsd   [rsp], xmm0
        fld     qword [rsp]
        fyl2x
        call    exponent2
        jmp     graph_mod.result

graph_mod:
        sub     rsp, 8
        movsd   [rsp], xmm1
        fld     qword [rsp]
        movsd   [rsp], xmm0
        fld     qword [rsp]
.remainder:
        fprem
        fstsw   ax
        test    ah, 4
        jnz     .remainder
        fstp    st1
.result:
        fstp    qword [rsp]
        movsd   xmm0, [rsp]
        add     rsp, 8
        ret
