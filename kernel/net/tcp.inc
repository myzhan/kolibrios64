; TCP over IPv4. One unacknowledged outgoing segment per connection.
; All socket state is touched on the same serialized desktop / syscall path
; as UDP. A detached closing socket can outlive its initiating process.
TCP_SOCKETS = 16
TCP_TIME_WAIT_SLOTS = 256
TCP_TIME_WAIT_TICKS = 120 * EVENT_TICKS_PER_SECOND
TCP_HEADER = 20
TCP_RX_SIZE = 8192
TCP_MSS = 536                   ; IPv4 default, fits a 576-byte datagram
TCP_FREE = 0
TCP_ARP = 1
TCP_SYN_SENT = 2
TCP_CONNECTED = 3
TCP_FAILED = 4
TCP_TIME_WAIT = 5
TCP_LISTEN = 6
TCP_SYN_RECV = 7
TCP_FIN = 1
TCP_SYN = 2
TCP_RST = 4
TCP_PSH = 8
TCP_ACK = 16

virtual at 0
        tcp_owner       dq ?
        tcp_handle      dq ?    ; zero is the original process-default socket
        tcp_next_try    dq ?
        tcp_linger      dq ?
        tcp_parent      dq ?    ; nonzero only before accept
        tcp_remote      dd ?
        tcp_hop         dd ?
        tcp_una         dd ?    ; first unacknowledged sequence number
        tcp_nxt         dd ?    ; first sequence number not yet sent
        tcp_rcv         dd ?    ; next expected byte from the peer
        tcp_local_port  dw ?    ; both port fields in wire order
        tcp_remote_port dw ?
        tcp_window      dw ?
        tcp_mss         dw ?
        tcp_rx_len      dw ?
        tcp_tx_len      dw ?
        tcp_mac         rb 6
        tcp_state       db ?
        tcp_backlog     db ?
        tcp_retries     db ?
        tcp_ack_due     db ?
        tcp_peer_fin    db ?
        tcp_active_closer db ?
        tcp_our_fin     db ?    ; 0 open, 1 sent, 2 acknowledged
        align 8
        TCP_TIME_WAIT_SIZE = $
        tcp_tx          rb TCP_MSS
        tcp_rx          rb TCP_RX_SIZE
        align 8
        TCP_SOCKET_SIZE = $
end virtual

; RBP = task, R11 = handle. Detached sockets never match.
net_tcp_lookup:
        lea     r13, [net_tcp_sockets]
        mov     ecx, TCP_SOCKETS
.next:
        cmp     [r13 + tcp_owner], rbp
        jne     .advance
        cmp     qword [r13 + tcp_parent], 0
        jne     .advance
        cmp     [r13 + tcp_handle],r11
        je      .out
.advance:
        add     r13, TCP_SOCKET_SIZE
        loop    .next
        xor     r13d, r13d
.out:
        ret

app_h_tcp:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        xor     r11d,r11d
        mov     rax,[r12+CPU_FRAME_RDI]
        cmp     eax,SYSTEM_NET_STREAM_OPEN
        jb      .lookup
        jne     .handle
        xor     r13d,r13d
        jmp     .open
.handle:
        mov     r11,[r12+CPU_FRAME_R10]
        test    r11,r11
        jz      .invalid
        sub     eax,SYSTEM_NET_STREAM_SEND-SYSTEM_NET_TCP_SEND
        cmp     eax,SYSTEM_NET_TCP_CLOSE+1
        jne     .lookup
        mov     eax,SYSTEM_NET_TCP_STATUS
.lookup:
        call    net_tcp_lookup
        cmp     eax,SYSTEM_NET_TCP_CONNECT
        je      .open
        test    r13, r13
        jz      .missing
        cmp     eax, SYSTEM_NET_TCP_CLOSE
        je      .close
        cmp     byte [r13 + tcp_state], TCP_FAILED
        je      .unreachable
        cmp     eax,SYSTEM_NET_TCP_STATUS
        je      .status
        cmp     byte [r13 + tcp_state], TCP_CONNECTED
        jne     .again
        mov     r14, [r12 + CPU_FRAME_RDX]
        test    r14, r14
        jz      .invalid
        mov     rcx, [r12 + CPU_FRAME_RSI]
        cmp     eax, SYSTEM_NET_TCP_RECV
        je      .receive
        cmp     word [r13 + tcp_tx_len], 0
        jne     .again
        movzx   eax, word [r13 + tcp_mss]
        movzx   edx, word [r13 + tcp_window]
        cmp     eax, edx
        cmova   eax, edx
        ; Queue one octet at a closed window. Its retransmissions probe for
        ; a lost window update until the peer acknowledges or reopens.
        mov     edx, 1
        test    eax, eax
        cmovz   eax, edx
        cmp     r14, rax
        cmova   r14, rax
        mov     rdx, r14
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [r13 + tcp_tx]
        mov     r8, r14
        call    app_copy_from_user
        test    eax, eax
        jnz     .signed
        mov     [r13 + tcp_tx_len], r14w
        call    tcp_retry_now
        jmp     .count
