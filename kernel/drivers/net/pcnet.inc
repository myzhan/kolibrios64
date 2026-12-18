; AMD PCnet PCI, FAST and Home. Software style 2 DMA descriptors.
; pcnet32.asm init_ring uses 32 descriptors in each direction. Keep the
; initialization block beyond the last style-2 receive descriptor.
PCNET_RING_BITS = 5
PCNET_SLOTS = 1 shl PCNET_RING_BITS
PCNET_INIT_BLOCK = net_rx_ring + PCNET_SLOTS * 16
PCNET_RX_BYTES = 1544
PCNET_TX_OFFSET = 2048
if PCNET_RX_BYTES > PCNET_TX_OFFSET | PCNET_TX_OFFSET + NET_FRAME_CAP > MM_PAGE_SIZE
        err 'PCnet RX and TX buffers must fit in one DMA page'
end if
if PCNET_SLOTS * 16 + 32 > NET_Q_PAGES * 4096
        err 'PCnet descriptors and initialization block exceed DMA storage'
end if

include 'pcnet-registers.inc'
include 'pcnet-media.inc'

; PCnet32 CSR0 has W1C status and a writable interrupt-enable latch.
; Never echo command bits or acknowledge an unrelated completion on TDMD.
PCNET_INTEN  = 0x0040
PCNET_EVENTS = 0x7f00
pcnet_irq_masked:
        xor     ecx,ecx
        call    pcnet_csr_read
        test    ax,PCNET_INTEN
        ret

pcnet_irq_enable:
        xor     ecx,ecx
        mov     eax,PCNET_INTEN
        call    pcnet_csr_write
        call    pcnet_csr_read
        and     eax,PCNET_INTEN
        cmp     eax,PCNET_INTEN
        ret

pcnet_irq_disable:
        xor     ecx,ecx
        xor     eax,eax
        jmp     pcnet_csr_write

pcnet_irq_ack:
        xor     ecx,ecx
        call    pcnet_csr_read
        cmp     ax,0xffff
        je      .out
        and     eax,PCNET_EVENTS
        jz      .out
        or      eax,PCNET_INTEN
        jmp     pcnet_csr_write
.out:
        ret

pcnet_init:
        app_enter
        mov     r12d,ebx
        call    net_pci_wake
        jc      .fail
        call    pcnet_reset
        jc      .fail
        mov     ecx,20                 ; BCR20 software style
        mov     eax,2
        call    pcnet_bcr_write
        mov     ecx,20
        call    pcnet_bcr_read
        cmp     al,2
        jne     .fail
        call    pcnet_configure_media
        jc      .fail
        call    pcnet_read_mac
        jc      .fail
        call    net_dma_base
        test    eax, eax
        jnz     .fail
        mov     rbx, rdx
        lea     rax, [rbx + net_tx_ring - net_rx_ring + PCNET_SLOTS * 16 - 1]
        shr     rax, 32
        jnz     .fail
        lea     rdi, [PCNET_INIT_BLOCK]
        xor     eax, eax
        mov     ecx, 8
        rep stosd
        mov     word [PCNET_INIT_BLOCK + 2], (PCNET_RING_BITS shl 12) or (PCNET_RING_BITS shl 4)
        cmp     byte [pcnet_phy],0xff
        jne     .mii_port
        cmp     word [pcnet_revision],PCNET_HOME
        jne     .port_ready
.mii_port:
        mov     word [PCNET_INIT_BLOCK],0x0180
.port_ready:
        mov     qword [PCNET_INIT_BLOCK + 12], -1 ; logical address filter, all multicast
        mov     dword [PCNET_INIT_BLOCK + 20], ebx
        lea     eax, [rbx + net_tx_ring - net_rx_ring]
        mov     dword [PCNET_INIT_BLOCK + 24], eax
        mov     eax,[net_mac]
        mov     [PCNET_INIT_BLOCK+4],eax
        mov     ax,[net_mac+4]
        mov     [PCNET_INIT_BLOCK+8],ax
        lea     rdi, [net_rx_ring]
        lea     rsi, [net_tx_ring]
        ; Pair each RX and TX buffer in a zeroed, identity-mapped DMA32
        ; page. Keep CPU addresses outside the device-owned descriptors.
        xor     ebp, ebp
.rings:
        call    pmm_alloc_page
        test    eax, eax
        jnz     .release_pages
        mov     [pcnet_pages + rbp*4], edx
        mov     [rdi], edx
        mov     dword [rdi + 4], 0x80000000 or (0xffff and -PCNET_RX_BYTES)
        mov     qword [rdi + 8], 0
        add     edx, PCNET_TX_OFFSET
        mov     [rsi], edx
        mov     dword [rsi + 4], 0
        mov     qword [rsi + 8], 0
        add     rdi, 16
        add     rsi, 16
        inc     ebp
        cmp     ebp, PCNET_SLOTS
        jb      .rings
        mov     dword [pcnet_rx_slot], 0
        mov     dword [pcnet_tx_slot], 0
        mov     dword [pcnet_tx_last], 0
        mov     byte [net_tx_busy], 0
        sfence
        add     ebx, PCNET_INIT_BLOCK - net_rx_ring
        mov     ecx,1
        movzx   eax,bx
        call    pcnet_csr_write
        mov     ecx,2
        mov     eax,ebx
        shr     eax,16
        call    pcnet_csr_write
        mov     ecx,4
        mov     eax,0x0915             ; automatic TX padding
        call    pcnet_csr_write
        lea     ecx,[r12+4]
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,4                  ; rings are ready for bus mastering
        call    pci_cfg_write
        xor     ecx,ecx
        mov     eax,1                  ; INIT
        call    pcnet_csr_write
        mov     r13d,65536
