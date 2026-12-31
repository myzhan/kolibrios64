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
include '../common/console.inc'
include '../common/process.inc'

SAMPLE_PERIOD = EVENT_TICKS_PER_SECOND / 2

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
interfaces  rb NET_IF_SIZE * NET_IF_CAPACITY
previous    rb NET_IF_SIZE * NET_IF_CAPACITY
samples     rb NET_IF_SIZE * NET_IF_CAPACITY
rates       rq NET_IF_CAPACITY * 2
sample_time rq 1
count       rd 1
selection   rd 1
diagnostics rb NET_DIAG_SIZE
arp_first   rd 1
details     rb 1
mac_text    rb 18
ipv4_text   rb 16
number      rb 21
first       db 1
end virtual

start:
        cld
        mov     dword [selection], 1
.repaint:
        mov     byte [first], 1
.read:
        lea     rsi, [interfaces]
        mov     edx, NET_IF_CAPACITY
        mov     edi, SYSTEM_NET_INTERFACES
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jle     .wait
        cmp     eax, NET_IF_CAPACITY
        ja      .wait
        mov     ebx, eax
        call    update_rates
        mov     eax, ebx
        cmp     eax, [count]
        je      .compare
        mov     [count], eax
        cmp     [selection], eax
        jb      .update
        mov     dword [selection], 0
        jmp     .update
.compare:
        cmp     byte [details], 2
        je      .update
        cmp     byte [details], 5
        je      .update
        cmp     byte [first], 0
        jne     .update
        lea     rsi, [interfaces]
        lea     rdi, [previous]
        imul    ecx, eax, NET_IF_SIZE / 8
        repe cmpsq
        je      .wait
.update:
        lea     rsi, [interfaces]
        lea     rdi, [previous]
        imul    ecx, [count], NET_IF_SIZE / 8
        rep movsq
        mov     byte [first], 0
        cmp     byte [details], 2
        je      .diagnose
        cmp     byte [details], 5
        jne     .paint
.diagnose:
        mov     r10d, [selection]
        mov     edx, NET_DIAG_SIZE
        lea     rsi, [diagnostics]
        mov     edi, SYSTEM_NET_DIAGNOSTICS
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jnz     .wait
        mov     eax, [arp_first]
        cmp     eax, dword [diagnostics + NET_DIAG_COUNT]
        jb      .paint
        mov     dword [arp_first], 0
.paint:
        call    paint_status
.wait:
        mov     edi, EVENT_MASK or EVENT_REDRAW
        mov     esi, SAMPLE_PERIOD
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jnz     .click
        test    eax, EVENT_REDRAW
        jnz     .repaint
        jmp     .read
.click:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        cmp     ecx, 386
        jae     .right
        cmp     byte [details], 1
        jne     .wait
        cmp     dword [selection], 0
        je      .wait
        sub     ecx, 24
        cmp     ecx, 132
        jae     .wait
        shr     eax, 16
        sub     eax, 253
        cmp     eax, 26
        jae     .wait
        lea     rsi, [netcfg_path]
        call    .configure
        test    rax, rax
        jns     .read
        ; Minimal developer disks may contain just the short alias.
        lea     rsi, [netcfg_alias]
        call    .configure
        jmp     .read
.configure:
        xor     edx, edx
        mov     edi, PROCESS_SPAWN_CHECKED
        mov     eax, SYS_PROCESS
        syscall
        ret
.right:
        sub     ecx, 386
        cmp     ecx, 238
        jae     .wait
        shr     eax, 16
        cmp     eax, 124
        jb      .interface
        sub     eax, 124
        cmp     eax, 96
        jae     .wait
        mov     edx, eax
        and     edx, 31
        cmp     edx, 28
        jae     .wait
        shr     eax, 5
        add     eax, eax
        cmp     ecx, 116
        jb      .select_page
        cmp     ecx, 122
        jb      .wait
        inc     eax
.select_page:
        mov     [details], al
        jmp     .repaint
.interface:
        sub     eax, 44
        mov     ecx, eax
        and     ecx, 31
        cmp     ecx, 28
        jae     .wait
        shr     eax, 5
        cmp     eax, [count]
        jae     .wait
        mov     [selection], eax
        jmp     .repaint
.key:
        mov     eax, SYS_READ_KEY
        syscall
        cmp     edx, 1
        je      .exit
        cmp     edx, 15
        je      .tab
        cmp     byte [details], 2
        jne     .device
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        jne     .device
        mov     eax, [arp_first]
        add     eax, 2
        cmp     eax, dword [diagnostics + NET_DIAG_COUNT]
        jae     .wait
        inc     dword [arp_first]
        jmp     .repaint
.up:
        cmp     dword [arp_first], 0
        je      .wait
        dec     dword [arp_first]
        jmp     .repaint
.device:
        cmp     edx, 0x149
        je      .previous
        cmp     edx, 0x151
        jne     .read
        inc     dword [selection]
        mov     eax, [selection]
        cmp     eax, [count]
        jb      .repaint
        mov     dword [selection], 0
        jmp     .repaint
.previous:
        sub     dword [selection], 1
        jnc     .repaint
        mov     eax, [count]
        dec     eax
        mov     [selection], eax
        jmp     .repaint
.tab:
        inc     byte [details]
        cmp     byte [details], 6
        jb      .repaint
        mov     byte [details], 0
        jmp     .repaint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

; EBX current interface count. Retain a separate baseline for each
; interface, even when another tab is visible. A redraw is not a sample.
update_rates:
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     r10, rdx
        sub     rdx, [sample_time]
        cmp     ebx, [count]
        jne     .reset
        cmp     rdx, SAMPLE_PERIOD
        jb      .done
        imul    r9, rdx, 1000 / EVENT_TICKS_PER_SECOND
        lea     rsi, [interfaces]
        lea     rdi, [samples]
        lea     r8, [rates]
        mov     ecx, ebx
.interface:
        mov     eax, [rsi + NET_INFO_DRIVER]
        cmp     eax, [rdi + NET_INFO_DRIVER]
        jne     .reset
        mov     rax, [rsi + NET_INFO_MAC]
        xor     rax, [rdi + NET_INFO_MAC]
        shl     rax, 16                 ; exclude ARP conflict count
        jnz     .reset
        xor     r11d, r11d
.direction:
        mov     rax, [rsi + NET_IF_RX_BYTES + r11]
        sub     rax, [rdi + NET_IF_RX_BYTES + r11]
        jc      .reset
        xor     edx, edx
        div     r9
        cmp     rax, [r8 + r11]
        je      .same
        mov     [r8 + r11], rax
        mov     byte [first], 1
.same:
        add     r11d, 8
        cmp     r11d, 16
        jb      .direction
        add     rsi, NET_IF_SIZE
        add     rdi, NET_IF_SIZE
        add     r8, 16
        dec     ecx
        jnz     .interface
        jmp     .save
.reset:
        lea     rdi, [rates]
        xor     eax, eax
        mov     ecx, NET_IF_CAPACITY * 2
        rep stosq
        mov     byte [first], 1
.save:
        mov     [sample_time], r10
        lea     rsi, [interfaces]
        lea     rdi, [samples]
        imul    ecx, ebx, NET_IF_SIZE / 8
        rep movsq
.done:
        ret

macro status_number field, y, title
        mov     rax, [r12 + field]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 24, y, COLOR_MUTED, title
        canvas_text 205, y, COLOR_TEXT, number
end macro
macro status_address field, y, title
        lea     rsi, [r12 + field]
        lea     rdi, [ipv4_text]
        call    format_ipv4_text
        canvas_text 24, y, COLOR_MUTED, title
        canvas_text 205, y, COLOR_TEXT, ipv4_text
end macro

macro page_button index, x, y, title
        local draw
        mov     ebx, COLOR_PANEL
        cmp     byte [details], index
        jne     draw
        mov     ebx, COLOR_SELECTED
draw:
        canvas_box x, y, 116, 28, ebx
        canvas_text x+10, y+6, COLOR_TEXT, title
end macro

paint_status:
        call    clear_canvas
        canvas_text 24, 16, COLOR_TITLE, heading
        canvas_text 386, 16, COLOR_TITLE, interfaces_label
        page_button 0, 386, 124, physical
        page_button 1, 508, 124, ipv4
        page_button 2, 386, 156, arp
        page_button 3, 508, 156, icmp
        page_button 4, 386, 188, udp
        page_button 5, 508, 188, tcp
        xor     r13d, r13d
