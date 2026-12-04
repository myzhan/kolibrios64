; Native KReversi with the original 40-pixel grid and one-ply opponent ranking.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
virtual at 0x100600000
frame rd 330*376
align 16
reversi_bss = $
end virtual
start:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,330 or (376 shl 16)
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        and     rsp,-16
        call    play
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
include '../common/native-calls.inc'
include 'core.inc'
caption db 'Reversi'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