.wait:
        xor     ecx,ecx
        call    pcnet_csr_read
        test    ax,0x0800              ; DMA memory error
        jnz     .stop
        test    ax,0x0100
        jnz     .start
        pause
        dec     r13d
        jnz     .wait
.stop:
        xor     ecx,ecx
        mov     eax,4
        call    pcnet_csr_write
        ; Do not recycle pages until the device can no longer reach them.
        lea     ecx, [r12 + 4]
        call    pci_cfg_read
        movzx   edx, ax
        and     edx, not 4
        call    pci_cfg_write
        lea     ecx, [r12 + 4]
        call    pci_cfg_read
        test    al, 4
        jz      .release_pages
        mov     byte [net_dma_blocked], 1
        jmp     .fail
.release_pages:
        test    ebp, ebp
        jz      .fail
        dec     ebp
        xor     ecx, ecx
        xchg    ecx, [pcnet_pages + rbp*4]
        call    pmm_free_page
        jmp     .release_pages
.fail:
        xor     eax,eax
        jmp     .out
.start:
        xor     ecx,ecx
        mov     eax,0x0102             ; acknowledge IDON and start
        call    pcnet_csr_write
        call    pcnet_carrier
        mov     eax,1
.out:
        app_leave
        ret

; Like pcnet32.asm cur_tx and last_tx, publish at the producer and
; retire in order. Unmasked counters distinguish a full ring from an empty
; one even when the two descriptor indices are equal.
pcnet_send:
        app_enter
        mov     eax, [pcnet_tx_slot]
        sub     eax, [pcnet_tx_last]
        cmp     eax, PCNET_SLOTS
        jae     .busy
        mov     eax, [pcnet_tx_slot]
        and     eax, PCNET_SLOTS - 1
        mov     edi, [pcnet_pages + rax*4]
        add     edi, PCNET_TX_OFFSET
        shl     eax, 4
        lea     rsi, [net_tx_frame]
        test    byte [net_tx_ring + rax + 7], 0x80
        jnz     .busy
        mov     ebx, ecx
        rep movsb
        lea     rdi, [net_tx_ring + rax]
        neg     ebx
        mov     dword [rdi + 8], 0
        mov     [rdi + 4], bx
        sfence
        mov     word [rdi + 6], 0x8300  ; OWN | STP | ENP
        sfence
        inc     dword [pcnet_tx_slot]
        inc     qword [net_tx_packets]
        xor     ecx,ecx
        call    pcnet_csr_read
        and     eax,PCNET_INTEN
        or      eax,8                  ; demand transmit
        call    pcnet_csr_write
        app_leave
        jmp     pcnet_tx_status
.busy:
        mov     byte [net_tx_busy], 1
        app_leave
        ret

pcnet_reap:
        mov     eax, [pcnet_tx_last]
.next:
        cmp     eax, [pcnet_tx_slot]
        je      .done
        mov     edx, eax
        and     edx, PCNET_SLOTS - 1
        shl     edx, 4
        test    byte [net_tx_ring + rdx + 7], 0x80
        jnz     .done
        inc     eax
        jmp     .next
.done:
        mov     [pcnet_tx_last], eax
pcnet_tx_status:
        mov     eax, [pcnet_tx_slot]
        sub     eax, [pcnet_tx_last]
        cmp     eax, PCNET_SLOTS
        setae   byte [net_tx_busy]
        ret

pcnet_pump:
        app_enter
        call    pcnet_carrier
        mov     ebx, PCNET_SLOTS
.next:
        call    pcnet_reap
        mov     r12d, [pcnet_rx_slot]
        mov     eax, r12d
        shl     eax, 4
        lea     r13, [net_rx_ring + rax]
        mov     ax, [r13 + 6]
        test    ax, 0x8000
        jnz     .out
        lfence
        and     ax, 0x4300
        cmp     ax, 0x0300              ; good, single descriptor
        jne     .release
        mov     ecx, [r13 + 8]
        and     ecx, 0xfff
        sub     ecx, 4                  ; MCNT includes FCS
        cmp     ecx, 14
        jb      .release
        cmp     ecx, PCNET_RX_BYTES - 4
        ja      .release
        mov     esi, [pcnet_pages + r12*4]
        inc     qword [net_rx_packets]
        call    net_receive
.release:
        mov     dword [r13 + 8], 0
        sfence
        mov     word [r13 + 6], 0x8000
        inc     r12d
        and     r12d, PCNET_SLOTS - 1
        mov     [pcnet_rx_slot], r12d
        dec     ebx
        jnz     .next
.out:
        xor     ecx,ecx
        call    pcnet_csr_read
        test    ax,PCNET_INTEN
        jnz     .done                  ; IRQ handler owns the status bits
        and     eax,PCNET_EVENTS
        jz      .done
        call    pcnet_csr_write
.done:
        app_leave
        ret
