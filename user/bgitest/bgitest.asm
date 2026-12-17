; BGIFONT.INC demo, Ivushkin Andrey (Willow), 2004-2005.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../inputbox/native.inc'
start:
        cld
        and rsp,-16
        call demo_main
        mov edi,eax
        mov eax,SYS_EXIT
        syscall
rotation:
        movd eax,xmm0
        push rax
        fld dword [rsp]
        fsincos
        fstp dword [rdi]
        fstp dword [rsi]
        pop rax
        ret
scratch = 0x100600000
include 'bgitest.inc'
