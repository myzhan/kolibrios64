; SPDX-License-Identifier: GPL-2.0-only
; Based on programs/network/pppoe/pppoe.asm by hidnplayr@kolibrios.org.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

COLUMNS = 80
ROWS = 25
LINE_BYTES = COLUMNS + 1
WINDOW_CLIENT_WIDTH = COLUMNS * 8
WINDOW_CLIENT_HEIGHT = ROWS * 16
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/network.inc'
TEXT_CP866 = 1

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
lines           rb ROWS * LINE_BYTES
row             rd 1
column          rd 1
pending_paint   db 1
end virtual
start:
        cld
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W + (CLIENT_H shl 16)
        mov     edx, CLIENT_X + (CLIENT_Y shl 16)
        xor     r10d, r10d
        call    system_call
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        call    system_call
        mov     edi,SYSTEM_PPPOE_OPEN
        call    system_call
        test    rax,rax
        js      .error
        lea     rsi,[opening]
        call    print_line
.loop:
        call    paint_if_dirty
        mov     edi,EVENT_KEY or EVENT_WINDOW_CLOSE or EVENT_PPPOE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        js      .exit
        test    eax,EVENT_WINDOW_CLOSE
        jnz     .exit
        test    eax,EVENT_KEY
        jz      .receive
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        je      .exit
        jmp     .loop
.receive:
        mov     edi,SYSTEM_PPPOE_NEXT
        call    system_call
        cmp     rax,NET_UDP_AGAIN
        je      .loop
        test    rax,rax
        js      .exit
        lea     rbx,[messages]
.find:
        cmp     dword [rbx],0
        je      .loop
        cmp     eax,[rbx]
        je      .found
        add     rbx,12
        jmp     .find
.found:
        mov     rsi,[rbx+4]
        call    print_line
        cmp     dword [rbx],PPPOE_TERMINATED
        jne     .loop
        jmp     .finish
.error:
        lea     rsi,[unavailable]
        call    print_line
.finish:
        call    paint_if_dirty
.wait:
        mov     edi,EVENT_KEY or EVENT_WINDOW_CLOSE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     .exit
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,0x80
        jnz     .wait
.exit:
        mov     edi,SYSTEM_PPPOE_CLOSE
        call    system_call
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

system_call:
        mov     eax,SYS_SYSTEM
        syscall
        ret
print_line:
        xor     ecx,ecx
.next:
        cmp     byte [rsi+rcx],0
        je      append_text
        inc     ecx
        jmp     .next
include '../common/network-console.inc'

caption db 'PPPoE'
.end:
messages:
        dd PPPOE_OFFER
        dq offer
        dd PPPOE_CONFIRMED
        dq confirmed
        dd PPPOE_TERMINATED
        dq terminated
        dd PPPOE_LCP
        dq lcp
        dd PPPOE_CBCP
        dq cbcp
        dd PPPOE_PAP
        dq pap
        dd PPPOE_CHAP
        dq chap
        dd PPPOE_IPCP
        dq ipcp
        dd PPPOE_CCP
        dq ccp
        dd 0
opening db 'Sending PADI',10,0
offer db 'Got PADO',10,'Sending PADR',10,0
confirmed db 'Got PADS',10,'starting PPPoE session',10,0
terminated db 'Got PADT - connection terminated by Access Concentrator',10,0
lcp db 'Got LCP packet',10,0
cbcp db 'Got CBCP packet',10,0
pap db 'got PAP packet',10,0
chap db 'got CHAP packet',10,0
ipcp db 'got IPCP packet',10,0
ccp db 'got CCP packet',10,0
unavailable db 'No Ethernet adapter or PPPoE is already active.',10,0
