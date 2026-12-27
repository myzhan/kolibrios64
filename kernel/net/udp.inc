; UDP over IPv4, RFC 768. Socket state lives in the kernel and uses the
; process lifetime. Receive depth matches network/socket.inc in the original.
UDP_RX_LIMIT = 10
virtual at 0
        udp_rx_ipv4   dd ?
        udp_rx_port   dw ?
        udp_rx_length dw ?
        udp_rx_data   rb NET_UDP_PAYLOAD
        udp_rx_large  rq IP_PAGE_COUNT
        UDP_RX_SIZE = $
end virtual
UDP_HEADER = 8
UDP_PSEUDO = 12
UDP_RESOLVE = 1
UDP_SEND = 2
UDP_DEADLINE = 3 * EVENT_TICKS_PER_SECOND

virtual at 0
        udp_next       dq ?
        udp_link       dq ?     ; address of the preceding link or list head
        udp_owner      dq ?
        udp_deadline   dq ?
        udp_retry      dq ?
        udp_handle     dd ?     ; zero reserves the process-default endpoint
        udp_port       dw ?
        udp_tx_state   db ?
        udp_tx_error   db ?
        udp_rx_count   db ?
        udp_rx_head    db ?
        udp_ttl        db ?
        udp_next_mac   rb 6
        align 4
        udp_local_ip   dd ?     ; zero for wildcard binding
        udp_peer_ip    dd ?     ; persistent filter, independent of TX/ARP state
        udp_peer_port  dw ?
        align 4
        udp_remote     dd ?
        udp_next_ip    dd ?
        udp_remote_port dw ?
        udp_tx_length  dw ?
        udp_tx_data    rb NET_UDP_PAYLOAD
        udp_tx_large   rq IP_PAGE_COUNT
        udp_rx_first   rb UDP_RX_SIZE
        align 8
        udp_rx_pages   rq UDP_RX_LIMIT/2
        align 8
        UDP_SOCKET_SIZE = $
end virtual

assert UDP_SOCKET_SIZE <= MM_PAGE_SIZE
assert 2*UDP_RX_SIZE <= MM_PAGE_SIZE

app_h_udp:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     r15, [r12 + CPU_FRAME_RDI]
        xor     r11d,r11d
        cmp     r15d,SYSTEM_NET_DGRAM_BIND
        jne     .default
        mov     rax,[r12+CPU_FRAME_RDX]
        mov     edx,eax
        cmp     rax,rdx
        jne     .invalid
        test    eax,eax
        jz      .bound
        cmp     eax,IP_LOOPBACK
        je      .bound
        cmp     eax,[net_ipv4]
        jne     .invalid
.bound:
        mov     r15d,SYSTEM_NET_DGRAM_OPEN
.default:
        cmp     r15d,SYSTEM_NET_DGRAM_OPEN
        jb      .lookup
        jne     .handle
        xor     r13d,r13d
        jmp     .open
.handle:
        mov     r11,[r12+CPU_FRAME_R9]
        cmp     r15d,SYSTEM_NET_DGRAM_CLOSE
        cmove   r11,[r12+CPU_FRAME_RSI]
        mov     eax,r11d
        cmp     rax,r11
        jne     .invalid
        cmp     r15d,SYSTEM_NET_DGRAM_TTL
        je      .lookup
        cmp     r15d,SYSTEM_NET_DGRAM_CONNECT
        je      .lookup
        cmp     r15d,SYSTEM_NET_DGRAM_PEEK
        je      .lookup
        test    eax,eax
        jz      .invalid
        sub     r15d,SYSTEM_NET_DGRAM_OPEN-SYSTEM_NET_UDP_OPEN
.lookup:
        call    net_udp_lookup
        mov     r13, rax
        cmp     r15d, SYSTEM_NET_UDP_OPEN
        je      .open
        test    r13, r13
        jz      .missing
        cmp     r15d,SYSTEM_NET_DGRAM_TTL
        jne     .io
        cmp     qword [r12+CPU_FRAME_RSI],0
        je      .ttl
        cmp     byte [r13+udp_tx_state],0
        jne     .busy
