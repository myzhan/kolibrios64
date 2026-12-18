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
        cmp     qword [net_probe_head], 0
        jne     .busy
        cmp     qword [net_udp_sockets],0
        jne     .busy
        cmp     qword [net_tcp_sockets],0
        jne     .busy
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
        je      .same_address
        call    net_neighbors_clear
        call    net_frag_clear
        jmp     tcp_time_wait_clear
.same_address:
        ret

net_config_clear:
        call    net_neighbors_clear
        mov     qword [net_config], 0
        mov     qword [net_config + 8], 0
        jmp     net_frag_clear

include '../../user/common/net-config-check.inc'