.buttons:
        mov     r14d, r13d
        shl     r14d, 5
        add     r14d, 44
        mov     ebx, COLOR_PANEL
        cmp     r13d, [selection]
        jne     .button
        mov     ebx, COLOR_SELECTED
.button:
        canvas_box 386, r14d, 238, 28, ebx
        imul    eax, r13d, NET_IF_SIZE
        lea     r12, [interfaces]
        mov     eax, [r12 + rax + NET_INFO_DRIVER]
        call    net_device_name
        mov     edi, 396
        lea     esi, [r14 + 6]
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     r13d
        cmp     r13d, [count]
        jb      .buttons
        imul    eax, [selection], NET_IF_SIZE
        lea     r12, [interfaces]
        add     r12, rax
        mov     eax, [r12 + NET_INFO_DRIVER]
        call    net_device_name
        mov     edi, 24
        mov     esi, 47
        mov     edx, COLOR_TEXT
        call    draw_text
        test    byte [r12 + NET_INFO_FLAGS], NET_FLAG_LINK_DOWN
        jz      .address
        canvas_text 205, 47, COLOR_MUTED, no_link
.address:
        cmp     byte [details], 2
        je      .arp
        canvas_text 24, 284, COLOR_MUTED, hint
        test    byte [r12 + NET_INFO_FLAGS], NET_FLAG_LOOPBACK
        jnz     .local
        call    format_mac
        canvas_text 24, 84, COLOR_MUTED, mac_label
        canvas_text 205, 84, COLOR_TEXT, mac_text
        jmp     .ip
.local:
        canvas_text 24, 84, COLOR_MUTED, type_label
        canvas_text 205, 84, COLOR_TEXT, local_text
.ip:
        lea     rsi, [r12 + NET_INFO_IPV4]
        lea     rdi, [ipv4_text]
        call    format_ipv4_text
        canvas_text 24, 112, COLOR_MUTED, ipv4_label
        canvas_text 205, 112, COLOR_TEXT, ipv4_text
        movzx   eax, byte [details]
        cmp     eax, 1
        je      .config
        jb      .traffic
        dec     eax
        shl     eax, 4
        add     r12, rax
        status_number NET_IF_IP, 148, rx_label
        status_number NET_IF_IP+8, 176, tx_label
        cmp     byte [details], 5
        jne     present_canvas
        lea     r12, [diagnostics]
        status_number NET_DIAG_MISSED, 204, missed_label
        status_number NET_DIAG_DROPPED, 232, dropped_label
        status_number NET_DIAG_QUEUED, 260, queued_label
        jmp     present_canvas
.arp:
        status_number NET_IF_ARP, 148, rx_label
        status_number NET_IF_ARP+8, 176, tx_label
        movzx   eax, word [r12 + NET_INFO_CONFLICTS]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 24, 112, COLOR_MUTED, conflicts_label
        canvas_text 205, 112, COLOR_TEXT, number
        lea     r12, [diagnostics]
        status_number NET_DIAG_COUNT, 84, entries_label
        canvas_text 24, 284, COLOR_MUTED, arp_hint
        canvas_text 24, 216, COLOR_MUTED, arp_header
        mov     r13d, [arp_first]
        mov     r14d, 238
.row:
        cmp     r13d, dword [diagnostics + NET_DIAG_COUNT]
        jae     present_canvas
        imul    eax, r13d, NET_ARP_SIZE
        lea     r12, [diagnostics + NET_DIAG_TABLE]
        add     r12, rax
        lea     rsi, [r12 + NET_ARP_IP]
        lea     rdi, [ipv4_text]
        call    format_ipv4_text
        canvas_text 24, r14d, COLOR_TEXT, ipv4_text
        cmp     word [r12 + NET_ARP_STATE], 1
        jne     .pending
        lea     rsi, [r12 + NET_ARP_MAC]
        call    format_mac_bytes
        canvas_text 168, r14d, COLOR_TEXT, mac_text
        canvas_text 344, r14d, COLOR_TEXT, resolved
        jmp     .ttl
