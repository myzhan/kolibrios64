; Local routes use the normal transport input routines without a NIC,
; ARP, or access to a DMA buffer. Addresses are in wire byte order.
IP_LOOPBACK = 0x0100007f

; EAX destination, CF set for a local route. EDX is the source address.
net_local_route:
        mov     edx, IP_LOOPBACK
        cmp     al, 127
        je      .yes
        cmp     byte [net_ready], 0
        je      .no
        mov     edx, [net_ipv4]
        test    edx, edx
        jz      .no
        cmp     eax, edx
        jne     .no
.yes:
        stc
        ret
.no:
        clc
        ret

; EAX destination, CF set for limited or on-link directed broadcast.
; Point-to-point /31 and host /32 routes have no directed broadcast.
net_broadcast_route:
        cmp     eax, -1
        je      .yes
        mov     ecx, [net_mask]
        not     ecx
        bswap   ecx
        cmp     ecx, 1
        jbe     .no
        bswap   ecx
        or      ecx, [net_ipv4]
        cmp     eax, ecx
        jne     .no
.yes:
        stc
        ret
.no:
        clc
        ret

; Only UDP accepts broadcast destinations. A link broadcast alone must
; never make a foreign IP destination or a unicast TCP segment local.
net_accept_destination:
        mov     eax, [r14 + 16]
        cmp     dword [net_ipv4], 0
        je      .no
        test    ebx, ebx
        jnz     .broadcast
        cmp     eax, [net_ipv4]
        je      .yes
.broadcast:
        cmp     byte [r14 + 9], IP_UDP
        je      net_broadcast_route
.no:
        clc
        ret
.yes:
        stc
        ret
