; UHCI host based on drivers/usb/uhci.asm. Periodic interrupt queues
; precede the shared asynchronous control and bulk queue.
include 'uhci-transfer.inc'

uhci_init:
        input_enter
        xor     edi,edi
        xor     esi,esi
        xor     r14d,r14d
        lea     r13,[uhci_hosts]
.scan:
        cmp     dword [uhci_port_count],UHCI_PORT_LIMIT
        jae     .done
        mov     ecx,edi
        call    pci_next_function
        test    eax,eax
        jz      .done
        lea     edi,[rdx+1]
        mov     ebx,r8d
        lea     ecx,[rbx+8]
        call    pci_cfg_read
        shr     eax,8
        cmp     eax,0x0c0300
        jne     .scan
        lea     ecx,[rbx+0x20]
        call    pci_cfg_read
        test    al,1
        jz      .scan
        and     eax,-4
        test    eax,eax
        jz      .scan
        test    eax,0xffff001f
        jnz     .scan
        mov     r12d,eax
        ; A mirrored BAR must never reset an already live controller.
        lea     rdx,[uhci_hosts]
.unique:
        cmp     rdx,r13
        je      .claim
        cmp     [rdx+uhci_base],r12d
        je      .scan
        add     rdx,UHCI_HOST_BYTES
        jmp     .unique
.claim:
        mov     ebp,[uhci_port_count]
        call    uhci_start
        cmp     [uhci_port_count],ebp
        je      .scan
        add     esi,eax
        add     r13,UHCI_HOST_BYTES
        inc     r14d
        cmp     r14d,UHCI_HOST_LIMIT
        jb      .scan
.done:
        mov     [uhci_host_count],r14d
        mov     eax,esi
        input_leave
        ret

; EBX PCI function, R12D I/O base, R13 private schedule, EBP first
; unused port slot. Publish the slot range only after DMA starts.
uhci_start:
        input_enter
        mov     [r13+uhci_base],r12d
        cmp     qword [xhci_tsc_hz],0
        jne     .clock
        mov     rax,[irq_tsc_hz]
        test    rax,rax
        jz      .none
        mov     [xhci_tsc_hz],rax
.clock:
        sub     rsp,64
        lea     rcx,[r13+uhci_frames]
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        mov     rdx,[rsp+80]
        add     rsp,64
        test    eax,eax
        jnz     .none
        mov     eax,0x100000000-(uhci_buffer-uhci_frames+4096)
        cmp     rdx,rax
        ja      .none
        mov     [r13+uhci_dma],edx
        mov     dword [r13+uhci_qh],1
        mov     dword [r13+uhci_qh+4],1
        call    uhci_periodic_init

        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   r15d,ax
        mov     edx,r15d
        or      edx,0x401
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,1
        jz      .fail
        mov     edx,r12d
        xor     eax,eax
        out     dx,ax
        add     edx,4
        out     dx,ax
        lea     ecx,[rbx+0xc0]
        mov     r8d,2
        mov     r9d,0xaf00
        call    pci_cfg_write_sized
        mov     edx,r12d
        mov     ax,2
        out     dx,ax
        mov     esi,10
.reset:
        mov     ecx,1
        call    xhci_delay_ms
        mov     edx,r12d
        in      ax,dx
        test    al,2
        jz      .ports
        dec     esi
        jnz     .reset
        jmp     .fail
.ports:
        lea     edx,[r12+16]
        imul    ebp,ebp,USB_BOT_DEVICE_BYTES
        lea     rbp,[uhci_bot+rbp]
        mov     rsi,rbp
        xor     r14d,r14d
.detect:
        in      ax,dx
        cmp     ax,0xffff
        je      .start
        test    al,0x80
        jz      .start
        lea     eax,[r14+1]
        add     eax,[uhci_port_count]
        cmp     eax,UHCI_PORT_LIMIT
        ja      .start
        mov     [rbp+usb12_host],r13
        mov     [rbp+usb12_port],rdx
        mov     byte [rbp+usb_bot_transport],USB12_UHCI
        xor     eax,eax
        out     dx,ax
        add     rbp,USB_BOT_DEVICE_BYTES
        add     edx,2
        inc     r14d
        cmp     r14d,UHCI_ROOT_PORTS
        jb      .detect
.start:
        test    r14d,r14d
        jz      .fail
        lea     ecx,[rbx+4]
        mov     edx,r15d
        or      edx,0x405
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jz      .fail
        lea     edx,[r12+2]
        mov     ax,0x3f
        out     dx,ax
        add     edx,2
        xor     eax,eax
        out     dx,ax
        add     edx,2
        out     dx,ax
        add     edx,2
        mov     eax,[r13+uhci_dma]
        out     dx,eax
        in      eax,dx
        cmp     eax,[r13+uhci_dma]
        jne     .fail
        mov     edx,r12d
        mov     ax,0xc1
        out     dx,ax
        add     [uhci_port_count],r14d
        xor     edi,edi
        mov     rbp,rsi
