; Small C workbench and compiler. Regenerate with build-native.py.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

start:
        cld
        and     rsp,-16
        call    scc_main
        mov     edi,eax
        xor     eax,eax
        syscall
        ud2

; Map SysV arguments to K64. RAX and RDX form the C Result.
scc_sys:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        mov     r8,r9
        mov     r9,[rsp+8]
        syscall
        ret

include 'core.inc'
