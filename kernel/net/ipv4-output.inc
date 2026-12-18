; A single outstanding fragmented datagram shares the driver's normal
; TX path. Keep the full packet separate from the DMA frame until the
; last piece has been submitted. Short datagrams can interleave.
IP_FRAG_CHUNK = (1500 - IP_HEADER) and -8

; R15D transport bytes in net_frag_tx after the Ethernet/IP headers.
net_frag_start:
        mov     [net_frag_left], r15d
        mov     dword [net_frag_offset], 0
        mov     rax, [irq_tick_count]
        add     rax, IP_FRAG_LIFE
        mov     [net_frag_deadline], rax
        ret

net_frag_tick:
        app_enter
        mov     rax, [irq_tick_count]
        cmp     rax, [net_frag_sweep]
        jb      .transmit
        lea     rdx, [rax + IRQ_TICK_HZ]
        mov     [net_frag_sweep], rdx
        call    net_frag_expire
.transmit:
        cmp     dword [net_frag_left], 0
        je      .out
        cmp     byte [net_ready], 0
        je      .cancel
        mov     rax, [irq_tick_count]
        cmp     rax, [net_frag_deadline]
        jae     .cancel
        call    net_reap_tx
        cmp     byte [net_tx_busy], 0
        jne     .out
        lea     rsi, [net_frag_tx]
        lea     rdi, [net_tx_frame]
        mov     ecx, ETH_HEADER + IP_HEADER
        rep movsb
        lea     rbx, [net_tx_frame + ETH_HEADER]
        mov     eax, [net_frag_offset]
        add     rsi, rax
        shr     eax, 3
        mov     ebp, [net_frag_left]
        cmp     ebp, IP_FRAG_CHUNK
        jbe     .last
        mov     ebp, IP_FRAG_CHUNK
        or      eax, 0x2000
.last:
        xchg    al, ah
        mov     [rbx + 6], ax
        mov     ecx, ebp
        rep movsb
        add     [net_frag_offset], ebp
        sub     [net_frag_left], ebp
        lea     eax, [rbp + IP_HEADER]
        xchg    al, ah
        mov     [rbx + 2], ax
        mov     word [rbx + 10], 0
        mov     rsi, rbx
        mov     ecx, IP_HEADER
        call    net_checksum
        mov     [rbx + 10], ax
        lea     ecx, [rbp + IP_HEADER + ETH_HEADER]
        call    net_send
        jmp     .out
.cancel:
        mov     dword [net_frag_left], 0
.out:
        app_leave
        ret
