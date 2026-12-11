; Native port of the Keyboard ASCII codes utility.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 250
WINDOW_CLIENT_HEIGHT = 82
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

PAPER = 0xffffff
INK = 0x224466
virtual at 0x100600000
frame       rd CLIENT_W*CLIENT_H
decimal     rb 4
hexadecimal rb 4
end virtual

start:
        cld
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,200 or (200 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .exit
        xor     ebx,ebx
        xor     ebp,ebp
.paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,PAPER
        canvas_text 55,7,0,ascii_heading
        canvas_text 130,7,0,scan_heading
        canvas_text 8,29,0,decimal_heading
        canvas_text 8,52,0,hex_heading
        mov     eax,ebx
        mov     r12d,55
        call    draw_value
        mov     eax,ebp
        mov     r12d,130
        call    draw_value
        call    present_canvas
.wait:
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     eax,SYS_READ_KEY
        syscall
        test    edx,edx
        jz      .wait
        test    dl,0x80
        jnz     .wait
        movzx   ebx,al
        mov     ebp,edx
        jmp     .paint
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

; EAX is an OEM byte or a Set 1 make code including the extended-key bit.
draw_value:
        mov     r13d,eax
        lea     rdi,[decimal+2]
        mov     r8d,10
        mov     ecx,3
.decimal_digit:
        xor     edx,edx
        div     r8d
        add     dl,'0'
        mov     [rdi],dl
        dec     rdi
        loop    .decimal_digit
        canvas_text r12d,29,INK,decimal
        mov     eax,r13d
        lea     rdi,[hexadecimal+2]
        lea     r8,[digits]
        mov     ecx,3
.hex_digit:
        mov     edx,eax
        and     edx,15
        mov     dl,[r8+rdx]
        mov     [rdi],dl
        shr     eax,4
        dec     rdi
        loop    .hex_digit
        canvas_text r12d,52,INK,hexadecimal
        ret

caption         db 'Keyboard ASCII codes'
.end:           db 0
ascii_heading   db 'ASCII',0
scan_heading    db 'SCANCODE',0
decimal_heading db 'DEC:',0
hex_heading     db 'HEX:',0
digits          db '0123456789ABCDEF'
include '../common/canvas.inc'
