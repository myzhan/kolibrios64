; SPDX-License-Identifier: GPL-2.0-only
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
SERVER_PORT = 23
include 'window.inc'
include 'events.inc'
include 'system.inc'
include 'screen.inc'
include 'network.inc'
TEXT_CP866 = 1

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
lines           rb ROWS * LINE_BYTES
row             rd 1
column          rd 1
pending_paint   db 1
if SERVER_TCP
listener        rq 1
stream          rq 1
greeting_offset rq 1
else
socket_open     db 1
end if
if SERVER_TCP
buffer          rb NET_UDP_PAYLOAD
else
buffer          rb 65536       ; original udpserv BUFFERSIZE
end if
BUFFER_BYTES = $ - buffer
end virtual

start:
        cld
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W + (CLIENT_H shl 16)
        mov     edx, CLIENT_X + (CLIENT_Y shl 16)
        xor     r10d, r10d
        call    system_call
        lea     rsi, [opening]
        mov     ecx, opening.end - opening
        call    append_text
        mov     esi, SERVER_PORT
if SERVER_TCP
        mov     edi, SYSTEM_NET_TCP_LISTEN
        mov     edx, 1
        call    system_call
        test    rax, rax
        js      open_failed
        mov     [listener], rax
else
        mov     edi, SYSTEM_NET_UDP_OPEN
        call    system_call
        test    rax, rax
        js      open_failed
        mov     byte [socket_open], 1
end if
        lea     rsi, [listening]
        mov     ecx, listening.end - listening
        call    append_text
.loop:
        call    paint_if_dirty
        mov     rsi, EVENT_FOREVER
if SERVER_TCP
        mov     edi, EVENT_KEY or EVENT_STREAM_READ
        mov     r9, [stream]
        test    r9, r9
        jnz     .watch_stream
        mov     r9, [listener]
        jmp     .watch
.watch_stream:
        cmp     qword [greeting_offset], greeting.end - greeting
        jae     .watch
        or      edi, EVENT_STREAM_WRITE
.watch:
else
        mov     edi, EVENT_KEY or EVENT_DGRAM_READ
        xor     r8d, r8d
end if
        call    wait_key
        cmp     edx, 1                  ; Esc
        je      exit_server
if SERVER_TCP
        mov     r10, [stream]
        test    r10, r10
        jnz     .connected
        mov     r10, [listener]
        mov     edi, SYSTEM_NET_TCP_ACCEPT
        call    system_call
        cmp     rax, NET_TCP_AGAIN
        je      .loop
        test    rax, rax
        js      receive_failed
        mov     [stream], rax
        jmp     .loop
.connected:
        mov     rcx, [greeting_offset]
        mov     edx, greeting.end - greeting
        sub     rdx, rcx
        jz      .receive
        lea     rsi, [greeting]
        add     rsi, rcx
        mov     edi, SYSTEM_NET_STREAM_SEND
        call    system_call
        cmp     rax, NET_TCP_AGAIN
        je      .receive
        test    rax, rax
        js      receive_failed
        add     [greeting_offset], rax
.receive:
        mov     r10, [stream]
        mov     edi, SYSTEM_NET_STREAM_RECV
else
        mov     edi, SYSTEM_NET_UDP_RECV
end if
        lea     rsi, [buffer]
        mov     edx, BUFFER_BYTES
        call    system_call
        cmp     rax, NET_UDP_AGAIN
        je      .loop
        test    rax, rax
        js      receive_failed
if SERVER_TCP
        jz      peer_closed
end if
        lea     rsi, [buffer]
        mov     ecx, eax
        call    append_text
if SERVER_TCP = 0
        cmp     dword [column], 0
        je      .loop
        call    newline
end if
        jmp     .loop

open_failed:
        lea     rsi, [bind_error]
        mov     ecx, bind_error.end - bind_error
        jmp     finish
receive_failed:
        lea     rsi, [receive_error]
        mov     ecx, receive_error.end - receive_error
        jmp     finish
if SERVER_TCP
peer_closed:
        lea     rsi, [disconnected]
        mov     ecx, disconnected.end - disconnected
end if
finish:
        call    append_text
        call    close_sockets
        call    paint_if_dirty
.wait:
        mov     rsi, EVENT_FOREVER
        mov     edi, EVENT_KEY
        call    wait_key
        cmp     edx, 1
        je      exit_server
        cmp     edx, 0x1c               ; Enter
        jne     .wait
exit_server:
        call    close_sockets
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

; Closing explicit handles also permits a new instance while the final
; message is displayed. Process exit covers the window-manager close button.
close_sockets:
if SERVER_TCP
        xor     r10d, r10d
        xchg    r10, [stream]
        call    .close
        xor     r10d, r10d
        xchg    r10, [listener]
.close:
        test    r10, r10
        jz      .done
        mov     edi, SYSTEM_NET_STREAM_CLOSE
        jmp     system_call
else
        cmp     byte [socket_open], 0
        je      .done
        mov     byte [socket_open], 0
        mov     edi, SYSTEM_NET_UDP_CLOSE
        jmp     system_call
end if
.done:
        ret

wait_key:
        mov     eax, SYS_WAIT_EVENT
        syscall
        xor     edx, edx
        test    eax, EVENT_KEY
        jz      .done
        mov     eax, SYS_READ_KEY
        syscall
.done:
        ret

system_call:
        mov     eax, SYS_SYSTEM
        syscall
        ret

; The console only interprets CR and LF. Remote control bytes cannot
; trigger actions or insert terminal escape sequences.
append_text:
        mov     byte [pending_paint], 1
.next:
        test    ecx, ecx
        jz      .done
        lodsb
        dec     ecx
        cmp     al, 13
        je      .carriage
        cmp     al, 10
        je      .line
        cmp     al, 32
        jae     .print
        mov     al, '.'
.print:
        cmp     dword [column], COLUMNS
        jb      .store
        call    newline
.store:
        imul    edx, [row], LINE_BYTES
        mov     r8d, [column]
        lea     rdi, [lines]
        add     rdi, rdx
        mov     [rdi + r8], al
        inc     dword [column]
        jmp     .next
.carriage:
        mov     dword [column], 0
        jmp     .next
.line:
        call    newline
        jmp     .next
.done:
        ret

newline:
        mov     dword [column], 0
        cmp     dword [row], ROWS - 1
        jae     .scroll
        inc     dword [row]
        ret
.scroll:
        push    rax
        push    rcx
        push    rsi
        lea     rdi, [lines]
        lea     rsi, [rdi + LINE_BYTES]
        mov     ecx, (ROWS - 1) * LINE_BYTES
        rep     movsb
        mov     ecx, LINE_BYTES
        xor     eax, eax
        rep     stosb
        pop     rsi
        pop     rcx
        pop     rax
        ret

paint_if_dirty:
        cmp     byte [pending_paint], 0
        je      .done
        mov     byte [pending_paint], 0
        lea     rdi, [frame]
        mov     ecx, CLIENT_W * CLIENT_H
        xor     eax, eax
        rep     stosd
        xor     ebx, ebx
.line:
        imul    eax, ebx, LINE_BYTES
        lea     rcx, [lines]
        add     rcx, rax
        xor     edi, edi
        mov     esi, ebx
        shl     esi, 4
        mov     edx, 0xAAAAAA
        call    draw_text
        inc     ebx
        cmp     ebx, ROWS
        jb      .line
        jmp     present_canvas
.done:
        ret

include 'canvas.inc'

if SERVER_TCP
caption db 'TCP stream server demo'
.end:
listening db 'Listening for incoming TCP connections on port 23.', 10
.end:
greeting db 'Hello world!', 0
.end:
disconnected db 10, 'Peer closed the connection.', 10
.end:
else
caption db 'UDP stream server demo'
.end:
listening db 'Listening for incoming UDP datagrams on port 23.', 10
.end:
end if
opening db 'Opening socket', 10
.end:
bind_error db 'Could not open port 23.', 10
.end:
receive_error db 10, 'Socket receive failed.', 10
.end:
