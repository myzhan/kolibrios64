; Native window and animation loop shared by the original 8-bit indexed demos.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include 'window.inc'
include 'screen.inc'
include 'system.inc'
include 'events.inc'

virtual at 0x100600000
frame   rd CLIENT_W * CLIENT_H
indices rb CLIENT_W * CLIENT_H
        align 4
palette rd 256
DEMO_DATA_END = $
end virtual

start:
        cld
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, DEMO_X or (DEMO_Y shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jnz     .exit
        call    initialize
.paint:
        lea     rdi, [frame]
        lea     rsi, [indices]
        lea     rdx, [palette]
        mov     ecx, CLIENT_W * CLIENT_H
.pixel:
        movzx   eax, byte [rsi]
        inc     rsi
        mov     eax, [rdx + rax * 4]
        stosd
        dec     ecx
        jnz     .pixel
        lea     rdi, [frame]
        mov     esi, CLIENT_X
        mov     edx, CLIENT_Y
        mov     r10d, CLIENT_W
        mov     r8d, CLIENT_H
        mov     eax, SYS_BLIT
        syscall
        test    rax, rax
        js      .exit
        mov     edi, EVENT_KEY
        mov     esi, DEMO_PERIOD
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .next
        mov     eax, SYS_READ_KEY
        syscall
if defined DEMO_EXIT_ON_KEY
        test    edx, 0x80                ; ignore key releases
        jz      .exit
else
        cmp     edx, 1
        je      .exit
end if
.next:
        call    advance
        jmp     .paint
.exit:
        mov     eax, SYS_EXIT
        syscall
