; Heliothryx by Roman Shuvalov. Native x86-64 application.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
entry:
        cld
        and rsp,-16
        lea rsi,[helio_initial]
        lea rdi,[helio_rw]
        mov ecx,helio_initial_end-helio_initial
        rep movsb
        mov eax,SYS_SYSTEM
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,640 or (360 shl 16)
        mov edx,100 or (100 shl 16)
        xor r10d,r10d
        syscall
        test rax,rax
        jnz .exit
        set_native_caption caption
        call helio_main
.exit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
helio_call:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        mov r10,r8
        mov r8,r9
        syscall
        ret
helio_log equ rs_native_log
include '../common/rs-platform.inc'
include 'core.inc'
if helio_rw + helio_initial_end - helio_initial > 0x1007f0000
        err 'Heliothryx data overlaps stack'
end if
caption db 'Heliothryx'
.end:
