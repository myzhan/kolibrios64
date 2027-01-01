; Console-Solitaire native window and SysV ABI.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/process.inc'
include '../common/screen.inc'
virtual at 0x100600000
frame   rd 660*466
align 16
sol_bss = $
end virtual
entry:
        cld
        and rsp,-16
        mov r12,rdi
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,660 or (466 shl 16)
        mov edx,100 or (60 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js .exit
        mov rdi,r12
        call solitaire_main
.exit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
include '../common/native-calls.inc'
include 'core.inc'
caption db 'Solitaire'
.end:
font    file '../charsets/fonts/cp866-6x9.raw'
original_deal file 'upstream/solitaire.txt'
        db 0