.ttl:
        lea     rcx,[r13+udp_ttl]
        call    net_socket_ttl
        jmp     .out
.io:
        cmp     r15d,SYSTEM_NET_DGRAM_PEEK
        je      .peek
        cmp     r15d, SYSTEM_NET_UDP_CLOSE
        je      .close
        cmp     r15d, SYSTEM_NET_UDP_RECV
        je      .receive
        cmp     byte [r13 + udp_tx_state], 0
        jne     .busy
        cmp     r15d,SYSTEM_NET_DGRAM_CONNECT
        je      .connect
        mov     r14, [r12 + CPU_FRAME_RDX]
        cmp     r14, NET_UDP_MAX
        ja      .invalid
        mov     r15, [r12 + CPU_FRAME_R10]
        mov     rbx, [r12 + CPU_FRAME_R8]
        mov     eax,[r13+udp_peer_ip]
        test    eax,eax
        jz      .validate
        movzx   edx,word [r13+udp_peer_port]
        mov     rcx,rbx
        or      rcx,r15
        jz      .use_peer
        cmp     rax,r15
        jne     .invalid
        cmp     rdx,rbx
        jne     .invalid
.use_peer:
        mov     r15,rax
        mov     rbx,rdx
.validate:
        mov     eax, r15d
        cmp     rax, r15
        jne     .invalid
        cmp     eax, -1
        je      .port
        cmp     al, 240
        jae     .invalid
        test    al, al
        jz      .invalid
.port:
        mov     eax,[net_ipv4]
        cmp     r15b,127
        jne     .source_ip
        mov     eax,IP_LOOPBACK
.source_ip:
        cmp     dword [r13+udp_local_ip],0
        je      .check_destination
        cmp     eax,[r13+udp_local_ip]
        jne     .invalid
.check_destination:
        lea     rax, [rbx - 1]
        cmp     rax, 65534
        ja      .invalid
        cmp     r15b,127
        je      .send_buffer
        movzx   edx,byte [net_dhcp_state]
        dec     edx
        cmp     edx,DHCP_REQUEST-DHCP_DISCOVER
        jbe     .busy
        cmp     dword [net_ipv4],0
        je      .unreachable
.send_buffer:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r14
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [r13 + udp_tx_data]
        cmp     r14, NET_UDP_PAYLOAD
        jbe     .copy_tx
        lea     rdx, [net_transport_pseudo]
.copy_tx:
        mov     r8, r14
        call    app_copy_from_user
        test    eax, eax
        jnz     .signed
        mov     eax, r15d
        call    net_local_route
        jc      .local
        cmp     byte [net_ready], 0
        je      .unreachable
        mov     [r13 + udp_remote], r15d
        call    net_multicast_mac
        jnc     .broadcast
        mov     dword [r13 + udp_next_ip], 0
        mov     dword [r13 + udp_next_mac], eax
        shr     rax, 32
        mov     word [r13 + udp_next_mac + 4], ax
        jmp     .same_hop
.broadcast:
        call    net_broadcast_route
        jnc     .unicast
        mov     dword [r13 + udp_next_ip], 0
        mov     dword [r13 + udp_next_mac], -1
        mov     word [r13 + udp_next_mac + 4], -1
        jmp     .same_hop
.unicast:
        call    net_next_hop
        test    eax, eax
        jz      .unreachable
        mov     [r13 + udp_next_ip], eax
.same_hop:
        cmp     r14, NET_UDP_PAYLOAD
        jbe     .tx_ready
        lea     rcx, [r13 + udp_tx_large]
        xor     edx, edx
        mov     r8d, r14d
        lea     rsi, [net_transport_pseudo]
        call    ip_pages_write
        test    eax, eax
        jz      .tx_ready
        lea     rcx, [r13 + udp_tx_large]
        call    ip_pages_free
        mov     eax, APP_ENOMEM
        jmp     .signed
