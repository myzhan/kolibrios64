USB_CDC_NOTIFY_BYTES = 1024
CDC_NOTIFY_INTERVAL = USB_BULK_PIPE_SIZE
CDC_NOTIFY_STRIDE   = CDC_NOTIFY_INTERVAL + 4
CDC_NOTIFY_FAULT    = CDC_NOTIFY_STRIDE + 4
CDC_NOTIFY_RETRIED  = CDC_NOTIFY_FAULT + 1
CDC_NOTIFY_SIZE     = CDC_NOTIFY_STRIDE + 8
; Save an optional interrupt IN endpoint before the config buffer is reused.
; RCX = pipe with trailing interval dword, EDX = interface.
usb_cdc_notify_find:
        input_enter
        mov     r12,rcx
        mov     r13d,edx
        mov     dword [r12+USB_BULK_DCI],0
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
        cmp     eax,r13d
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
        cmp     edx,USB_CDC_NOTIFY_BYTES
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
        mov     [r12+USB_BULK_DCI],eax
        mov     [r12+USB_BULK_PACKET],edx
        mov     [r12+CDC_NOTIFY_INTERVAL],ecx
        jmp     .out
.advance:
        add     rsi,rbx
        jmp     .next
.out:
        input_leave
        ret

; Add the interrupt context without touching the running bulk contexts.
; RCX = pipe, EDX = bulk IN DCI, R8 = interrupt ring.
usb_cdc_notify_configure:
        input_enter
        mov     rsi,rcx
        mov     [rsi+CDC_NOTIFY_STRIDE],ebx
        mov     word [rsi+CDC_NOTIFY_FAULT],0
        mov     r14,r8
        mov     r12d,[rsi+USB_BULK_DCI]
        test    r12d,r12d
        jz      .out
        cmp     r12d,edx
        je      .failed
        mov     rdi,r14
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
        mov     ecx,[rsi+CDC_NOTIFY_INTERVAL]
        shl     ecx,16
        mov     [rax],ecx
        mov     edx,[rsi+USB_BULK_PACKET]
        mov     ecx,edx
        shl     ecx,16
        or      ecx,(7 shl 3) or (3 shl 1)
        mov     [rax+4],ecx
        mov     rcx,r14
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
        mov     dword [rsi+USB_BULK_INDEX],0
        mov     dword [rsi+USB_BULK_CYCLE],1
        jmp     .out
.failed:
        mov     dword [rsi+USB_BULK_DCI],0
.out:
        input_leave
        ret

; EAX = failed completion, RCX = notification pipe. The event dispatcher
; can run inside an EP0 wait. Only the desktop poll may issue commands.
usb_cdc_notify_fault:
        cmp     byte [rcx+CDC_NOTIFY_RETRIED],0
        jne     .stop
        cmp     eax,XHCI_TRB_STALL
        je      .pending
        cmp     eax,XHCI_TRB_TRANSACTION_ERROR
        jne     .stop
.pending:
        mov     [rcx+CDC_NOTIFY_FAULT],al
        mov     byte [rcx+CDC_NOTIFY_RETRIED],1
        ret
.stop:
        mov     dword [rcx+USB_BULK_DCI],0
        ret

; RCX pipe, RDX live slot field, R8 device context, R9 EP0 cursor pair,
; R10 notification ring. Return zero only if it is safe to ring the doorbell.
usb_cdc_notify_recover:
        input_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        mov     r15d,[r13]
        mov     rbp,r10
        test    r15d,r15d
        jz      .defer
        cmp     qword [xhci_retire_trb],0
        jne     .defer
        cmp     byte [r12+CDC_NOTIFY_FAULT],XHCI_TRB_STALL
        jne     .host
        ; Select this function's EP0 only for CLEAR_FEATURE(ENDPOINT_HALT).
        mov     rdi,r9
        mov     rbx,[xhci_current_device]
        mov     rsi,[xhci_control_index]
        mov     [xhci_current_device],r14
        mov     rax,[rdi]
        mov     [xhci_control_index],rax
        mov     ecx,[r12+USB_BULK_DCI]
        shr     ecx,1
        or      ecx,0x80
        shl     rcx,32
        or      rcx,0x0102
        mov     r8d,r15d
        call    xhci_control_request_optional
        cmp     eax,XHCI_TRANSFER_STALL
        jne     .restore
        cmp     [r13],r15d
        jne     .restore
        ; A device may reject the request. Save EP0 for normal I/O.
        lea     rcx,[r13]
        call    xhci_control_continue_live
        mov     eax,-1
.restore:
        mov     rcx,[xhci_control_index]
        mov     [xhci_control_index],rsi
        mov     [xhci_current_device],rbx
        cmp     [r13],r15d
        jne     .defer
        mov     [rdi],rcx
        test    eax,eax
        jnz     .disable
.host:
        mov     eax,[r12+USB_BULK_DCI]
        mov     ebx,r15d
        shl     ebx,8
        or      ebx,eax
        shl     ebx,16
        imul    eax,[r12+CDC_NOTIFY_STRIDE]
        mov     eax,[r14+rax]
        and     eax,7
        cmp     eax,XHCI_EP_STOPPED
        je      .dequeue
        cmp     eax,XHCI_EP_HALTED
        jne     .disable
        xor     ecx,ecx
        xor     edx,edx
        mov     r8d,ebx
        or      r8d,XHCI_TRB_RESET_EP shl 10
        call    xhci_command
        cmp     [r13],r15d
        jne     .defer
        test    eax,eax
        jnz     .disable
.dequeue:
        ; Advance past the failed TD, including a Link TRB at ring wrap.
        mov     ecx,[r12+USB_BULK_INDEX]
        shl     ecx,4
        add     rcx,rbp
        add     rcx,[xhci_dma_delta]
        mov     eax,[r12+USB_BULK_CYCLE]
        or      rcx,rax
        xor     edx,edx
        mov     r8d,ebx
        or      r8d,XHCI_TRB_SET_DEQ shl 10
        call    xhci_command
        cmp     [r13],r15d
        jne     .defer
        test    eax,eax
        jnz     .disable
        mov     byte [r12+CDC_NOTIFY_FAULT],0
        jmp     .out
.disable:
        mov     dword [r12+USB_BULK_DCI],0
.defer:
        mov     eax,-1
.out:
        input_leave
        ret
