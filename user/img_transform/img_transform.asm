; Native x86-64 port of IgorA’s Image transform.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
MAX_DIMENSION = 4096
include '../common/raster-window.inc'
include 'core.inc'
block_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
modifiers:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        ret
caption db 'Image transform 21.05.25'
.end:

font file '../charsets/fonts/cp866-6x9.raw'
align 4
icons file 'toolbar.raw'