.tx_ready:
        mov     [r13 + udp_remote_port], bx
        mov     [r13 + udp_tx_length], r14w
        mov     rax, [irq_tick_count]
        mov     [r13 + udp_retry], rax
        lea     rdx, [rax + UDP_DEADLINE]
        mov     [r13 + udp_deadline], rdx
        mov     byte [r13 + udp_tx_error], 0
        mov     ecx, UDP_RESOLVE
        mov     edx, UDP_SEND
        cmp     dword [r13 + udp_next_ip], 0
        cmove   ecx, edx
        mov     [r13 + udp_tx_state], cl
        mov     rax, r14
        jmp     .out
; Deliver before returning, even if the sender closes immediately. Build
; the full datagram outside the DMA frame and use the ordinary RX queue.
.local:
        lea     rdi, [net_loop_frame]
        mov     r8d, r15d
        movzx   r9d,byte [r13+udp_ttl]
        or      r9d,IP_UDP shl 8
        lea     ecx, [r14 + IP_HEADER + UDP_HEADER]
        call    net_ipv4_out_ttl
        mov     ax, [r13 + udp_port]
        xchg    al, ah
        stosw
        mov     eax, ebx
        xchg    al, ah
        stosw
        lea     eax, [r14 + UDP_HEADER]
        xchg    al, ah
        stosw
        xor     eax, eax
        stosw
        lea     rsi, [r13 + udp_tx_data]
        cmp     r14, NET_UDP_PAYLOAD
        jbe     .local_copy
        lea     rsi, [net_transport_pseudo]
.local_copy:
        mov     ecx, r14d
        rep movsb
        lea     rsi, [net_loop_frame + ETH_HEADER]
        lea     ecx, [r14 + UDP_HEADER]
        call    net_transport_checksum
        test    ax, ax
        jnz     .local_checksum
        mov     ax, -1
.local_checksum:
        lea     rsi, [net_loop_frame + ETH_HEADER]
        mov     [rsi + IP_HEADER + 6], ax
        lea     ecx, [r14 + IP_HEADER + UDP_HEADER]
        call    net_receive.loopback
        mov     byte [r13 + udp_tx_error], 0
        mov     rax, r14
        jmp     .out
; Like udp_connect, check the route before installing the association.
; Do not discard already queued datagrams or retarget an in-flight send.
.connect:
        cmp     byte [r13+udp_rx_count],0
        jne     .busy
        mov     r15,[r12+CPU_FRAME_R10]
        mov     rbx,[r12+CPU_FRAME_R8]
        mov     rax,r15
        or      rax,rbx
        jz      .set_peer
        lea     rax,[rbx-1]
        cmp     rax,65534
        ja      .invalid
        mov     eax,r15d
        cmp     rax,r15
        jne     .invalid
        test    al,al
        jz      .invalid
        cmp     al,224
        jae     .invalid
        cmp     dword [r13+udp_local_ip],0
        je      .route
        mov     edx,[net_ipv4]
        cmp     al,127
        jne     .check_local
        mov     edx,IP_LOOPBACK
.check_local:
        cmp     edx,[r13+udp_local_ip]
        jne     .invalid
.route:
        cmp     al,127
        je      .set_peer
        movzx   edx,byte [net_dhcp_state]
        dec     edx
        cmp     edx,DHCP_REQUEST-DHCP_DISCOVER
        jbe     .busy
        cmp     byte [net_ready],0
        je      .unreachable
        call    net_broadcast_route
        jc      .invalid
        call    net_next_hop
        test    eax,eax
        jz      .unreachable
.set_peer:
        mov     [r13+udp_peer_ip],r15d
        mov     [r13+udp_peer_port],bx
        mov     byte [r13+udp_tx_error],0
        xor     eax,eax
        jmp     .out
.open:
        test    r13, r13
        jnz     .busy
        mov     rbx, [r12 + CPU_FRAME_RSI]
        cmp     rbx, 65535
        ja      .invalid
        test    ebx,ebx
        jz      .auto
        bt      qword [net_udp_bound],rbx
        jc      .busy
        jmp     .allocate
