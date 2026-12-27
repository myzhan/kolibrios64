; SysV x86-64 alloca, port of TinyCC lib/alloca86_64.S.
; Keep RSP aligned for the next call and return on the adjusted stack.
format ELF64
section '.text' executable
public alloca
alloca:
        mov     rax,rdi
        add     rax,15
        jc      .overflow
        and     rax,-16
        jz      .empty
        pop     rdx
        sub     rsp,rax
        mov     rax,rsp
        push    rdx
.empty:
        ret
.overflow:
        xor     eax,eax
        ret
