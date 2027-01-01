; Native console entry and syscall adapter for the C++ converter.
include '../common/coff-entry.inc'
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        xor     r8d,r8d
        xor     r9d,r9d
        syscall
        ret

include 'core.inc'
assert $ + 160 <= 0x100600000

; Embed the same initializer as EXE2KOS. Its own ORG applies to the
; generated application's image, so keep it last in this binary.
pe_template:
include '../fp/exe2kos/start64.asm'
assert $ - image = 160
