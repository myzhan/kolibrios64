; SysV entry and syscall adapters for the original KTCC clayer C example.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../inputbox/native.inc'
include '../common/screen.inc'

start:
        cld
        and     rsp,-16
        lea     rsi,[rw_initial]
        lea     rdi,[rw_rw]
        mov     ecx,rw_initial_end-rw_initial
        rep     movsb
        call    demo_main
        mov     edi,eax
native_exit:
        mov     eax,SYS_EXIT
        syscall

read_key_scan:
        mov     eax,SYS_READ_KEY
        syscall
        mov     eax,edx
        ret

put_image24:
        mov     r10d,edx
        mov     edx,esi
        mov     rsi,rdi
        mov     edi,SYSTEM_PUT_IMAGE
        mov     r9d,24
        mov     eax,SYS_SYSTEM
        syscall
        ret

demo_bss = 0x100600000
include 'rasterworks.inc'
