; TCP over IPv4. Paged send and receive rings with cumulative ACKs.
; All socket state is touched on the same serialized desktop / syscall path
; as UDP. A detached closing socket can outlive its initiating process.
TCP_MAX_BACKLOG = 20           ; original network/stack.inc
TCP_TIME_WAIT_SLOTS = 256
TCP_TIME_WAIT_TICKS = 120 * EVENT_TICKS_PER_SECOND
TCP_HEADER = 20
TCP_TX_CAPACITY = 4096 * 32       ; network/stack.inc SOCKET_BUFFER_SIZE
TCP_TX_PAGES = TCP_TX_CAPACITY / MM_PAGE_SIZE
TCP_RX_DEFAULT = 8192
TCP_RX_SCALE = 2
TCP_RX_MAX = 128 * 1024
TCP_RX_PAGES = TCP_RX_MAX / MM_PAGE_SIZE
TCP_RX_MAPS = TCP_RX_PAGES / 8   ; one bit per position in the receive ring
TCP_MAX_MSS = 1500 - IP_HEADER - TCP_HEADER
TCP_MSS = 536                   ; IPv4 default, fits a 576-byte datagram
TCP_FREE = 0
TCP_ARP = 1
TCP_SYN_SENT = 2
TCP_CONNECTED = 3
TCP_FAILED = 4
TCP_TIME_WAIT = 5
TCP_LISTEN = 6
TCP_SYN_RECV = 7
TCP_BOUND = 8                   ; reserved port, no packets or pending opens
TCP_FIN = 1
TCP_SYN = 2
TCP_RST = 4
TCP_PSH = 8
TCP_ACK = 16
TCP_TS_BYTES = 12                ; two NOPs and the ten-byte timestamp
TCP_PAWS_IDLE = 24 * 24 * 60 * 60 * EVENT_TICKS_PER_SECOND

virtual at 0
        tcp_owner       dq ?
        tcp_handle      dq ?    ; zero is the original process-default socket
        tcp_next_try    dq ?
        tcp_linger      dq ?
        tcp_parent      dq ?    ; nonzero only before accept
        tcp_ts_age      dq ?    ; tick when TS.Recent was updated
        tcp_ts_recent   dd ?
        tcp_last_ack    dd ?
        tcp_local_ip    dd ?
        tcp_remote      dd ?
        tcp_hop         dd ?
        tcp_una         dd ?    ; first unacknowledged sequence number
        tcp_nxt         dd ?    ; first sequence number not yet sent
        tcp_rcv         dd ?    ; next expected byte from the peer
        tcp_local_port  dw ?    ; both port fields in wire order
        tcp_remote_port dw ?
        tcp_window      dd ?    ; peer window in bytes after scaling
        tcp_rx_capacity dd ?
        tcp_rx_len      dd ?
        tcp_snd_scale   db ?
        tcp_rcv_scale   db ?    ; zero unless both sides exchanged WS
        tcp_mss         dw ?
        tcp_fast        db ?    ; 1 retry pending, 2 fast recovery
        tcp_mac         rb 6
        tcp_loop        db ?
        tcp_state       db ?
        tcp_backlog     db ?
        tcp_retries     db ?
        tcp_dupacks     db ?
        tcp_ack_due     db ?
        tcp_timestamps  db ?    ; zero TSval is valid
        tcp_peer_fin    db ?
        tcp_active_closer db ?
        tcp_ttl         db ?
        tcp_our_fin     db ?    ; 0 open, 1 sent, 2 acknowledged
        align 8
        TCP_TIME_WAIT_SIZE = $
        tcp_tx_head     dd ?
        tcp_tx_len      dd ?    ; unacknowledged prefix + unsent suffix
        tcp_cwnd        dd ?
        tcp_ssthresh    dd ?
        tcp_tx_pages    rq TCP_TX_PAGES
        tcp_next        dq ?
        tcp_link        dq ?
        tcp_rx_pages    rq TCP_RX_PAGES
        tcp_rx_maps     rq TCP_RX_MAPS
        tcp_rx_queued   dd ?    ; unique bytes beyond the first gap
        tcp_fin_seq     dd ?
        tcp_wl1         dd ?    ; sequence of latest window update
        tcp_wl2         dd ?    ; ACK of latest window update
        tcp_wl_valid    db ?
        tcp_fin_pending db ?
        align 4
        tcp_number      dd ?
        tcp_rx_head     dd ?
        tcp_srtt        dd ?    ; smoothed RTT in eighths of a tick
        tcp_rttvar      dd ?    ; mean absolute deviation in quarter ticks
        tcp_sample      dq ?    ; first transmission tick + 1, zero if ambiguous
        align 8
        TCP_SOCKET_SIZE = $
end virtual

; RBP = task, R11 = handle. Detached sockets never match.
net_tcp_lookup:
        mov     r13,[net_tcp_sockets]
.next:
        test    r13,r13
        jz      .out
        cmp     [r13 + tcp_owner], rbp
        jne     .advance
        cmp     qword [r13 + tcp_parent], 0
        jne     .advance
        cmp     [r13 + tcp_handle],r11
        je      .out
.advance:
        mov     r13,[r13+tcp_next]
        jmp     .next
.out:
        ret

app_h_tcp:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        xor     r11d,r11d
        mov     rax,[r12+CPU_FRAME_RDI]
        cmp     eax,SYSTEM_NET_STREAM_BIND
        je      .bind
        ja      .bound_op
        cmp     eax,SYSTEM_NET_TCP_TRANSFER
        je      .transfer
        cmp     eax,SYSTEM_NET_STREAM_OPEN
        jb      .lookup
        jne     .handle
        xor     r13d,r13d
        jmp     .open
.handle:
        mov     r11,[r12+CPU_FRAME_R10]
        cmp     eax,SYSTEM_NET_STREAM_TTL
        je      .lookup
        cmp     eax,SYSTEM_NET_STREAM_PEEK
        je      .lookup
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
        cmp     eax,SYSTEM_NET_STREAM_TTL
        jne     .io
        lea     rcx,[r13+tcp_ttl]
        call    net_socket_ttl
        jmp     .out
.io:
        cmp     eax, SYSTEM_NET_TCP_CLOSE
        je      .close
        cmp     byte [r13 + tcp_state], TCP_FAILED
        je      .unreachable
        cmp     eax,SYSTEM_NET_TCP_STATUS
        je      .status
        cmp     byte [r13 + tcp_state], TCP_CONNECTED
        jne     .again
        cmp     eax,SYSTEM_NET_STREAM_PEEK
        je      .receive
        mov     r14, [r12 + CPU_FRAME_RDX]
        test    r14, r14
        jz      .invalid
        mov     rcx, [r12 + CPU_FRAME_RSI]
        cmp     eax, SYSTEM_NET_TCP_RECV
        je      .receive
        mov     eax, TCP_TX_CAPACITY
        sub     eax, [r13 + tcp_tx_len]
        jz      .again
        cmp     r14, rax
        cmova   r14, rax
        mov     rdx, r14
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        call    tcp_tx_append
        test    eax, eax
        jnz     .signed
        cmp     dword [r13 + tcp_tx_len], 0
        jne     .append
        call    tcp_retry_now
.append:
        add     [r13 + tcp_tx_len], r14d
        jmp     .count
.status:
        xor     eax,eax
        cmp     byte [r13+tcp_state],TCP_CONNECTED
        sete    al
        jmp     .out
.receive:
        mov     eax, [r13 + tcp_rx_len]
        test    eax, eax
        jnz     .copy
        cmp     byte [r13 + tcp_peer_fin], 0
        je      .again
        jmp     .out
.copy:
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_NET_STREAM_PEEK
        je      .out
        cmp     r14, rax
        cmova   r14, rax
        mov     rdx, r14
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        call    tcp_rx_read
        test    eax,eax
        jnz     .signed
        mov     byte [r13 + tcp_ack_due], 1
.count:
        mov     rax, r14
        jmp     .out
.bind:
        mov     r14,[r12+CPU_FRAME_RDX]
        mov     eax,r14d
        cmp     rax,r14
        jne     .invalid
        test    eax,eax
        jz      .bind_port
        cmp     eax,IP_LOOPBACK
        je      .bind_port
        cmp     eax,[net_ipv4]
        jne     .invalid
.bind_port:
        mov     r15,[r12+CPU_FRAME_RSI]
        cmp     r15,65535
        ja      .invalid
        call    tcp_init_slot
        test    r13,r13
        jz      .nomem
        mov     [r13+tcp_local_ip],r14d
        mov     byte [r13+tcp_state],TCP_BOUND
        test    r15d,r15d
        jz      .auto_port
        mov     eax,r15d
        xor     r9d,r9d               ; no retries for a specific port
        jmp     .check_port
.bound_op:
        mov     r11,[r12+CPU_FRAME_R10]
        test    r11,r11
        jz      .invalid
        call    net_tcp_lookup
        test    r13,r13
        jz      .missing
        cmp     eax,SYSTEM_NET_STREAM_ENDPOINT
        je      .endpoint
        cmp     byte [r13+tcp_state],TCP_BOUND
        jne     .invalid
        cmp     eax,SYSTEM_NET_STREAM_CONNECT
        je      .destination
        mov     rdx,[r12+CPU_FRAME_RDX]
        mov     eax,TCP_MAX_BACKLOG
        cmp     rdx,rax
        cmova   edx,eax
        mov     [r13+tcp_backlog],dl
        mov     byte [r13+tcp_state],TCP_LISTEN
        xor     eax,eax
        jmp     .out
.endpoint:
        mov     rdx,[r12+CPU_FRAME_RSI]
        test    rdx,rdx
        jz      .local_endpoint
        cmp     rdx,1
        jne     .invalid
        movzx   eax,word [r13+tcp_remote_port]
        test    eax,eax
        jz      .unreachable
        mov     edx,[r13+tcp_remote]
        jmp     .pack_endpoint
.local_endpoint:
        movzx   eax,word [r13+tcp_local_port]
        mov     edx,[r13+tcp_local_ip]
.pack_endpoint:
        xchg    al,ah
        shl     rax,32
        or      rax,rdx
        jmp     .out
.open:
        test    r13, r13
        jnz     .again
.destination:
        mov     r14, [r12 + CPU_FRAME_RSI]
        mov     eax, r14d
        cmp     rax, r14
        jne     .invalid
        test    al, al
        jz      .invalid
        cmp     al, 224
        jae     .invalid
        call    net_local_route
        jc      .local_route
        cmp     byte [net_ready], 0
        je      .unreachable
        call    net_broadcast_route
        jc      .invalid
        call    net_next_hop
        test    eax, eax
        jz      .unreachable
        mov     ebx, eax
        jmp     .peer_port
.local_route:
        xor     ebx, ebx
.peer_port:
        mov     r15, [r12 + CPU_FRAME_RDX]
        lea     rax, [r15-1]
        cmp     rax, 65534
        ja      .invalid
        test    r13,r13
        jz      .new_socket
        ; Keep a failed connect bound. Validate before changing the tuple.
        mov     eax,[net_ipv4]
        cmp     r14b,127
        jne     .check_source
        mov     eax,IP_LOOPBACK
.check_source:
        cmp     dword [r13+tcp_local_ip],0
        je      .allocate
        cmp     [r13+tcp_local_ip],eax
        jne     .invalid
        jmp     .allocate
.new_socket:
        call    tcp_init_slot
        test    r13,r13
        jnz     .allocate
.nomem:
        mov     eax,APP_ENOMEM
        jmp     .signed
.allocate:
        mov     [r13 + tcp_remote], r14d
        mov     [r13 + tcp_hop], ebx
        mov     eax, r15d
        xchg    al, ah
        mov     [r13 + tcp_remote_port], ax
        cmp     byte [r13+tcp_state],TCP_BOUND
        je      .activate
.auto_port:
        mov     r9d,16384
.port:
        dec     r9d
        jns     .candidate
        call    tcp_free
        jmp     .again
.candidate:
        mov     ax, [net_tcp_port_next]
        inc     word [net_tcp_port_next]
        or      word [net_tcp_port_next], 0xc000
.check_port:
        xchg    al, ah
        mov     rdi,[net_tcp_sockets]
.used:
        test    rdi,rdi
        jz      .retired
        cmp     [rdi+tcp_local_port],ax
        je      .port
        mov     rdi,[rdi+tcp_next]
        jmp     .used
.retired:
        call    tcp_time_wait_port
        jc      .port
        mov     [r13 + tcp_local_port], ax
        mov     [r13 + tcp_owner], rbp
        cmp     byte [r13+tcp_state],TCP_BOUND
        jne     .activate
        xchg    al,ah
        movzx   eax,ax
        mov     [r12+CPU_FRAME_RDX],rax
        call    tcp_assign_handle
        jmp     .out
.activate:
        mov     eax, [net_ipv4]
        mov     byte [r13 + tcp_state], TCP_ARP
        test    ebx, ebx
        jnz     .source
        mov     byte [r13 + tcp_loop], 1
        mov     byte [r13 + tcp_state], TCP_SYN_SENT
        cmp     r14b, 127
        jne     .source
        mov     eax, IP_LOOPBACK
.source:
        mov     [r13 + tcp_local_ip], eax
        xor     eax,eax
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_NET_STREAM_OPEN
        jne     .out
        call    tcp_assign_handle
        jmp     .out
; Only handle zero can move. Resolve both endpoints on this serialized
; syscall path before changing ownership. RX, FIN and timers stay in place.
.transfer:
        call    net_tcp_lookup
        test    r13,r13
        jz      .missing
        cmp     byte [r13+tcp_state],TCP_CONNECTED
        jne     .unreachable
        mov     r14,r13
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    app_task_lookup
        test    rax,rax
        jz      .missing
        mov     rcx,[rbp+task_pid]
        cmp     [rax+task_parent],rcx
        jne     .denied
        mov     rbp,rax
        xor     r11d,r11d
        call    net_tcp_lookup
        test    r13,r13
        jnz     .again
        mov     [r14+tcp_owner],rbp
        xor     eax,eax
        jmp     .out
.denied:
        mov     eax,APP_EPERM
        jmp     .signed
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

include 'tcp-storage.inc'
include 'tcp-reassembly.inc'
include 'tcp-timer.inc'
include 'tcp-output.inc'
tcp_assign_handle:
        inc     qword [net_tcp_handle_next]
        mov     rax, [net_tcp_handle_next]
        mov     [r13 + tcp_handle], rax
        ret

net_tcp_release:
        app_enter
        mov     r14,[net_tcp_sockets]
.next:
        test    r14,r14
        jz      .done
        mov     r13,r14
        mov     r14,[r13+tcp_next]
        cmp     [r13+tcp_owner],rbp
        jne     .next
        ; New sockets are prepended. Children therefore precede their
        ; listener and no later list node is invalidated by its close.
        call    tcp_detach
        jmp     .next
.done:
        app_leave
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
        ; Discard unread bytes without moving any queued future bytes.
        call    tcp_rx_discard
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
tcp_retry_now:
        mov     byte [r13 + tcp_fast], 0
        mov     byte [r13 + tcp_dupacks], 0
        mov     byte [r13 + tcp_retries], 0
        mov     qword [r13 + tcp_next_try], 0
        ret

; R12 points at a validated ARP reply.
net_tcp_arp_reply:
        mov     rdx,[net_tcp_sockets]
.next:
        test    rdx,rdx
        jz      .out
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
        mov     rdx,[rdx+tcp_next]
        jmp     .next
.out:
        ret

; RSI IPv4 header, ECX total validated IPv4 bytes. R12 = TCP header,
; R13 = socket, R14D = payload size, R15 = first payload byte.
net_tcp_receive:
        app_enter
        mov     rbp, rsi
        sub     ecx, IP_HEADER
        cmp     ecx, TCP_HEADER
        jb      .invalid
        cmp     ecx, IP_FRAG_LIMIT
        ja      .invalid
        lea     r12, [rbp + IP_HEADER]
        movzx   eax, byte [r12 + 12]
        shr     eax, 4
        shl     eax, 2
        cmp     eax, TCP_HEADER
        jb      .invalid
        mov     r14d, ecx
        sub     r14d, eax
        jb      .invalid
        lea     r15, [r12 + rax]
        call    net_transport_checksum
        test    ax, ax
        jz      .valid
.invalid:
        inc     qword [net_tcp_dropped]
        jmp     .out
.valid:
        mov     r13,[net_tcp_sockets]
.find:
        test    r13,r13
        jz      .unmatched
        cmp     byte [r13 + tcp_state], TCP_SYN_SENT
        jb      .next
        cmp     byte [r13 + tcp_state], TCP_LISTEN
        je      .next
        cmp     byte [r13 + tcp_state], TCP_BOUND
        je      .next
        mov     ax, [r12 + 2]
        cmp     ax, [r13 + tcp_local_port]
        jne     .next
        mov     ax, [r12]
        cmp     ax, [r13 + tcp_remote_port]
        jne     .next
        mov     eax, [rbp + 16]
        cmp     eax, [r13 + tcp_local_ip]
        jne     .next
        mov     eax, [rbp + 12]
        cmp     eax, [r13 + tcp_remote]
        je      .found
.next:
        mov     r13,[r13+tcp_next]
        jmp     .find
.unmatched:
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
        call    tcp_parse_options
        jc      .out
.opened:
        call    tcp_ack_sample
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
        call    tcp_check_timestamp
        jc      .out
        call    tcp_ack_sample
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
        call    tcp_check_timestamp
        jc      .out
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
        test    eax, eax          ; signed modulo-2^32 distance
        jle     .overlap
        ; Future bytes are acceptable only inside the current window.
        mov     ecx, [r13 + tcp_rx_capacity]
        sub     ecx, [r13 + tcp_rx_len]
        cmp     eax, ecx
        jae     .ack
        test    r14d, r14d
        jnz     .future
        test    byte [r12 + 13], TCP_FIN
        jz      .ack
.future:
        xor     eax, eax
.overlap:
        neg     eax
        cmp     eax, r14d
        ja      .ack
        mov     r11d, eax          ; preserve overlap until options are parsed
        mov     eax, edx
        sub     eax, [r13 + tcp_nxt]
        test    eax, eax          ; signed modulo-2^32 distance
        jg      .ack
        call    tcp_check_timestamp
        jnc     .acknowledged
        test    eax, eax
        jz      .out               ; missing or malformed option
        jmp     .ack               ; PAWS rejects an old duplicate
.acknowledged:
        ; Repeat the cumulative ACK even when trimming a duplicate leaves
        ; no new payload. The previous ACK may have been lost.
        test    r11d, r11d
        jz      .ack_number
        mov     byte [r13 + tcp_ack_due], 1
        sub     r14d, r11d
        add     r15, r11
        add     ebx, r11d
.ack_number:
        mov     eax, edx
        sub     eax, [r13 + tcp_una]
        js      .payload
        jnz     .progress
        call    tcp_duplicate_ack
        jmp     .window
.progress:
        call    tcp_ack_sample
        mov     [r13 + tcp_una], edx
        cmp     byte [r13 + tcp_our_fin], 1
        jne     .data_ack
        mov     byte [r13 + tcp_our_fin], 2
        jmp     .window
.data_ack:
        call    tcp_tx_advance
.window:
        movzx   eax, word [r12 + 14]
        xchg    al, ah
        ; The window in a SYN is always unscaled (RFC 7323).
        test    byte [r12 + 13], TCP_SYN
        jnz     .check_window
        mov     cl, [r13 + tcp_snd_scale]
        shl     eax, cl
.check_window:
        ; tcp_input.inc SND.WL1/SND.WL2. Compare the original wire
        ; sequence, not the adjusted start after SYN or overlap trimming.
        mov     ecx, [r12 + 4]
        bswap   ecx
        mov     edx, [r12 + 8]
        bswap   edx
        cmp     byte [r13 + tcp_wl_valid], 0
        je      .record_window
        mov     r8d, ecx
        sub     r8d, [r13 + tcp_wl1]
        test    r8d, r8d          ; signed modulo-2^32 distance
        jg      .record_window
        jl      .payload
        mov     r8d, edx
        sub     r8d, [r13 + tcp_wl2]
        test    r8d, r8d          ; signed modulo-2^32 distance
        jg      .record_window
        jl      .payload
        cmp     eax, [r13 + tcp_window]
        jbe     .payload
.record_window:
        mov     [r13 + tcp_wl1], ecx
        mov     [r13 + tcp_wl2], edx
        mov     byte [r13 + tcp_wl_valid], 1
        cmp     dword [r13 + tcp_window], 0
        jne     .new_window
        test    eax, eax
        jz      .new_window
        call    tcp_retry_now
.new_window:
        mov     [r13 + tcp_window], eax
.payload:
        test    r14d, r14d
        jnz     .receive_data
        test    byte [r12 + 13], TCP_FIN
        jz      .done
.receive_data:
        mov     byte [r13 + tcp_ack_due], 1
        cmp     byte [r13 + tcp_peer_fin], 0
        jne     .done
        call    tcp_rx_segment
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

include 'tcp-options.inc'

; A loopback peer never waits for a physical descriptor. CF means busy.
tcp_tx_blocked:
        cmp     byte [r13 + tcp_loop], 0
        jne     .available
        cmp     byte [net_ready], 0
        je      .busy
        sub     rsp, 40
        call    net_reap_tx
        add     rsp, 40
        cmp     byte [net_tx_busy], 0
        jne     .busy
.available:
        clc
        ret
.busy:
        stc
        ret

net_tcp_tick:
        app_enter
        mov     rbp, [irq_tick_count]
        call    tcp_time_wait_ack
        jc      .out
        call    tcp_reset_tick
        jc      .out
        mov     r14d,[net_tcp_count]
.next:
        mov     r13,[net_tcp_cursor]
        test    r13,r13
        cmovz   r13,[net_tcp_sockets]
        test    r13,r13
        jz      .out
        mov     rax,[r13+tcp_next]
        mov     [net_tcp_cursor],rax
        cmp     byte [r13 + tcp_state], TCP_FAILED
        je      .advance
        cmp     byte [r13 + tcp_state], TCP_LISTEN
        je      .advance
        cmp     byte [r13 + tcp_state], TCP_BOUND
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
        call    tcp_tx_blocked
        jc      .advance
        cmp     byte [r13 + tcp_state], TCP_ARP
        je      .retry
        cmp     byte [r13 + tcp_state], TCP_SYN_SENT
        je      .retry
        cmp     byte [r13 + tcp_state], TCP_SYN_RECV
        je      .retry
        cmp     byte [r13 + tcp_state], TCP_TIME_WAIT
        je      .pending_ack
        cmp     dword [r13 + tcp_tx_len], 0
        je      .drained
        call    tcp_select_data
        jc      .expired
        test    r15d, r15d
        jz      .pending_ack
        mov     ebx, TCP_ACK or TCP_PSH
        jmp     .emit
.drained:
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
        cmp     byte [r13 + tcp_state], TCP_ARP
        je      .resolve
        cmp     ecx, TCP_MAX_RETRIES + 1
        jae     .expired
.backoff:
        call    tcp_arm_timer
        jmp     .transport
.resolve:
        cmp     ecx, 6
        jae     .expired
        mov     eax, [r13 + tcp_hop]
        lea     rdi, [r13 + tcp_mac]
        call    net_arp_lookup
        jnc     .request
        mov     byte [r13 + tcp_state], TCP_SYN_SENT
        call    tcp_retry_now
        xor     ecx, ecx
        jmp     .backoff
.request:
        movzx   ecx, byte [r13 + tcp_retries]
        mov     edx, EVENT_TICKS_PER_SECOND
        shl     edx, cl
        add     rdx, rbp
        mov     [r13 + tcp_next_try], rdx
        inc     byte [r13 + tcp_retries]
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
        cmp     byte [r13 + tcp_loop], 0
        je      .frame
        lea     rdi, [net_loop_frame]
.frame:
        lea     r11, [rdi + ETH_HEADER]
        mov     eax, dword [r13 + tcp_mac]
        mov     [rdi], eax
        mov     ax, word [r13 + tcp_mac + 4]
        mov     [rdi + 4], ax
        ; R14D counts option bytes. Keep R15D as payload length until
        ; copying data so TCP options never advance sequence numbers.
        xor     r14d, r14d
        test    bl, TCP_SYN
        jz      .timestamp_size
        mov     r14d, 4
        test    bl, TCP_ACK
        jz      .offer_scale
        cmp     byte [r13 + tcp_rcv_scale], 0
        je      .timestamp_size
.offer_scale:
        add     r14d, 4
.timestamp_size:
        cmp     bl, TCP_SYN
        je      .offer_timestamp
        cmp     byte [r13 + tcp_timestamps], 0
        je      .length
.offer_timestamp:
        add     r14d, TCP_TS_BYTES
.length:
        lea     ecx, [r15 + r14 + TCP_HEADER + IP_HEADER]
        mov     r8d, [r13 + tcp_remote]
        movzx   r9d,byte [r13+tcp_ttl]
        or      r9d,IP_TCP shl 8
        mov     edx, [r13 + tcp_local_ip]
        call    net_ipv4_out_ttl
        mov     ax, [r13 + tcp_local_port]
        stosw
        mov     ax, [r13 + tcp_remote_port]
        stosw
        mov     eax, r10d
        bswap   eax
        stosd
        mov     eax, [r13 + tcp_rcv]
        mov     [r13 + tcp_last_ack], eax
        bswap   eax
        stosd
        mov     eax, r14d
        shl     eax, 2
        add     al, 0x50
        stosb
        mov     eax, ebx
        stosb
        mov     eax, TCP_RX_DEFAULT
        test    bl, TCP_SYN
        jnz     .advertise
        mov     eax, [r13 + tcp_rx_capacity]
        sub     eax, [r13 + tcp_rx_len]
        mov     cl, [r13 + tcp_rcv_scale]
        shr     eax, cl
.advertise:
        xchg    al, ah
        stosw
        xor     eax, eax
        stosd
        test    bl, TCP_SYN
        jz      .timestamp
        mov     ax, 0x0402
        stosw
        mov     ax, TCP_MAX_MSS
        xchg    al, ah
        stosw
        cmp     r14d, 8
        je      .scale
        cmp     r14d, 8 + TCP_TS_BYTES
        jne     .timestamp
.scale:
        mov     eax, (TCP_RX_SCALE shl 24) or 0x030301  ; NOP, WS, length, shift
        stosd
.timestamp:
        cmp     r14d, TCP_TS_BYTES
        jb      .payload
        mov     eax, 0x0a080101    ; NOP, NOP, timestamp, length
        stosd
        mov     eax, [irq_tick_count]
        bswap   eax
        stosd
        mov     eax, [r13 + tcp_ts_recent]
        bswap   eax
        stosd
.payload:
        test    r15d, r15d
        jz      .checksum
        call    tcp_tx_copy
.checksum:
        add     r15d, r14d
        mov     rsi, r11
        lea     ecx, [r15 + TCP_HEADER]
        call    net_transport_checksum
        mov     [r11 + IP_HEADER + 16], ax
        cmp     byte [r13 + tcp_loop], 0
        jne     .local
        lea     ecx, [r15 + TCP_HEADER + IP_HEADER + ETH_HEADER]
        jmp     net_send
.local:
        ; RX schedules ACKs for the next pump and never sends recursively.
        lea     ecx, [r15 + TCP_HEADER + IP_HEADER]
        jmp     net_receive.loopback
