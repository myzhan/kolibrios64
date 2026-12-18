; Native KolibriOS DNS lookup for IPv4 host addresses.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/network.inc'

NAME_LIMIT = 253
DNS_HEADER = 12
DNS_PORT = 53
REPLY_LIMIT = 6

virtual at 0x100600000
frame        rd CLIENT_W * CLIENT_H
config       rb NET_CONFIG_SIZE
resolver     rb 16
server_ipv4  rd 1
hostname     rb NAME_LIMIT + 1
name_view    rb 73
query        rb DNS_HEADER + 255 + 4
answer       rb NET_UDP_MAX
addresses    rd REPLY_LIMIT
ip_text      rb 16
deadline     rq 1
message      rq 1
input_length rd 1
query_length rd 1
reply_count  rd 1
pending      db 1
end virtual

start:
        cld
        call    load_config
        lea     rax, [ready]
        mov     [message], rax
.paint:
        call    paint_lookup
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [pending], 0
        je      .sleep
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     rsi, [deadline]
        sub     rsi, rdx
        jbe     .reply
        mov     edi, EVENT_MASK or EVENT_DGRAM_READ
        xor     r8d, r8d
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .pointer
.reply:
        call    check_reply
        jmp     .paint
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        shr     eax, 16
        sub     eax, 94
        cmp     eax, 32
        jae     .wait
        sub     ecx, 488
        cmp     ecx, 128
        jae     .wait
        jmp     .lookup
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x1c
        je      .lookup
        cmp     byte [pending], 0
        jne     .wait
        mov     ecx, [input_length]
        cmp     edx, 0x153
        je      .clear
        cmp     edx, 0x0e
        je      .backspace
        cmp     ecx, NAME_LIMIT
        jae     .wait
        mov     dl, al
        or      al, 0x20
        sub     al, 'a'
        cmp     al, 25
        ja      .non_letter
        add     al, 'a'
        jmp     .put
.non_letter:
        mov     al, dl
        cmp     al, '.'
        je      .put
        cmp     al, '-'
        je      .put
        sub     dl, '0'
        cmp     dl, 9
        ja      .wait
.put:
        lea     rdx, [hostname]
        mov     [rdx + rcx], al
        inc     ecx
        jmp     .edit
.backspace:
        test    ecx, ecx
        jz      .wait
        dec     ecx
        jmp     .edit
.clear:
        xor     ecx, ecx
.edit:
        lea     rdx, [hostname]
        mov     byte [rdx + rcx], 0
        mov     [input_length], ecx
        mov     dword [reply_count], 0
        lea     rax, [ready]
        jmp     .status
.lookup:
        cmp     byte [pending], 0
        jne     .wait
        mov     dword [reply_count], 0
        call    build_query
        jc      .bad_name
        call    load_config
        cmp     dword [server_ipv4], 0
        je      .unavailable
        mov     edi, SYSTEM_NET_UDP_OPEN
        xor     esi, esi
        call    system_call
        test    rax, rax
        js      .unavailable
        mov     ebx, eax
        mov     edi, SYSTEM_NET_DGRAM_CONNECT
        xor     r9d, r9d
        mov     r10d, [server_ipv4]
        mov     r8d, DNS_PORT
        call    system_call
        test    rax, rax
        js      .close_error
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        lea     rax, [rdx + 4 * EVENT_TICKS_PER_SECOND]
        mov     [deadline], rax
        xor     ebx, edx
        mov     word [query], bx
        mov     edi, SYSTEM_NET_UDP_SEND
        lea     rsi, [query]
        mov     edx, [query_length]
        xor     r10d, r10d
        xor     r8d, r8d
        call    system_call
        test    rax, rax
        js      .close_error
        mov     byte [pending], 1
        lea     rax, [waiting]
        jmp     .status
.close_error:
        mov     edi, SYSTEM_NET_UDP_CLOSE
        call    system_call
.unavailable:
        lea     rax, [no_device]
        jmp     .status
.bad_name:
        lea     rax, [invalid_name]
.status:
        mov     [message], rax
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

load_config:
        mov     edi, SYSTEM_NET_CONFIG
        lea     rsi, [config]
        call    system_call
        mov     eax, dword [config + NET_CFG_DNS]
        mov     [server_ipv4], eax
        lea     rsi, [config + NET_CFG_DNS]
        lea     rdi, [resolver]
        jmp     format_ipv4_text

system_call:
        mov     eax, SYS_SYSTEM
        syscall
        ret

check_reply:
        mov     edi, SYSTEM_NET_UDP_RECV
        lea     rsi, [answer]
        mov     edx, NET_UDP_MAX
        call    system_call
        test    rax, rax
        js      .poll_deadline
        cmp     edx, [server_ipv4]
        jne     .poll_deadline
        cmp     r8d, DNS_PORT
        jne     .poll_deadline
        call    read_answer
        jc      .poll_deadline
        lea     rdx, [dns_messages]
        mov     rax, [rdx + rax * 8]
        mov     [message], rax
        jmp     .close
.poll_deadline:
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rdx, [deadline]
        jb      .out
        lea     rax, [timed_out]
        mov     [message], rax
.close:
        mov     edi, SYSTEM_NET_UDP_CLOSE
        call    system_call
        mov     byte [pending], 0
.out:
        ret

include '../common/dns-query.inc'

paint_lookup:
        call    clear_canvas
        canvas_text 24, 16, COLOR_TITLE, heading
        canvas_text 24, 38, COLOR_MUTED, resolver_label
        canvas_text 122, 38, COLOR_TEXT, resolver
        canvas_box 24, 58, 592, 34, COLOR_PANEL
        mov     eax, [input_length]
        sub     eax, 72
        jnc     .input_offset
        xor     eax, eax
.input_offset:
        lea     rsi, [hostname]
        add     rsi, rax
        lea     rdi, [name_view]
        mov     ecx, 72
        call    copy_bounded_text
        canvas_text 33, 66, COLOR_TEXT, name_view
        canvas_box 488, 94, 128, 32, COLOR_SELECTED
        canvas_text 510, 102, COLOR_TEXT, go_button
        mov     edi, 24
        mov     esi, 130
        mov     edx, COLOR_TITLE
        mov     rcx, [message]
        call    draw_text
        xor     ebx, ebx
        mov     r13d, 157
.each:
        cmp     ebx, [reply_count]
        jae     .present
        lea     rsi, [addresses]
        lea     rsi, [rsi + rbx * 4]
        lea     rdi, [ip_text]
        call    format_ipv4_text
        canvas_text 28, r13d, COLOR_TEXT, ip_text
        add     r13d, 22
        inc     ebx
        jmp     .each
.present:
        jmp     present_canvas

heading       db 'DNS lookup', 0
resolver_label db 'DNS server', 0
go_button     db 'Lookup', 0
ready         db 'Enter a host name and press Enter.', 0
waiting       db 'Waiting for the DNS server...', 0
resolved      db 'IPv4 addresses', 0
no_answers    db 'No IPv4 address was returned.', 0
timed_out     db 'DNS query timed out.', 0
invalid_name  db 'Enter a valid DNS host name.', 0
not_found     db 'Host name not found.', 0
server_error  db 'The DNS server refused or failed the query.', 0
too_long      db 'The server response was truncated.', 0
no_device     db 'Could not start the DNS query.', 0
include '../common/ipv4-text.inc'
include '../common/fileio.inc'
include '../common/canvas.inc'

align 8
dns_messages dq resolved, no_answers, not_found, server_error, too_long
