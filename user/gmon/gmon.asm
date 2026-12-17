; Native Ghost Monitor on the scheduler and CPU sensor services.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 310
WINDOW_CLIENT_HEIGHT = 460
include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/console.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
align 16
gmon_bss = $
end virtual
pixels = frame

start:
        cld
        and     rsp,-16
        call    gmon_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall
        ud2

worker_entry:
        cld
        and     rsp,-16
        call    run_test
        mov     edi,3                  ; PROC_THREAD_EXIT
        mov     eax,SYS_PROCESS
        syscall
        ud2

; RDI = destination for TSC, aggregate completed app cycles and online count.
runtime_clock:
        mov     r10,rdi
        mov     edi,SYSTEM_RUNTIME_CLOCK
        mov     eax,SYS_SYSTEM
        syscall
        mov     [r10],rdx
        mov     [r10+8],r8
        mov     [r10+16],r9
        ret

memory_info:
        mov     r10,rdi
        mov     edi,SYSTEM_MEMORY
        mov     eax,SYS_SYSTEM
        syscall
        mov     [r10],rdx
        ret

cpu_id:
        push    rbx
        mov     r8,rsi
        mov     eax,edi
        xor     ecx,ecx
        cpuid
        mov     [r8],eax
        mov     [r8+4],ebx
        mov     [r8+8],ecx
        mov     [r8+12],edx
        pop     rbx
        ret

; Run a batch and return its exact arithmetic result.
test_batch:
        mov     ecx,4096
        cmp     edi,2
        je      .sse
        cmp     edi,1
        je      .x87
        xor     eax,eax
.int_loop:
        imul    rdx,rax,3
        lea     rax,[rdx+1]
        rol     rax,7
        ror     rax,7
        sub     rax,rdx
        add     rax,rdx
        dec     ecx
        jnz     .int_loop
        ret
.x87:
        fldz
        fld1
.x87_loop:
        fadd    st1,st0
        dec     ecx
        jnz     .x87_loop
        fstp    st0
        sub     rsp,8
        fistp   qword [rsp]
        pop     rax
        ret
.sse:
        mov     eax,1
        movq    xmm1,rax
        punpcklqdq xmm1,xmm1
        pxor    xmm0,xmm0
.sse_loop:
        paddq   xmm0,xmm1
        dec     ecx
        jnz     .sse_loop
        movhlps xmm1,xmm0
        paddq   xmm0,xmm1
        movq    rax,xmm0
        ret

include '../common/native-calls.inc'
include '../common/text.inc'
font = video_font
include 'core.inc'
