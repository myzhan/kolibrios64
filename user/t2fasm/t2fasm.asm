; Original source: programs/bcc32/t2fasm/t2fasm.cpp
define tool_file 'T2FASM'
include '../common/coff-entry.inc'
tool_main:
        push    rdi
        lea     rsi,[t2_initial]
        lea     rdi,[t2_rw]
        mov     ecx,t2_initial_end-t2_initial
        rep movsb
        pop     rdi
        jmp     run_t2fasm
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
quit:
        xor     eax,eax
        syscall
        ud2
include 'core.inc'