.status:
        xor     eax,eax
        cmp     byte [r13+tcp_state],TCP_CONNECTED
        sete    al
        jmp     .out
.receive:
        movzx   eax, word [r13 + tcp_rx_len]
        test    eax, eax
        jnz     .copy
        cmp     byte [r13 + tcp_peer_fin], 0
        je      .again
        jmp     .out
.copy:
        cmp     r14, rax
        cmova   r14, rax
        mov     rdx, r14
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [r13 + tcp_rx]
        mov     r8, r14
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .signed
        sub     [r13 + tcp_rx_len], r14w
        movzx   ecx, word [r13 + tcp_rx_len]
        lea     rdi, [r13 + tcp_rx]
        lea     rsi, [rdi + r14]
        rep movsb
        mov     byte [r13 + tcp_ack_due], 1
.count:
        mov     rax, r14
        jmp     .out
.open:
        test    r13, r13
        jnz     .again
        cmp     byte [net_ready], 0
        je      .unreachable
        mov     r14, [r12 + CPU_FRAME_RSI]
        mov     eax, r14d
        cmp     rax, r14
        jne     .invalid
        test    al, al
        jz      .invalid
        cmp     al, 224
        jae     .invalid
        call    net_next_hop
        test    eax, eax
        jz      .unreachable
        mov     ebx, eax
        mov     r15, [r12 + CPU_FRAME_RDX]
        lea     rax, [r15-1]
        cmp     rax, 65534
        ja      .invalid
        lea     r13, [net_tcp_sockets]
        mov     ecx, TCP_SOCKETS
.free:
        cmp     byte [r13 + tcp_state], TCP_FREE
        je      .allocate
        add     r13, TCP_SOCKET_SIZE
        loop    .free
        mov     eax, APP_ENOMEM
        jmp     .signed
.allocate:
        call    tcp_init_slot
        mov     [r13 + tcp_remote], r14d
        mov     [r13 + tcp_hop], ebx
        mov     eax, r15d
        xchg    al, ah
        mov     [r13 + tcp_remote_port], ax
.port:
        mov     ax, [net_tcp_port_next]
        inc     word [net_tcp_port_next]
        or      word [net_tcp_port_next], 0xc000
        xchg    al, ah
        lea     rdi, [net_tcp_sockets]
        mov     ecx, TCP_SOCKETS
.used:
        cmp     byte [rdi + tcp_state], TCP_FREE
        je      .advance
        cmp     [rdi + tcp_local_port], ax
        je      .port
.advance:
        add     rdi, TCP_SOCKET_SIZE
        loop    .used
        call    tcp_time_wait_port
        jc      .port
        mov     [r13 + tcp_local_port], ax
        mov     [r13 + tcp_owner], rbp
        mov     byte [r13 + tcp_state], TCP_ARP
        xor     eax,eax
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_NET_STREAM_OPEN
        jne     .out
        call    tcp_assign_handle
        jmp     .out
.close:
        call    tcp_detach
        xor     eax, eax
        jmp     .out
.missing:
        mov     eax, APP_ENOENT
        jmp     .signed
.invalid:
        mov     eax, APP_EINVAL
        jmp     .signed
.again:
        mov     eax, FS_EBUSY
        jmp     .signed
.unreachable:
        mov     eax, APP_ENOTREADY
.signed:
        cdqe
.out:
        app_leave
        ret

tcp_init_slot:
        mov     rdi, r13
        xor     eax, eax
        mov     ecx, TCP_SOCKET_SIZE / 8
        rep stosq
        rdtsc
        xor     eax, edx
        mov     [r13 + tcp_una], eax
        mov     [r13 + tcp_nxt], eax
        mov     word [r13 + tcp_mss], TCP_MSS
        ret
tcp_assign_handle:
        inc     qword [net_tcp_handle_next]
        mov     rax, [net_tcp_handle_next]
        mov     [r13 + tcp_handle], rax
        ret

net_tcp_release:
        push    r13
        push    r14
        lea     r13,[net_tcp_sockets]
        mov     r14d,TCP_SOCKETS
.next:
        cmp     [r13+tcp_owner],rbp
        jne     .advance
        call    tcp_detach
.advance:
        add     r13,TCP_SOCKET_SIZE
        dec     r14d
        jnz     .next
        pop     r14
        pop     r13
        ret

tcp_detach:
        cmp     byte [r13 + tcp_state], TCP_LISTEN
        je      tcp_listener_close
        cmp     qword [r13 + tcp_parent], 0
        jne     tcp_free
        mov     qword [r13 + tcp_owner], 0
        cmp     byte [r13 + tcp_state], TCP_CONNECTED
        jne     tcp_free
        ; Keep receiving and acknowledging while remaining TX bytes and FIN drain.
        mov     word [r13 + tcp_rx_len], 0
        mov     rax, [irq_tick_count]
        add     rax, 60 * EVENT_TICKS_PER_SECOND
        mov     [r13 + tcp_linger], rax
        ret
tcp_fail:
        cmp     qword [r13 + tcp_parent], 0
        jne     tcp_free
        cmp     qword [r13 + tcp_owner], 0
        je      tcp_free
        mov     byte [r13 + tcp_state], TCP_FAILED
        ret
tcp_free:
        mov     qword [r13 + tcp_owner], 0
        mov     qword [r13 + tcp_parent], 0
        mov     byte [r13 + tcp_state], TCP_FREE
        ret
tcp_retry_now:
        mov     byte [r13 + tcp_retries], 0
        mov     qword [r13 + tcp_next_try], 0
        ret

; R12 points at a validated ARP reply.
net_tcp_arp_reply:
        lea     rdx, [net_tcp_sockets]
        mov     ecx, TCP_SOCKETS
.next:
        cmp     byte [rdx + tcp_state], TCP_ARP
        jne     .advance
        mov     eax, [r12 + 28]
        cmp     eax, [rdx + tcp_hop]
        jne     .advance
        mov     eax, [r12 + 22]
        mov     dword [rdx + tcp_mac], eax
        mov     ax, [r12 + 26]
        mov     word [rdx + tcp_mac + 4], ax
        mov     byte [rdx + tcp_state], TCP_SYN_SENT
        mov     byte [rdx + tcp_retries], 0
        mov     qword [rdx + tcp_next_try], 0
.advance:
        add     rdx, TCP_SOCKET_SIZE
        loop    .next
        ret

; RSI IPv4 header, ECX total validated IPv4 bytes. R12 = TCP header,
; R13 = socket, R14D = payload size, R15 = first payload byte.
net_tcp_receive:
        app_enter
        mov     rbp, rsi
        sub     ecx, IP_HEADER
        cmp     ecx, TCP_HEADER
        jb      .out
        cmp     ecx, 1500 - IP_HEADER
        ja      .out
        lea     r12, [rbp + IP_HEADER]
        movzx   eax, byte [r12 + 12]
        shr     eax, 4
        shl     eax, 2
        cmp     eax, TCP_HEADER
        jb      .out
        mov     r14d, ecx
        sub     r14d, eax
        jb      .out
        lea     r15, [r12 + rax]
        call    net_transport_checksum
        test    ax, ax
        jnz     .out
        lea     r13, [net_tcp_sockets]
        mov     ecx, TCP_SOCKETS
.find:
        cmp     byte [r13 + tcp_state], TCP_SYN_SENT
        jb      .next
        cmp     byte [r13 + tcp_state], TCP_LISTEN
        je      .next
        mov     ax, [r12 + 2]
        cmp     ax, [r13 + tcp_local_port]
        jne     .next
        mov     ax, [r12]
        cmp     ax, [r13 + tcp_remote_port]
        jne     .next
        mov     eax, [rbp + 12]
        cmp     eax, [r13 + tcp_remote]
        je      .found
.next:
        add     r13, TCP_SOCKET_SIZE
        loop    .find
        call    tcp_time_wait_receive
        jc      .out
        call    tcp_receive_listener
        jmp     .out
