; Native host for Willow's Sokoban for Menuet.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
soko_bss = 0x100600000

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        set_native_caption caption
        mov     rdi,r12
        call    soko_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
include 'core.inc'
FRAME_POINTER = 1
frame = pixels
include '../common/native-calls.inc'
include '../common/fileio.inc'
caption db 'Sokoban'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
