; Tiny BASIC 1.0.4 by Damian Gareth Walker, native batch interpreter.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
start:
        cld
        push    rdi
        lea     rsi,[tb_initial]
        lea     rdi,[tb_rw]
        mov     ecx,tb_initial_end-tb_initial
        rep movsb
        pop     rdi
        and     rsp,-16
        call    tb_main
        mov     edi,eax
quit:
        xor     eax,eax
        syscall
        ud2
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
include '../common/fileio.inc'
include 'core.inc'

include 'executable.inc'
