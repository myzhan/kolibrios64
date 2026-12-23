; Shared input, memory and math routines for the RS games.
sample_key:
        mov eax,SYS_READ_KEY
        syscall
        movzx eax,dl
        ret
wait_input:
        mov esi,edi
        mov edi,EVENT_MASK
        mov eax,SYS_WAIT_EVENT
        jmp sample_pair
sample_pointer:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
sample_pair:
        syscall
        mov eax,eax
        shl rdx,32
        or rax,rdx
        ret
memcpy:
        mov rax,rdi
        mov ecx,edx
        rep movsb
        ret
memset:
        mov r8,rdi
        mov eax,esi
        mov ecx,edx
        rep stosb
        mov rax,r8
        ret
sqrt:
        sqrtsd xmm0,xmm0
        ret
sqrtf:
        sqrtss xmm0,xmm0
        ret
; Positive powers in the procedural textures and filters use natural log.
rs_native_log:
        fldln2
        movsd [rsp-8],xmm0
        fld qword [rsp-8]
        fyl2x
        jmp fp_result
sin:
        movsd [rsp-8],xmm0
        fld qword [rsp-8]
        fsin
        jmp fp_result
exp:
        movsd [rsp-8],xmm0
        fld qword [rsp-8]
        fldl2e
        fmulp st1,st0
        fld st0
        frndint
        fxch st1
        fsub st0,st1
        f2xm1
        fld1
        faddp st1,st0
        fscale
        fstp st1
fp_result:
        fstp qword [rsp-8]
        movsd xmm0,[rsp-8]
        ret
include '../common/fileio.inc'
