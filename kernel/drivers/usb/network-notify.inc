; Interrupt IN notifications on the CDC communications interface.
USB_NET_NOTIFY_BYTES = USB_CDC_NOTIFY_BYTES
CDC_NOTIFY_CONNECTION = 0x00a1
CDC_NOTIFY_RESPONSE = 0x01a1
CDC_NOTIFY_SPEED = 0x2aa1

usb_net_notify_find:
        lea     rcx,[usb_net_notify_pipe]
        mov     edx,[usb_net_control_iface]
        jmp     usb_cdc_notify_find

usb_net_notify_configure:
        lea     rcx,[usb_net_notify_pipe]
        mov     edx,[usb_net_pipes+USB_BULK_PIPE_SIZE+USB_BULK_DCI]
        lea     r8,[usb_net_notify_ring]
        jmp     usb_cdc_notify_configure

usb_net_notify_poll:
        input_enter
        mov     r8d,[usb_net_slot]
        test    r8d,r8d
        jz      .out
        cmp     dword [usb_net_notify_pipe+USB_BULK_DCI],0
        je      .out
        cmp     qword [usb_net_notify_trb],0
        jne     .control
        cmp     byte [usb_net_notify_pipe+CDC_NOTIFY_FAULT],0
        je      .submit
        ; Wait for a pending RNDIS response before borrowing the control ring.
        cmp     qword [rndis_runtime_trb],0
        jne     .out
        cmp     byte [rndis_runtime_disabled],0
        jne     .out
        lea     rcx,[usb_net_notify_pipe]
        lea     rdx,[usb_net_slot]
        mov     r8,[rndis_runtime_device]
        lea     r9,[rndis_runtime_index]
        lea     r10,[usb_net_notify_ring]
        call    usb_cdc_notify_recover
        test    eax,eax
        jnz     .out
        mov     r8d,[usb_net_slot]
.submit:
        lea     rcx,[usb_net_notify_data]
        mov     edx,[usb_net_notify_pipe+USB_BULK_PACKET]
        lea     r9,[usb_net_notify_pipe]
        lea     r10,[usb_net_notify_ring]
        call    xhci_bulk_submit
        mov     [usb_net_notify_trb],rdx
.control:
        cmp     dword [usb_net_kind],NET_CARD_USB_RNDIS
        jne     .out
        call    rndis_runtime_poll
.out:
        input_leave
        ret

; Transfer-event context. Update link and control flags without invoking
; networking code or starting a control transfer from a nested wait.
usb_net_notify_event:
        test    rdx,rdx
        jz      .out
        cmp     rdx,[usb_net_notify_trb]
        jne     .out
        mov     qword [usb_net_notify_trb],0
        cmp     eax,XHCI_TRB_SUCCESS
        je      .length
        cmp     eax,XHCI_TRB_SHORT
        jne     .stopped
.length:
        mov     byte [usb_net_notify_pipe+CDC_NOTIFY_RETRIED],0
        mov     edx,[usb_net_notify_pipe+USB_BULK_PACKET]
        sub     edx,r8d
        jb      .out
        jz      .out
        lea     rcx,[usb_net_notify_data]
        cmp     dword [usb_net_kind],NET_CARD_USB_RNDIS
        je      rndis_runtime_notify
        ; A speed report can span two polls on an eight-byte endpoint.
        cmp     byte [usb_net_speed_tail],0
        je      .header
        mov     byte [usb_net_speed_tail],0
        ret
.header:
        cmp     edx,8
        jb      .out
        movzx   eax,word [rcx+4]
        cmp     eax,[usb_net_control_iface]
        jne     .out
        cmp     word [rcx],CDC_NOTIFY_CONNECTION
        je      .link
        cmp     word [rcx],CDC_NOTIFY_SPEED
        jne     .out
        cmp     word [rcx+6],8
        jne     .out
        cmp     edx,8
        sete    [usb_net_speed_tail]
        ret
.link:
        cmp     word [rcx+6],0
        jne     .out
        movzx   ecx,word [rcx+2]
        cmp     ecx,1
        ja      .out
        xor     ecx,1                  ; 1 means the link is down
        jmp     usb_net_set_carrier
.stopped:
        mov     byte [usb_net_speed_tail],0
        lea     rcx,[usb_net_notify_pipe]
        jmp     usb_cdc_notify_fault
.out:
        ret

usb_net_set_carrier:
        mov     [usb_net_carrier_down],cl
        test    ecx,ecx
        jz      .publish
        mov     dword [usb_net_rx_size],0
.publish:
        cmp     qword [net_ops],usb_net_net_ops
        jne     .out
        jmp     net_set_carrier
.out:
        ret
