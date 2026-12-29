; Native Network devices with manual IPv4 settings and DHCP.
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

FIELD_Y = 80
FIELD_STEP = 32
FIELD_COUNT = 4

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
config      rb NET_CONFIG_SIZE
net_record  rb NET_INFO_SIZE
input_text  rb FIELD_COUNT * 16
lengths     rd FIELD_COUNT
status      rq 1
selected    rd 1
waiting     db 1
startup     dd 1
ini_size    rd 1
ini         rb NET_INI_CAP
align 8
text_aa_state rq 2
end virtual

start:
        cld
.reload:
        call    load_config
        call    load_startup
        mov     edi, SYSTEM_NET_DHCP_STATUS
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, DHCP_LINK_PROBE
        je      .link_pending
        cmp     eax, DHCP_LINK_LOCAL
        je      .link_bound
        dec     eax
        cmp     eax, DHCP_REQUEST - DHCP_DISCOVER
        jbe     .dhcp_pending
        mov     byte [waiting], 0
        lea     rax, [help]
        mov     [status], rax
.paint:
        call    paint_config
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     byte [waiting], 0
        je      .wait_event
        mov     esi, EVENT_TICKS_PER_SECOND / 5
.wait_event:
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        test    eax, EVENT_POINTER
        jz      .dhcp_poll
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        cmp     eax, 221
        jb      .field_click
        cmp     eax, 252
        jae     .startup_click
        sub     ebx, 24
        cmp     ebx, 118
        jb      .apply
        cmp     ebx, 130
        jb      .wait
        cmp     ebx, 270
        jb      .reload
        sub     ebx, 282
        cmp     ebx, 162
        jb      .dhcp
        jmp     .wait
.startup_click:
        cmp     eax, 272
        jae     .wait
        sub     ebx, 24
        cmp     ebx, 263
        jb      .startup_next
        sub     ebx, 282
        cmp     ebx, 162
        jb      .startup_save
        jmp     .wait
.field_click:
        sub     eax, FIELD_Y
        cmp     eax, FIELD_COUNT * FIELD_STEP
        jae     .wait
        shr     eax, 5
        mov     [selected], eax
        jmp     .paint
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x3c
        je      .apply
        cmp     edx, 0x3d
        je      .reload
        cmp     edx, 0x3e
        je      .dhcp
        cmp     edx, 0x3f
        je      .startup_save
        cmp     edx, 0x40
        je      .startup_next
        cmp     edx, 0x1c
        je      .apply
        cmp     edx, 0x0f
        je      .next_field
        mov     ebx, [selected]
        lea     r9, [lengths]
        lea     r9, [r9 + rbx * 4]
        shl     ebx, 4
        lea     r8, [input_text]
        add     r8, rbx
        mov     ecx, [r9]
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
        mov     [r8 + rcx], al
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
        mov     byte [r8 + rcx], 0
        mov     [r9], ecx
        lea     rax, [help]
        jmp     .status
.next_field:
        inc     dword [selected]
        and     dword [selected], FIELD_COUNT - 1
        jmp     .paint
.apply:
        call    parse_fields
        jc      .invalid
        mov     edi, SYSTEM_NET_CONFIG_SET
        lea     rsi, [config]
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jz      .applied
        cmp     eax, NET_UDP_AGAIN
        jne     .invalid
        lea     rax, [busy]
        jmp     .status
.invalid:
        lea     rax, [invalid]
        jmp     .status
.applied:
        mov     byte [waiting], 0
        lea     rax, [saved]
        jmp     .status
.startup_next:
        mov     eax, [startup]
        inc     eax
        xor     ecx, ecx
        cmp     eax, NET_BOOT_DISABLED
        cmova   eax, ecx
        mov     [startup], eax
        lea     rax, [startup_pending]
        jmp     .status
.startup_save:
        cmp     dword [startup], NET_BOOT_STATIC
        jne     .save_ini
        call    parse_fields
        jc      .invalid
        lea     rdx, [config]
        call    net_validate_ipv4_config
        jc      .invalid
.save_ini:
        call    write_startup
        test    eax, eax
        lea     rax, [startup_error]
        js      .status
        lea     rax, [startup_saved]
        jmp     .status
.dhcp:
        mov     edi, SYSTEM_NET_DHCP_START
        mov     eax, SYS_SYSTEM
        syscall
        test    eax, eax
        jz      .dhcp_pending
        cmp     eax, NET_UDP_AGAIN
        lea     rax, [missing_device]
        jne     .status
        lea     rax, [dhcp_busy]
        jmp     .status
