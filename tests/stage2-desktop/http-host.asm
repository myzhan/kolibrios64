; Run the real module on an x86-64 host with a simulated syscall boundary.
; The callback returns RAX and RDX and must see a SysV-aligned stack.
macro syscall
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        mov     rcx,rax
        call    qword [base+65528]
        leave
end macro
include '../../user/libhttp/library.asm'
assert memory_end <= base+65528
