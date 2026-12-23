; Rocket Forces 0.2. Original game by Serial (2007) and Leency (2018).
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/native-calls.inc'

start:
        cld
        and rsp,-16
        lea rsi,[rf_initial]
        lea rdi,[rf_rw]
        mov ecx,rf_initial_end-rf_initial
        rep movsb
        lea rbx,[rf_constructors]
        lea rbp,[rf_constructors_end]
.next:
        cmp rbx,rbp
        jae .window
        call qword [rbx]
        add rbx,8
        jmp .next
.window:
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,640 or (480 shl 16)
        mov edx,10 or (40 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js .exit
        call rforces_main
.exit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
sample_pointer:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        mov eax,eax
        shl rdx,32
        or rax,rdx
        ret

; Same rotation arithmetic as mymath.h with SysV XMM arguments.
round_int:
        addsd xmm0,xmm0
        addsd xmm0,[half]
        cvtsd2si eax,xmm0
        sar eax,1
        ret
sqrt:
        sqrtsd xmm0,xmm0
        ret
atan:
        movsd [rsp-8],xmm0
        fld qword [rsp-8]
        fld1
        fpatan
        jmp result
acos:
        movsd [rsp-8],xmm0
        fld qword [rsp-8]
        fld st0
        fmul st0,st1
        fld1
        fsubrp st1,st0
        fsqrt
        fxch st1
        fpatan
        jmp result
sin:
        movsd [rsp-8],xmm0
        fld qword [rsp-8]
        fsin
        jmp result
cos:
        movsd [rsp-8],xmm0
        fld qword [rsp-8]
        fcos
result:
        fstp qword [rsp-8]
        movsd xmm0,[rsp-8]
        ret
align 8
half dq 0.5
caption db 'Rocket Forces'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
include 'core.inc'
if rf_rw+rf_initial_end-rf_initial > 0x1007f0000
        err 'Rocket Forces data overlaps the stack'
end if
