; SysV x87 adapters from the native TinyPy port.
; Positive magnitude raised to a real power, using the x87 log2/exp2 pair.
positive_power:
        sub rsp,16
        movsd [rsp],xmm1
        fld qword [rsp]
        movsd [rsp],xmm0
        fld qword [rsp]
        fyl2x
        fld st0
        frndint
        fxch st1
        fsub st0,st1
        f2xm1
        fld1
        faddp
        fscale
        fstp st1
        fstp qword [rsp]
        movsd xmm0,[rsp]
        add rsp,16
        ret

; Native functions for std_modules/math. The SysV caller passes doubles
; in XMM0 and XMM1; leave the x87 stack empty on all return paths.
sqrt:
        sqrtsd xmm0,xmm0
        ret
sin:
        sub rsp,8
        movsd [rsp],xmm0
        fld qword [rsp]
        fsin
        jmp fp_result
cos:
        sub rsp,8
        movsd [rsp],xmm0
        fld qword [rsp]
        fcos
        jmp fp_result
atan2:
        sub rsp,8
        movsd [rsp],xmm0
        fld qword [rsp]
        movsd [rsp],xmm1
        fld qword [rsp]
        fpatan
        jmp fp_result
log10:
        sub rsp,8
        movsd [rsp],xmm0
        fldlg2
        fld qword [rsp]
        fyl2x
        jmp fp_result
fmod:
        sub rsp,8
        movsd [rsp],xmm1
        fld qword [rsp]
        movsd [rsp],xmm0
        fld qword [rsp]
.reduce:
        fprem
        fnstsw ax
        test ah,4
        jnz .reduce
        fstp st1
fp_result:
        fstp qword [rsp]
        movsd xmm0,[rsp]
        add rsp,8
        ret