.dhcp_pending:
        mov     byte [waiting], 1
        lea     rax, [dhcp_waiting]
        jmp     .status
.dhcp_poll:
        cmp     byte [waiting], 0
        je      .wait
        mov     edi, SYSTEM_NET_DHCP_STATUS
        mov     eax, SYS_SYSTEM
        syscall
        cmp     eax, DHCP_DISCOVER
        je      .wait
        cmp     eax, DHCP_REQUEST
        je      .wait
        cmp     eax, DHCP_LINK_PROBE
        jne     .finished
        lea     rax, [link_waiting]
        cmp     [status], rax
        je      .wait
        jmp     .link_pending
.finished:
        mov     byte [waiting], 0
        cmp     eax, DHCP_LINK_LOCAL
        je      .link_bound
        cmp     eax, DHCP_BOUND
        je      .dhcp_bound
        cmp     eax, DHCP_REJECTED
        lea     rax, [dhcp_timeout]
        jne     .status
        lea     rax, [dhcp_rejected]
        jmp     .status
.link_pending:
        mov     byte [waiting], 1
        call    load_config
        lea     rax, [link_waiting]
        jmp     .status
.link_bound:
        call    load_config
        lea     rax, [link_applied]
        jmp     .status
.dhcp_bound:
        call    load_config
        lea     rax, [dhcp_applied]
.status:
        mov     [status], rax
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

parse_fields:
        xor     r12d, r12d
.parse:
        lea     rsi, [input_text]
        mov     eax, r12d
        shl     eax, 4
        add     rsi, rax
        call    parse_ipv4_text
        jc      .out
        lea     rdx, [config]
        mov     [rdx + r12 * 4], eax
        inc     r12d
        cmp     r12d, FIELD_COUNT
        jb      .parse
        clc
.out:
        ret

read_startup:
        lea     rdi, [net_ini_path]
        lea     rsi, [ini]
        mov     edx, NET_INI_CAP
        jmp     load_bounded

load_startup:
        call    read_startup
        test    rax, rax
        mov     dword [startup], NET_BOOT_STATIC
        js      .out
        mov     ecx, eax
        lea     rdi, [ini]
        call    net_ini_mode
        mov     [startup], eax
.out:
        ret

write_startup:
        call    read_startup
        cmp     rax, -3               ; missing file
        jne     .loaded
        xor     eax, eax
.loaded:
        test    rax, rax
        js      .out
        mov     [ini_size], eax
        mov     eax, [startup]
        lea     r8, [startup_values]
        mov     r8, [r8 + rax*8]
        lea     rdx, [net_ini_type]
        call    update_ini
        test    eax, eax
        js      .out
        cmp     dword [startup], NET_BOOT_STATIC
        jne     .replace
        xor     r12d, r12d
.field:
        lea     rax, [net_ini_fields]
        mov     rdx, [rax + r12*8]
        mov     eax, r12d
        shl     eax, 4
        lea     r8, [input_text]
        add     r8, rax
        call    update_ini
        test    eax, eax
        js      .out
        inc     r12d
        cmp     r12d, FIELD_COUNT
        jb      .field
.replace:
        mov     r10d, [ini_size]
        xor     edi, edi
        lea     rsi, [net_ini_path]
        lea     rdx, [ini]
        mov     eax, 11
        syscall
.out:
        ret

; RDX key, R8 value, updated length returned in EAX.
update_ini:
        lea     rdi, [ini]
        mov     ecx, [ini_size]
        lea     rsi, [net_ini_ip1]
        mov     r9d, NET_INI_CAP
        call    ini_store
        mov     [ini_size], eax
        ret

load_config:
        mov     edi, SYSTEM_NET_CONFIG
        lea     rsi, [config]
        mov     eax, SYS_SYSTEM
        syscall
        mov     edi, SYSTEM_NET_INFO
        lea     rsi, [net_record]
        mov     eax, SYS_SYSTEM
        syscall
        xor     r12d, r12d
.field:
        lea     rsi, [config]
        lea     rsi, [rsi + r12 * 4]
        mov     eax, r12d
        shl     eax, 4
        lea     r13, [input_text]
        add     r13, rax
        mov     rdi, r13
        call    format_ipv4_text
        sub     rdi, r13
        dec     edi
        lea     rax, [lengths]
        mov     [rax + r12 * 4], edi
        inc     r12d
        cmp     r12d, FIELD_COUNT
        jb      .field
        ret

paint_config:
        call    clear_canvas
        canvas_text 24, 16, COLOR_TITLE, heading
        mov     edi, 24
        mov     esi, 42
        mov     edx, COLOR_MUTED
        mov     eax, dword [net_record + NET_INFO_DRIVER]
        call    net_device_name
        lea     rax, [missing_device]
        test    byte [net_record + NET_INFO_FLAGS], 1
        cmovz   rcx, rax
        call    draw_text
        xor     r12d, r12d
        mov     r13d, FIELD_Y
.field:
        lea     rax, [labels]
        mov     rcx, [rax + r12 * 8]
        mov     edi, 24
        lea     esi, [r13 + 5]
        mov     edx, COLOR_MUTED
        call    draw_text
        mov     ecx, COLOR_PANEL
        mov     eax, COLOR_SELECTED
        cmp     r12d, [selected]
        cmove   ecx, eax
        canvas_box 177, r13d, 237, 26, ecx
        mov     eax, r12d
        shl     eax, 4
        lea     rcx, [input_text]
        add     rcx, rax
        mov     edi, 186
        lea     esi, [r13 + 5]
        mov     edx, COLOR_TEXT
        call    draw_text
        inc     r12d
        add     r13d, FIELD_STEP
        cmp     r12d, FIELD_COUNT
        jb      .field
        canvas_box 24, 221, 118, 31, COLOR_SELECTED
        canvas_text 33, 228, COLOR_TEXT, apply_label
        canvas_box 154, 221, 140, 31, COLOR_SELECTED
        canvas_text 163, 228, COLOR_TEXT, reload_label
        canvas_box 306, 221, 162, 31, COLOR_SELECTED
        canvas_text 315, 228, COLOR_TEXT, dhcp_label
        canvas_box 24, 254, 263, 20, COLOR_PANEL
        mov     eax, [startup]
        lea     rcx, [startup_labels]
        mov     rcx, [rcx + rax*8]
        mov     edi, 33
        mov     esi, 256
        mov     edx, COLOR_TEXT
        call    draw_text
        canvas_box 306, 254, 162, 20, COLOR_SELECTED
        canvas_text 315, 256, COLOR_TEXT, startup_save_label
        mov     edi, 24
        mov     esi, 278
        mov     edx, COLOR_TITLE
        mov     rcx, [status]
        call    draw_text
        jmp     present_canvas

heading        db 'Network devices', 0
missing_device db 'No supported network device is connected.', 0
include '../common/net-device.inc'
address_label  db 'IPv4 address', 0
mask_label     db 'Subnet mask', 0
gateway_label  db 'Gateway', 0
dns_label      db 'DNS server', 0
apply_label    db 'Apply (F2)', 0
reload_label   db 'Reload (F3)', 0
dhcp_label     db 'DHCP (F4)', 0
startup_save_label db 'Save startup (F5)', 0
startup_static_label db 'Startup: Static (F6)', 0
startup_dhcp_label db 'Startup: DHCP (F6)', 0
startup_auto_label db 'Startup: Auto (F6)', 0
link_waiting db 'Checking a link-local address...', 0
link_applied db 'IPv4 link-local address assigned.', 0
startup_disabled_label db 'Startup: Disabled (F6)', 0
startup_pending db 'Press F5 to save the startup mode.', 0
startup_saved db 'Startup network settings saved.', 0
startup_error db 'Could not save NETWORK.INI.', 0
dhcp_waiting   db 'Requesting DHCP settings...', 0
dhcp_applied   db 'DHCP settings applied.', 0
dhcp_rejected  db 'DHCP rejected. Keeping current settings.', 0
dhcp_timeout   db 'DHCP timed out. Keeping current settings.', 0
dhcp_busy      db 'DHCP pending or another network operation is active.', 0
help           db 'Tab switches address fields.', 0
saved          db 'Static settings applied.', 0
invalid        db 'Invalid address, mask, gateway or DNS.', 0
busy           db 'Close active network operations before applying.', 0
align 8
startup_labels dq startup_static_label, startup_dhcp_label, startup_auto_label, startup_disabled_label
startup_values dq net_ini_static, net_ini_dhcp, net_ini_auto, net_ini_disabled
labels dq address_label, mask_label, gateway_label, dns_label
include '../common/net-ini.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
include '../common/fileio.inc'
include '../common/net-config-check.inc'
include '../common/parse-ipv4.inc'
include '../common/ipv4-text.inc'
include '../common/canvas.inc'