.port:
        mov     edx,dword [rbp+usb12_port]
        in      ax,dx
        and     eax,1
        cmp     eax,1
        jne     .next
        call    uhci_attach
        add     edi,eax
.next:
        add     rbp,USB_BOT_DEVICE_BYTES
        dec     r14d
        jnz     .port
        mov     eax,edi
        jmp     .out
.fail:
        lea     ecx,[rbx+4]
        mov     edx,r15d
        call    pci_cfg_write
.none:
        xor     eax,eax
.out:
        input_leave
        ret

; Full-speed devices must not share address zero while being enumerated.
; Boot scans synchronously. Runtime polling uses the same steps on ticks.
uhci_attach:
        input_enter
        mov     edx,dword [rbp+usb12_port]
        mov     ax,0x20a
        out     dx,ax
        mov     ecx,55
        call    xhci_delay_ms
        mov     edx,dword [rbp+usb12_port]
        xor     eax,eax
        out     dx,ax
        mov     ecx,1
        call    xhci_delay_ms
        call    uhci_enable_port
        mov     ecx,10
        call    xhci_delay_ms
        call    uhci_enumerate
        input_leave
        ret

uhci_enable_port:
        mov     edx,dword [rbp+usb12_port]
        mov     ax,0x0e
        out     dx,ax
        ret

uhci_enumerate:
        input_enter
        mov     edx,dword [rbp+usb12_port]
        in      ax,dx
        test    ax,0x100
        setnz   byte [rbp+usb1_low_speed]
        and     eax,7
        cmp     eax,5
        jne     .bad
        mov     r12d,edx
        mov     r13,[rbp+usb12_host]
        sub     r12d,[r13+uhci_base]
        sub     r12d,14
        shr     r12d,1
        lea     r15,[r13+uhci_buffer]
        call    usb12_enumerate
        cmp     dword [rbp+usb_bot_slot],0
        jnz     .out
.bad:
        mov     edx,dword [rbp+usb12_port]
        xor     eax,eax
        out     dx,ax
.out:
        input_leave
        ret

uhci_poll_ports:
        cmp     dword [uhci_port_count],0
        je      .return
        input_enter
        lea     rbp,[uhci_bot]
        mov     edi,[uhci_port_count]
.next:
        mov     r13,[rbp+usb12_host]
        cmp     byte [r13+uhci_failed],0
        jne     .lost
        mov     edx,dword [rbp+usb12_port]
        in      ax,dx
        cmp     dword [rbp+usb_bot_slot],0
        je      .free
        and     eax,7
        cmp     eax,5
        je      .advance
.lost:
        call    usb1_disconnect
        jmp     .idle
.free:
        test    al,2
        jnz     .change
        test    al,1
        jz      .idle
        cmp     byte [rbp+usb12_phase],0
        je      .advance
        mov     rsi,[irq_tick_count]
        cmp     rsi,[rbp+usb12_due]
        jb      .advance
        cmp     byte [rbp+usb12_phase],1
        je      .reset
        cmp     byte [rbp+usb12_phase],2
        je      .release
        cmp     byte [rbp+usb12_phase],3
        je      .enable
        call    uhci_enumerate
        jmp     .idle
.change:
        mov     cx,ax
        mov     ax,0xa
        out     dx,ax
        and     ecx,1
        cmp     ecx,1
        jne     .idle
        mov     byte [rbp+usb12_phase],1
        mov     rsi,[irq_tick_count]
        add     rsi,IRQ_TICK_HZ/10+1
        mov     [rbp+usb12_due],rsi
        jmp     .unlock
.reset:
        cmp     qword [r13+uhci_reset_owner],0
        jne     .advance
        mov     [r13+uhci_reset_owner],rbp
        mov     ax,0x200
        out     dx,ax
        add     rsi,IRQ_TICK_HZ/20+1
        jmp     .deadline
.release:
        xor     eax,eax
        out     dx,ax
        add     rsi,2
        jmp     .deadline
.enable:
        call    uhci_enable_port
        add     rsi,IRQ_TICK_HZ/100+1
.deadline:
        inc     byte [rbp+usb12_phase]
        mov     [rbp+usb12_due],rsi
        jmp     .advance
.idle:
        mov     byte [rbp+usb12_phase],0
.unlock:
        cmp     [r13+uhci_reset_owner],rbp
        jne     .advance
        mov     qword [r13+uhci_reset_owner],0
.advance:
        add     rbp,USB_BOT_DEVICE_BYTES
        dec     edi
        jnz     .next
        input_leave
.return:
        ret
