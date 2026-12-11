; Native network status for the KolibriOS64 Ethernet stack.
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

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
info        rb NET_INFO_SIZE
previous    rb NET_INFO_SIZE
mac_text    rb 18
ipv4_text   rb 16
number      rb 21
first       db 1
end virtual

start:
        cld
        mov     byte [first], 1
.read:
        lea     rsi, [info]
        mov     edi, SYSTEM_NET_INFO
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jnz     .wait
        cmp     byte [first], 0
        jne     .update
        lea     rsi, [info]
        lea     rdi, [previous]
        mov     ecx, NET_INFO_SIZE / 8
        repe cmpsq
        je      .wait
.update:
        lea     rsi, [info]
        lea     rdi, [previous]
        mov     ecx, NET_INFO_SIZE / 8
        rep movsq
        mov     byte [first], 0
        call    paint_status
.wait:
        mov     edi, EVENT_KEY
        mov     esi, EVENT_TICKS_PER_SECOND
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .read
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        jne     .read
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint_status:
        call    clear_canvas
        canvas_text 24, 16, COLOR_TITLE, heading
        test    byte [info + NET_INFO_FLAGS], NET_FLAG_READY
        jz      .disconnected
        mov     eax, dword [info + NET_INFO_DRIVER]
        call    net_device_name
        mov     edi, 24
        mov     esi, 47
        mov     edx, COLOR_TEXT
        call    draw_text
        test    byte [info + NET_INFO_FLAGS], NET_FLAG_LINK_DOWN
        jz      .address
        canvas_text 205, 47, COLOR_MUTED, no_link
.address:
        call    format_mac
        lea     rsi, [info + NET_INFO_IPV4]
        lea     rdi, [ipv4_text]
        call    format_ipv4_text
        canvas_text 24, 84, COLOR_MUTED, mac_label
        canvas_text 205, 84, COLOR_TEXT, mac_text
        canvas_text 24, 112, COLOR_MUTED, ipv4_label
        canvas_text 205, 112, COLOR_TEXT, ipv4_text
        mov     rax, qword [info + NET_INFO_RX]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 24, 148, COLOR_MUTED, rx_label
        canvas_text 205, 148, COLOR_TEXT, number
        mov     rax, qword [info + NET_INFO_TX]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 24, 176, COLOR_MUTED, tx_label
        canvas_text 205, 176, COLOR_TEXT, number
        jmp     present_canvas
.disconnected:
        canvas_text 24, 47, COLOR_TEXT, no_device
        jmp     present_canvas

format_mac:
        lea     rsi, [info + NET_INFO_MAC]
        lea     rdi, [mac_text]
        lea     r8, [digits]
        mov     ecx, 6
.next:
        movzx   eax, byte [rsi]
        inc     rsi
        mov     edx, eax
        shr     eax, 4
        and     edx, 15
        mov     al, [r8 + rax]
        stosb
        mov     al, [r8 + rdx]
        stosb
        dec     ecx
        jz      .done
        mov     al, ':'
        stosb
        jmp     .next
.done:
        mov     byte [rdi], 0
        ret

heading      db 'Network status', 0
include '../common/net-device.inc'
no_device    db 'No supported network device is connected.', 0
no_link      db 'Link down', 0
mac_label    db 'MAC address', 0
ipv4_label   db 'IPv4 address', 0
rx_label     db 'Received frames', 0
tx_label     db 'Transmitted frames', 0
digits       db '0123456789ABCDEF'
include '../common/ipv4-text.inc'
include '../common/canvas.inc'
