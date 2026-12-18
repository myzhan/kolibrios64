; Adapt network/tcp_output.inc and tcp_input.inc to a paged TX ring.
; SND.NXT is the high-water mark even on retransmission. The timer covers
; the oldest outstanding byte, never the most recently queued segment.
; RBP tick, R13 socket. Return R10D sequence and R15D data length (zero
; for no work). CF indicates retransmission exhaustion.
tcp_select_data:
        xor     r15d,r15d
        mov     edx,[r13 + tcp_nxt]
        sub     edx,[r13 + tcp_una]       ; flight, modulo 2^32
        jz      .first
        cmp     rbp,[r13 + tcp_next_try]
        jae     .resend
        mov     eax,[r13 + tcp_window]
        cmp     eax,[r13 + tcp_cwnd]
        cmova   eax,[r13 + tcp_cwnd]
        cmp     eax,[r13 + tcp_tx_len]
        cmova   eax,[r13 + tcp_tx_len]
        sub     eax,edx
        jbe     .ready
        mov     r15d,eax
        jmp     .new
.first:
        xor     ecx,ecx
        call    tcp_arm_timer
        mov     r15d,[r13 + tcp_tx_len]
        cmp     r15d,[r13 + tcp_cwnd]
        cmova   r15d,[r13 + tcp_cwnd]
        call    .peer_limit
.new:
        mov     r10d,[r13 + tcp_nxt]
        movzx   eax,word [r13 + tcp_mss]
        cmp     r15d,eax
        cmova   r15d,eax
        add     [r13 + tcp_nxt],r15d
.ready:
        clc
        ret
.resend:
        mov     r15d,edx
        movzx   ecx,byte [r13 + tcp_retries]
        cmp     dword [r13 + tcp_window],0
        je      .persist
        test    ecx,ecx
        jz      .arm                      ; window reopened
        cmp     byte [r13 + tcp_fast],1
        je      .loss
        mov     byte [r13 + tcp_fast],0
        mov     byte [r13 + tcp_dupacks],0
        cmp     ecx,TCP_MAX_RETRIES
        ja      .expired
.loss:
        ; Halve the effective window in whole segments, at least two.
        mov     eax,[r13 + tcp_cwnd]
        cmp     eax,[r13 + tcp_window]
        cmova   eax,[r13 + tcp_window]
        shr     eax,1
        movzx   r8d,word [r13 + tcp_mss]
        xor     edx,edx
        div     r8d
        mov     edx,2
        cmp     eax,edx
        cmovb   eax,edx
        imul    eax,r8d
        mov     [r13 + tcp_ssthresh],eax
        mov     [r13 + tcp_cwnd],r8d
        cmp     byte [r13 + tcp_fast],0
        je      .arm
        mov     byte [r13 + tcp_fast],2
        dec     ecx
        movzx   edx,byte [r13 + tcp_dupacks]
        imul    edx,r8d
        add     eax,edx
        mov     edx,TCP_TX_CAPACITY
        cmp     eax,edx
        cmova   eax,edx
        mov     [r13 + tcp_cwnd],eax
        jmp     .arm
.persist:
        mov     eax,TCP_MAX_RETRIES
        cmp     ecx,eax
        cmova   ecx,eax
.arm:
        mov     [r13 + tcp_retries],cl
        call    tcp_arm_timer
        mov     r10d,[r13 + tcp_una]
        movzx   eax,word [r13 + tcp_mss]
        cmp     r15d,eax
        cmova   r15d,eax
.peer_limit:
        mov     eax,[r13 + tcp_window]
        test    eax,eax
        jnz     .limit
        inc     eax                      ; one byte persist probe
.limit:
        cmp     r15d,eax
        cmova   r15d,eax
        clc
        ret
.expired:
        stc
        ret

; EAX newly acknowledged bytes, already checked against SND.NXT. Slide
; the head in O(1). Slow start adds one MSS, then use the original
; MSS*MSS/cwnd + MSS/8 growth rule on each advancing ACK.
tcp_tx_advance:
        sub     [r13 + tcp_tx_len],eax
        add     [r13 + tcp_tx_head],eax
        and     dword [r13 + tcp_tx_head],TCP_TX_CAPACITY-1
        mov     ecx,[r13 + tcp_cwnd]
        cmp     byte [r13 + tcp_fast],2
        jne     .grow
        cmp     ecx,[r13 + tcp_ssthresh]
        cmova   ecx,[r13 + tcp_ssthresh]
.grow:
        movzx   eax,word [r13 + tcp_mss]
        cmp     ecx,[r13 + tcp_ssthresh]
        jbe     .add
        mov     r8d,eax
        imul    eax,eax
        xor     edx,edx
        div     ecx
        shr     r8d,3
        add     eax,r8d
        jnz     .add
        inc     eax
.add:
        add     eax,ecx
        mov     ecx,TCP_TX_CAPACITY
        cmp     eax,ecx
        cmova   eax,ecx
        mov     [r13 + tcp_cwnd],eax
        call    tcp_retry_now
        mov     eax,[r13 + tcp_una]
        cmp     eax,[r13 + tcp_nxt]
        je      .done
        push    rbp
        mov     rbp,[irq_tick_count]
        xor     ecx,ecx
        call    tcp_arm_timer
        pop     rbp
.done:
        ret
