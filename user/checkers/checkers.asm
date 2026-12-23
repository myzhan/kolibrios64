; Native Checkers. The original search uses recursion through capture chains.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
virtual at 0x100600000
        rb 128*1024
search_stack = $
checkers_bss = $
end virtual
start:
        cld
        mov     r15,rdi
        mov     rsp,search_stack
        lea     rdi,[checkers_rw]
        lea     rsi,[checkers_initial]
        mov     ecx,checkers_initial_end-checkers_initial
        rep movsb
        lea     r12,[checkers_constructors]
        lea     r13,[checkers_constructors_end]
.next:
        cmp     r12,r13
        jae     .run
        call    qword [r12]
        add     r12,8
        jmp     .next
.run:
        set_native_caption caption
        mov     rdi,r15
        call    checkers_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
pointer_state:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        shl     rdx,32
        mov     eax,eax
        or      rax,rdx
        ret
sin:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fsin
        jmp     return_fp
cos:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fcos
return_fp:
        fstp    qword [rsp]
        movsd   xmm0,[rsp]
        add     rsp,8
        ret
FRAME_POINTER = 1
frame = pixels
include '../common/native-calls.inc'
include 'core.inc'
caption db 'Checkers'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
