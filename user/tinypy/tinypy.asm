; TinyPy, from KolibriOS programs/develop/tinypy. See LICENSE.txt.
TOOL_GUI_OPTION = 1
define tool_file 'TINYPY'
include '../common/coff-entry.inc'
tool_main:
        mov r12,rdi
        lea rsi,[pyt_initial]
        lea rdi,[pyt_rw]
        mov ecx,pyt_initial_end-pyt_initial
        rep movsb
        mov rdi,r12
        jmp tinypy_main
py_blit:
        mov r10,rcx
        add esi,192
        add edx,224
        mov eax,1
        syscall
        ret
py_key:
        mov eax,13
        mov edi,204
        syscall
        ; Preserve the event's modifier snapshot above the Set 1 code.
        shl r9,16
        or rdx,r9
        ret
; System-call adapter with operation in RDI and five syscall arguments.
; It is used by UDP where the handle occupies R9.
py_call6:
        mov eax,13
        mov r10,rcx
        syscall
        ret
py_wait_socket:
        mov eax,15
        mov r10,rcx
        syscall
        ret
py_pair:
native_call:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        mov r10,r8
        xor r8d,r8d
        xor r9d,r9d
        syscall
        ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
memset:
        mov r8,rdi
        mov rcx,rdx
        mov eax,esi
        rep stosb
        mov rax,r8
        ret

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

include 'core.inc'
if pyt_rw + pyt_initial_end-pyt_initial > 0x100780000
        err 'TinyPy data overlaps user stack'
end if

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
