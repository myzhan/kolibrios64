; Go AMD64 ABIInternal adapters for programs/develop/golang/example.
use64
APP_BASE = 0x100400000
WINDOW_CLIENT_WIDTH = 420
WINDOW_CLIENT_HEIGHT = 200
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/debuglog.inc'

virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
time_text rb 15
end virtual

entry:
        cld
        and     rsp,-16
        xor     r14d,r14d
        pxor    xmm15,xmm15
        call    go_Main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

; AX/BX/CX/DI hold x, y, width and height. SI/R8 are the caption and length.
go_openWindow:
        shl     ebx,16
        or      ebx,eax
        shl     edi,16
        or      ecx,edi
        mov     edx,r8d
        push    rbx
        push    rcx
        mov     edi,SYSTEM_WINDOW_TITLE
        mov     eax,SYS_SYSTEM
        syscall
        pop     rsi
        pop     rdx
        xor     r10d,r10d
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .failed
        ret
.failed:
        mov     edi,1
        mov     eax,SYS_EXIT
        syscall

go_rectangle:
        mov     r8d,edi
        mov     edi,eax
        mov     edx,ecx
        mov     ecx,esi
        mov     esi,ebx
        jmp     fill_box

; generate.py appends a terminator to each read-only string literal.
go_writeText:
        mov     edx,ecx
        mov     rcx,rdi
        mov     edi,eax
        mov     esi,ebx
        jmp     draw_text

go_present:
        jmp     present_canvas

; Return packed client coordinates, -1 to exit, or -2 for redraw.
go_event:
.wait:
        mov     edi,EVENT_MASK or EVENT_REDRAW
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      .pointer
        mov     eax,SYS_READ_KEY
        syscall
        cmp     dl,1
        jne     .wait
        mov     rax,-1
        ret
.pointer:
        test    eax,EVENT_POINTER
        jz      .refresh
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        test    edx,POLL_PRESS
        jz      .wait
        mov     eax,eax
        ret
.refresh:
        mov     rax,-2
        ret

; Match the source's debug output of 0x00SSMMHH in packed BCD.
go_debugTime:
        mov     edi,SYSTEM_TIME
        mov     eax,SYS_SYSTEM
        syscall
        lea     rdi,[time_text]
        mov     dword [rdi],'Time'
        mov     dword [rdi+4],': 00'
        mov     byte [rdi+14],10
        add     rdi,8
        mov     ecx,3
        mov     ebx,10
.next:
        mov     r8d,eax
        movzx   eax,al
        xor     edx,edx
        div     ebx
        add     al,'0'
        stosb
        lea     eax,[rdx+'0']
        stosb
        mov     eax,r8d
        shr     eax,8
        loop    .next
        lea     rsi,[time_text]
        mov     edx,15
        mov     edi,SYSTEM_DEBUG_WRITE
        mov     eax,SYS_SYSTEM
        syscall
        ret

include '../common/canvas.inc'
include 'core.inc'