.auto:
        mov     ecx,16384
.ephemeral:
        movzx   ebx,word [net_udp_port_next]
        inc     word [net_udp_port_next]
        or      word [net_udp_port_next],0xc000
        bt      qword [net_udp_bound],rbx
        jnc     .allocate
        loop    .ephemeral
        jmp     .busy
.allocate:
        call    pmm_alloc_page
        test    eax,eax
        jz      .publish
        mov     rax,APP_ENOMEM
        jmp     .out
.publish:
        mov     r13,rdx
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_NET_DGRAM_BIND
        jne     .port_ready
        mov     eax,[r12+CPU_FRAME_RDX]
        mov     [r13+udp_local_ip],eax
.port_ready:
        mov     [r13 + udp_port], bx
        mov     byte [r13+udp_ttl],NET_SOCKET_TTL
        mov     eax,ebx
        cmp     r15d,SYSTEM_NET_DGRAM_OPEN
        jne     .owned
        ; A re-open, even on the same port, must not revive a stale handle.
        ; Skip zero and any live value on counter wrap.
.new_handle:
        inc     dword [net_udp_handle_next]
        jz      .new_handle
        mov     r11d,[net_udp_handle_next]
        call    net_udp_lookup
        test    rax,rax
        jnz     .new_handle
        mov     [r13+udp_handle],r11d
        mov     [r12+CPU_FRAME_RDX],rbx
        mov     eax,r11d
.owned:
        mov     [r13 + udp_owner], rbp
        bts     qword [net_udp_bound],rbx
        mov     rdx,[net_udp_sockets]
        mov     [r13+udp_next],rdx
        test    rdx,rdx
        jz      .first
        lea     rcx,[r13+udp_next]
        mov     [rdx+udp_link],rcx
.first:
        lea     rcx,[net_udp_sockets]
        mov     [r13+udp_link],rcx
        mov     [net_udp_sockets],r13
        inc     dword [net_udp_count]
        jmp     .out
.peek:
        xor     eax,eax
        cmp     byte [r13+udp_rx_count],0
        je      .out
        jmp     .packet
.receive:
        cmp     byte [r13 + udp_rx_count], 0
        jne     .packet
        cmp     byte [r13 + udp_tx_error], 0
        je      .busy
        mov     byte [r13 + udp_tx_error], 0
        jmp     .unreachable
.packet:
        movzx   eax,byte [r13+udp_rx_head]
        mov     rbx,r13
        call    net_udp_rx_slot
        mov     rbx,rax
        movzx   r14d, word [rbx + udp_rx_length]
        cmp     r15d,SYSTEM_NET_DGRAM_PEEK
        je      .size
        cmp     r14, [r12 + CPU_FRAME_RDX]
        ja      .overflow
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r14
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        lea     rdx, [rbx + udp_rx_data]
        cmp     r14, NET_UDP_PAYLOAD
        jbe     .copy_rx
        lea     rcx, [rbx + udp_rx_large]
        lea     rdi, [net_transport_pseudo]
        mov     r8d, r14d
        call    ip_pages_read
        lea     rdx, [net_transport_pseudo]
.copy_rx:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     r8, r14
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .signed
        ; Keep the head queued until validation and user copy both succeed.
        cmp     r14, NET_UDP_PAYLOAD
        jbe     .consume
        lea     rcx, [rbx + udp_rx_large]
        call    ip_pages_free
.consume:
        dec     byte [r13+udp_rx_count]
        jz      .empty
        inc     byte [r13+udp_rx_head]
        cmp     byte [r13+udp_rx_head],UDP_RX_LIMIT
        jb      .source
.empty:
        mov     byte [r13+udp_rx_head],0
.source:
        mov     edx, [rbx + udp_rx_ipv4]
        mov     [r12 + CPU_FRAME_RDX], rdx
        movzx   edx, word [rbx + udp_rx_port]
        mov     [r12 + CPU_FRAME_R8], rdx
