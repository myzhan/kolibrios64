; OHCI register declarations
; All of the registers should be read and written as Dwords.
; Partition 1. Control and Status registers.
OhciRevisionReg         = 0
OhciControlReg          = 4
OhciCommandStatusReg    = 8
OhciInterruptStatusReg  = 0Ch
OhciInterruptEnableReg  = 10h
OhciInterruptDisableReg = 14h
; Partition 2. Memory Pointer registers.
OhciHCCAReg             = 18h
OhciPeriodCurrentEDReg  = 1Ch
OhciControlHeadEDReg    = 20h
OhciControlCurrentEDReg = 24h
OhciBulkHeadEDReg       = 28h
OhciBulkCurrentEDReg    = 2Ch
OhciDoneHeadReg         = 30h
; Partition 3. Frame Counter registers.
OhciFmIntervalReg       = 34h
OhciFmRemainingReg      = 38h
OhciFmNumberReg         = 3Ch
OhciPeriodicStartReg    = 40h
OhciLSThresholdReg      = 44h
; Partition 4. Root Hub registers.
OhciRhDescriptorAReg    = 48h
OhciRhDescriptorBReg    = 4Ch
OhciRhStatusReg         = 50h
OhciRhPortStatusReg     = 54h

; Port of drivers/usb/ohci.asm. Periodic, control and bulk lists.
OHCI_VA = 0xffffc00022220000
include 'ohci-transfer.inc'
include 'ohci-periodic.inc'

ohci_init:
        input_enter
        xor     edi,edi
        mov     dword [rsp+32],0
        usb12_scan_mmio ohci_hosts,ohci_host_count,OHCI_HOST_LIMIT,OHCI_HOST_BYTES,ohci_bar,OHCI_VA,0x0c0310,0xff
        mov     [rbp+ohci_regs],r12
        mov     eax,[r12+OhciRevisionReg]
        cmp     al,0x10
        jne     .restore
        cmp     qword [xhci_tsc_hz],0
        jne     .clock
        mov     rax,[irq_tsc_hz]
        test    rax,rax
        jz      .restore
        mov     [xhci_tsc_hz],rax
.clock:
        sub     rsp,64
        lea     rcx,[rbp+ohci_hcca]
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        mov     rdx,[rsp+80]
        add     rsp,64
        test    eax,eax
        jnz     .restore
        mov     eax,0x100000000-OHCI_HOST_BYTES
        cmp     rdx,rax
        ja      .restore
        mov     [rbp+ohci_dma],edx
        test    dword [r12+OhciControlReg],0x100
        jz      .claim
        mov     dword [r12+OhciCommandStatusReg],8
        mov     esi,500
.handoff:
        mov     ecx,1
        call    xhci_delay_ms
        test    dword [r12+OhciControlReg],0x100
        jz      .claim
        dec     esi
        jnz     .handoff
        jmp     .restore
.claim:
        mov     eax,[r12+OhciRhDescriptorAReg]
        movzx   r14d,al
        test    r14d,r14d
        jz      .restore
        cmp     r14d,OHCI_ROOT_PORTS
        ja      .restore
        mov     eax,[ohci_port_count]
        add     eax,r14d
        cmp     eax,OHCI_PORT_LIMIT
        ja      .restore
        mov     dword [r12+OhciInterruptDisableReg],-1
        mov     edi,[r12+OhciFmIntervalReg]
        mov     dword [r12+OhciCommandStatusReg],1
        mov     esi,10
.reset:
        mov     ecx,1
        call    xhci_delay_ms
        test    dword [r12+OhciCommandStatusReg],1
        jz      .ready
        dec     esi
        jnz     .reset
        jmp     .restore
.ready:
        lea     ecx,[rbx+4]
        mov     edx,r15d
        or      edx,0x406
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jz      .restore
        and     edi,0x7fffffff
        mov     eax,edi
        and     eax,0x3fff
        jz      .default
        cmp     eax,0x2edf
        jne     .interval
.default:
        mov     edi,0x27792edf
        mov     eax,0x2edf
.interval:
        mov     edx,[r12+OhciFmIntervalReg]
        not     edx
        and     edx,0x80000000
        or      edi,edx
        mov     [r12+OhciFmIntervalReg],edi
        mov     edx,0xe6666667
        mul     edx
        mov     [r12+OhciPeriodicStartReg],edx
        call    ohci_periodic_init
        mov     eax,[rbp+ohci_dma]
        mov     dword [rbp+ohci_ctrl_ed],0x4000
        mov     dword [rbp+ohci_bulk_ed],0x4000
        mfence
        mov     [r12+OhciHCCAReg],eax
        add     eax,ohci_ctrl_ed-ohci_hcca
        mov     [r12+OhciControlHeadEDReg],eax
        add     eax,ohci_bulk_ed-ohci_ctrl_ed
        mov     [r12+OhciBulkHeadEDReg],eax
        mov     dword [r12+OhciInterruptDisableReg],-1
        mov     dword [r12+OhciInterruptStatusReg],-1
        mov     dword [r12+OhciControlReg],0xb4
        mov     dword [r12+OhciRhStatusReg],0x10000
        lea     rsi,[r12+OhciRhPortStatusReg]
        mov     r13,rbp
        imul    eax,[ohci_port_count],USB_BOT_DEVICE_BYTES
        lea     rbp,[ohci_bot]
        add     rbp,rax
        mov     r15,rbp
        mov     ecx,r14d
.power:
        mov     [rbp+usb12_host],r13
        mov     [rbp+usb12_port],rsi
        mov     byte [rbp+usb_bot_transport],USB12_OHCI
        mov     dword [rsi],0x100
        add     rsi,4
        add     rbp,USB_BOT_DEVICE_BYTES
        loop    .power
        mov     ecx,[r12+OhciRhDescriptorAReg]
        shr     ecx,24
        lea     ecx,[rcx*2+100]
        call    xhci_delay_ms
        add     [ohci_port_count],r14d
        mov     rbp,r15
        xor     edi,edi
.boot:
        mov     rsi,[rbp+usb12_port]
        mov     eax,[rsi]
        mov     dword [rsi],0x1f0001
        and     eax,1
        cmp     eax,1
        jne     .next
        mov     dword [rsi],16
        mov     ebx,100
.wait:
        mov     ecx,1
        call    xhci_delay_ms
        test    dword [rsi],16
        jz      .recover
        dec     ebx
        jnz     .wait
        mov     dword [rsi],1
        jmp     .next
.recover:
        mov     ecx,10
        call    xhci_delay_ms
        call    ohci_enumerate
        add     edi,eax
.next:
        add     rbp,USB_BOT_DEVICE_BYTES
        dec     r14d
        jnz     .boot
        cmp     byte [r13+ohci_failed],0
        jne     .retire
        add     [rsp+32],edi
        jmp     .next_host
.retire:
        sub     rbp,USB_BOT_DEVICE_BYTES
        call    usb1_disconnect
        cmp     rbp,r15
        jne     .retire
.next_host:
        inc     dword [ohci_host_count]
        lea     rbp,[r13+OHCI_HOST_BYTES]
        mov     edi,[rsp+36]
        jmp     .scan
.restore:
        lea     ecx,[rbx+4]
        mov     edx,r15d
        call    pci_cfg_write
        mov     rcx,r12
        and     rcx,-4096
        call    vmm_unmap_page
        mov     edi,[rsp+36]
        jmp     .scan
.done:
        mov     eax,[rsp+32]
        input_leave
        ret

; RSI root port register. Port number doubles as bus address.
ohci_enumerate:
        input_enter
        mov     eax,[rsi]
        test    eax,0x200
        setnz   byte [rbp+usb1_low_speed]
        and     eax,0x10013
        cmp     eax,3
        jne     .bad
        mov     dword [rsi],0x120000
        mov     r12,rsi
        mov     r15,[rbp+usb12_host]
        sub     r12,[r15+ohci_regs]
        sub     r12d,OhciRhPortStatusReg-4
        shr     r12d,2
        add     r15,ohci_buffer
        call    usb12_enumerate
        cmp     dword [rbp+usb_bot_slot],0
        jnz     .out
.bad:
        mov     dword [rsi],1
        xor     eax,eax
.out:
        input_leave
        ret

; Serialize resets through address assignment. Debounce and recovery use
; the desktop ticks, so a second port can be detached while the first waits.
ohci_poll_ports:
        cmp     dword [ohci_port_count],0
        je      .return
        input_enter
        mov     edi,[ohci_port_count]
        lea     rbp,[ohci_bot]
.next:
        mov     r12,[rbp+usb12_host]
        cmp     byte [r12+ohci_failed],0
        je      .active
        cmp     dword [rbp+usb_bot_slot],0
        jne     .lost
        jmp     .advance
.active:
        mov     rsi,[rbp+usb12_port]
        mov     eax,[rsi]
        cmp     dword [rbp+usb_bot_slot],0
        je      .free
        and     eax,0x10003
        cmp     eax,3
        je      .advance
.lost:
        call    usb1_disconnect
        jmp     .idle
.free:
        test    eax,0x10000
        jnz     .change
        test    al,1
        jz      .idle
        cmp     byte [rbp+usb12_phase],0
        je      .advance
        mov     rbx,[irq_tick_count]
        cmp     byte [rbp+usb12_phase],2
        je      .resetting
        cmp     rbx,[rbp+usb12_due]
        jb      .advance
        cmp     byte [rbp+usb12_phase],1
        je      .reset
        call    ohci_enumerate
        jmp     .idle
.change:
        mov     dword [rsi],0x1f0001
        and     eax,1
        cmp     eax,1
        jne     .idle
        mov     byte [rbp+usb12_phase],1
        mov     rbx,[irq_tick_count]
        add     rbx,IRQ_TICK_HZ/10+1
        mov     [rbp+usb12_due],rbx
        jmp     .unlock
.reset:
        cmp     qword [r12+ohci_owner],0
        jne     .advance
        mov     [r12+ohci_owner],rbp
        mov     dword [rsi],16
        add     rbx,IRQ_TICK_HZ/10+1
        jmp     .due
.resetting:
        test    al,16
        jz      .recovery
        cmp     rbx,[rbp+usb12_due]
        jb      .advance
        mov     dword [rsi],1
        jmp     .idle
.recovery:
        add     rbx,IRQ_TICK_HZ/100+1
.due:
        inc     byte [rbp+usb12_phase]
        mov     [rbp+usb12_due],rbx
        jmp     .advance
.idle:
        mov     byte [rbp+usb12_phase],0
.unlock:
        cmp     [r12+ohci_owner],rbp
        jne     .advance
        mov     qword [r12+ohci_owner],0
.advance:
        add     rbp,USB_BOT_DEVICE_BYTES
        dec     edi
        jnz     .next
        input_leave
.return:
        ret
