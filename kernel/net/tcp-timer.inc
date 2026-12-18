; Port of network/tcp_subr.inc tcp_xmit_timer and TCP_backoff.
; The original slow clock advances every 64 ticks of the 100 Hz clock.
TCP_MAX_RETRIES = 12
TCP_SLOW_TICK = 64
TCP_RTO_MIN = 2 * TCP_SLOW_TICK
TCP_RTO_MAX = 100 * TCP_SLOW_TICK
TCP_PERSIST_MIN = 8 * TCP_SLOW_TICK
TCP_PERSIST_MAX = 94 * TCP_SLOW_TICK
TCP_RTO_INITIAL = 3 * EVENT_TICKS_PER_SECOND

; R13 socket, RBP tick, ECX previous transmissions. Called for SYN,
; data and FIN only. Never time a retransmission, including the suffix
; left after a partial ACK or a resend triggered by a window update.
tcp_arm_timer:
        mov     qword [r13 + tcp_sample], 0
        mov     eax, [r13 + tcp_srtt]
        shr     eax, 3
        mov     edx, [r13 + tcp_rttvar]
        cmp     byte [r13 + tcp_state], TCP_CONNECTED
        jne     .normal
        cmp     dword [r13 + tcp_window], 0
        jne     .normal
        cmp     dword [r13 + tcp_tx_len], 0
        je      .normal
        shr     edx, 1                 ; persist uses SRTT + 2 * deviation
        mov     r8d, TCP_PERSIST_MIN
        mov     r9d, TCP_PERSIST_MAX
        jmp     .delay
.normal:
        mov     r8d, TCP_RTO_MIN
        mov     r9d, TCP_RTO_MAX
        mov     r10d, [r13 + tcp_nxt]
        cmp     r10d, [r13 + tcp_una]
        jne     .delay
        lea     r10, [rbp + 1]
        mov     [r13 + tcp_sample], r10
.delay:
        add     eax, edx
        mov     edx, TCP_RTO_INITIAL
        cmovz   eax, edx
        cmp     eax, r8d
        cmovb   eax, r8d
        mov     edx, 6
        cmp     ecx, edx
        cmova   ecx, edx
        shl     eax, cl
        cmp     eax, r9d
        cmova   eax, r9d
        add     rax, rbp
        mov     [r13 + tcp_next_try], rax
        inc     byte [r13 + tcp_retries]
        ret

; Called only for a validated, advancing ACK. Preserve EAX (acknowledged
; length) and EDX (sequence). Consume the sample exactly once.
tcp_ack_sample:
        mov     rcx, [r13 + tcp_sample]
        test    rcx, rcx
        jz      tcp_update_rtt.out
        mov     qword [r13 + tcp_sample], 0
        mov     r8, [irq_tick_count]
        inc     r8
        sub     r8, rcx

; R8 elapsed ticks. Same-tick replies count as one clock quantum.
tcp_update_rtt:
        test    r8, r8
        mov     ecx, 1
        cmovz   r8, rcx
        mov     ecx, TCP_RTO_MAX
        cmp     r8, rcx
        cmova   r8, rcx
        mov     ecx, [r13 + tcp_srtt]
        test    ecx, ecx
        jnz     .smooth
        lea     ecx, [r8 * 8]
        mov     [r13 + tcp_srtt], ecx
        add     r8d, r8d
        mov     [r13 + tcp_rttvar], r8d
.out:
        ret
.smooth:
        shr     ecx, 3
        sub     r8d, ecx
        add     [r13 + tcp_srtt], r8d
        mov     ecx, r8d
        neg     ecx
        cmovs   ecx, r8d
        mov     r8d, [r13 + tcp_rttvar]
        shr     r8d, 2
        sub     ecx, r8d
        add     [r13 + tcp_rttvar], ecx
        ret

; network/tcp_input.inc fast retransmit. A pure duplicate must carry
; the same scaled window and acknowledge the first outstanding byte.
; The pump owns TX, so make that segment due without sending from RX.
TCP_REXMIT_THRESH = 3
tcp_duplicate_ack:
        cmp     byte [r12 + 13], TCP_ACK
        jne     .reset
        mov     eax, r14d
        or      eax, r11d               ; includes trimmed duplicate payload
        jnz     .reset
        cmp     dword [r13 + tcp_tx_len], 0
        je      .reset
        cmp     edx, [r13 + tcp_nxt]
        je      .reset
        movzx   eax, word [r12 + 14]
        test    eax, eax
        jz      .reset                  ; persist uses its own timer
        xchg    al, ah
        mov     cl, [r13 + tcp_snd_scale]
        shl     eax, cl
        cmp     eax, [r13 + tcp_window]
        jne     .reset
        cmp     byte [r13 + tcp_fast], 2
        je      .inflate
        cmp     byte [r13 + tcp_dupacks], 255
        je      .out
        inc     byte [r13 + tcp_dupacks]
        cmp     byte [r13 + tcp_dupacks], TCP_REXMIT_THRESH
        jne     .out
        ; A fast retransmit is not a timeout. Reuse the current backoff.
        cmp     byte [r13 + tcp_retries], 0
        je      .out
        mov     byte [r13 + tcp_fast], 1
        mov     qword [r13 + tcp_next_try], 0
.out:
        ret
.inflate:
        ; Each further duplicate ACK indicates a segment left the network.
        movzx   eax, word [r13 + tcp_mss]
        add     eax, [r13 + tcp_cwnd]
        mov     ecx, TCP_TX_CAPACITY
        cmp     eax, ecx
        cmova   eax, ecx
        mov     [r13 + tcp_cwnd], eax
        ret
.reset:
        cmp     byte [r13 + tcp_fast], 1
        je      .out
        mov     byte [r13 + tcp_dupacks], 0
        ret