.size:
        mov     rax, r14
        jmp     .out
.close:
        call    net_udp_unlink
        xor     eax, eax
        jmp     .out
.overflow:
        mov     eax, FS_EOVERFLOW
        jmp     .signed
.invalid:
        mov     eax, APP_EINVAL
        jmp     .signed
.missing:
        mov     eax, APP_ENOENT
        jmp     .signed
.busy:
        mov     eax, FS_EBUSY
        jmp     .signed
.unreachable:
        mov     eax, APP_ENOTREADY
.signed:
        cdqe
.out:
        app_leave
        ret

; RBX socket, EAX queue index. The first packet fits in the socket page.
; Additional pairs share a zeroed page until the endpoint closes.
net_udp_rx_slot:
        test    eax,eax
        jnz     .extra
        lea     rax,[rbx+udp_rx_first]
        ret
.extra:
        dec     eax
        mov     ecx,eax
        shr     ecx,1
        and     eax,1
        imul    eax,UDP_RX_SIZE
        mov     rdx,[rbx+udp_rx_pages+rcx*8]
        test    rdx,rdx
        jnz     .ready
        push    rax
        push    rcx
        sub     rsp,40
        call    pmm_alloc_page
        add     rsp,40
        pop     rcx
        pop     rax
        mov     [rbx+udp_rx_pages+rcx*8],rdx
        test    rdx,rdx
        jnz     .ready
        xor     eax,eax
        ret
.ready:
        add     rax,rdx
        ret

; RBP owner, R11D handle, RAX socket or zero.
net_udp_lookup:
        mov     rax,[net_udp_sockets]
.loop:
        test    rax,rax
        jz      .out
        cmp     [rax+udp_owner],rbp
        jne     .next
        cmp     [rax+udp_handle],r11d
        je      .out
.next:
        mov     rax,[rax+udp_next]
        jmp     .loop
.out:
        ret

; R13 socket. Release outstanding vectors without allocating queue slots.
net_udp_free_large:
        app_enter
        lea     rcx, [r13 + udp_tx_large]
        call    ip_pages_free
        lea     rcx, [r13 + udp_rx_first + udp_rx_large]
        call    ip_pages_free
        xor     ebx, ebx
.loop:
        mov     rbp, [r13 + udp_rx_pages + rbx*8]
        test    rbp, rbp
        jz      .next
        lea     rcx, [rbp + udp_rx_large]
        call    ip_pages_free
        lea     rcx, [rbp + UDP_RX_SIZE + udp_rx_large]
        call    ip_pages_free
.next:
        inc     ebx
        cmp     ebx, UDP_RX_LIMIT/2
        jb      .loop
        app_leave
        ret

; R13 socket. Repair the round-robin cursor before returning any pages.
net_udp_unlink:
        app_enter
        movzx   eax,word [r13+udp_port]
        btr     qword [net_udp_bound],rax
        dec     dword [net_udp_count]
        mov     rcx,[r13+udp_link]
        mov     rdx,[r13+udp_next]
        mov     [rcx],rdx
        test    rdx,rdx
        jz      .cursor
        mov     [rdx+udp_link],rcx
.cursor:
        cmp     [net_udp_cursor],r13
        jne     .pages
        mov     [net_udp_cursor],rdx
.pages:
        call    net_udp_free_large
        xor     ebx,ebx
.free:
        mov     rcx,[r13+udp_rx_pages+rbx*8]
        test    rcx,rcx
        jz      .next
        call    pmm_free_page
.next:
        inc     ebx
        cmp     ebx,UDP_RX_LIMIT/2
        jb      .free
        mov     rcx,r13
        call    pmm_free_page
        app_leave
        ret

net_udp_release_all:
        push    rbp
        sub     rsp,32
        xor     ebp,ebp
        call    net_udp_release
        add     rsp,32
        pop     rbp
        ret

net_udp_release:
        app_enter
        mov     r14,[net_udp_sockets]
