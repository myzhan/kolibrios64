; K64 entry for Dron2004's quiz
use64
APP_BASE = 0x100400000
org APP_BASE
db 'K64APP01'
dd 24,entry-APP_BASE
dq 0
include '../common/window.inc'
include '../common/events.inc'
app_data = 0x100600000
entry:
        cld
        and rsp,-16
        call quiz_main
        mov edi,eax
        xor eax,eax
        syscall
include '../common/native-calls.inc'
include '../common/fileio.inc'
font file '../charsets/fonts/cp866-6x9.raw'
include 'core.inc'
