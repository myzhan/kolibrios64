; VirtIO Ethernet uses separate descriptors for the VirtIO header
; and Ethernet data on both PCI transports.
; See OASIS VirtIO 1.2, sections 2.7, 4.1.5 and 5.1.
NET_PCI_ID = 0x10001af4
NET_PCI_ID_MODERN = 0x10411af4
NET_F_MAC = 1 shl 5
NET_Q_MAX = 256
NET_Q_PAGES = 3
NET_RX_COUNT = 16
NET_FRAME_CAP = 1536
NET_HEADER_LEGACY = 10
NET_HEADER_MODERN = 12
NET_RX = 0
NET_TX = 1

NET_PORT_GUEST = 4
NET_PORT_PFN = 8
NET_PORT_SIZE = 12
NET_PORT_SELECT = 14
NET_PORT_NOTIFY = 16
NET_PORT_STATUS = 18
NET_PORT_ISR = 19
NET_PORT_MAC = 20
NET_STATUS_DRIVER = 3
NET_STATUS_OK = 7
NET_DESC_NEXT = 1
NET_DESC_WRITE = 2
NET_NO_INTERRUPT = 1

virtio_net_init:
        app_enter
        call    net_dma_base
        test    eax, eax
        jnz     .out
        sub     rdx, net_rx_ring
        mov     [net_dma_delta], rdx
        xor     r12d, r12d
.pci:
        mov     ecx, r12d
        call    pci_next_function
        test    eax, eax
        jz      .out
        lea     r12d, [rdx + 1]
        mov     ebx, r8d
        cmp     eax, NET_PCI_ID_MODERN
        je      .modern
        cmp     eax, NET_PCI_ID
        jne     .continue
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        test    al, al
        jnz     .continue
        lea     ecx, [rbx + 0x2c]
        call    pci_cfg_read
        shr     eax, 16
        cmp     eax, 1
        jne     .continue
        lea     ecx, [rbx + 0x10]
        call    pci_cfg_read
        test    al, 1
        jz      .modern
        and     eax, 0xfffffffc
        test    eax, eax
        jz      .modern
        cmp     eax, 0xffe0
        ja      .modern
        mov     [net_iobase], ax
        jmp     .enable
.continue:
        jmp     .pci
.modern:
        mov     ecx, ebx
        call    net_modern_init
        test    eax, eax
        jnz     .fail
        mov     dword [net_header_bytes], NET_HEADER_MODERN
        jmp     .queues
.enable:
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        and     eax, 0xffff
        or      eax, 0x405               ; I/O, bus master, disable INTx
        mov     edx, eax
        call    pci_cfg_write

        mov     dx, [net_iobase]
        add     dx, NET_PORT_STATUS
        xor     eax, eax
        out     dx, al
        in      al, dx
        test    al, al
        jnz     .fail
        mov     al, 1
        out     dx, al
        mov     al, NET_STATUS_DRIVER
        out     dx, al
        mov     dx, [net_iobase]
        in      eax, dx
        test    eax, NET_F_MAC
        jz      .fail
        add     dx, NET_PORT_GUEST
        mov     eax, NET_F_MAC
        out     dx, eax
        add     dx, NET_PORT_MAC - NET_PORT_GUEST
        lea     rdi, [net_mac]
        mov     ecx, 6
.mac:
        in      al, dx
        stosb
        inc     dx
        loop    .mac

.queues:
        xor     ecx, ecx
        lea     rsi, [net_rx_ring]
        call    .queue
        test    eax, eax
        jz      .fail
        cmp     eax, NET_RX_COUNT * 2
        jb      .fail
        mov     [net_rx_size], eax
        mov     [net_rx_avail], r10
        mov     [net_rx_used], r11
        mov     ecx, NET_TX
        lea     rsi, [net_tx_ring]
        call    .queue
        cmp     eax, 2
        jb      .fail
        mov     [net_tx_size], eax
        mov     [net_tx_avail], r10
        mov     [net_tx_used], r11

        lea     rdi, [net_rx_ring]
        lea     rsi, [net_rx_headers]
        lea     r8, [net_rx_frames]
        mov     r9, [net_dma_delta]
        mov     r10, [net_rx_avail]
        xor     ecx, ecx