.loop:
        test    r14,r14
        jz      .out
        mov     r13,r14
        mov     r14,[r13+udp_next]
        test    rbp,rbp
        jz      .release
        cmp     [r13+udp_owner],rbp
        jne     .loop
.release:
        call    net_udp_unlink
        jmp     .loop
.out:
        app_leave
        ret

; RSI IPv4 header and ECX IPv4 total bytes. IPv4 has already validated.
net_udp_receive:
        app_enter
        mov     r12, rsi
        sub     ecx, IP_HEADER
        cmp     ecx, UDP_HEADER
        jb      .out
        cmp     ecx, UDP_HEADER + NET_UDP_MAX
        ja      .out
        lea     r13, [r12 + IP_HEADER]
        movzx   eax, word [r13 + 4]
        xchg    al, ah
        cmp     eax, ecx
        jne     .out
        mov     r14d, eax
        cmp     word [r13 + 6], 0
        je      .dispatch
        call    net_transport_checksum
        test    ax, ax
        jnz     .out
.dispatch:
        movzx   eax, word [r13 + 2]
        xchg    al, ah
        mov     rbx,[net_udp_sockets]
.find:
        test    rbx,rbx
        jz      .out
        cmp     [rbx+udp_port],ax
        je      .deliver
        mov     rbx,[rbx+udp_next]
        jmp     .find
.deliver:
        mov     eax,[rbx+udp_local_ip]
        test    eax,eax
        jz      .peer
        cmp     eax,[r12+16]
        jne     .out
.peer:
        mov     eax,[rbx+udp_peer_ip]
        test    eax,eax
        jz      .enqueue
        cmp     eax,[r12+12]
        jne     .out
        mov     ax,[r13]
        xchg    al,ah
        cmp     ax,[rbx+udp_peer_port]
        jne     .out
.enqueue:
        movzx   eax,byte [rbx+udp_rx_count]
        cmp     eax,UDP_RX_LIMIT
        jae     .out
        add     al,[rbx+udp_rx_head]
        cmp     eax,UDP_RX_LIMIT
        jb      .tail
        sub     eax,UDP_RX_LIMIT
.tail:
        call    net_udp_rx_slot
        test    rax,rax
        jz      .out
        mov     r15,rax
        mov     eax, [r12 + 12]
        mov     [r15 + udp_rx_ipv4], eax
        mov     ax, [r13]
        xchg    al, ah
        mov     [r15 + udp_rx_port], ax
        sub     r14d, UDP_HEADER
        mov     [r15 + udp_rx_length], r14w
        mov     ecx, r14d
        lea     rsi, [r13 + UDP_HEADER]
        cmp     ecx, NET_UDP_PAYLOAD
        jbe     .inline
        mov     r8d, ecx
        xor     edx, edx
        lea     rcx, [r15 + udp_rx_large]
        call    ip_pages_write
        test    eax, eax
        jz      .publish
        lea     rcx, [r15 + udp_rx_large]
        call    ip_pages_free
        jmp     .out
.inline:
        lea     rdi, [r15 + udp_rx_data]
        rep movsb
.publish:
        inc     byte [rbx + udp_rx_count]
.out:
        app_leave
        ret

; R12 received ARP frame whose target IPv4/MAC and sender MAC were validated.
net_udp_arp_reply:
        mov     edx, [r12 + 28]
        mov     rcx,[net_udp_sockets]
.next:
        test    rcx,rcx
        jz      .done
        cmp     byte [rcx + udp_tx_state], UDP_RESOLVE
        jne     .advance
        cmp     [rcx + udp_next_ip], edx
        jne     .advance
        mov     eax, [r12 + 22]
        mov     dword [rcx + udp_next_mac], eax
        mov     ax, [r12 + 26]
        mov     word [rcx + udp_next_mac + 4], ax
        mov     byte [rcx + udp_tx_state], UDP_SEND
.advance:
        mov     rcx,[rcx+udp_next]
        jmp     .next
.done:
        ret

net_udp_tick:
        cmp     byte [net_ready], 0
        je      .skip
        app_enter
        mov     r13, [irq_tick_count]
        mov     r14d,[net_udp_count]
        test    r14d,r14d
        jz      .out
