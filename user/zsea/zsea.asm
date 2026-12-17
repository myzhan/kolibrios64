; zSea controls and toolbar over the native shared image viewer.
ZSEA_VIEWER = 1
include '../kiv/kiv.asm'

zsea_process:
        mov     eax,10
        syscall
        ret
include 'bmp.inc'
