use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
entry:
        cld
        and     rsp,-16
        call    example_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall

virtual at 0x100600000
if defined TEXT_DYNAMIC_STRIDE
frame rq 1
frame_w rd 1
else
frame rd CLIENT_W*CLIENT_H
end if
align 16
example_bss = $
end virtual
include '../common/native-calls.inc'