.rx_desc:
        lea     rax, [rsi + r9]
        mov     [rdi], rax
        mov     eax, [net_header_bytes]
        mov     [rdi + 8], eax
        mov     word [rdi + 12], NET_DESC_NEXT or NET_DESC_WRITE
        lea     eax, [rcx * 2 + 1]
        mov     [rdi + 14], ax
        dec     eax
        mov     [r10 + 4 + rcx * 2], ax
        lea     rax, [r8 + r9]
        mov     [rdi + 16], rax
        mov     dword [rdi + 24], NET_FRAME_CAP
        mov     dword [rdi + 28], NET_DESC_WRITE
        add     rdi, 32
        add     rsi, NET_HEADER_MODERN
        add     r8, NET_FRAME_CAP
        inc     ecx
        cmp     ecx, NET_RX_COUNT
        jb      .rx_desc
        sfence
        mov     [r10 + 2], cx

        mov     rdx, [net_mmio_common]
        test    rdx, rdx
        jz      .legacy_ready
        mov     al, NET_STATUS_OK or VIRTIO_PCI_STATUS_FEATURES_OK
        mov     [rdx + VIRTIO_PCI_DEVICE_STATUS], al
        cmp     [rdx + VIRTIO_PCI_DEVICE_STATUS], al
        jne     .fail
        jmp     .ready
.legacy_ready:
        mov     dx, [net_iobase]
        add     dx, NET_PORT_STATUS
        mov     al, NET_STATUS_OK
        out     dx, al
        in      al, dx
        cmp     al, NET_STATUS_OK
        jne     .fail
.ready:
        mov     byte [net_ready], 1
        xor     eax, eax
        call    net_notify
        jmp     .out
.fail:
        cmp     qword [net_mmio_common], 0
        je      .legacy_fail
        call    net_modern_release
        jmp     .out
.legacy_fail:
        mov     dx, [net_iobase]
        test    dx, dx
        jz      .out
        add     dx, NET_PORT_STATUS
        xor     eax, eax
        out     dx, al
        mov     ecx, NET_RESET_POLLS
.wait_reset:
        in      al, dx
        test    al, al
        jz      .out
        pause
        dec     ecx
        jnz     .wait_reset
        mov     byte [net_dma_blocked], 1
.out:
        app_leave
        ret

; ECX queue number, RSI aligned ring. Return count and avail/used pointers.
.queue:
        cmp     qword [net_mmio_common], 0
        jne     net_modern_queue
        mov     dx, [net_iobase]
        add     dx, NET_PORT_SELECT
        mov     eax, ecx
        out     dx, ax
        sub     dx, NET_PORT_SELECT - NET_PORT_SIZE
        xor     eax, eax
        in      ax, dx
        test    eax, eax
        jz      .queue_done
        cmp     eax, NET_Q_MAX
        ja      .queue_bad
        lea     ecx, [rax - 1]
        test    eax, ecx
        jnz     .queue_bad
        mov     r8d, eax
        mov     r10d, eax
        sub     rsp, 40
        call    virtio_pci_ring_offsets
        add     rsp, 40
        add     r10, rsi
        add     r11, rsi
        mov     word [r10], NET_NO_INTERRUPT
        lea     rax, [rsi]
        add     rax, [net_dma_delta]
        shr     rax, 12
        mov     ecx, eax
        cmp     rax, rcx
        jne     .queue_bad
        sub     dx, NET_PORT_SIZE - NET_PORT_PFN
        out     dx, eax
        mov     ecx, eax
        in      eax, dx
        cmp     eax, ecx
        jne     .queue_bad
        mov     eax, r8d
.queue_done:
        ret