.pending:
        canvas_text 344, r14d, COLOR_TEXT, pending
.ttl:
        mov     eax, [r12 + NET_ARP_TTL]
        cmp     eax, -1
        jne     .dynamic
        canvas_text 456, r14d, COLOR_TEXT, static_label
        jmp     .advance
.dynamic:
        lea     rdi, [number]
        call    format_decimal
        canvas_text 456, r14d, COLOR_TEXT, number
.advance:
        inc     r13d
        add     r14d, 22
        cmp     r14d, 282
        jb      .row
        jmp     present_canvas
.traffic:
        status_number NET_INFO_RX, 148, rx_label
        status_number NET_INFO_TX, 176, tx_label
        status_number NET_IF_RX_BYTES, 204, rx_bytes
        status_number NET_IF_TX_BYTES, 232, tx_bytes
        mov     eax, [selection]
        shl     eax, 4
        lea     r12, [rates]
        add     r12, rax
        status_number 0, 258, download
        mov     rax, [r12 + 8]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 386, 258, COLOR_MUTED, upload
        canvas_text 508, 258, COLOR_TEXT, number
        jmp     present_canvas
.config:
        mov     rax, [r12 + NET_IF_IP]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 386, 232, COLOR_MUTED, ip_rx
        canvas_text 460, 232, COLOR_TEXT, number
        mov     rax, [r12 + NET_IF_IP + 8]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 386, 256, COLOR_MUTED, ip_tx
        canvas_text 460, 256, COLOR_TEXT, number
        status_address NET_IF_MASK, 148, mask_label
        status_address NET_IF_GATEWAY, 176, gateway_label
        status_address NET_IF_DNS, 204, dns_label
        mov     eax, [r12 + NET_IF_MTU]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 24, 232, COLOR_MUTED, mtu_label
        canvas_text 205, 232, COLOR_TEXT, number
        test    byte [r12 + NET_INFO_FLAGS], NET_FLAG_LOOPBACK
        jnz     present_canvas
        canvas_box 24, 253, 132, 26, COLOR_PANEL
        canvas_text 34, 258, COLOR_TEXT, configure
        jmp     present_canvas

format_mac:
        lea     rsi, [r12 + NET_INFO_MAC]
format_mac_bytes:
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

missed_label db 'Packets missed', 0
dropped_label db 'Packets dropped', 0
queued_label db 'Packets queued', 0
entries_label db 'ARP entries', 0
conflicts_label db 'ARP conflicts', 0
arp_header db 'IP address        MAC address           Status        TTL (s)', 0
arp_hint db 'Up/Down  Rows    PgUp/PgDn  Interface    Tab  Protocol    Esc  Close', 0
resolved db 'Resolved', 0
static_label db 'Static', 0
pending db 'Pending', 0
physical db 'Physical', 0
ipv4     db 'IPv4', 0
arp      db 'ARP', 0
icmp     db 'ICMP', 0
udp      db 'UDP', 0
tcp      db 'TCP', 0
ip_rx    db 'IPv4 RX', 0
ip_tx    db 'IPv4 TX', 0
download db 'Download (kB/s)', 0
upload db 'Upload (kB/s)', 0
configure db 'Configure', 0
netcfg_path db '/SYS/NETWORK/NETCFG', 0
netcfg_alias db '/PROGRAMS/NETCFG.BIN', 0
heading      db 'Network status', 0
include '../common/net-device.inc'
interfaces_label db 'Interfaces', 0
type_label   db 'Type', 0
local_text   db 'Local only', 0
mask_label   db 'Subnet mask', 0
gateway_label db 'Gateway', 0
dns_label    db 'DNS server', 0
mtu_label    db 'MTU', 0
rx_bytes     db 'Received bytes', 0
tx_bytes     db 'Transmitted bytes', 0
hint         db 'PgUp/PgDn  Interface     Tab  Protocol     Esc  Close', 0
no_link      db 'Link down', 0
mac_label    db 'MAC address', 0
ipv4_label   db 'IPv4 address', 0
rx_label     db 'Received packets', 0
tx_label     db 'Transmitted packets', 0
digits       db '0123456789ABCDEF'
include '../common/ipv4-text.inc'
include '../common/canvas.inc'
