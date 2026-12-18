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
input  rb 128*1024+1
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
        mov     r10,r12
        mov     edi,SYSTEM_NET_STREAM_TTL
        mov     esi,42
        call    system
        cmp     rax,42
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
        mov     r10,r13
        mov     edi,SYSTEM_NET_STREAM_TTL
        xor     esi,esi
        call    system
        cmp     rax,42
        jne     fail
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
        ; The original kernel clamps a large requested backlog to 20.
        mov     edi,SYSTEM_NET_TCP_LISTEN
        mov     esi,9091
        mov     edx,100
        call    system
        test    rax,rax
        jle     fail
        mov     r12,rax
        lea     rbx,[passed]
        call    paint
.wait_child:
        call    idle
        call    accept
        cmp     rax,NET_TCP_AGAIN
        je      .wait_child
        test    rax,rax
        jle     fail
        cmp     r8d,32100
        jne     fail
        mov     r13,rax
        mov     edi,SYSTEM_NET_STREAM_CLOSE
        mov     r10,r12
        call    system
        test    rax,rax
        jnz     fail
        ; Only the accepted stream should remain after retiring 19 SYNs.
        mov     edi,SYSTEM_SOCKET_SNAPSHOT
        xor     esi,esi
        xor     edx,edx
        call    system
        cmp     rax,1
        jne     fail
        ; Fill the send ring with a non-page-periodic pattern. A short
        ; write must leave the extra byte unqueued until space opens.
        lea     rdi,[input]
        xor     eax,eax
        mov     ecx,128*1024
.pattern:
        stosb
        inc     eax
        cmp     eax,251
        jb      .next
        xor     eax,eax
.next:
        loop    .pattern
        mov     edi,SYSTEM_NET_STREAM_SEND
        lea     rsi,[input]
        mov     edx,128*1024+1
        mov     r10,r13
        call    system
        cmp     rax,128*1024
        jne     fail
        ; The peer withholds its ACK until all 128 KiB are queued. This
        ; second send gates reads without relying on guest or host timing.
        mov     byte [input],0xa5
.gate:
        mov     edi,SYSTEM_NET_STREAM_SEND
        lea     rsi,[input]
        mov     edx,1
        mov     r10,r13
        call    system
        cmp     rax,NET_TCP_AGAIN
        jne     .sent
        call    idle
        jmp     .gate
.sent:
        cmp     rax,1
        jne     fail
        mov     edi,SYSTEM_NET_STREAM_PEEK
        mov     r10,r13
        call    system
        cmp     rax,128*1024
        jne     fail
        xor     ebp,ebp
.bulk:
        mov     edi,SYSTEM_NET_STREAM_RECV
        mov     r10,r13
        lea     rsi,[input]
        mov     edx,777
        call    system
        cmp     rax,NET_TCP_AGAIN
        je      .idle_read
        test    rax,rax
        js      fail
        jz      .finish
        mov     ecx,eax
        lea     rsi,[input]
.verify:
        lodsb
        cmp     al,bpl
        jne     fail
        inc     ebp
        loop    .verify
        jmp     .bulk
.idle_read:
        call    idle
        jmp     .bulk
.finish:
        mov     edi,SYSTEM_NET_STREAM_PEEK
        mov     r10,r13
        call    system
        test    rax,rax
        jnz     fail
        cmp     ebp,144000
        jne     fail
        mov     edi,SYSTEM_NET_STREAM_CLOSE
        mov     r10,r13
        call    system
        test    rax,rax
        jnz     fail
        lea     rbx,[bulk_pass]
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
bulk_pass db 'TCP ring passed',0
failed    db 'TCP server probe failed', 0
reply     db 'world'
include '../../user/common/canvas.inc'
