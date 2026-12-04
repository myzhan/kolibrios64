; Ring 3 probe for the native listen/accept syscalls and stream interaction.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
include '../../user/common/window.inc'
include '../../user/common/system.inc'
include '../../user/common/events.inc'
include '../../user/common/network.inc'

virtual at 0x100600000
frame  rd CLIENT_W * CLIENT_H
input  rb 5
end virtual

start:
        cld
        mov     edi, SYSTEM_NET_TCP_LISTEN
        mov     esi, 9090
        mov     edx, 1
        call    system
        test    rax, rax
        jle     fail
        mov     r12, rax
        call    system
        cmp     rax, NET_TCP_AGAIN    ; duplicate bind
        jne     fail
        call    accept
        cmp     rax, NET_TCP_AGAIN
        jne     fail
        lea     rbx, [ready]
        call    paint
.accept:
        call    accept
        cmp     rax, NET_TCP_AGAIN
        jne     .accepted
        call    idle
        jmp     .accept
.accepted:
        test    rax, rax
        jle     fail
        cmp     edx, 0x0202000a
        jne     fail
        cmp     r8d, 32100
        jne     fail
        mov     r13, rax
        mov     edi, SYSTEM_NET_STREAM_CLOSE
        mov     r10, r12
        call    system
        test    rax, rax
        jnz     fail
        call    accept
        cmp     rax, -3
        jne     fail
        lea     rbx, [accepted]
        call    paint
        xor     ebp, ebp
.read:
        mov     edi, SYSTEM_NET_STREAM_RECV
        lea     rsi, [input]
        add     rsi, rbp
        mov     edx, 5
        sub     edx, ebp
        mov     r10, r13
        call    system
        cmp     rax, NET_TCP_AGAIN
        je      .read_wait
        test    rax, rax
        jle     fail
        add     ebp, eax
        cmp     ebp, 5
        je      .read_done
.read_wait:
        call    idle
        jmp     .read
.read_done:
        cmp     dword [input], 'hell'
        jne     fail
        cmp     byte [input + 4], 'o'
        jne     fail
        xor     ebp, ebp
.write:
        mov     edi, SYSTEM_NET_STREAM_SEND
        lea     rsi, [reply]
        add     rsi, rbp
        mov     edx, 5
        sub     edx, ebp
        mov     r10, r13
        call    system
        cmp     rax, NET_TCP_AGAIN
        je      .write_wait
        test    rax, rax
        jle     fail
        add     ebp, eax
        cmp     ebp, 5
        je      .eof
.write_wait:
        call    idle
        jmp     .write
.eof:
        mov     edi, SYSTEM_NET_STREAM_RECV
        lea     rsi, [input]
        mov     edx, 5
        mov     r10, r13
        call    system
        cmp     rax, NET_TCP_AGAIN
        jne     .close
        call    idle
        jmp     .eof
.close:
        test    rax, rax
        jnz     fail
        mov     edi, SYSTEM_NET_STREAM_CLOSE
        mov     r10, r13
        call    system
        test    rax, rax
        jnz     fail
        lea     rbx, [passed]
        jmp     show
fail:
        lea     rbx, [failed]
show:
        call    paint
.idle:
        call    idle
        jmp     .idle

accept:
        mov     edi, SYSTEM_NET_TCP_ACCEPT
        mov     r10, r12
system:
        mov     eax, SYS_SYSTEM
        syscall
        ret
idle:
        xor     edi, edi
        mov     esi, 1
        mov     eax, SYS_WAIT_EVENT
        syscall
        ret
paint:
        call    clear_canvas
        mov     edi, 12
        mov     esi, 24
        mov     edx, COLOR_TITLE
        mov     rcx, rbx
        call    draw_text
        jmp     present_canvas

ready     db 'Listening on 9090', 0
accepted  db 'Accepted and closed listener', 0
passed    db 'TCP server passed', 0
failed    db 'TCP server probe failed', 0
reply     db 'world'
include '../../user/common/canvas.inc'
