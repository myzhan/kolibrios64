use64
include '../common/library.inc'
base = 0x100400000
org base
include 'exports.inc'
include '../inputbox/native.inc'
memmove:
        cmp rdi,rsi
        jbe memcpy
        mov rax,rdi
        lea rdi,[rdi+rdx-1]
        lea rsi,[rsi+rdx-1]
        mov rcx,rdx
        std
        rep movsb
        cld
        ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
memset:
        mov r8,rdi
        mov eax,esi
        mov rcx,rdx
        rep stosb
        mov rax,r8
        ret
include 'library.inc'
times ((-($-base)) and 4095) db 0
image_end:
assert image_end-base+4096 <= LIBRARY_MAX_BYTES