.found:
        mov     ebx, [r12 + 4]
        bswap   ebx
        mov     edx, [r12 + 8]
        bswap   edx
        cmp     byte [r13 + tcp_state], TCP_SYN_RECV
        je      .incoming_ack
        cmp     byte [r13 + tcp_state], TCP_SYN_SENT
        jne     .synchronized
        test    byte [r12 + 13], TCP_ACK
        jz      .out
        mov     eax, edx
        sub     eax, [r13 + tcp_una]
        cmp     eax, 1
        jne     .out
        cmp     edx, [r13 + tcp_nxt]
        jne     .out
        test    byte [r12 + 13], TCP_RST
        jnz     .reset
        test    byte [r12 + 13], TCP_SYN
        jz      .out
        call    tcp_read_mss
        jc      .out
.opened:
        mov     [r13 + tcp_una], edx
        inc     ebx
        mov     [r13 + tcp_rcv], ebx
        mov     byte [r13 + tcp_state], TCP_CONNECTED
        mov     byte [r13 + tcp_ack_due], 1
        call    tcp_retry_now
        jmp     .window
.incoming_ack:
        mov     al, [r12 + 13]
        test    al, TCP_RST
        jnz     .incoming_reset
        test    al, TCP_SYN
        jnz     .repeat_syn
        test    al, TCP_ACK
        jz      .out
        cmp     ebx, [r13 + tcp_rcv]
        jne     .out
        mov     eax, edx
        sub     eax, [r13 + tcp_una]
        cmp     eax, 1
        jne     .out
        cmp     edx, [r13 + tcp_nxt]
        jne     .out
        mov     [r13 + tcp_una], edx
        mov     byte [r13 + tcp_state], TCP_CONNECTED
        call    tcp_assign_handle
        call    tcp_pending_deadline
        call    tcp_retry_now
        jmp     .window
.incoming_reset:
        cmp     ebx, [r13 + tcp_rcv]
        je      .reset
        jmp     .out
.repeat_syn:
        inc     ebx
        cmp     ebx, [r13 + tcp_rcv]
        jne     .out
        mov     qword [r13 + tcp_next_try], 0
        jmp     .out
.synchronized:
        cmp     byte [r13 + tcp_state], TCP_FAILED
        je      .out
        cmp     byte [r13 + tcp_state], TCP_TIME_WAIT
        jne     .live
        test    byte [r12 + 13], TCP_FIN
        jz      .out
        lea     eax, [rbx+r14+1]
        cmp     eax, [r13 + tcp_rcv]
        jne     .out
        mov     rax, [irq_tick_count]
        add     rax, TCP_TIME_WAIT_TICKS
        mov     [r13 + tcp_linger], rax
        jmp     .ack
.live:
        test    byte [r12 + 13], TCP_RST
        jz      .sequence
        cmp     ebx, [r13 + tcp_rcv]
        je      .reset
        jmp     .out
.sequence:
        test    byte [r12 + 13], TCP_SYN
        jnz     .ack
        test    byte [r12 + 13], TCP_ACK
        jz      .out
        mov     eax, ebx
        sub     eax, [r13 + tcp_rcv]
        jg      .ack
        jz      .acknowledged
        neg     eax
        cmp     eax, r14d
        ja      .ack
        sub     r14d, eax
        add     r15, rax
.acknowledged:
        mov     eax, edx
        sub     eax, [r13 + tcp_nxt]
        jg      .ack
        mov     eax, edx
        sub     eax, [r13 + tcp_una]
        js      .payload
        jz      .window
        mov     [r13 + tcp_una], edx
        cmp     byte [r13 + tcp_our_fin], 1
        jne     .data_ack
        mov     byte [r13 + tcp_our_fin], 2
        jmp     .window
.data_ack:
        sub     [r13 + tcp_tx_len], ax
        movzx   ecx, word [r13 + tcp_tx_len]
        lea     rdi, [r13 + tcp_tx]
        lea     rsi, [rdi + rax]
        rep movsb
        call    tcp_retry_now
.window:
        mov     ax, [r12 + 14]
        xchg    al, ah
        cmp     word [r13 + tcp_window], 0
        jne     .new_window
        test    ax, ax
        jz      .new_window
        call    tcp_retry_now
.new_window:
        mov     [r13 + tcp_window], ax
.payload:
        test    r14d, r14d
        jz      .fin
        cmp     byte [r13 + tcp_peer_fin], 0
        jne     .ack
        cmp     qword [r13 + tcp_owner], 0
        je      .accepted
        movzx   eax, word [r13 + tcp_rx_len]
        mov     ecx, TCP_RX_SIZE
        sub     ecx, eax
        cmp     r14d, ecx
        jbe     .store
        ; Only advance through the advertised window. FIN lies beyond it.
        add     [r13 + tcp_rcv], ecx
        add     [r13 + tcp_rx_len], cx
        lea     rdi, [r13 + tcp_rx + rax]
        mov     rsi, r15
        rep movsb
        jmp     .ack
