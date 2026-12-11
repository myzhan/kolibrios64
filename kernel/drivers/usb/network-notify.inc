; Interrupt IN notifications on the CDC communications interface.
USB_NET_NOTIFY_BYTES = 1024
CDC_NOTIFY_CONNECTION = 0x00a1
CDC_NOTIFY_RESPONSE = 0x01a1
CDC_NOTIFY_SPEED = 0x2aa1

; Save an optional interrupt IN endpoint before the config buffer is reused.
usb_net_notify_find:
        input_enter
        mov     dword [usb_net_notify_pipe+USB_BULK_DCI],0
        lea     rsi,[xhci_descriptor+9]
        movzx   eax,word [xhci_descriptor+2]
        lea     rdi,[rsi+rax-9]
        xor     ebp,ebp
.next:
        cmp     rsi,rdi
        jae     .out
        movzx   ebx,byte [rsi]
        cmp     byte [rsi+1],USB_DESCRIPTOR_INTERFACE
        jne     .endpoint
        cmp     byte [rsi+3],0
        jne     .clear
        movzx   eax,byte [rsi+2]
        cmp     eax,[usb_net_control_iface]
        sete    bpl
        jmp     .advance
.clear:
        xor     ebp,ebp
        jmp     .advance
.endpoint:
        test    ebp,ebp
        jz      .advance
        cmp     byte [rsi+1],USB_DESC_ENDPOINT
        jne     .advance
        cmp     ebx,7
        jb      .advance
        movzx   eax,byte [rsi+3]
        and     eax,3
        cmp     eax,3
        jne     .advance
        movzx   eax,byte [rsi+2]
        test    al,0x80
        jz      .advance
        and     eax,15
        jz      .advance
        movzx   edx,word [rsi+4]
        cmp     edx,8
        jb      .advance
        cmp     edx,USB_NET_NOTIFY_BYTES
        ja      .advance
        movzx   ecx,byte [rsi+6]
        test    ecx,ecx
        jz      .advance
        cmp     r14d,3
        jae     .microframes
        shl     ecx,3
        bsr     ecx,ecx
        jmp     .save
.microframes:
        cmp     ecx,16
        ja      .advance
        dec     ecx
.save:
        lea     eax,[rax*2+1]
        mov     [usb_net_notify_pipe+USB_BULK_DCI],eax
        mov     [usb_net_notify_pipe+USB_BULK_PACKET],edx
        mov     [usb_net_notify_interval],ecx
        jmp     .out
.advance:
        add     rsi,rbx
        jmp     .next
.out:
        input_leave
        ret

; Add the interrupt context without touching the running bulk contexts.
usb_net_notify_configure:
        input_enter
        mov     r12d,[usb_net_notify_pipe+USB_BULK_DCI]
        test    r12d,r12d
        jz      .out
        cmp     r12d,[usb_net_pipes+USB_BULK_PIPE_SIZE+USB_BULK_DCI]
        je      .failed
        lea     rdi,[usb_net_notify_ring]
        xor     eax,eax
        mov     ecx,4096/8
        cld
        rep stosq
        lea     rdi,[xhci_input_ctx]
        mov     ecx,4096/8
        rep stosq
        lea     r13,[xhci_input_ctx]
        mov     eax,1
        bts     eax,r12d
        mov     [r13+4],eax
        mov     rax,[xhci_current_device]
        mov     edx,[rax]
        mov     ecx,edx
        shr     ecx,27
        cmp     ecx,r12d
        cmovb   ecx,r12d
        and     edx,not (31 shl 27)
        shl     ecx,27
        or      edx,ecx
        mov     [r13+rbx],edx
        mov     edx,[rax+4]
        mov     [r13+rbx+4],edx
        mov     edx,[rax+8]
        mov     [r13+rbx+8],edx
        lea     eax,[r12+1]
        imul    eax,ebx
        add     rax,r13
        mov     ecx,[usb_net_notify_interval]
        shl     ecx,16
        mov     [rax],ecx
        mov     edx,[usb_net_notify_pipe+USB_BULK_PACKET]
        mov     ecx,edx
        shl     ecx,16
        or      ecx,(7 shl 3) or (3 shl 1)
        mov     [rax+4],ecx
        lea     rcx,[usb_net_notify_ring]
        add     rcx,[xhci_dma_delta]
        or      rcx,1
        mov     [rax+8],rcx
        mov     ecx,edx
        shl     ecx,16
        or      ecx,edx                ; Max ESIT payload and average TRB length
        mov     [rax+16],ecx
        lea     rcx,[r13]
        add     rcx,[xhci_dma_delta]
        xor     edx,edx
        mov     r8d,r15d
        shl     r8d,24
        or      r8d,XHCI_TRB_CONFIGURE shl 10
        call    xhci_command
        test    eax,eax
        jnz     .failed
        mov     dword [usb_net_notify_pipe+USB_BULK_INDEX],0
        mov     dword [usb_net_notify_pipe+USB_BULK_CYCLE],1
        jmp     .out
.failed:
        mov     dword [usb_net_notify_pipe+USB_BULK_DCI],0
.out:
        input_leave
        ret

usb_net_notify_poll:
        input_enter
        mov     r8d,[usb_net_slot]
        test    r8d,r8d
        jz      .out
        cmp     dword [usb_net_notify_pipe+USB_BULK_DCI],0
        je      .out
        cmp     qword [usb_net_notify_trb],0
        jne     .control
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
        cmp     rdx,[usb_net_notify_trb]
        jne     .out
        mov     qword [usb_net_notify_trb],0
        cmp     eax,XHCI_TRB_SUCCESS
        je      .length
        cmp     eax,XHCI_TRB_SHORT
        jne     .stopped
.length:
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
        mov     dword [usb_net_notify_pipe+USB_BULK_DCI],0
.out:
        ret

usb_net_set_carrier:
        mov     [usb_net_carrier_down],cl
        test    ecx,ecx
        jz      .publish
        mov     dword [usb_net_rx_size],0
.publish:
        mov     eax,[usb_net_kind]
        cmp     eax,[net_driver_kind]
        jne     .out
        jmp     net_set_carrier
.out:
        ret
