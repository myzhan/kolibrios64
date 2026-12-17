; Native counterpart of the CPU SPEED example.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 200
WINDOW_CLIENT_HEIGHT = 41
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
line rb line_template.end-line_template
end virtual

start:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        call    clear_canvas
        mov     edi,SYSTEM_TSC_FREQUENCY
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jle     .unavailable
        xor     edx,edx
        mov     ecx,1000000
        div     rcx
        cmp     rax,99999
        ja      .unavailable
        mov     ebx,eax
        lea     rsi,[line_template]
        lea     rdi,[line]
        mov     ecx,line_template.end-line_template
        rep movsb
        lea     rdi,[line+digits-line_template+4]
        mov     eax,ebx
        mov     ecx,10
        mov     r8d,5
.digit:
        xor     edx,edx
        div     ecx
        add     dl,'0'
        mov     [rdi],dl
        dec     rdi
        dec     r8d
        jnz     .digit
        canvas_text 4, 12, COLOR_TEXT, line
        jmp     .present
.unavailable:
        canvas_text 4, 12, COLOR_TEXT, unavailable
.present:
        call    present_canvas
.wait:
        mov     edi,EVENT_KEY or EVENT_WINDOW_CLOSE
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_WINDOW_CLOSE
        jnz     .exit
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1
        jne     .wait
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

caption db 'CPU SPEED',0
.end:
line_template db 'CPU RUNNING AT '
digits db '00000 MHZ',0
line_template.end:
unavailable db 'Frequency unavailable.',0

include '../common/canvas.inc'
