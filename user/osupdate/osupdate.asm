include '../common/cmm64.inc'
include 'core.inc'
include 'sha.inc'
memset:
        mov     rcx,rdx
        mov     rdx,rdi
        mov     eax,esi
        rep stosb
        mov     rax,rdx
        ret
