; PasswordGen v0.2, original C by Rustem Gimadutdinov, GPLv2.
; SysV startup and the shared native window primitives only.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 400
WINDOW_CLIENT_HEIGHT = 180
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
passwordgen_bss = $
end virtual

start:
        cld
        and     rsp,-16
        set_native_caption caption
        xor     edi,edi
        xor     esi,esi
        call    main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall
        ud2

caption db 'PasswordGen v0.2'
.end:
k64_call:
include '../common/native-calls.inc'
include '../common/canvas.inc'
font = video_font
include 'core.inc'
