; Native entry for the shared PCM mixer.
define DRIVER_PUMP infinity_pump
define DRIVER_EXIT infinity_shutdown
include '../service.inc'
service_name db 'INFINITY',0

sound_pending:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_PCM_PENDING
        xor     edx,edx
        syscall
        ret

sound_call:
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

include 'infinity.inc'
