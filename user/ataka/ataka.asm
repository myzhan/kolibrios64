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
frame rd 300*200
align 16
ataka_bss = $
end virtual
entry:
        cld
        and rsp,-16
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,300 or (200 shl 16)
        mov edx,100 or (100 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        call ataka_main
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
include '../common/native-calls.inc'
include 'core.inc'
caption db 'ATAKA v1.0  '
.end:
align 4
artwork file 'art.bin'
small_font file '../charsets/fonts/cp866-6x9.raw'
font file '../charsets/fonts/cp866-8x16.raw'
include 'labels.inc'
