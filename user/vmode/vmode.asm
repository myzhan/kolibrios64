; Native video mode panel.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 570
WINDOW_CLIENT_HEIGHT = 342
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/display-mode.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
align 8
text_aa_state rq 2
align 16
vmode_bss = $
end virtual
pixels = frame

start:
        cld
        and     rsp,-16
        call    vmode_main
        mov     edi,eax
        xor     eax,eax
        syscall
        ud2

; Both queries return the primary result in RAX and three extra words.
query_dp_link:
        mov     esi,DISPLAY_DP_LINK
        jmp     display_request
query_display:
        mov     esi,DISPLAY_QUERY
display_request:
        mov     r10,rdi
        mov     edi,SYSTEM_DISPLAY_MODE
        mov     eax,SYS_SYSTEM
        syscall
        mov     [r10],rdx
        mov     [r10+8],r8
        mov     [r10+16],r9
        ret

include '../common/native-calls.inc'
include '../common/text.inc'
font = video_font
include 'core.inc'
