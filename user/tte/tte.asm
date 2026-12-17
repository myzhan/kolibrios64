; SPDX-License-Identifier: GPL-3.0-or-later
; TinyTextEditor 0.0.5, (C) Daniel Morales 2017. Native 80x25 frontend.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 80*8
WINDOW_CLIENT_HEIGHT = 25*16
TEXT_CP866 = 1
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
tte_bss = $
end virtual
pixels = frame
start:
        cld
        and     rsp,-16
        mov     rbx,rdi
        lea     rsi,[tte_initial]
        lea     rdi,[tte_rw]
        mov     ecx,tte_initial_end-tte_initial
        rep movsb
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,192 or (156 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      quit
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,rbx
        call    tte_main
        xor     edi,edi
quit:
        mov     eax,SYS_EXIT
        syscall
        ud2
caption db 'TinyTextEditor'
.end:
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/text.inc'
font = video_font
include 'core.inc'
