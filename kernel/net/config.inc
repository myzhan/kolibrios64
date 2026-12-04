app_h_net_config:
        app_enter
        mov     r12, rcx
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     edx, NET_CONFIG_SIZE
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_NET_CONFIG
        jne     .set
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [net_config]
        mov     r8d, NET_CONFIG_SIZE
        call    fsys_copy_to_user
        jmp     .signed
.set:
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [net_config_candidate]
        mov     r8d, NET_CONFIG_SIZE
        call    app_copy_from_user
        test    eax, eax
        jnz     .signed

        call    net_config_validate
        jc      .invalid
        call    net_config_quiet
        jc      .busy
        call    net_config_apply
        mov     byte [net_dhcp_dns_fixed], 0
        mov     byte [net_dhcp_auto], 0
        mov     qword [net_dhcp_expiry], 0
        mov     dword [net_dhcp_lease], 0
        mov     byte [net_dhcp_state], DHCP_IDLE
        xor     eax, eax
        jmp     .signed
.invalid:
        mov     eax, APP_EINVAL
        jmp     .signed
.busy:
        mov     eax, FS_EBUSY
.signed:
        cdqe
        app_leave
        ret

; Validate a complete candidate before changing live network settings.
net_config_validate:
        lea     rdx, [net_config_candidate]
        jmp     net_validate_ipv4_config

net_config_quiet:
        cmp     qword [net_ping_owner], 0
        jne     .busy
        lea     rax, [net_udp_sockets]
        mov     ecx, UDP_SOCKETS
.socket:
        cmp     qword [rax + udp_owner], 0
        jne     .busy
        add     rax, UDP_SOCKET_SIZE
        dec     ecx
        jnz     .socket
        lea     rax, [net_tcp_sockets]
        mov     ecx, TCP_SOCKETS
.tcp:
        cmp     byte [rax + tcp_state], TCP_FREE
        jne     .busy
        add     rax, TCP_SOCKET_SIZE
        loop    .tcp
        clc
        ret
.busy:
        stc
        ret

net_config_apply:
        lea     rsi, [net_config_candidate]
        lea     rdi, [net_config]
        mov     eax, [rsi]
        cmp     eax, [rdi]
        mov     ecx, NET_CONFIG_SIZE / 4
        cld
        rep     movsd
        jne     tcp_time_wait_clear
        ret

net_config_clear:
        mov     qword [net_config], 0
        mov     qword [net_config + 8], 0
        ret

include '../../user/common/net-config-check.inc'
