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
frame rd 347*441
align 16
lines_bss = $
end virtual
entry:
        cld
        and rsp,-16
        call lines_main
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
include '../common/native-calls.inc'
include 'core.inc'
font file '../charsets/fonts/cp866-8x16.raw'
