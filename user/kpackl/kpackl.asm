; Native silent in-place compressor. Preserve the KPACKL exit convention.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
kp_bss = 0x100600000

macro copy_initial prefix
        lea     rdi,[prefix#_rw]
        lea     rsi,[prefix#_initial]
        mov     ecx,prefix#_initial_end-prefix#_initial
        rep movsb
end macro
start:
        cld
        and     rsp,-16
        mov     r12,rdi
        copy_initial kp_encode
        copy_initial kp_cli
        mov     rdi,r12
        call    kpackl_main
        xor     edi,edi
        xor     eax,eax
        syscall
native_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        syscall
        ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
include '../kpack/encode.inc'
include 'cli.inc'

; Patch locations travel with the loader. No instruction offsets are
; duplicated in the C encoder and none of the loader executes in K64.
align 4
kernel_loader:
        dd classic.loader_size
        dd classic.loader_patch1+1-classic.loader_start
        dd classic.loader_patch1+6-classic.loader_start
        dd classic.loader_patch2+4-classic.loader_start
        dd classic.loader_patch3+2-classic.loader_start
        dd classic.loader_patch4+1-classic.loader_start
        dd classic.loader_patch5-1-classic.loader_start
namespace classic
use32
org 0x280000
include 'loader.inc'
end namespace
use64
