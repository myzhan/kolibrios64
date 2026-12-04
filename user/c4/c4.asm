; C4, native x86-64. The two 32x32 stones are the original PCX artwork.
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
frame rd 260*276
align 16
c4_bss = $
end virtual
start:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,260 or (276 shl 16)
        mov     edx,382 or (234 shl 16)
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
caption db 'C4'
.end:
font file '../charsets/fonts/cp866-6x9.raw'

align 4
stones file 'stones.bgrx'
