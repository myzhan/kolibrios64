; UDP over IPv4, RFC 768. Socket state lives in the kernel and uses the
; process lifetime. Receive depth matches network/socket.inc in the original.
UDP_RX_LIMIT = 10
virtual at 0
        udp_rx_ipv4   dd ?
        udp_rx_port   dw ?
        udp_rx_length dw ?
        udp_rx_data   rb NET_UDP_PAYLOAD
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
        udp_cache_end  dq ?
        udp_handle     dd ?     ; zero reserves the process-default endpoint
        udp_port       dw ?
        udp_tx_state   db ?
        udp_tx_error   db ?
        udp_rx_count   db ?
        udp_rx_head    db ?
        udp_next_mac   rb 6
        align 4
        udp_remote     dd ?
        udp_next_ip    dd ?
        udp_remote_port dw ?
        udp_tx_length  dw ?
        udp_tx_data    rb NET_UDP_PAYLOAD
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
        cmp     r15d,SYSTEM_NET_DGRAM_PEEK
        je      .peek
        cmp     r15d, SYSTEM_NET_UDP_CLOSE
        je      .close
        cmp     r15d, SYSTEM_NET_UDP_RECV
        je      .receive
        cmp     byte [net_ready], 0
        je      .unreachable
        cmp     byte [r13 + udp_tx_state], 0
        jne     .busy
        mov     r14, [r12 + CPU_FRAME_RDX]
        cmp     r14, NET_UDP_PAYLOAD
        ja      .invalid
        mov     r15, [r12 + CPU_FRAME_R10]
        mov     eax, r15d
        cmp     rax, r15
        jne     .invalid
        cmp     al, 224
        jae     .invalid
        test    al, al
        jz      .invalid
        mov     rbx, [r12 + CPU_FRAME_R8]
        lea     rax, [rbx - 1]
        cmp     rax, 65534
        ja      .invalid
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r14
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [r13 + udp_tx_data]
        mov     r8, r14
        call    app_copy_from_user
        test    eax, eax
        jnz     .signed
        mov     [r13 + udp_remote], r15d
        mov     eax, r15d
        call    net_next_hop
        test    eax, eax
        jz      .unreachable
        cmp     [r13 + udp_next_ip], eax
        je      .same_hop
        mov     [r13 + udp_next_ip], eax
        mov     qword [r13 + udp_cache_end], 0
.same_hop:
        mov     [r13 + udp_remote_port], bx
        mov     [r13 + udp_tx_length], r14w
        mov     rax, [irq_tick_count]
        mov     [r13 + udp_retry], rax
        lea     rdx, [rax + UDP_DEADLINE]
        mov     [r13 + udp_deadline], rdx
        mov     byte [r13 + udp_tx_error], 0
        mov     ecx, UDP_RESOLVE
        mov     edx, UDP_SEND
        cmp     rax, [r13 + udp_cache_end]
        cmovb   ecx, edx
        mov     [r13 + udp_tx_state], cl
        mov     rax, r14
        jmp     .out
.open:
        cmp     byte [net_ready], 0
        je      .unreachable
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
        mov     [r13 + udp_port], bx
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
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [rbx + udp_rx_data]
        mov     r8, r14
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .signed
        ; Keep the head queued until validation and user copy both succeed.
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
        cmp     ecx, UDP_HEADER + NET_UDP_PAYLOAD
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
        lea     rdi, [r15 + udp_rx_data]
        rep movsb
        inc     byte [rbx + udp_rx_count]
.out:
        app_leave
        ret

; R12 received ARP frame whose target IPv4/MAC and sender MAC were validated.
net_udp_arp_reply:
        mov     r9, [irq_tick_count]
        add     r9, 30 * EVENT_TICKS_PER_SECOND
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
        mov     [rcx + udp_cache_end], r9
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
        call    net_arp_request
        jmp     .out
.expired:
        mov     byte [r12 + udp_tx_state], 0
        mov     byte [r12 + udp_tx_error], 1
.advance:
        dec     r14d
        jnz     .next
        jmp     .out
.datagram:
        lea     rdi, [net_tx_frame]
        mov     eax, dword [r12 + udp_next_mac]
        mov     [rdi], eax
        mov     ax, word [r12 + udp_next_mac + 4]
        mov     [rdi + 4], ax
        mov     r8d, [r12 + udp_remote]
        movzx   edx, word [r12 + udp_tx_length]
        lea     r15d, [rdx + UDP_HEADER]
        lea     ecx, [r15 + IP_HEADER]
        mov     r9d, IP_UDP
        call    net_ipv4_out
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
        rep movsb
        lea     rsi, [net_tx_frame + ETH_HEADER]
        mov     ecx, r15d
        call    net_transport_checksum
        mov     edx, 0xffff
        test    ax, ax
        cmovz   eax, edx
        mov     [rbx - 2], ax
        lea     ecx, [r15 + ETH_HEADER + IP_HEADER]
        mov     byte [r12 + udp_tx_state], 0
        call    net_send
.out:
        app_leave
.skip:
        ret
