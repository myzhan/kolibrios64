; Native System Panel configuration for Docky.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 700
WINDOW_CLIENT_HEIGHT = 445
include '../common/window.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/decimal.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
dialog_pid rq 1
dialog_arg rb 32
dialog_path rb 128
align 16
barscfg_bss = $
end virtual
pixels = frame

start:
        cld
        and     rsp,-16
        call    barscfg_main
        mov     edi,eax
        xor     eax,eax
        syscall
        ud2

memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret

memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret

include '../common/open-dialog.inc'
include '../common/native-calls.inc'
include '../common/text.inc'
font = video_font
include 'core.inc'