.store:
        lea     rdi, [r13 + tcp_rx + rax]
        mov     rsi, r15
        mov     ecx, r14d
        rep movsb
        add     [r13 + tcp_rx_len], r14w
.accepted:
        add     [r13 + tcp_rcv], r14d
        mov     byte [r13 + tcp_ack_due], 1
.fin:
        test    byte [r12 + 13], TCP_FIN
        jz      .done
        cmp     byte [r13 + tcp_peer_fin], 0
        jne     .ack
        cmp     word [r13 + tcp_rx_len], TCP_RX_SIZE
        je      .ack
        inc     dword [r13 + tcp_rcv]
        mov     byte [r13 + tcp_peer_fin], 1
        mov     byte [r13 + tcp_ack_due], 1
.done:
        cmp     byte [r13 + tcp_our_fin], 2
        jne     .out
        cmp     byte [r13 + tcp_peer_fin], 0
        je      .out
        ; The passive closer can release once the peer ACKs its FIN.
        cmp     byte [r13 + tcp_active_closer], 0
        jne     .linger
        call    tcp_free
        jmp     .out
.linger:
        mov     byte [r13 + tcp_state], TCP_TIME_WAIT
        mov     rax, [irq_tick_count]
        add     rax, TCP_TIME_WAIT_TICKS
        mov     [r13 + tcp_linger], rax
        call    tcp_time_wait_retire
        jmp     .out
.reset:
        call    tcp_fail
        jmp     .out
.ack:
        mov     byte [r13 + tcp_ack_due], 1
.out:
        app_leave
        ret

tcp_read_mss:
        ; Limit outgoing segments to the smaller of our default and peer MSS.
        lea     rsi, [r12 + TCP_HEADER]
.option:
        cmp     rsi, r15
        jae     .valid
        lodsb
        test    al, al
        jz      .valid
        cmp     al, 1
        je      .option
        cmp     rsi, r15
        jae     .invalid
        movzx   ecx, byte [rsi]
        cmp     ecx, 2
        jb      .invalid
        lea     rdi, [rsi + rcx - 1]
        cmp     rdi, r15
        ja      .invalid
        cmp     al, 2
        jne     .option_next
        cmp     ecx, 4
        jne     .invalid
        movzx   eax, word [rsi + 1]
        xchg    al, ah
        test    eax, eax
        jz      .invalid
        cmp     ax, [r13 + tcp_mss]
        jae     .option_next
        mov     [r13 + tcp_mss], ax
.option_next:
        mov     rsi, rdi
        jmp     .option
.valid:
        clc
        ret
.invalid:
        stc
        ret

net_tcp_tick:
        cmp     byte [net_ready], 0
        je      .skip
        app_enter
        mov     rbp, [irq_tick_count]
        call    tcp_time_wait_ack
        jc      .out
        mov     r14d, TCP_SOCKETS
.next:
        mov     eax, [net_tcp_cursor]
        inc     dword [net_tcp_cursor]
        and     dword [net_tcp_cursor], TCP_SOCKETS-1
        imul    eax, TCP_SOCKET_SIZE
        lea     r13, [net_tcp_sockets + rax]
        cmp     byte [r13 + tcp_state], TCP_FREE
        je      .advance
        cmp     byte [r13 + tcp_state], TCP_FAILED
        je      .advance
        cmp     byte [r13 + tcp_state], TCP_LISTEN
        je      .advance
        cmp     qword [r13 + tcp_parent], 0
        jne     .check_linger
        cmp     qword [r13 + tcp_owner], 0
        jne     .ready
.check_linger:
        cmp     rbp, [r13 + tcp_linger]
        jb      .ready
        call    tcp_free
        jmp     .advance
.ready:
        call    net_reap_tx
        cmp     byte [net_tx_busy], 0
        jne     .out
        cmp     byte [r13 + tcp_state], TCP_ARP
        je      .retry
        cmp     byte [r13 + tcp_state], TCP_SYN_SENT
        je      .retry
        cmp     byte [r13 + tcp_state], TCP_SYN_RECV
        je      .retry
        cmp     byte [r13 + tcp_state], TCP_TIME_WAIT
        je      .pending_ack
        cmp     word [r13 + tcp_tx_len], 0
        jne     .retry
        cmp     qword [r13 + tcp_owner], 0
        jne     .pending_ack
        cmp     byte [r13 + tcp_our_fin], 2
        je      .pending_ack
        cmp     byte [r13 + tcp_our_fin], 0
        jne     .retry
        call    tcp_retry_now
.retry:
        cmp     rbp, [r13 + tcp_next_try]
        jb      .pending_ack
        movzx   ecx, byte [r13 + tcp_retries]
        cmp     ecx, 6
        jb      .backoff
        cmp     byte [r13 + tcp_state], TCP_CONNECTED
        jne     .expired
        cmp     word [r13 + tcp_window], 0
        jne     .expired
        cmp     word [r13 + tcp_tx_len], 0
        je      .expired
        mov     ecx, 5
        mov     [r13 + tcp_retries], cl
.backoff:
        mov     eax, EVENT_TICKS_PER_SECOND
        shl     eax, cl
        add     rax, rbp
        mov     [r13 + tcp_next_try], rax
        inc     byte [r13 + tcp_retries]
        cmp     byte [r13 + tcp_state], TCP_ARP
        jne     .transport
        mov     eax, [r13 + tcp_hop]
        call    net_arp_request
        jmp     .out
.expired:
        call    tcp_fail
.advance:
        dec     r14d
        jnz     .next
        jmp     .out
.pending_ack:
        cmp     byte [r13 + tcp_ack_due], 0
        je      .advance
        mov     r10d, [r13 + tcp_nxt]
        mov     ebx, TCP_ACK
        xor     r15d, r15d
        jmp     .emit
.transport:
        mov     r10d, [r13 + tcp_una]
        cmp     byte [r13 + tcp_state], TCP_SYN_SENT
        je      .syn
        cmp     byte [r13 + tcp_state], TCP_SYN_RECV
        jne     .connected
        mov     ebx, TCP_SYN or TCP_ACK
        jmp     .sequence_byte
.syn:
        mov     ebx, TCP_SYN
        jmp     .sequence_byte
.connected:
        movzx   r15d, word [r13 + tcp_tx_len]
        test    r15d, r15d
        jz      .fin
        lea     eax, [r10+r15]
        mov     [r13 + tcp_nxt], eax
        mov     ebx, TCP_ACK or TCP_PSH
        jmp     .emit
.fin:
        cmp     byte [r13 + tcp_our_fin], 0
        jne     .repeat_fin
        cmp     byte [r13 + tcp_peer_fin], 0
        sete    byte [r13 + tcp_active_closer]
.repeat_fin:
        mov     byte [r13 + tcp_our_fin], 1
        mov     ebx, TCP_ACK or TCP_FIN
.sequence_byte:
        lea     eax, [r10+1]
        mov     [r13 + tcp_nxt], eax
        xor     r15d, r15d
.emit:
        mov     byte [r13 + tcp_ack_due], 0
        call    tcp_send_segment
.out:
        app_leave
.skip:
        ret

; R13 = socket, EBX flags, R10D sequence, R15D number of queued data bytes.
tcp_send_segment:
        lea     rdi, [net_tx_frame]
        mov     eax, dword [r13 + tcp_mac]
        mov     [rdi], eax
        mov     ax, word [r13 + tcp_mac + 4]
        mov     [rdi + 4], ax
        lea     ecx, [r15 + TCP_HEADER + IP_HEADER]
        mov     r8d, [r13 + tcp_remote]
        mov     r9d, IP_TCP
        call    net_ipv4_out
        mov     ax, [r13 + tcp_local_port]
        stosw
        mov     ax, [r13 + tcp_remote_port]
        stosw
        mov     eax, r10d
        bswap   eax
        stosd
        mov     eax, [r13 + tcp_rcv]
        bswap   eax
        stosd
        mov     al, 0x50
        stosb
        mov     eax, ebx
        stosb
        mov     eax, TCP_RX_SIZE
        sub     ax, [r13 + tcp_rx_len]
        xchg    al, ah
        stosw
        xor     eax, eax
        stosd
        lea     rsi, [r13 + tcp_tx]
        mov     ecx, r15d
        rep movsb
        lea     rsi, [net_tx_frame + ETH_HEADER]
        lea     ecx, [r15 + TCP_HEADER]
        call    net_transport_checksum
        mov     [net_tx_frame + ETH_HEADER + IP_HEADER + 16], ax
        lea     ecx, [r15 + TCP_HEADER + IP_HEADER + ETH_HEADER]
        jmp     net_send
