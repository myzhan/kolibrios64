use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
start:
        cld
        and rsp,-16
        call Main
        mov edi,eax
        mov eax,SYS_EXIT
        syscall
        ud2
include '../inputbox/native.inc'
include '../common/screen.inc'
paint_image:
        mov rsi,rdi
        mov edx,(300 shl 16) or 200
        mov r10d,(3 shl 16) or 3
        mov r9d,24
        mov edi,SYSTEM_PUT_IMAGE
        mov eax,SYS_SYSTEM
        syscall
        ret
include 'client.inc'
