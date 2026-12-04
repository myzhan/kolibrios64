; Single active interface, using the original NETWORK.INI keys.
NET_INI_CAP = 4096
NET_BOOT_STATIC = 0
NET_BOOT_DHCP = 1
NET_BOOT_AUTO = 2
NET_BOOT_DISABLED = 3

; RDI/ECX = INI span. EAX = mode, RDX = section for the remaining
; fields ([ip1] if it has a mode, otherwise [ip?]).
net_ini_mode:
        push    rbx
        push    rbp
        push    r12
        mov     r12, rdi
        mov     ebp, ecx
        lea     rbx, [net_ini_ip1]
        mov     rsi, rbx
        lea     rdx, [net_ini_type]
        call    ini_value
        jnc     .found
        lea     rbx, [net_ini_default]
        mov     rdi, r12
        mov     ecx, ebp
        mov     rsi, rbx
        lea     rdx, [net_ini_type]
        call    ini_value
        jnc     .found
        lea     rbx, [net_ini_ip1]
        jmp     .static
.found:
        cmp     ecx, 4
        jne     .not_dynamic
        mov     eax, [rsi]
        or      eax, 0x20202020
        cmp     eax, 'dhcp'
        je      .dynamic
        cmp     eax, 'auto'
        jne     .not_dynamic
        mov     eax, NET_BOOT_AUTO
        jmp     .out
.not_dynamic:
        cmp     ecx, 8
        jne     .static
        mov     rax, [rsi]
        mov     rdx, 0x2020202020202020
        or      rax, rdx
        mov     rdx, 'disabled'
        cmp     rax, rdx
        jne     .static
        mov     eax, NET_BOOT_DISABLED
        jmp     .out
.dynamic:
        mov     eax, NET_BOOT_DHCP
        jmp     .out
.static:
        mov     eax, NET_BOOT_STATIC
.out:
        mov     rdx, rbx
        pop     r12
        pop     rbp
        pop     rbx
        ret

net_ini_path     db '/SETTINGS/NETWORK.INI', 0
net_ini_ip1      db 'ip1', 0
net_ini_default  db 'ip?', 0
net_ini_type     db 'ip_type', 0
net_ini_dns_type db 'dns_type', 0
net_ini_static   db 'static', 0
net_ini_dhcp     db 'dhcp', 0
net_ini_auto     db 'auto', 0
net_ini_disabled db 'disabled', 0
net_ini_address  db 'ip', 0
net_ini_mask     db 'subnet', 0
net_ini_gateway  db 'gateway', 0
net_ini_dns      db 'dns', 0
align 8
net_ini_fields   dq net_ini_address, net_ini_mask, net_ini_gateway, net_ini_dns
