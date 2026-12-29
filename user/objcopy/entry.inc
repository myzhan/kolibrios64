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

; The shared zlib reader can request a byte at any nesting depth.
; Align for its C callback independently of the decoder's stack.
inflate_source_byte:
        push    rbp
        mov     rbp,rsp
        and     rsp,-16
        call    object_zlib_byte
        mov     rsp,rbp
        pop     rbp
        ret
INFLATE_ZLIB = 1
include '../common/inflate.inc'
virtual at tool_bss
        inflate_storage
        align 16
        object_bss = $
end virtual
include 'core.inc'
assert $ < 0x100600000
