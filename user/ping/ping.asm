; Native KolibriOS Ping utility.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/network.inc'
include '../common/console.inc'

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
address     rb 16
elapsed     rb 21
input_size  rd 1
message     rq 1
pending     db 1
show_time   db 1
hostname    rb 254
query       rb 272
answer      rb NET_UDP_PAYLOAD
config      rb NET_CONFIG_SIZE
addresses   rd 1
reply_count rd 1
query_length rd 1
align 16
ping_bss = $
end virtual

start:
        cld
        and     rsp, -16
        mov     rbx, rdi
        cmp     byte [rbx], 0
        jne     .console
        mov     edi, CONSOLE_INFO
        mov     eax, SYS_CONSOLE
        syscall
        cmp     eax, CONSOLE_ATTACHED
        jne     .window
.console:
        mov     rdi, rbx
        call    ping_main
        mov     edi, eax
        mov     eax, SYS_EXIT
        syscall
        ud2
.window:
        lea     rsi, [default_address]
        lea     rdi, [address]
        mov     ecx, default_address_end - default_address
        rep movsb
        mov     dword [input_size], default_address_end - default_address - 1
        lea     rax, [ready]
        mov     [message], rax
.paint:
        call    paint_ping
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [pending], 0
        je      .sleep
        mov     esi, EVENT_TICKS_PER_SECOND / 10
.sleep:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .pointer
        call    get_result
        jmp     .paint
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        shr     eax, 16
        cmp     eax, 57
        jb      .wait
        cmp     eax, 91
        jae     .wait
        sub     ecx, 252
        cmp     ecx, 118
        jae     .wait
        jmp     .ping
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x1c
        je      .ping
        cmp     byte [pending], 0
        jne     .wait
        mov     ecx, [input_size]
        cmp     edx, 0x153
        je      .clear
        cmp     edx, 0x0e
        je      .backspace
        cmp     ecx, 15
        jae     .wait
        cmp     al, '.'
        je      .append
        cmp     al, '0'
        jb      .wait
        cmp     al, '9'
        ja      .wait
.append:
        lea     rdx, [address]
        mov     [rdx + rcx], al
        inc     ecx
        jmp     .edited
.backspace:
        test    ecx, ecx
        jz      .wait
        dec     ecx
        jmp     .edited
.clear:
        xor     ecx, ecx
.edited:
        lea     rdx, [address]
        mov     byte [rdx + rcx], 0
        mov     [input_size], ecx
        mov     byte [show_time], 0
        lea     rax, [ready]
        mov     [message], rax
        jmp     .paint
.ping:
        cmp     byte [pending], 0
        jne     .wait
        mov     byte [show_time], 0
        lea     rsi, [address]
        call    parse_ipv4_text
        jc      .invalid
        mov     esi, eax
        mov     edi, SYSTEM_NET_PING
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jz      .started
        cmp     eax, -7
        je      .unavailable
        cmp     eax, -1
        je      .invalid
        lea     rax, [busy]
        jmp     .status
.started:
        mov     byte [pending], 1
        lea     rax, [waiting]
        jmp     .status
.invalid:
        lea     rax, [bad_address]
        jmp     .status
.unavailable:
        lea     rax, [no_device]
.status:
        mov     [message], rax
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

get_result:
        cmp     byte [pending], 0
        je      .out
        mov     edi, SYSTEM_NET_RESULT
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, NET_PING_PENDING
        je      .out
        mov     byte [pending], 0
        cmp     eax, NET_PING_REPLY
        jne     .timeout
        lea     rdi, [elapsed]
        imul    rax, rdx, 1000 / EVENT_TICKS_PER_SECOND
        call    format_decimal
        mov     byte [show_time], 1
        lea     rax, [reply]
        jmp     .status
.timeout:
        lea     rax, [timed_out]
.status:
        mov     [message], rax
.out:
        ret

paint_ping:
        call    clear_canvas
        canvas_text 24, 16, COLOR_TITLE, heading
        canvas_box 24, 57, 209, 34, COLOR_PANEL
        canvas_text 36, 65, COLOR_TEXT, address
        canvas_box 252, 57, 118, 34, COLOR_SELECTED
        canvas_text 270, 65, COLOR_TEXT, heading
        mov     edi, 24
        mov     esi, 121
        mov     edx, COLOR_TITLE
        mov     rcx, [message]
        call    draw_text
        cmp     byte [show_time], 0
        je      .present
        canvas_text 137, 121, COLOR_TEXT, elapsed
        canvas_text 210, 121, COLOR_MUTED, milliseconds
.present:
        jmp     present_canvas

heading         db 'Ping', 0
ready           db 'Enter sends an IPv4 echo request.', 0
waiting         db 'Waiting for a reply...', 0
reply           db 'Echo reply:', 0
timed_out       db 'Request timed out.', 0
milliseconds    db 'ms', 0
busy            db 'Another ping is pending.', 0
bad_address     db 'Enter a valid unicast IPv4 address.', 0
no_device       db 'No supported network device is connected.', 0
default_address db '10.0.2.2', 0
default_address_end:
; SysV: IPv4, data length, TTL, timeout in hundredths.
echo_start:
        mov     r10, rcx
        mov     r8, rdx
        mov     rdx, rsi
        mov     rsi, rdi
        mov     edi, SYSTEM_NET_ECHO
        jmp     system

DNS_HEADER = 12
REPLY_LIMIT = 1
include '../common/net-console.inc'
include '../common/dns-resolve.inc'
include 'core.inc'
include '../common/canvas.inc'
