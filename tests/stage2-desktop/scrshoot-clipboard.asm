; Seed a UTF-8 path containing characters outside the active keyboard layout.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include '../../user/common/system.inc'
include '../../user/common/clipboard.inc'
start:
        mov     edi,SYSTEM_CLIP_PUSH_TEXT
        lea     rsi,[prefix]
        mov     edx,finish-prefix
        mov     r10d,CLIP_UTF8
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,rax
        xor     eax,eax
        syscall
prefix  db '/截图'
finish:
