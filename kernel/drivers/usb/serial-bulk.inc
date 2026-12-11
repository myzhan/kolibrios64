; Shared xHCI serial transport. Each instance owns an independent COM queue,
; EP0 cursor and DMA buffers. The class driver only handles line settings.
USB_SERIAL_BUFFER_BYTES = 1024

virtual at 0
        usb_serial_port          dq ?
        usb_serial_rings         dq ?
        usb_serial_begin         dq ?
        usb_serial_program       dq ?
        usb_serial_end           dq ?
        usb_serial_control_dev   dq ?
        usb_serial_tx_pending    dq ?
        usb_serial_rx_pending    dq ?
        usb_serial_slot          dd ?
        usb_serial_ring_owner    dd ?
        usb_serial_control_index dd ?
        usb_serial_control_cycle dd ?
        usb_serial_tx_length     dd ?
        usb_serial_control_iface dd ?
        usb_serial_failed        db ?
        usb_serial_rx_discard    db ?
        usb_serial_status_bytes  db ?
                                 align 4
        usb_serial_pipes         rb 2 * USB_BULK_PIPE_SIZE
                                 align 8
        USB_SERIAL_DEVICE_BYTES = $
end virtual

; RCX = device, R15D = slot, EBX = xHCI context size.
usb_serial_configure_pipes:
        mov     [rcx+usb_serial_ring_owner],r15d
        mov     rdx,[rcx+usb_serial_rings]
        add     rcx,usb_serial_pipes
        jmp     xhci_bulk_configure

usb_serial_publish:
        mov     rax,[xhci_current_device]
        mov     [rcx+usb_serial_control_dev],rax
        mov     eax,[xhci_control_index]
        mov     [rcx+usb_serial_control_index],eax
        mov     eax,[xhci_control_cycle]
        mov     [rcx+usb_serial_control_cycle],eax
        mov     byte [rcx+usb_serial_failed],0
        mov     [rcx+usb_serial_slot],r15d
        inc     dword [xhci_retained_slots]
        ret

; RCX = serial device, RDX = setup packet. OUT data, if any, is in
; xhci_descriptor. Borrow xHCI's default control endpoint workspace.
usb_serial_control:
        input_enter
        mov     r12,rcx
        mov     r8d,[r12+usb_serial_slot]
        test    r8d,r8d
        jz      .removed
        mov     r13,[xhci_current_device]
        mov     r14d,[xhci_control_index]
        mov     r15d,[xhci_control_cycle]
        mov     rax,[r12+usb_serial_control_dev]
        mov     [xhci_current_device],rax
        mov     eax,[r12+usb_serial_control_index]
        mov     [xhci_control_index],eax
        mov     eax,[r12+usb_serial_control_cycle]
        mov     [xhci_control_cycle],eax
        mov     rcx,rdx
        call    xhci_control_request
        mov     edx,[xhci_control_index]
        mov     ecx,[xhci_control_cycle]
        mov     [xhci_control_index],r14d
        mov     [xhci_control_cycle],r15d
        ; Restore the caller's EP0 window after saving the serial cursor.
        mov     [xhci_current_device],r13
        cmp     dword [r12+usb_serial_slot],0
        je      .removed
        mov     [r12+usb_serial_control_index],edx
        mov     [r12+usb_serial_control_cycle],ecx
        jmp     .out
.removed:
        mov     eax,APP_ENOENT
.out:
        input_leave
        ret

; RCX = serial device. The context and DMA remain reserved until Disable Slot.
usb_serial_disconnect:
        mov     dword [rcx+usb_serial_slot],0
        mov     qword [rcx+usb_serial_rx_pending],0
        mov     qword [rcx+usb_serial_tx_pending],0
        mov     rax,[rcx+usb_serial_port]
        mov     qword [rax+serial_owner],0
        ret

; Cancel pending RX before reassigning the software port to another process.
usb_serial_close:
        input_enter
        mov     r12,rcx
        mov     rax,[r12+usb_serial_port]
        mov     qword [rax+serial_owner],0
        mov     byte [r12+usb_serial_rx_discard],1
        mov     ebp,[r12+usb_serial_slot]
        test    ebp,ebp
        jz      .out
        cmp     qword [r12+usb_serial_rx_pending],0
        je      .hangup
        mov     eax,dword [r12+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_DCI]
        shl     eax,16
        mov     r13d,ebp
        shl     r13d,24
        or      r13d,eax
        mov     r8d,r13d
        or      r8d,XHCI_TRB_STOP_EP shl 10
        xor     ecx,ecx
        xor     edx,edx
        call    xhci_command
        cmp     [r12+usb_serial_slot],ebp
        jne     .out
        test    eax,eax
        jnz     .failed
        mov     qword [r12+usb_serial_rx_pending],0
        mov     r14,[r12+usb_serial_rings]
        add     r14,4096
        mov     rdi,r14
        mov     ecx,4096 / 8
        xor     eax,eax
        cld
        rep stosq
        mov     dword [r12+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_INDEX],0
        mov     dword [r12+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_CYCLE],1
        mov     rcx,r14
        add     rcx,[xhci_dma_delta]
        or      rcx,1
        xor     edx,edx
        mov     r8d,r13d
        or      r8d,XHCI_TRB_SET_DEQ shl 10
        call    xhci_command
        cmp     [r12+usb_serial_slot],ebp
        jne     .out
        test    eax,eax
        jnz     .failed
.hangup:
        cmp     qword [r12+usb_serial_end],0
        je      .out
        cmp     byte [r12+usb_serial_failed],0
        jne     .out
        mov     rcx,r12
        call    [r12+usb_serial_end]
        test    eax,eax
        jz      .out
.failed:
        cmp     [r12+usb_serial_slot],ebp
        jne     .out
        mov     rcx,r12
        call    usb_serial_fault
.out:
        input_leave
        ret

usb_serial_service:
        cmp     dword [rcx+usb_serial_slot],0
        je      .idle
        cmp     byte [rcx+usb_serial_failed],0
        jne     .idle
        mov     rax,[rcx+usb_serial_port]
        cmp     qword [rax+serial_owner],0
        je      .idle
        input_enter
        cld
        mov     r12,rcx
        mov     r13,rax
        mov     r14,[r12+usb_serial_rings]
        cmp     qword [r12+usb_serial_tx_pending],0
        jne     .rx
        mov     ecx,[r13+serial_tx_head]
        sub     ecx,[r13+serial_tx_tail]
        jz      .rx
        mov     eax,dword [r12+usb_serial_pipes+USB_BULK_PACKET]
        cmp     ecx,eax
        cmova   ecx,eax
        mov     [r12+usb_serial_tx_length],ecx
        lea     rdi,[r14+8192]
        mov     r8d,[r13+serial_tx_tail]
.copy:
        mov     eax,r8d
        and     eax,SERIAL_BUFFER_MASK
        mov     al,[r13+serial_tx+rax]
        stosb
        inc     r8d
        loop    .copy
        lea     rcx,[r14+8192]
        mov     edx,[r12+usb_serial_tx_length]
        mov     r8d,[r12+usb_serial_slot]
        lea     r9,[r12+usb_serial_pipes]
        mov     r10,r14
        call    xhci_bulk_submit
        mov     [r12+usb_serial_tx_pending],rdx
.rx:
        cmp     qword [r12+usb_serial_rx_pending],0
        jne     .out
        mov     edx,dword [r12+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_PACKET]
        mov     eax,[r13+serial_rx_head]
        sub     eax,[r13+serial_rx_tail]
        add     eax,edx
        movzx   ecx,byte [r12+usb_serial_status_bytes]
        sub     eax,ecx
        cmp     eax,SERIAL_BUFFER_BYTES
        ja      .out
        mov     byte [r12+usb_serial_rx_discard],0
        lea     rcx,[r14+8192+USB_SERIAL_BUFFER_BYTES]
        mov     r8d,[r12+usb_serial_slot]
        lea     r9,[r12+usb_serial_pipes+USB_BULK_PIPE_SIZE]
        lea     r10,[r14+4096]
        call    xhci_bulk_submit
        mov     [r12+usb_serial_rx_pending],rdx
.out:
        input_leave
.idle:
        ret

; RCX = device, R9D = endpoint, RDX = TRB, R8D = completion.
usb_serial_event:
        mov     r10,rcx
        mov     r11,[r10+usb_serial_port]
        mov     eax,r8d
        shr     eax,24
        and     r8d,0xffffff
        cmp     r9d,dword [r10+usb_serial_pipes+USB_BULK_DCI]
        jne     .read
        cmp     rdx,[r10+usb_serial_tx_pending]
        jne     .out
        mov     qword [r10+usb_serial_tx_pending],0
        cmp     eax,XHCI_TRB_SUCCESS
        jne     .fault
        test    r8d,r8d
        jnz     .fault
        mov     eax,[r10+usb_serial_tx_length]
        add     [r11+serial_tx_tail],eax
        ret
.read:
        cmp     r9d,dword [r10+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_DCI]
        jne     .out
        cmp     rdx,[r10+usb_serial_rx_pending]
        jne     .out
        mov     qword [r10+usb_serial_rx_pending],0
        cmp     byte [r10+usb_serial_rx_discard],0
        jne     .out
        cmp     eax,XHCI_TRB_SUCCESS
        je      .payload
        cmp     eax,XHCI_TRB_SHORT
        jne     .fault
.payload:
        cmp     qword [r11+serial_owner],0
        je      .out
        mov     ecx,dword [r10+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_PACKET]
        sub     ecx,r8d
        jb      .fault
        mov     rsi,[r10+usb_serial_rings]
        add     rsi,8192+USB_SERIAL_BUFFER_BYTES
        movzx   edx,byte [r10+usb_serial_status_bytes]
        sub     ecx,edx
        jb      .fault
        test    edx,edx
        jz      .copy_payload
        movzx   eax,byte [rsi+1]
        and     eax,0x1e                 ; FTDI overrun, parity, framing, break
        or      [r11+serial_errors],eax
        add     rsi,rdx
.copy_payload:
        jrcxz   .out
        cld
        lea     rdi,[r11+serial_rx]
        mov     r8d,[r11+serial_rx_head]
.receive:
        mov     edx,r8d
        and     edx,SERIAL_BUFFER_MASK
        lodsb
        mov     [rdi+rdx],al
        inc     r8d
        loop    .receive
        mov     [r11+serial_rx_head],r8d
.out:
        ret
.fault:
        mov     rcx,r10
usb_serial_fault:
        mov     byte [rcx+usb_serial_failed],1
        mov     rax,[rcx+usb_serial_port]
        or      dword [rax+serial_errors],SERIAL_USB_IO_ERROR
        ret
