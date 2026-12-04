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
frame rd 270*320
notes_bss = $
end virtual
entry:
        cld
        and rsp,-16
        call notes_main
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
notes_pointer:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        shl rdx,32
        mov eax,eax
        or rax,rdx
        ret
notes_modifiers:
        mov eax,SYS_SYSTEM
        mov edi,SYSTEM_INPUT_ACTIVITY
        syscall
        mov eax,edx
        ret
include '../common/native-calls.inc'
include '../common/fileio.inc'
include 'core.inc'
font file '../charsets/fonts/cp866-6x9.raw'
edge file 'edge.bgr'
checkbox file 'checkbox.bgr'
