; Shared native event loop for programs/develop/examples/clipboard.
; Copyright (c) 2013, Marat Zakiyanov aka Mario79, aka Mario. See LICENSE.TXT.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,START-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/clipboard.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
button_style rd 1
example_data = $
end virtual
include '../common/button.inc'
include '../common/canvas.inc'

; The original style 13h uses window coordinates, including the title bar.
BUTTON_Y = 40-24
START:
        cld
        set_native_caption title
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        xor     edx,edx
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      exit
red:
        call    read_button_style
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        call    draw_window
        call    present_canvas
still:
        mov     edi,EVENT_KEY or EVENT_POINTER or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,eax
        js      exit
        test    eax,EVENT_REDRAW
        jnz     red
        test    eax,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        jmp     key
.pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      still
        movzx   ecx,ax
        shr     eax,16
        sub     eax,BUTTON_Y
        cmp     eax,21
        jb      button
        jmp     still
exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
