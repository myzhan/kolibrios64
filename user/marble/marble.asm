; Marble Match 3 by Roman Shuvalov. Native x86-64 application.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
entry:
        cld
        and rsp,-16
        lea rsi,[marble_initial]
        lea rdi,[marble_rw]
        mov ecx,marble_initial_end-marble_initial
        rep movsb
        mov eax,SYS_SYSTEM
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,512 or (512 shl 16)
        mov edx,256 or (116 shl 16)
        xor r10d,r10d
        syscall
        test rax,rax
        jnz .exit
        set_native_caption caption
        call marble_main
.exit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
marble_call:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        mov r10,r8
        mov r8,r9
        syscall
        ret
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
marble_log:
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
include 'core.inc'
if marble_rw + marble_initial_end - marble_initial > 0x1007f0000
        err 'Marble data overlaps stack'
end if
caption db 'Marble Match 3'
.end:
