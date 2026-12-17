; Native counterpart of drivers/i2chid/tpreload.asm. Like the original,
; run without a window and report the service result to the debug board.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
include '../common/window.inc'
include '../common/system.inc'
include '../common/debuglog.inc'
start:
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_TOUCHPAD_RELOAD
        syscall
        lea     rsi,[ok_msg]
        mov     edx,no_driver-ok_msg
        test    rax,rax
        jz      .write
        lea     rsi,[no_driver]
        mov     edx,refused-no_driver
        cmp     rax,-3
        je      .write
        lea     rsi,[refused]
        mov     edx,msg_end-refused
.write:
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     eax,SYS_SYSTEM
        syscall
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2
ok_msg db 'tpreload: touchpad settings reloaded',13,10
no_driver db 'tpreload: the I2C touchpad driver is not loaded',13,10
refused db 'tpreload: the driver refused the request',13,10
msg_end:
