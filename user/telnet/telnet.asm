; SPDX-License-Identifier: GPL-2.0-only
; Native Telnet client. Interactive prompt and console geometry follow
; programs/network/telnet. All socket and keyboard operations are nonblocking.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
COLS = 80
ROWS = 25
WINDOW_CLIENT_WIDTH = COLS*8
WINDOW_CLIENT_HEIGHT = ROWS*16
include '../common/window.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/network.inc'
DNS_HEADER = 12
REPLY_LIMIT = 1
PROMPT = 0
RESOLVING = 1
CONNECTING = 2
ONLINE = 3
TX_CAP = 8192
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
cells rw COLS*ROWS
attr db 1
esc_state db 1
arg_count db 1
csi_args rd 8
cursor_x rd 1
cursor_y rd 1
dirty db 1
phase db 1
parser db 1
negotiation db 1
remote_options rd 1
local_options rd 1
hostname rb 260
input_len rd 1
port rd 1
ip rd 1
ip_text rb 16
deadline rq 1
config rb NET_CONFIG_SIZE
query rb 272
query_length rd 1
answer rb NET_UDP_PAYLOAD
addresses rd 1
reply_count rd 1
incoming rb 1024
outgoing rb TX_CAP
tx_count rd 1
end virtual

start:
        cld
        mov     r12,rdi
        set_native_caption caption
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,192 or (144 shl 16)
        xor     r10d,r10d
        syscall
        call    clear_screen
        cmp     byte [r12],0
        je      .welcome
        lea     rdi,[hostname]
        mov     rsi,r12
        mov     ecx,253
.copy:
        lodsb
        stosb
        test    al,al
        jz      dial
        loop    .copy
        jmp     invalid_host
.welcome:
        lea     rsi,[welcome]
        call    write_text
prompt:
        mov     byte [phase],PROMPT
        mov     dword [input_len],0
        mov     byte [hostname],0
        lea     rsi,[prompt_text]
        call    write_text
event_loop:
        cmp     byte [dirty],0
        je      .wait
        call    paint
.wait:
        mov     edi,EVENT_KEY
        mov     rsi,EVENT_FOREVER
        cmp     byte [phase],PROMPT
        je      .sleep
        mov     esi,2
        ; Backpressure stops keyboard consumption until the stream can drain.
        cmp     dword [tx_count],TX_CAP-16
        jb      .sleep
        xor     edi,edi
.sleep:
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    eax,EVENT_KEY
        jz      pump
        mov     eax,SYS_READ_KEY
        syscall
        test    dl,0x80
        jnz     pump
        cmp     byte [phase],PROMPT
        jne     session_key
        cmp     dl,1
        je      quit
        cmp     dl,0x1c
        je      .enter
        mov     ecx,[input_len]
        cmp     dl,0x0e
        je      .back
        cmp     al,32
        jb      event_loop
        cmp     al,126
        ja      event_loop
        cmp     ecx,253
        jae     event_loop
        lea     rdi,[hostname]
        mov     [rdi+rcx],al
        inc     dword [input_len]
        mov     byte [rdi+rcx+1],0
        call    put_char
        jmp     event_loop
.back:
        test    ecx,ecx
        jz      event_loop
        dec     ecx
        mov     [input_len],ecx
        lea     rdi,[hostname]
        mov     byte [rdi+rcx],0
        call    erase_char
        jmp     event_loop
.enter:
        mov     al,10
        call    put_char
        cmp     dword [input_len],0
        jne     dial
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
session_key:
        cmp     byte [phase],ONLINE
        je      .send
        cmp     dl,1
        jne     pump
        jmp     disconnected
.send:
        mov     r14d,edx
        mov     r15d,eax
        mov     edi,SYSTEM_INPUT_ACTIVITY
        call    system_call
        test    dl,4                    ; Ctrl-letter and local Ctrl-] escape
        mov     eax,r15d
        mov     edx,r14d
        jz      .plain
        cmp     dl,0x1b
        je      disconnected
        and     al,0xdf
        cmp     al,'A'
        jb      pump
        cmp     al,'Z'
        ja      pump
        and     al,31
        jmp     .queue
.plain:
        cmp     edx,0x1c
        jne     .special
        mov     al,13
        call    queue_byte
        mov     al,10
        jmp     .echo
.special:
        cmp     edx,0x0e
        je      .backspace
        cmp     edx,1
        je      .escape
        cmp     edx,0x148
        je      .up
        cmp     edx,0x150
        je      .down
        cmp     edx,0x14d
        je      .right
        cmp     edx,0x14b
        je      .left
        test    al,al
        jz      pump
        jmp     .echo
.up:
        mov     cl,'A'
        jmp     .arrow
.down:
        mov     cl,'B'
        jmp     .arrow
.right:
        mov     cl,'C'
        jmp     .arrow
.left:
        mov     cl,'D'
.arrow:
        mov     al,27
        call    queue_byte
        mov     al,'['
        call    queue_byte
        mov     al,cl
        jmp     .queue
.backspace:
        mov     al,8
.echo:
        test    byte [remote_options],2
        jnz     .queue
        push    rax
        call    put_char
        pop     rax
        jmp     .queue
.escape:
        mov     al,27
.queue:
        call    queue_byte
pump:
        movzx   eax,byte [phase]
        test    eax,eax
        jz      event_loop
        cmp     eax,ONLINE
        je      pump_online
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        cmp     byte [phase],RESOLVING
        jne     .tcp
        cmp     rdx,[deadline]
        jae     dns_error
        mov     edi,SYSTEM_NET_UDP_RECV
        lea     rsi,[answer]
        mov     edx,NET_UDP_PAYLOAD
        call    system_call
        cmp     rax,NET_UDP_AGAIN
        je      event_loop
        test    rax,rax
        js      dns_error
        cmp     edx,dword [config+NET_CFG_DNS]
        jne     event_loop
        cmp     r8d,53
        jne     event_loop
        call    read_answer
        jc      event_loop
        cmp     eax,DNS_RESOLVED
        jne     dns_error
        mov     edi,SYSTEM_NET_UDP_CLOSE
        call    system_call
        mov     eax,[addresses]
        jmp     connect_ip
.tcp:
        cmp     rdx,[deadline]
        jae     socket_error
        mov     edi,SYSTEM_NET_TCP_STATUS
        call    system_call
        test    rax,rax
        js      socket_error
        jz      event_loop
        call    clear_screen
        mov     byte [phase],ONLINE
pump_online:
        mov     edx,[tx_count]
        test    edx,edx
        jz      .recv
        mov     edi,SYSTEM_NET_TCP_SEND
        lea     rsi,[outgoing]
        call    system_call
        cmp     rax,NET_TCP_AGAIN
        je      .recv
        test    rax,rax
        jle     socket_error
        sub     [tx_count],eax
        mov     ecx,[tx_count]
        lea     rdi,[outgoing]
        lea     rsi,[rdi+rax]
        rep movsb
.recv:
        ; A refused option can produce three reply bytes. Reserve enough
        ; space before consuming this chunk, even across packet boundaries.
        cmp     dword [tx_count],TX_CAP-1026
        ja      event_loop
        mov     edi,SYSTEM_NET_TCP_RECV
        lea     rsi,[incoming]
        mov     edx,1024
        call    system_call
        cmp     rax,NET_TCP_AGAIN
        je      event_loop
        test    rax,rax
        js      socket_error
        jz      disconnected
        lea     r12,[incoming]
        lea     r13,[r12+rax]
.byte:
        mov     al,[r12]
        call    telnet_byte
        inc     r12
        cmp     r12,r13
        jb      .byte
        jmp     event_loop

dial:
        mov     dword [port],23
        lea     rsi,[hostname]
.host:
        lodsb
        cmp     al,':'
        je      .port
        cmp     al,' '
        ja      .host
        mov     byte [rsi-1],0
        jmp     .resolve
.port:
        mov     byte [rsi-1],0
        xor     edx,edx
.digit:
        lodsb
        cmp     al,' '
        jbe     .end
        sub     al,'0'
        cmp     al,9
        ja      invalid_host
        movzx   eax,al
        imul    edx,10
        add     edx,eax
        cmp     edx,65535
        ja      invalid_host
        jmp     .digit
.end:
        test    edx,edx
        jz      invalid_host
        mov     [port],edx
.resolve:
        cmp     byte [hostname],0
        je      invalid_host
        lea     rsi,[hostname]
        call    parse_ipv4_text
        jnc     connect_ip
        call    build_query
        jc      invalid_host
        mov     edi,SYSTEM_NET_CONFIG
        lea     rsi,[config]
        call    system_call
        test    rax,rax
        js      dns_error
        mov     edi,SYSTEM_NET_UDP_OPEN
        xor     esi,esi
        call    system_call
        test    rax,rax
        js      dns_error
        mov     byte [phase],RESOLVING
        mov     ebx,eax
        call    set_deadline
        xor     ebx,edx
        mov     word [query],bx
        mov     edi,SYSTEM_NET_UDP_SEND
        lea     rsi,[query]
        mov     edx,[query_length]
        mov     r8d,53
        mov     r10d,dword [config+NET_CFG_DNS]
        call    system_call
        test    rax,rax
        js      dns_error
        jmp     event_loop
connect_ip:
        mov     [ip],eax
        call    clear_screen
        lea     rsi,[connecting]
        call    write_text
        lea     rsi,[hostname]
        call    write_text
        lea     rsi,[paren]
        call    write_text
        lea     rsi,[ip]
        lea     rdi,[ip_text]
        call    format_ipv4_text
        lea     rsi,[ip_text]
        call    write_text
        lea     rsi,[paren_end]
        call    write_text
        mov     edi,SYSTEM_NET_TCP_CONNECT
        mov     esi,[ip]
        mov     edx,[port]
        call    system_call
        test    rax,rax
        js      socket_error
        mov     byte [phase],CONNECTING
        mov     byte [parser],0
        mov     dword [tx_count],0
        mov     dword [local_options],0
        mov     dword [remote_options],0
        call    set_deadline
        jmp     event_loop

set_deadline:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        lea     rax,[rdx+1000]
        mov     [deadline],rax
        ret
invalid_host:
        lea     rsi,[bad_host]
        jmp     report
dns_error:
        lea     rsi,[bad_dns]
        jmp     report
socket_error:
        lea     rsi,[bad_socket]
        jmp     report
disconnected:
        lea     rsi,[closed]
report:
        call    write_text
        mov     edi,SYSTEM_NET_UDP_CLOSE
        call    system_call
        mov     edi,SYSTEM_NET_TCP_CLOSE
        call    system_call
        jmp     prompt
system_call:
        mov     eax,SYS_SYSTEM
        syscall
        ret
queue_byte:
        mov     edx,[tx_count]
        lea     rsi,[outgoing]
        mov     [rsi+rdx],al
        inc     dword [tx_count]
        ret

include 'protocol.inc'
include 'display.inc'
include '../common/parse-ipv4.inc'
include '../common/ipv4-text.inc'
include '../common/dns-query.inc'

caption db 'Telnet'
.end:
welcome db 'Telnet for KolibriOS',10,10,'Please enter URL of telnet server (host:port)',10,10
        db 'fun stuff:',10,'telehack.com            - arpanet simulator',10
        db 'towel.blinkenlights.nl  - ASCII Star Wars',10,'nyancat.dakko.us        - Nyan cat',10,10,0
prompt_text db '> ',0
connecting db 'Connecting to ',0
paren db ' (',0
paren_end db ')',10,0
bad_host db 'Invalid hostname.',10,10,0
bad_dns db 'Name resolution failed.',10,10,0
bad_socket db 'Could not open socket.',10,10,0
closed db 10,'Remote host closed the connection.',10,10,0
