; Native Driver Installer, based on cmm_apps/drvinst.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 600
WINDOW_CLIENT_HEIGHT = 400
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/setup.inc'
include '../common/console.inc'
include '../common/process.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
button_style rd 1
align 16
CMM_DATA = $
end virtual
frame_w dd CLIENT_W
frame_h dd CLIENT_H
start:
        cld
        and rsp,-16
        lea rsi,[cmm_initial]
        lea rdi,[cmm_rw]
        mov ecx,cmm_initial_end-cmm_initial
        rep movsb
        set_native_caption caption
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,CLIENT_W or CLIENT_H shl 16
        mov edx,215 or 100 shl 16
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        call cmm_entry
        xor edi,edi
        xor eax,eax
        syscall
        ud2
caption db 'Driver Installer'
.end:
icons file 'icons.bgrx'
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/ini-c.inc'
include '../common/text.inc'
include '../common/button.inc'
font = video_font
cmm_call = native_call
include 'core.inc'
