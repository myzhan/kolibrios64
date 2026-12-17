USB_NET_DMA_BYTES = 65536

; Use the first configuration supported by a native USB network driver.
; Binding is deferred until all devices from this xHCI poll are stable.
usb_net_attach:
        input_enter
        cmp     dword [usb_net_ring_owner],0
        jne     .unmatched
        cmp     byte [net_ready],0
        je      .available
if defined K64_RUNTIME
        call    xhci_net_active
        jne     .unmatched
else
        jmp     .unmatched
end if
.available:
        xor     r12d,r12d
.config:
        call    ecm_find
        test    eax,eax
        jz      .ecm
if ~ defined K64_TEST_USB_ECM
        call    ncm_find
        test    eax,eax
        jz      .ncm
        call    rndis_find
        test    eax,eax
        jz      .rndis
end if
        inc     r12d
        movzx   eax,byte [xhci_config_count]
        cmp     r12d,eax
        jae     .restore
        mov     ecx,r12d
        call    xhci_read_config
        test    eax,eax
        jz      .config
        jmp     .failed
.restore:
        cmp     r12d,1
        je      .unmatched
        xor     ecx,ecx
        call    xhci_read_config
        test    eax,eax
        jnz     .failed
.unmatched:
        mov     eax,1
        jmp     .out
.ecm:
        call    usb_net_notify_find
        call    ecm_configure
        test    eax,eax
        jnz     .failed
        mov     dword [usb_net_kind],NET_CARD_USB_ECM
        mov     dword [usb_net_rx_capacity],ECM_RX_BYTES
        jmp     .publish
.rndis:
        call    usb_net_notify_find
        call    rndis_configure
        test    eax,eax
        jnz     .failed
        mov     dword [usb_net_kind],NET_CARD_USB_RNDIS
        mov     dword [usb_net_rx_capacity],RNDIS_RX_BYTES
        jmp     .publish
.ncm:
        call    usb_net_notify_find
        call    ncm_configure
        test    eax,eax
        jnz     .failed
        mov     dword [usb_net_kind],NET_CARD_USB_NCM
        mov     eax,[ncm_rx_capacity]
        mov     [usb_net_rx_capacity],eax
.publish:
        call    usb_net_notify_configure
        mov     rax,[xhci_current_device]
        mov     [rndis_runtime_device],rax
        mov     eax,[xhci_control_index]
        mov     [rndis_runtime_index],eax
        mov     eax,[xhci_control_cycle]
        mov     [rndis_runtime_cycle],eax
        mov     byte [rndis_runtime_disabled],0
        mov     byte [usb_net_carrier_down],0
        lea     rcx,[usb_net_tx_workspace]
        call    usb_net_align_dma
        mov     [usb_net_tx_buffer],rax
        lea     rcx,[usb_net_rx_workspace]
        call    usb_net_align_dma
        mov     [usb_net_rx_buffer],rax
        mov     [usb_net_slot],r15d
        inc     dword [xhci_retained_slots]
        xor     eax,eax
        jmp     .out
.failed:
        mov     eax,-1
.out:
        input_leave
        ret

; The physical buffer must fit in one 64 KiB window for a Normal TRB.
usb_net_align_dma:
        mov     rdx,[xhci_dma_delta]
        lea     rax,[rcx+rdx+USB_NET_DMA_BYTES-1]
        and     rax,-USB_NET_DMA_BYTES
        sub     rax,rdx
        ret

; Configure both bulk endpoints. The ring stays reserved until Disable Slot.
usb_net_configure_pipes:
        mov     [usb_net_ring_owner],r15d
        lea     rcx,[usb_net_pipes]
        lea     rdx,[usb_net_rings]
        jmp     xhci_bulk_configure

; ECX = frame bytes. The controller owns a private copy until completion.
usb_net_send:
        input_enter
        cmp     dword [usb_net_slot],0
        je      .out
        cmp     byte [usb_net_carrier_down],0
        jne     .out
        cmp     ecx,1514
        ja      .out
        cmp     dword [usb_net_kind],NET_CARD_USB_RNDIS
        jne     .ncm
        call    rndis_prepare_tx
        test    eax,eax
        jnz     .out
        jmp     .submit
.ncm:
        cmp     dword [usb_net_kind],NET_CARD_USB_NCM
        jne     .raw
        call    ncm_prepare_tx
        jmp     .submit
.raw:
        mov     [usb_net_tx_size],ecx
        mov     rdi,[usb_net_tx_buffer]
        lea     rsi,[net_tx_frame]
        cld
        rep movsb
.submit:
        mov     byte [net_tx_busy],1
        mov     edx,[usb_net_tx_size]
        call    usb_net_submit_tx
.out:
        input_leave
        ret

usb_net_submit_tx:
        sub     rsp,40
        mov     rcx,[usb_net_tx_buffer]
        mov     r8d,[usb_net_slot]
        lea     r9,[usb_net_pipes]
        lea     r10,[usb_net_rings]
        call    xhci_bulk_submit
        mov     [usb_net_tx_trb],rdx
        add     rsp,40
        ret

usb_net_pump:
        input_enter
        cmp     byte [usb_net_carrier_down],0
        jne     .out
        xor     ecx,ecx
        xchg    ecx,[usb_net_rx_size]
        test    ecx,ecx
        jz      .arm
        cmp     dword [usb_net_kind],NET_CARD_USB_RNDIS
        jne     .ncm
        call    rndis_receive
        jmp     .arm
