; Native entry for barsuk's @clip 0.2 and its clients.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 400
WINDOW_CLIENT_HEIGHT = 250-24
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/native-calls.inc'
virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
align 16
app_data = $
end virtual
entry:
        cld
        and     rsp,-16
        set_native_caption caption
if defined CLIP_GUI
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,100 or (100 shl 16)
else
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
end if
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        call    clip_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall
font file '../../kernel/desktop/assets/classic-font.raw'
