include '../common/window.inc'
include '../common/system.inc'
include '../common/process.inc'
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
