; Root changes arrive as controller events, even with no devices bound.
; Wait for debounce and for pending DMA ownership fences before resetting
; an attached port. Reuse native HID/BOT binding and the media pump.
xhci_root_poll:
        mov     rax,[irq_tick_count]
        cmp     rax,[xhci_root_due]
        jb      .idle
        cmp     byte [xhci_downstream_rebind_failed],0
        jne     .idle
        cmp     dword [xhci_device_retire],0
        jne     .idle
        cmp     qword [xhci_retire_trb],0
        jne     .idle
        cmp     qword [xhci_hub_probe_trb],0
        jne     .idle
        lea     rdx,[xhci_root_pending]
        xor     ecx,ecx
.pending:
        mov     rax,[rdx]
        test    rax,rax
        jnz     .bind
        add     rdx,8
        add     ecx,64
        cmp     ecx,256
        jb      .pending
.idle:
        ret
.bind:
        bsf     rax,rax
        btr     qword [rdx],rax
        lea     edx,[rcx+rax]
        lea     ecx,[rdx-1]
        shl     ecx,4
        add     rcx,[xhci_operational]
        add     rcx,XHCI_PORTSC
        test    dword [rcx],XHCI_PORT_CONNECT
        jz      .idle
        sub     rsp,40
        mov     byte [xhci_live_binding],1
        call    xhci_enumerate_port
        mov     byte [xhci_live_binding],0
        test    eax,eax
        jnz     .failed
        call    xhci_hid_start
        jmp     .out
.failed:
        mov     byte [xhci_downstream_rebind_failed],1
.out:
        add     rsp,40
        ret
