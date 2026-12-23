; Marble Match 3 by Roman Shuvalov. Native x86-64 application.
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
        lea rsi,[marble_initial]
        lea rdi,[marble_rw]
        mov ecx,marble_initial_end-marble_initial
        rep movsb
        mov eax,SYS_SYSTEM
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,512 or (512 shl 16)
        mov edx,256 or (116 shl 16)
        xor r10d,r10d
        syscall
        test rax,rax
        jnz .exit
        set_native_caption caption
        call marble_main
.exit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
marble_call:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        mov r10,r8
        mov r8,r9
        syscall
        ret
marble_log equ rs_native_log
include '../common/rs-platform.inc'
include 'core.inc'
if marble_rw + marble_initial_end - marble_initial > 0x1007f0000
        err 'Marble data overlaps stack'
end if
caption db 'Marble Match 3'
.end:
