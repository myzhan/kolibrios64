; Native EHCI high-speed storage transport, ported from drivers/usb/ehci.asm.
; One asynchronous queue, direct root ports. No periodic or split traffic.
EHCI_VA = 0xffffc00022210000
include 'ehci-transfer.inc'

; Claim a conventional PCI EHCI function. R12 = capability registers,
; EBX = CF8. Never force a firmware handoff on timeout.
ehci_claim:
        input_enter
        mov     esi,[r12+8]
        shr     esi,8
        and     esi,0xff
        mov     edi,48
.next:
        test    esi,esi
        jz      .ok
        cmp     esi,0x40
        jb      .bad
        test    esi,3
        jnz     .bad
        lea     ecx,[rbx+rsi]
        call    pci_cfg_read
        cmp     al,1
        je      .legacy
        movzx   esi,ah
        dec     edi
        jnz     .next
        jmp     .bad
.legacy:
        cmp     esi,0xf8
        ja      .bad
        test    eax,1 shl 16
        jz      .disable_smi
        mov     edx,eax
        or      edx,1 shl 24
        call    pci_cfg_write
        mov     edi,1000
.wait:
        mov     ecx,1
        call    xhci_delay_ms
        lea     ecx,[rbx+rsi]
        call    pci_cfg_read
        test    eax,1 shl 16
        jz      .disable_smi
        dec     edi
        jnz     .wait
        and     eax,not (1 shl 24)
        mov     edx,eax
        call    pci_cfg_write
        jmp     .bad
.disable_smi:
        add     ecx,4
        xor     edx,edx
        call    pci_cfg_write
.ok:
        xor     eax,eax
        jmp     .out
.bad:
        mov     eax,-1
.out:
        input_leave
        ret

ehci_init:
        input_enter
        xor     edi,edi
        mov     dword [rsp+32],0    ; total LUNs on healthy controllers
        usb12_scan_mmio ehci_hosts,ehci_host_count,EHCI_HOST_LIMIT,EHCI_HOST_BYTES,ehci_bar,EHCI_VA,0x0c0320,0x3ff
        mov     eax,[r12]
        movzx   ecx,al
        cmp     ecx,0x10
        jb      .restore
        test    cl,3
        jnz     .restore
        shr     eax,16
        cmp     eax,0x100
        jb      .restore
        cmp     eax,0x1ff
        ja      .restore
        lea     r13,[r12+rcx]
        mov     r14d,[r12+4]
        and     r14d,15
        jz      .restore
        mov     eax,[ehci_port_count]
        add     eax,r14d
        cmp     eax,EHCI_PORT_LIMIT
        ja      .restore
        cmp     qword [xhci_tsc_hz],0
        jne     .clock
        mov     rax,[irq_tsc_hz]
        test    rax,rax
        jz      .calibrate
        mov     [xhci_tsc_hz],rax
        jmp     .clock
.calibrate:
        call    xhci_calibrate_tsc
        test    eax,eax
        jnz     .restore
.clock:
        sub     rsp,64
        lea     rcx,[rbp+ehci_qh]
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        mov     rdx,[rsp+80]
        add     rsp,64
        test    eax,eax
        jnz     .restore
        mov     eax,0xffffe000
        cmp     rdx,rax
        ja      .restore
        mov     [rbp+ehci_dma],edx
        call    ehci_claim
        test    eax,eax
        jnz     .restore
        mov     [rbp+ehci_regs],r13
        mov     dword [r13+8],0
        mov     dword [r13],0
        lea     rcx,[r13+4]
        mov     edx,0x1000
        mov     r8d,edx
        call    xhci_wait
        test    eax,eax
        jnz     .restore
        mov     dword [r13],2
        mov     rcx,r13
        mov     edx,2
        xor     r8d,r8d
        call    xhci_wait
        test    eax,eax
        jnz     .restore
        lea     ecx,[rbx+4]
        mov     edx,r15d
        or      edx,0x406
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jz      .restore
        test    dword [r12+8],1
        jz      .run
        mov     dword [r13+0x10],0
.run:
        mov     dword [r13+8],0
        mov     dword [r13+4],0x3f
        mov     dword [r13],0x10001
        mov     dword [r13+0x40],1
        lea     rsi,[r13+0x44]
        xor     ecx,ecx
.power:
        mov     dword [rsi+rcx*4],0x1000
        inc     ecx
        cmp     ecx,r14d
        jb      .power
        mov     ecx,100
        call    xhci_delay_ms
        mov     [rsp+36],ebx
        mov     rbx,rbp
        imul    eax,[ehci_port_count],USB_BOT_DEVICE_BYTES
        lea     rbp,[ehci_bot]
        add     rbp,rax
        xor     r12d,r12d
.port:
        mov     [rbp+usb12_host],rbx
        mov     [rbp+usb12_port],rsi
        mov     byte [rbp+usb_bot_transport],USB12_EHCI
        mov     eax,[rsi]
        test    al,1
        jz      .advance
        and     eax,0xc00
        cmp     eax,0x400
        je      .companion
        mov     dword [rsi],0x112a
        mov     ecx,55
        call    xhci_delay_ms
        mov     dword [rsi],0x1000
        mov     rcx,rsi
        mov     edx,0x100
        xor     r8d,r8d
        call    xhci_wait
        test    eax,eax
        jnz     .advance
        mov     ecx,10
        call    xhci_delay_ms
        test    dword [rsi],4
        jz      .companion
        call    ehci_enumerate
        test    eax,eax
        jz      .not_bound
        add     r12d,eax
        jmp     .advance
