; Native Kolibri Bus Disconnect 1.1 (programs/testing/kbd).
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 432
WINDOW_CLIENT_HEIGHT = 112
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/pci.inc'
include '../common/notify.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
button_style rd 1
state rd 1
identity rq 1
model_name rq 1
boot db ?
end virtual
include '../common/button.inc'

start:
        cld
        cmp     byte [rdi],0
        je      .query
        mov     eax,dword [rdi]
        or      eax,0x20202020
        cmp     eax,'boot'
        jne     .query
        cmp     byte [rdi+4],0
        sete    [boot]
.query:
        mov     esi,BRIDGE_QUERY
        jmp     .call
.toggle:
        cmp     dword [state],BRIDGE_UNSUPPORTED
        je      .wait
        mov     esi,BRIDGE_ENABLE
        cmp     dword [state],BRIDGE_ON
        jne     .call
        mov     esi,BRIDGE_DISABLE
.call:
        mov     rdx,[identity]
        mov     edi,SYSTEM_BUS_DISCONNECT
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,PCI_ACCESS_DISABLED
        je      .denied
        cmp     rax,BRIDGE_PARTIAL
        ja      .missing
        mov     [identity],rdx
        mov     [state],eax
        cmp     byte [boot],0
        je      .model
        cmp     eax,BRIDGE_ON
        je      .exit
        cmp     esi,BRIDGE_QUERY
        jne     .failed
        cmp     eax,BRIDGE_UNSUPPORTED
        je      .failed
        mov     esi,BRIDGE_ENABLE
        jmp     .call
.model:
        lea     rdi,[models]
.find:
        cmp     dword [rdi],0
        je      .missing
        cmp     [rdi],edx
        je      .found
        add     rdi,36
        jmp     .find
.found:
        add     rdi,4
        mov     [model_name],rdi
        cmp     esi,BRIDGE_QUERY
        jne     .paint
        set_native_caption title
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
.paint:
        call    read_button_style
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xf0f0f0
        canvas_text 12,10,0x121212,north
        mov     rcx,[model_name]
        mov     edi,140
        mov     esi,10
        mov     edx,0x121212
        call    draw_text
        canvas_text 12,39,0x121212,status
        mov     eax,[state]
        lea     rcx,[states]
        mov     rcx,[rcx+rax*8]
        mov     edi,140
        mov     esi,39
        mov     edx,0x121212
        call    draw_text
        cmp     dword [state],BRIDGE_UNSUPPORTED
        je      .info
        canvas_button 288,33,128,28,0xbbd5e6
        canvas_text 300,39,0x142537,toggle
.info:
        canvas_text 12,79,0x555555,divisors
        call    present_canvas
.wait:
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_REDRAW
        jnz     .paint
        test    eax,EVENT_KEY
        jnz     .key
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        movzx   ecx,ax
        sub     ecx,288
        cmp     ecx,128
        jae     .wait
        shr     eax,16
        sub     eax,33
        cmp     eax,28
        jb      .toggle
        jmp     .wait
.key:
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        je      .exit
        cmp     dl,0x3c
        je      .toggle
        jmp     .wait
.denied:
        lea     rsi,[denied]
        jmp     .notify
.failed:
        lea     rsi,[failed]
        jmp     .notify
.missing:
        lea     rsi,[missing]
.notify:
        mov     edi,SYSTEM_NOTICE_POST
        mov     eax,SYS_SYSTEM
        syscall
.exit:
        xor     edi,edi
        xor     eax,eax
        syscall

title db 'Kolibri Bus Disconnect 1.1'
.end:
north db 'North bridge :',0
status db 'Status :',0
toggle db 'F2 Toggle',0
divisors db 'K7 clock divisors unavailable in long mode',0
states dq disabled,enabled,unsupported,partial
disabled db 'Disabled',0
enabled db 'Enabled',0
unsupported db 'Not supported',0
partial db 'Partial',0
macro error_notice label,message
        local msg,finish
label:  dd finish-msg,2,NOTICE_PIN or NOTICE_TITLE,0,100
msg:    db 'KBD',10,message
finish:
end macro
error_notice missing,'Controller not found'
error_notice denied,'PCI access disabled'
error_notice failed,'Cannot enable bus disconnect'
models:
macro bridge_model id,name,mask
        local text
        dd id
text:   db name,0
        db 32-($-text) dup 0
end macro
include '../common/bridge-models.inc'
purge bridge_model
        dd 0
include '../common/canvas.inc'
