; CHARSET command line client for the K64LIB02 runtime.
define tool_file 'CHARSET'
include '../common/coff-entry.inc'
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
include 'charset.inc'
