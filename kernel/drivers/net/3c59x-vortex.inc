; Early 3c59x MACs exchange length and data through a 32-bit port FIFO.
VORTEX_FIFO         = 0x10
VORTEX_RX_STATUS    = 0x18
VORTEX_TX_SPACE     = 0x1c
VORTEX_RX_DISCARD   = 8 shl 11
VORTEX_TX_THRESHOLD = 18 shl 11

; Apply the latency-timer workaround for PCI Vortex boards.
vortex_latency:
        sub     rsp,40
        lea     ecx,[rbx+0x0c]
        call    pci_cfg_read
        cmp     ah,248
        jae     .out
        mov     ah,248
        mov     edx,eax
        call    pci_cfg_write
.out:
        add     rsp,40
        ret

; Keep a local copy until the FIFO has enough room for the whole frame.
vortex_send:
        app_enter
        mov     [vortex_tx_pending],ecx
        lea     rsi,[net_tx_frame]
        lea     rdi,[net_tx_ring]
        cld
        rep     movsb
        mov     dword [rdi],0          ; the FIFO reads a whole final DWORD
        mov     rax,[irq_tick_count]
        add     rax,2*IRQ_TICK_HZ
        mov     [xl_tx_due],rax
        mov     byte [net_tx_busy],1
        call    xl_reap
        app_leave
        ret

; Called only while busy, after checking the MAC's error status.
vortex_reap:
        xl_read ax, VORTEX_TX_SPACE
        mov     ecx,[vortex_tx_pending]
        test    ecx,ecx
        jz      .draining
        lea     r8d,[rcx+3]
        and     r8d,-4
        lea     r9d,[r8+4]             ; data padding and the length DWORD
        movzx   eax,ax
        cmp     eax,r9d
        jb      .out
        mov     [vortex_tx_space],ax
        mov     eax,ecx
        xl_write eax, VORTEX_FIFO
        mov     ecx,r8d
        shr     ecx,2
        push    rsi
        lea     rsi,[net_tx_ring]
        cld
        rep     outsd
        pop     rsi
        mov     dword [vortex_tx_pending],0
        ret
.draining:
        cmp     ax,[vortex_tx_space]
        jb      .out
        inc     qword [net_tx_packets]
        mov     byte [net_tx_busy],0
.out:
        ret

; Drain whole frames only. Advance the FIFO before calling the network
; stack, which can synchronously send a reply through the same data port.
vortex_receive:
        app_enter
        mov     ebp,NET_RX_COUNT
.next:
        xl_read ax, VORTEX_RX_STATUS
        test    ax,ax                 ; zero is empty, bit 15 is incomplete
        jle     .done
        xor     r12d,r12d
        test    ax,XL_RX_ERROR
        jnz     .discard
        and     eax,0x1fff
        cmp     eax,ETH_HEADER
        jb      .discard
        cmp     eax,NET_FRAME_CAP
        ja      .discard
        mov     r12d,eax
        lea     ecx,[rax+3]
        shr     ecx,2
        lea     rdi,[net_rx_frames]
        nic_port VORTEX_FIFO
        cld
        rep     insd
.discard:
        mov     ax,VORTEX_RX_DISCARD
        call    xl_wait_command
        jc      .failed
        test    r12d,r12d
        jz      .advance
        inc     qword [net_rx_packets]
        lea     rsi,[net_rx_frames]
        mov     ecx,r12d
        call    net_receive
.advance:
        dec     ebp
        jnz     .next
.done:
        xl_command XL_ACK or 1 or 8    ; latch and TX-space event
        mov     eax,1
        jmp     .out
.failed:
        xor     eax,eax
.out:
        app_leave
        ret
