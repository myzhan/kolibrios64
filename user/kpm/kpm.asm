; Native read-only Kolibri package manager, using the attached console.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
entry:
        cld
        and     rsp,-16
        call    kpm_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall
include '../inputbox/native.inc'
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
kpm_bss = 0x100600000
include 'kpm.inc'
include 'collection.inc'