.next:
        mov     r12,[net_udp_cursor]
        test    r12,r12
        cmovz   r12,[net_udp_sockets]
        mov     rax,[r12+udp_next]
        mov     [net_udp_cursor],rax
        cmp     byte [r12 + udp_tx_state], 0
        je      .advance
        cmp     r13, [r12 + udp_deadline]
        jae     .expired
        call    net_reap_tx
        cmp     byte [net_tx_busy], 0
        jne     .advance
        cmp     byte [r12 + udp_tx_state], UDP_SEND
        je      .datagram
        cmp     r13, [r12 + udp_retry]
        jb      .advance
        lea     rax, [r13 + EVENT_TICKS_PER_SECOND / 2]
        mov     [r12 + udp_retry], rax
        mov     eax, [r12 + udp_next_ip]
        lea     rdi, [r12 + udp_next_mac]
        call    net_arp_lookup
        jnc     .request
        mov     byte [r12 + udp_tx_state], UDP_SEND
        jmp     .datagram
.request:
        call    net_arp_request
        jmp     .out
.expired:
        lea     rcx, [r12 + udp_tx_large]
        call    ip_pages_free
        mov     byte [r12 + udp_tx_state], 0
        mov     byte [r12 + udp_tx_error], 1
.advance:
        dec     r14d
        jnz     .next
        jmp     .out
.datagram:
        lea     rdi, [net_tx_frame]
        cmp     word [r12 + udp_tx_length], NET_UDP_PAYLOAD
        jbe     .frame
        cmp     dword [net_frag_left], 0
        jne     .advance
        lea     rdi, [net_frag_tx]
.frame:
        mov     rbp, rdi
        mov     eax, dword [r12 + udp_next_mac]
        mov     [rdi], eax
        mov     ax, word [r12 + udp_next_mac + 4]
        mov     [rdi + 4], ax
        mov     r8d, [r12 + udp_remote]
        movzx   edx, word [r12 + udp_tx_length]
        lea     r15d, [rdx + UDP_HEADER]
        lea     ecx, [r15 + IP_HEADER]
        movzx   r9d,byte [r12+udp_ttl]
        or      r9d,IP_UDP shl 8
        mov     edx,[net_ipv4]
        call    net_ipv4_out_ttl
        lea     rbx, [rdi + UDP_HEADER]  ; RDI points to the transport header
        mov     ax, [r12 + udp_port]
        xchg    al, ah
        mov     [rdi], ax
        mov     ax, [r12 + udp_remote_port]
        xchg    al, ah
        mov     [rdi + 2], ax
        mov     eax, r15d
        xchg    al, ah
        mov     [rdi + 4], ax
        mov     word [rdi + 6], 0
        mov     rdi, rbx
        lea     rsi, [r12 + udp_tx_data]
        movzx   ecx, word [r12 + udp_tx_length]
        cmp     ecx, NET_UDP_PAYLOAD
        jbe     .inline
        mov     r8d, ecx
        lea     rcx, [r12 + udp_tx_large]
        call    ip_pages_read
        lea     rcx, [r12 + udp_tx_large]
        call    ip_pages_free
        inc     word [net_frag_ident]
        mov     ax, [net_frag_ident]
        xchg    al, ah
        mov     [rbp + ETH_HEADER + 4], ax
        jmp     .check
.inline:
        rep movsb
.check:
        lea     rsi, [rbp + ETH_HEADER]
        mov     ecx, r15d
        call    net_transport_checksum
        mov     edx, 0xffff
        test    ax, ax
        cmovz   eax, edx
        mov     [rbx - 2], ax
        mov     byte [r12 + udp_tx_state], 0
        cmp     r15d, IP_FRAG_CHUNK
        jbe     .single
        call    net_frag_start
        jmp     .out
.single:
        lea     ecx, [r15 + ETH_HEADER + IP_HEADER]
        call    net_send
.out:
        app_leave
.skip:
        ret