.queue_bad:
        xor     eax, eax
        ret

; EAX queue id.
net_notify:
        mfence
        cmp     qword [net_mmio_common], 0
        je      .legacy
        mov     rdx, [net_mmio_notify + rax * 8]
        mov     [rdx], ax
        ret
.legacy:
        mov     dx, [net_iobase]
        add     dx, NET_PORT_NOTIFY
        out     dx, ax
        ret

virtio_net_reap:
        mov     rax, [net_tx_used]
        mov     cx, [net_tx_expected]
        cmp     [rax + 2], cx
        jne     .out
        lfence
        mov     byte [net_tx_busy], 0
.out:
        ret

; ECX complete frame length in net_tx_frame. One transfer can be in flight.
virtio_net_send:
        mov     rax, [net_dma_delta]
        lea     rdx, [net_tx_header]
        add     rdx, rax
        mov     [net_tx_ring], rdx
        mov     edx, [net_header_bytes]
        mov     [net_tx_ring + 8], edx
        mov     dword [net_tx_ring + 12], NET_DESC_NEXT or (1 shl 16)
        lea     rdx, [net_tx_frame]
        add     rdx, rax
        mov     [net_tx_ring + 16], rdx
        mov     [net_tx_ring + 24], ecx
        mov     dword [net_tx_ring + 28], 0
        mov     r8, [net_tx_avail]
        movzx   eax, word [r8 + 2]
        mov     ecx, [net_tx_size]
        dec     ecx
        and     ecx, eax
        mov     word [r8 + 4 + rcx * 2], 0
        inc     eax
        mov     [net_tx_expected], ax
        mov     byte [net_tx_busy], 1
        sfence
        mov     [r8 + 2], ax
        inc     qword [net_tx_packets]
        mov     eax, NET_TX
        jmp     net_notify
.out:
        ret

virtio_net_pump:
        cmp     byte [net_ready], 0
        je      .skip
        app_enter
        cld
        cmp     qword [net_mmio_common], 0
        jne     .poll
        mov     dx, [net_iobase]
        add     dx, NET_PORT_ISR
        in      al, dx
.poll:
        mov     r12, [net_rx_used]
        mov     r13, [net_rx_avail]
        mov     ebx, [net_rx_size]
        dec     ebx
        mov     r14d, NET_RX_COUNT
.next:
        movzx   eax, word [net_rx_seen]
        cmp     [r12 + 2], ax
        je      .out
        lfence
        and     eax, ebx
        mov     r15d, [r12 + 4 + rax * 8]
        mov     ebp, [r12 + 8 + rax * 8]
        inc     word [net_rx_seen]
        cmp     r15d, NET_RX_COUNT * 2
        jae     .fault
        test    r15b, 1
        jnz     .fault
        sub     ebp, [net_header_bytes]
        cmp     ebp, NET_FRAME_CAP
        ja      .requeue
        cmp     ebp, 14
        jb      .requeue
        call    net_reap_tx
        inc     qword [net_rx_packets]
        mov     eax, r15d
        shr     eax, 1
        imul    eax, NET_FRAME_CAP
        lea     rsi, [net_rx_frames + rax]
        mov     ecx, ebp
        call    net_receive
.requeue:
        movzx   eax, word [r13 + 2]
        mov     ecx, eax
        and     ecx, ebx
        mov     [r13 + 4 + rcx * 2], r15w
        inc     eax
        sfence
        mov     [r13 + 2], ax
        xor     eax, eax
        call    net_notify
        dec     r14d
        jnz     .next
        jmp     .out
.fault:
        mov     byte [net_ready], 0
        cmp     qword [net_mmio_common], 0
        je      .fault_legacy
        call    net_modern_release
        jmp     .out
.fault_legacy:
        mov     dx, [net_iobase]
        add     dx, NET_PORT_STATUS
        xor     eax, eax
        out     dx, al
.out:
        app_leave
.skip:
        ret
