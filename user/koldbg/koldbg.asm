; Native KolDbg, after programs/develop/koldbg by Diamond.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 768
WINDOW_CLIENT_HEIGHT = 464
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
koldbg_bss = $
end virtual
pixels = frame
start:
        cld
        and     rsp,-16
        mov     rbx,rdi
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,56 or (58 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        mov     rdi,rbx
        call    koldbg_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2
; SysV (child PID, register index, value), main thread only.
set_register:
        mov     r8,rdx
        mov     r10,rsi
        mov     rsi,rdi
        xor     edx,edx
        mov     edi,PROCESS_CHILD_SET_REGISTER
        mov     eax,10
        syscall
        ret

caption db 'KolDbg - SunSys Debugger 0.01+'
.end:
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/text.inc'
font = video_font
include '../mtdbg/parser.inc'
include 'native.inc'