.ncm:
        cmp     dword [usb_net_kind],NET_CARD_USB_NCM
        jne     .raw
        call    ncm_receive
        jmp     .arm
.raw:
        mov     rsi,[usb_net_rx_buffer]
        inc     qword [net_rx_packets]
        call    net_receive
.arm:
        cmp     dword [usb_net_slot],0
        je      .out
        cmp     qword [usb_net_rx_trb],0
        jne     .out
        mov     rcx,[usb_net_rx_buffer]
        mov     edx,[usb_net_rx_capacity]
        mov     r8d,[usb_net_slot]
        lea     r9,[usb_net_pipes+USB_BULK_PIPE_SIZE]
        lea     r10,[usb_net_rings+4096]
        call    xhci_bulk_submit
        mov     [usb_net_rx_trb],rdx
.out:
        input_leave
        ret

; Do not call the network stack from a transfer event. Storage and control
; waits can dispatch this handler while another subsystem owns its scratch.
usb_net_event:
        cmp     eax,[usb_net_slot]
        jne     .out
        test    eax,eax
        jz      .out
        mov     eax,r8d
        shr     eax,24
        and     r8d,0xffffff
        cmp     r9d,[usb_net_notify_pipe+USB_BULK_DCI]
        je      usb_net_notify_event
        cmp     r9d,[usb_net_pipes+USB_BULK_DCI]
        jne     .rx
        cmp     rdx,[usb_net_tx_trb]
        jne     .out
        mov     qword [usb_net_tx_trb],0
        cmp     eax,XHCI_TRB_SUCCESS
        jne     .failed
        test    r8d,r8d
        jnz     .failed
        mov     eax,[usb_net_tx_size]
        test    eax,eax
        jz      .sent
        cmp     dword [usb_net_kind],NET_CARD_USB_RNDIS
        je      .sent
        cmp     dword [usb_net_kind],NET_CARD_USB_NCM
        jne     .packet
        cmp     eax,[ncm_tx_capacity]    ; full NTB is already delimited
        je      .sent
.packet:
        xor     edx,edx
        div     dword [usb_net_pipes+USB_BULK_PACKET]
        test    edx,edx
        jnz     .sent
        mov     dword [usb_net_tx_size],0
        jmp     usb_net_submit_tx           ; exact packet multiple needs a ZLP
.sent:
        inc     qword [net_tx_packets]
        mov     byte [net_tx_busy],0
        ret
.rx:
        cmp     r9d,[usb_net_pipes+USB_BULK_PIPE_SIZE+USB_BULK_DCI]
        jne     .out
        cmp     rdx,[usb_net_rx_trb]
        jne     .out
        mov     qword [usb_net_rx_trb],0
        cmp     eax,XHCI_TRB_SUCCESS
        je      .length
        cmp     eax,XHCI_TRB_SHORT
        jne     .failed
.length:
        cmp     byte [usb_net_carrier_down],0
        jne     .out
        mov     eax,[usb_net_rx_capacity]
        sub     eax,r8d
        jb      .out
        cmp     dword [usb_net_kind],NET_CARD_USB_ECM
        jne     .received
        cmp     eax,1514
        ja      .out
        cmp     eax,14
        jb      .out
.received:
        mov     [usb_net_rx_size],eax
.out:
        ret
.failed:
        mov     byte [usb_net_failed],1
        jmp     usb_net_unbind

usb_net_unbind:
        ; Two adapters may have the same driver kind on different buses.
        cmp     qword [net_ops],usb_net_net_ops
        jne     .out
        mov     byte [net_ready],0
        mov     byte [net_carrier_down],0
        mov     byte [net_carrier_recovered],0
        mov     byte [net_tx_busy],0
        mov     dword [net_driver_kind],0
        mov     qword [net_ops],net_no_ops
        mov     byte [usb_net_reset_network],1
.out:
        ret

usb_net_disconnect:
        mov     dword [usb_net_slot],0
        mov     qword [usb_net_notify_trb],0
        mov     qword [rndis_runtime_trb],0
        mov     dword [rndis_runtime_received],0
        mov     byte [rndis_notification_pending],0
        mov     byte [usb_net_speed_tail],0
        mov     byte [usb_net_failed],0
        mov     qword [usb_net_tx_trb],0
        mov     qword [usb_net_rx_trb],0
        mov     dword [usb_net_rx_size],0
        jmp     usb_net_unbind

usb_net_bind:
        cmp     dword [usb_net_slot],0
        je      .out
        cmp     byte [usb_net_failed],0
        jne     .out
        cmp     byte [net_ready],0
        jne     .out
        mov     eax,[usb_net_mac]
        mov     dx,[usb_net_mac+4]
        mov     [net_mac],eax
        mov     [net_mac+4],dx
        mov     qword [net_ops],usb_net_net_ops
        mov     eax,[usb_net_kind]
        mov     [net_driver_kind],eax
        mov     al,[usb_net_carrier_down]
        mov     [net_carrier_down],al
        mov     byte [net_ready],1
.out:
        ret

align 8
usb_net_net_ops dq usb_net_send,net_noop,usb_net_pump
