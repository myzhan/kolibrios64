; Native console frontend for the KolibriOS TinyBasic interpreter.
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
        lea     rsi,[tinybasic_initial]
        lea     rdi,[tinybasic_rw]
        mov     ecx,tinybasic_initial_end-tinybasic_initial
        rep movsb
        pop     rdi
        and     rsp,-16
        call    tiny_main
        mov     edi,eax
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

include 'core.inc'
