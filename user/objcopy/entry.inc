; SysV AMD64 to native system call adapter.
object_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        xor     r8d,r8d
        xor     r9d,r9d         ; MUTATE_GET_BDFE requests metadata only
        syscall
        ret
include 'core.inc'
assert $ < 0x100600000
