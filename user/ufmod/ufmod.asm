; Native Jump2Pattern, with optional external XM path.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
include 'imports.inc'
WINDOW_CLIENT_WIDTH = 176
WINDOW_CLIENT_HEIGHT = 120
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/native-calls.inc'
TEXT_CP866 = 1
include '../common/text.inc'
font = video_font
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
example_bss = $
end virtual
entry:
        cld
        and rsp,-16
        lea rsi,[track_xm]
        mov edx,track_end-track_xm
if defined MINI
        mov ecx,1
else
        xor ecx,ecx
end if
        call examples_main
        mov edi,eax
        xor eax,eax
        syscall
include 'examples.inc'
track_xm:
if defined MINI
        file 'mini.xm'
else
        file 'BLITZXMK.XM'
end if
track_end:
