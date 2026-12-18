; Preserve the original single-device ABI for existing applications.
; RDI points at a NET_INFO_SIZE record and is preserved.
net_physical_info:
        movzx   eax, byte [net_ready]
        movzx   edx, byte [net_carrier_down]
        shl     edx,1
        or      eax,edx
        mov     [rdi + NET_INFO_FLAGS], rax
        mov     eax, [net_mac]
        mov     [rdi + NET_INFO_MAC], eax
        mov     ax, [net_mac + 4]
        mov     [rdi + NET_INFO_MAC + 4], ax
        mov     ax,[net_conflicts]
        mov     [rdi+NET_INFO_CONFLICTS],ax
        mov     eax, [net_ipv4]
        mov     [rdi + NET_INFO_IPV4], eax
        mov     eax, [net_driver_kind]
        mov     [rdi + NET_INFO_DRIVER], eax
        mov     rax, [net_rx_packets]
        mov     [rdi + NET_INFO_RX], rax
        mov     rax, [net_tx_packets]
        mov     [rdi + NET_INFO_TX], rax
        ret

; R12 is the saved user frame. Only kernel-validated record counts are
; multiplied. A hardware change between size query and read is harmless.
net_interfaces:
        app_enter
        mov     ebx, 1
        cmp     byte [net_ready], 0
        je      .capacity
        inc     ebx
.capacity:
        mov     rax, [r12 + CPU_FRAME_RDX]
        test    rax, rax
        jz      .count
        cmp     rax, rbx
        jb      .short
        imul    ebp, ebx, NET_IF_SIZE
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     edx, ebp
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .error
        lea     rdi, [net_interfaces_buf]
        xor     eax, eax
        mov     ecx, NET_IF_SIZE / 8
        rep stosq
        lea     rdi, [net_interfaces_buf]
        mov     qword [rdi + NET_INFO_FLAGS], NET_FLAG_READY or NET_FLAG_LOOPBACK
        mov     dword [rdi + NET_INFO_DRIVER], NET_CARD_LOOPBACK
        mov     dword [rdi + NET_INFO_IPV4], IP_LOOPBACK
        mov     dword [rdi + NET_IF_MASK], 255
        mov     dword [rdi + NET_IF_MTU], 65535
        mov     rax, [net_loop_packets]
        mov     [rdi + NET_INFO_RX], rax
        mov     [rdi + NET_INFO_TX], rax
        mov     rax, [net_loop_bytes]
        mov     [rdi + NET_IF_RX_BYTES], rax
        mov     [rdi + NET_IF_TX_BYTES], rax
        lea     rsi, [net_loop_stats]
        add     rdi, NET_IF_IP
        mov     ecx, (NET_IF_SIZE - NET_IF_IP) / 8
        rep movsq
        cmp     ebx, 1
        je      .copy
        call    net_physical_info
        mov     rax, [net_rx_bytes]
        mov     [rdi + NET_IF_RX_BYTES], rax
        mov     rax, [net_tx_bytes]
        mov     [rdi + NET_IF_TX_BYTES], rax
        mov     eax, [net_mask]
        mov     [rdi + NET_IF_MASK], eax
        mov     eax, [net_gateway]
        mov     [rdi + NET_IF_GATEWAY], eax
        mov     eax, [net_dns]
        mov     [rdi + NET_IF_DNS], eax
        mov     dword [rdi + NET_IF_MTU], 1500
        lea     rsi, [net_nic_stats]
        add     rdi, NET_IF_IP
        mov     ecx, (NET_IF_SIZE - NET_IF_IP) / 8
        rep movsq
.copy:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [net_interfaces_buf]
        mov     r8d, ebp
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .error
.count:
        mov     eax, ebx
        jmp     .out
.short:
        mov     eax, FS_EOVERFLOW
.error:
        cdqe
.out:
        app_leave
        ret
