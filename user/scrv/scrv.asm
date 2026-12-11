; Native port of O. Bogomaz's ScrV 0.2.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 284
WINDOW_CLIENT_HEIGHT = 205
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'

SYS_OPEN = 4
SYS_READ = 5
SYS_CLOSE = 6
HOBETA_HEADER_BYTES = 17

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
screen_data rb SPECTRUM_BYTES + HOBETA_HEADER_BYTES + 1
path        rb 128
end virtual

start:
        cld
        mov     rsi,rdi
        cmp     byte [rsi],0
        je      .draw
        cmp     byte [rsi],'"'
        jne     .open
        inc     rsi
        lea     rdi,[path]
        mov     ecx,127
.quoted:
        lodsb
        test    al,al
        jz      .draw
        cmp     al,'"'
        je      .end_quote
        stosb
        loop    .quoted
        cmp     byte [rsi],'"'
        jne     .draw
.end_quote:
        mov     byte [rdi],0
        lea     rsi,[path]
.open:
        mov     rdi,rsi
        xor     esi,esi
        mov     eax,SYS_OPEN
        syscall
        test    rax,rax
        js      .draw
        mov     r12d,eax
        mov     edi,eax
        lea     rsi,[screen_data]
        mov     edx,SPECTRUM_BYTES + HOBETA_HEADER_BYTES + 1
        mov     eax,SYS_READ
        syscall
        mov     r13,rax
        mov     edi,r12d
        mov     eax,SYS_CLOSE
        syscall
        cmp     r13,SPECTRUM_BYTES
        je      .raw
        cmp     r13,SPECTRUM_BYTES + HOBETA_HEADER_BYTES
        jne     .draw
        lea     rbx,[screen_data + HOBETA_HEADER_BYTES]
        jmp     .draw_ready
.raw:
        lea     rbx,[screen_data]
.draw_ready:
        xor     r14d,r14d
        jmp     .place
.draw:
        mov     r14d,1
.place:
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,10 or (10 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .exit
        canvas_box 0, 0, CLIENT_W, CLIENT_H, 0xffffff
        test    r14,r14
        jz      .decode
        canvas_text 5, 5, 0, invalid_file
        jmp     .present
.decode:
        lea     r13,[frame + 5*STRIDE + 5*4]
        xor     r15d,r15d
.row:
        mov     eax,r15d
        mov     rsi,rbx
        mov     rdi,r13
        xor     ecx,ecx                  ; the original ScrV shows the static phase
        call    spectrum_decode_row
        add     r13,STRIDE
        inc     r15d
        cmp     r15d,SPECTRUM_HEIGHT
        jb      .row
.present:
        call    present_canvas
.wait:
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,SYS_READ_KEY
        syscall
        cmp     edx,1                    ; Escape
        jne     .wait
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

caption db 'ScrV 0.2 by O.Bogomaz',0
.end = $ - 1
invalid_file db 'Open a 6912- or 6929-byte screen.',0

include '../common/spectrum-screen.inc'
include '../common/canvas.inc'
