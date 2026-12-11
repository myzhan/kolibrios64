; Native FLI Player v0.31 window and ABI wrappers.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 336
WINDOW_CLIENT_HEIGHT = 286
include '../common/window.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/screen.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
align 16
fliplayer_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,20 or (170 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .exit
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    fliplayer_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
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

caption db 'FLI Player v0.31'
.end:
include '../common/native-calls.inc'
include '../common/canvas.inc'
include 'core.inc'
font file '../charsets/fonts/cp866-8x16.raw'
