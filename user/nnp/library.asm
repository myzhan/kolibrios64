; MIT, Artem Yashin (2020). See LICENSE.txt.
use64
include '../common/library.inc'
base = 0x100400000
org base
        dq LIBRARY_V2_MAGIC
        dd image_end-base,8,image_end-base,image_end-base,0,code_start-base
        dd lib_init-base,init_name-base
        dd NNP_Create-base,create_name-base
        dd NNP_Reset-base,reset_name-base
        dd NNP_FeedForward-base,feed_name-base
        dd NNP_BackPropagation-base,back_name-base
        dd NNP_GetMemData-base,get_name-base
        dd NNP_SetMemData-base,set_name-base
        dd NNP_Destroy-base,destroy_name-base
init_name db 'lib_init',0
create_name db 'NNP_Create',0
reset_name db 'NNP_Reset',0
feed_name db 'NNP_FeedForward',0
back_name db 'NNP_BackPropagation',0
get_name db 'NNP_GetMemData',0
set_name db 'NNP_SetMemData',0
destroy_name db 'NNP_Destroy',0
align 16
code_start:
allocate:
        mov rsi,rdi
        mov eax,10
        mov edi,48
        syscall
        test rax,rax
        jns .done
        xor eax,eax
.done:  ret
release:
        mov rsi,rdi
        mov eax,10
        mov edi,49
        syscall
        ret
; nnp.asm sigmoid and ieee754_exp with a balanced x87 stack and XMM0 ABI.
sigmoid:
        sub rsp,8
        movsd [rsp],xmm0
        fld qword[rsp]
        fchs
        fldl2e
        fmulp
        fld st0
        frndint
        fxch
        fsub st0,st1
        f2xm1
        fld1
        faddp
        fscale
        fstp st1
        fld1
        faddp
        fld1
        fdivrp
        fstp qword[rsp]
        movsd xmm0,[rsp]
        add rsp,8
        ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
memset:
        mov r8,rdi
        mov eax,esi
        mov rcx,rdx
        rep stosb
        mov rax,r8
        ret
include 'library.inc'
file 'LICENSE.txt'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base <= LIBRARY_MAX_BYTES