.not_bound:
        cmp     byte [rbx+ehci_failed],0
        jne     .withdraw
        mov     dword [rsi],0x1000   ; isolate address zero before next reset
        jmp     .advance
.companion:
        mov     dword [rsi],0x3000
.advance:
        add     rsi,4
        add     rbp,USB_BOT_DEVICE_BYTES
        dec     r14d
        jnz     .port
        sub     rsi,r13
        sub     esi,0x44
        shr     esi,2
        add     [ehci_port_count],esi
        add     [rsp+32],r12d
.next_host:
        lea     rbp,[rbx+EHCI_HOST_BYTES]
        inc     dword [ehci_host_count]
        jmp     .scan
.withdraw:
        ; Keep the failed host's DMA allocation pinned. Retire only its
        ; published LUNs, leaving previous hosts and their queues intact.
        mov     dword [r13+0x40],0
        mov     dword [r13],0
        mov     ecx,[rsp+36]
        add     ecx,4
        mov     edx,r15d
        and     edx,not 4
        call    pci_cfg_write
        sub     rsi,r13
        sub     esi,0x40
        shr     esi,2
        add     [ehci_port_count],esi
.retire:
        call    usb_bot_media_lost
        sub     rbp,USB_BOT_DEVICE_BYTES
        dec     esi
        jnz     .retire
        jmp     .next_host
.restore:
        lea     ecx,[rbx+4]
        mov     edx,r15d
        call    pci_cfg_write
        mov     rcx,r12
        and     rcx,-4096
        call    vmm_unmap_page
        jmp     .scan
.done:
        mov     eax,[rsp+32]
        input_leave
        ret

; Address one high-speed device, then reuse the validated configuration
; walker and the SCSI/LUN implementation of the native BOT driver.
ehci_enumerate:
        input_enter
        ; Use the one-based root port as the USB address, independent
        ; of usbhdN allocation and of the order ports were attached.
        mov     r12,[rbp+usb12_port]
        mov     r15,[rbp+usb12_host]
        sub     r12,[r15+ehci_regs]
        sub     r12d,0x40
        shr     r12d,2
        add     r15,ehci_buffer
        call    usb12_enumerate
        input_leave
        ret

; A disconnect invalidates only the LUNs behind that port. Debouncing
; overlaps across ports but only one device can use address zero at a time.
ehci_poll_port:
        cmp     dword [ehci_port_count],0
        je      .return
        input_enter
        lea     rbp,[ehci_bot]
        mov     edi,[ehci_port_count]
.next:
        mov     rbx,[rbp+usb12_host]
        cmp     byte [rbx+ehci_failed],0
        je      .online
        cmp     dword [rbp+usb_bot_slot],0
        je      .advance
        call    usb_bot_media_lost
        jmp     .advance
.online:
        mov     rsi,[rbp+usb12_port]
        mov     eax,[rsi]
        cmp     dword [rbp+usb_bot_slot],0
        je      .unbound
        and     eax,7
        cmp     eax,5
        je      .advance
        call    usb_bot_media_lost
        jmp     .idle
.unbound:
        test    al,1
        jz      .absent
        test    al,2
        jnz     .changed
        cmp     byte [rbp+usb12_phase],0
        je      .advance
        mov     rax,[irq_tick_count]
        cmp     rax,[rbp+usb12_due]
        jb      .advance
        cmp     byte [rbp+usb12_phase],1
        je      .reset
        cmp     byte [rbp+usb12_phase],2
        je      .release
        test    dword [rsi],4
        jz      .companion
        call    ehci_enumerate
        test    eax,eax
        jnz     .idle
        mov     dword [rsi],0x1000
        jmp     .idle
.absent:
        test    al,2
        jz      .idle
        mov     dword [rsi],0x1002
        jmp     .idle
.changed:
        mov     dword [rsi],0x1002
        mov     byte [rbp+usb12_phase],1
        mov     rax,[irq_tick_count]
        add     rax,IRQ_TICK_HZ/10+1
        mov     [rbp+usb12_due],rax
        jmp     .unlock
.reset:
        cmp     qword [rbx+ehci_reset_owner],0
        jne     .advance
        mov     ecx,[rsi]
        and     ecx,0xc00
        cmp     ecx,0x400
        je      .companion
        mov     [rbx+ehci_reset_owner],rbp
        mov     dword [rsi],0x1100
        mov     byte [rbp+usb12_phase],2
        add     rax,IRQ_TICK_HZ/20+1
        jmp     .deadline
.release:
        mov     dword [rsi],0x1000
        mov     byte [rbp+usb12_phase],3
        add     rax,IRQ_TICK_HZ/100+1
.deadline:
        mov     [rbp+usb12_due],rax
        jmp     .advance
.companion:
        mov     dword [rsi],0x3000
.idle:
        mov     byte [rbp+usb12_phase],0
.unlock:
        cmp     [rbx+ehci_reset_owner],rbp
        jne     .advance
        mov     qword [rbx+ehci_reset_owner],0
.advance:
        add     rbp,USB_BOT_DEVICE_BYTES
        dec     edi
        jnz     .next
        input_leave
.return:
        ret
