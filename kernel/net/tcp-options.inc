tcp_parse_options:
        ; Keep the IPv4 fallback if MSS is absent. Commit only after
        ; validating every option, so a malformed SYN cannot alter a retry.
        push    rdx
        xor     edx, edx
        xor     r9d, r9d         ; pointer to TSval, if present
        mov     r8d, -1          ; scale zero is a valid offer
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
        cmp     al, 8
        jne     .other
        cmp     ecx, 10
        jne     .invalid
        test    r9, r9
        jnz     .invalid
        lea     r9, [rsi + 1]
        jmp     .option_next
.other:
        test    byte [r12 + 13], TCP_SYN
        jz      .option_next
        cmp     al, 3
        jne     .try_mss
        cmp     ecx, 3
        jne     .invalid
        cmp     r8d, -1
        jne     .invalid
        movzx   r8d, byte [rsi + 1]
        mov     eax, 14
        cmp     r8d, eax
        cmova   r8d, eax
        jmp     .option_next
.try_mss:
        cmp     al, 2
        jne     .option_next
        cmp     ecx, 4
        jne     .invalid
        movzx   eax, word [rsi + 1]
        xchg    al, ah
        test    eax, eax
        jz      .invalid
        test    edx, edx
        jnz     .invalid
        mov     edx, TCP_MAX_MSS
        cmp     eax, edx
        cmovb   edx, eax
.option_next:
        mov     rsi, rdi
        jmp     .option
.valid:
        test    byte [r12 + 13], TCP_SYN
        jz      .success
        test    edx, edx
        jz      .fallback
        mov     [r13 + tcp_mss], dx
.fallback:
        cmp     r8d, -1
        je      .unscaled
        mov     [r13 + tcp_snd_scale], r8b
        mov     byte [r13 + tcp_rcv_scale], TCP_RX_SCALE
        mov     dword [r13 + tcp_rx_capacity], TCP_RX_MAX
.unscaled:
        test    r9, r9
        jz      .success
        mov     byte [r13 + tcp_timestamps], 1
        ; Leave room for options even on retransmissions. Never underflow
        ; the payload limit if a peer advertises a tiny MSS.
        movzx   eax, word [r13 + tcp_mss]
        sub     eax, TCP_TS_BYTES
        mov     ecx, 1
        cmovle  eax, ecx
        mov     [r13 + tcp_mss], ax
        mov     eax, [r9]
        bswap   eax
        call    tcp_record_timestamp
.success:
        pop     rdx
        clc
        ret
.invalid:
        pop     rdx
        stc
        ret


; Called only after validating the sequence and ACK, before changing
; stream state. RST bypasses PAWS. R11 preserves overlap, RDX the ACK.
tcp_check_timestamp:
        cmp     byte [r13 + tcp_timestamps], 0
        je      .accept
        call    tcp_parse_options
        jc      .missing
        test    r9, r9
        jz      .missing
        mov     eax, [r9]
        bswap   eax
        mov     ecx, eax
        sub     ecx, [r13 + tcp_ts_recent]
        jns     .fresh             ; serial arithmetic across TSval wrap
        mov     rcx, [irq_tick_count]
        sub     rcx, [r13 + tcp_ts_age]
        cmp     rcx, TCP_PAWS_IDLE
        jb      .stale
.fresh:
        mov     ecx, ebx
        sub     ecx, [r13 + tcp_last_ack]
        test    ecx, ecx          ; signed modulo-2^32 distance
        jg      .accept
        call    tcp_record_timestamp
.accept:
        clc
        ret
.missing:
        xor     eax, eax
        stc
        ret
.stale:
        mov     eax, 1
        stc
        ret

tcp_record_timestamp:
        mov     [r13 + tcp_ts_recent], eax
        mov     rcx, [irq_tick_count]
        mov     [r13 + tcp_ts_age], rcx
        ret
