; Native port of KolibriOS kterm v0.3.0 (GPL v2).
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 392
WINDOW_CLIENT_HEIGHT = 222
include '../common/window.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/serial.inc'
include '../common/serial-port.inc'
include '../common/native-calls.inc'
include '../common/canvas.inc'

start:
        cld
        and rsp,-16
        lea rsi,[kt_initial]
        lea rdi,[kt_rw]
        mov ecx,kt_initial_end-kt_initial
        rep movsb
        set_native_caption title
        mov edi,SYSTEM_WINDOW_PLACE
        mov esi,CLIENT_W or (CLIENT_H shl 16)
        mov edx,200 or (160 shl 16)
        xor r10d,r10d
        mov eax,SYS_SYSTEM
        syscall
        test rax,rax
        js .exit
        call kterm_main
.exit:
        xor edi,edi
        mov eax,SYS_EXIT
        syscall

pixels:
        lea rax,[frame]
        ret
wait_input:
        mov rsi,rdi
        mov edi,EVENT_KEY or EVENT_POINTER or EVENT_SCROLL or EVENT_SERIAL_RX
        mov eax,SYS_WAIT_EVENT
        syscall
        ret
wheel:
        mov edi,SYSTEM_POINTER_SCROLL
        mov eax,SYS_SYSTEM
        syscall
        ret
wall_time:
        mov edi,SYSTEM_TIME
        mov eax,SYS_SYSTEM
        syscall
        ret
title db 'kterm v0.3.0'
.end:
align 4
font file 'icons.raw'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
kt_data = $
end virtual
include 'core.inc'
if kt_rw+kt_initial_end-kt_initial > 0x1007f0000
        err 'kterm data overlaps stack'
end if
