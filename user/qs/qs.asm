; QS command line client for the K64LIB02 runtime.
define tool_file 'QS'
include '../common/coff-entry.inc'
ticks:
        xor     edi,edi
        xor     esi,esi
        mov     eax,15
        syscall
        mov     rax,rdx
        ret
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
include 'core.inc'
