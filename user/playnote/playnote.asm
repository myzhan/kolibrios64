; PlayNote startup and the platform ABI used by playnote.c.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 420
WINDOW_CLIENT_HEIGHT = 288
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
kp_decode_bss = $
end virtual
entry:
        cld
        and     rsp,-16
        call    playnote_entry
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep     movsb
        ret
include '../common/native-calls.inc'
include '../kpack/decode.inc'
playnote_bss = kp_decode_rw + (kp_decode_initial_end-kp_decode_initial)
include 'client.inc'
include '../common/text.inc'
font file '../charsets/fonts/cp866-6x9.raw'
