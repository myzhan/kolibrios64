; Native port of N-Sider by e_shi games (2014).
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
virtual at 0x100600000
nsider_bss = $
end virtual
entry:
        cld
        and rsp,-16
        lea rsi,[nsider_initial]
        lea rdi,[nsider_rw]
        mov ecx,nsider_initial_end-nsider_initial
        rep movsb
        set_native_caption caption
        call nsider_main
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
include '../common/fullscreen-c.inc'
nsider_syscall:
        mov rax,rdi
        mov rdi,rsi
        mov rsi,rdx
        mov rdx,rcx
        mov r10,r8
        mov r8,r9
        syscall
        ret
keyboard_sample:
        mov eax,SYS_READ_KEY
        syscall
        movzx eax,al
        shl edx,8
        or eax,edx
        ret
memcpy:
        mov rax,rdi
        mov rcx,rdx
        rep movsb
        ret
memset:
        mov r8,rdi
        mov eax,esi
        mov rcx,rdx
        rep stosb
        mov rax,r8
        ret
include '../common/fileio.inc'
include 'core.inc'
if nsider_rw + nsider_initial_end - nsider_initial > 0x1007f0000
        err 'N-Sider data overlaps stack'
end if
caption db 'N-Sider'
.end:
