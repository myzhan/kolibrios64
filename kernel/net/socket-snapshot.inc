; The serialized network path keeps task slots stable for this walk.
; Copy only public scalar fields. The TIME_WAIT cache is not a live socket.
socket_snapshot_count:
        mov     eax,[net_udp_count]
        add     eax,[net_tcp_count]
        ret

; RSI and RBP are independent cursors through the UDP and TCP lists.
socket_snapshot:
        xor     eax,eax
.udp:
        test    rsi,rsi
        jz      .streams
        cmp     eax,SOCKET_SNAPSHOT_BATCH
        jae     .out
        mov     rdx,[rsi+udp_owner]
        movzx   ecx,word [rsi+udp_port]
        add     ecx,16
        mov     [rdi+SOCKET_RECORD_NUMBER],ecx
        mov     byte [rdi+SOCKET_RECORD_PROTOCOL],17
        mov     r8b,[rsi+udp_tx_state]
        mov     [rdi+SOCKET_RECORD_STATE],r8b
        mov     r8w,[rsi+udp_port]
        mov     [rdi+SOCKET_RECORD_PORT],r8w
        mov     rdx,[rdx+task_pid]
        mov     [rdi+SOCKET_RECORD_PID],rdx
        inc     eax
        add     rdi,SOCKET_RECORD_SIZE
        mov     rsi,[rsi+udp_next]
        jmp     .udp
.streams:
        test    rbp,rbp
        jz      .out
        cmp     eax,SOCKET_SNAPSHOT_BATCH
        jae     .out
        mov     ecx,[rbp+tcp_number]
        mov     r8b,[rbp+tcp_state]
        mov     [rdi+SOCKET_RECORD_NUMBER],ecx
        mov     byte [rdi+SOCKET_RECORD_PROTOCOL],6
        mov     [rdi+SOCKET_RECORD_STATE],r8b
        mov     dx,[rbp+tcp_local_port]
        xchg    dl,dh
        mov     [rdi+SOCKET_RECORD_PORT],dx
        mov     rdx,[rbp+tcp_owner]
        test    rdx,rdx
        jz      .detached
        mov     rdx,[rdx+task_pid]
.detached:
        mov     [rdi+SOCKET_RECORD_PID],rdx
        inc     eax
        add     rdi,SOCKET_RECORD_SIZE
        mov     rbp,[rbp+tcp_next]
        jmp     .streams
.out:
        ret
