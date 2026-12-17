; Ethernet devices use one active transport. Keep interrupts disabled at
; the NIC until the target vector has been installed and read back.
NET_INTEL_EVENTS = 0xd5                ; TXDW, LSC, RXDMT0, RXO, RXT0
NET_RTL_EVENTS = 0x0f                 ; RX and TX completion/error

; forcedeth.asm IRQ_RX_ALL | IRQ_TX_ALL, without timer or PHY events.
NVNET_IRQ_EVENTS = 0x19f

; RDX = nForce MMIO. Clear old W1C status before arming a new ring.
nvnet_irq_enable:
        mov     dword [rdx],0x1ff
        mov     dword [rdx+4],NVNET_IRQ_EVENTS
        mov     eax,[rdx+4]
        cmp     eax,NVNET_IRQ_EVENTS
        ret

; Port I/O adapters share the PCI route lifecycle. Each driver checks
; its own mask, returns ZF on successful enable, and acknowledges only
; the status it observed. An all-ones register means the device vanished.
macro net_port_irq action, kind, driver, width, events
        local skip
        if `kind = 'tulip_ops'
                lea     rax,[tulip_ops]
                cmp     [net_ops],rax
        else
                cmp     dword [net_driver_kind],kind
        end if
        jne     skip
        if `action = 'masked'
                movzx   r12d,word [net_iobase]
        end if
        call    driver#_irq_#action
        if `action = 'masked'
                jne     .done
                jmp     .bind
        else if `action = 'enable'
                jne     .abort
                jmp     .activate
        else if `action = 'disable'
                jmp     .masked
        else
                cmp     width,-1
                je      .stop
                test    width,events
                jz      .unclaimed
                jmp     .drain
        end if
skip:
end macro

macro net_port_irqs action
        net_port_irq action, NET_CARD_RHINE,  rhine,  ax,  RHINE_IRQ_EVENTS
        net_port_irq action, NET_CARD_MTD80X, mtd,    eax, MTD_IRQ_EVENTS
        net_port_irq action, NET_CARD_SIS900, sis900, eax, eax
        net_port_irq action, NET_CARD_I8255X, eepro,  al,  EEPRO_IRQ_EVENTS
        net_port_irq action, tulip_ops,       tulip,  eax, TULIP_IRQ_CAUSES
        net_port_irq action, NET_CARD_PCNET,  pcnet,  ax,  PCNET_EVENTS
        net_port_irq action, NET_CARD_R6040,  r6040,  ax,  R6040_IRQ_EVENTS
end macro

; EBX = selected CF8 address. The driver's DMA rings are live, IF is clear.
net_irq_start:
        app_enter
        net_port_irqs masked
        cmp     dword [net_driver_kind],NET_CARD_AR81XX
        jne     .nv
        mov     r12,ALX_BASE
        cmp     dword [r12+ALX_IMR],0
        jne     .done
        jmp     .bind
.nv:
        cmp     dword [net_driver_kind],NET_CARD_FORCEDETH
        jne     .other
        mov     r12,NVNET_BASE
        cmp     dword [r12+4],0
        jne     .done
        jmp     .bind
.other:
        lea     rax,[intel_net_ops]
        cmp     [net_ops],rax
        jne     .realtek
        mov     r12,I8254X_VA
        cmp     dword [r12+0xd0],0
        jne     .done
        jmp     .bind
.realtek:
        mov     r12,[rtl_desc_regs]
        cmp     dword [net_driver_kind],NET_CARD_RTL8139
        jne     .regs
        movzx   r12d,word [net_iobase]
.regs:
        test    r12,r12
        jz      .done
        lea     rdx,[r12+0x3c]
        rtl_read ax
        test    ax,ax
        jnz     .done
.bind:
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        cmp     ax,0xffff
        je      .done
        mov     [net_irq_regs],r12
        cmp     dword [net_driver_kind],NET_CARD_I82576
        jne     .single
        test    ax,0x400
        jz      .done
        test    dword [r12+IGB_GPIE],IGB_MSIX_MODE
        jnz     .done
        cmp     dword [r12+IGB_EIMS],0
        jne     .done
        call    i82576_msix_start
        test    eax,eax
        jnz     .done
        test    dword [r12+IGB_GPIE],IGB_MSIX_MODE
        jnz     .done
.single:
        call    pci_msi_enable
        test    eax,eax
        jnz     .enable
        call    pci_intx_prepare
        test    eax,eax
        jz      .done
.enable:
        net_port_irqs enable
        cmp     dword [net_driver_kind],NET_CARD_AR81XX
        jne     .nv_enable
        call    alx_irq_enable
        jne     .abort
        jmp     .activate
.nv_enable:
        cmp     dword [net_driver_kind],NET_CARD_FORCEDETH
        jne     .legacy
        mov     rdx,r12
        call    nvnet_irq_enable
        jne     .abort
        jmp     .activate
.legacy:
        lea     rax,[intel_net_ops]
        cmp     [net_ops],rax
        jne     .rtl
        mov     eax,[r12+0xc0]          ; ICR is read-to-clear
        mov     dword [r12+0xd0],NET_INTEL_EVENTS
        mov     eax,[r12+0xd0]
        and     eax,NET_INTEL_EVENTS
        cmp     eax,NET_INTEL_EVENTS
        jne     .abort
        jmp     .activate
.rtl:
        lea     rdx,[r12+0x3e]
        mov     ax,-1
        rtl_write ax
        lea     rdx,[r12+0x3c]
        mov     ax,NET_RTL_EVENTS
        rtl_write ax
        rtl_read ax
        cmp     ax,NET_RTL_EVENTS
        jne     .abort
.activate:
        cmp     dword [pci_msi_function],0
        jne     .done
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 0x400
        call    pci_cfg_write
        call    pci_cfg_read
        test    ax,0x400
        jnz     .abort
        call    pci_intx_rearm
        call    input_ioapic_read
        and     eax,not 0x5000
        cmp     eax,PCI_INTX_LOW
        je      .done
        mov     edx,PCI_INTX_PARKED
        call    input_ioapic_write
.abort:
        call    net_irq_stop
.done:
        app_leave
        ret

net_irq_stop:
        mov     rdx,[net_irq_regs]
        cmp     dword [pci_msix_function],0
        jne     i82576_msix_stop
        sub     rsp,40
        net_port_irqs disable
        cmp     dword [net_driver_kind],NET_CARD_AR81XX
        jne     .nv
        mov     dword [rdx+ALX_ISR],ALX_ISR_DIS
        mov     dword [rdx+ALX_IMR],0
        mov     eax,[rdx+ALX_IMR]
        jmp     .masked
.nv:
        cmp     dword [net_driver_kind],NET_CARD_FORCEDETH
        jne     .other
        mov     dword [rdx+4],0
        mov     eax,[rdx+4]
        jmp     .masked
.other:
        lea     rax,[intel_net_ops]
        cmp     [net_ops],rax
        jne     .rtl
        mov     dword [rdx+0xd8],-1     ; IMC
        mov     eax,[rdx+0xc0]
        jmp     .masked
.rtl:
        add     rdx,0x3c
        xor     eax,eax
        rtl_write ax
        rtl_read ax
.masked:
        cmp     dword [pci_msi_function],0
        je      .intx
        call    pci_msi_restore
        jmp     .done
.intx:
        mov     ecx,[pci_intx_function]
        add     ecx,4
        call    pci_cfg_read
        cmp     ax,0xffff
        je      .restore
        movzx   edx,ax
        or      edx,0x400
        call    pci_cfg_write
.restore:
        mov     ecx,[pci_intx_index]
        call    pci_intx_restore
.done:
        add     rsp,40
        ret

; Service in the desktop loop with IF clear. Reading Intel ICR or writing
; observed Realtek ISR bits before draining DMA leaves later events pending.
net_irq_pump:
        sub     rsp,40
        xor     eax,eax
        xchg    eax,[pci_msix_pending]
        test    eax,eax
        jz      .single
        mov     rdx,[net_irq_regs]
        mov     [rdx+IGB_EICR],eax
        test    al,4
        jz      .poll
        mov     eax,[rdx+0xc0]
        jmp     .poll
.single:
        cmp     byte [pci_intx_pending],0
        jne     .ack
        cmp     byte [pci_msi_pending],0
        je      .poll
        mov     byte [pci_msi_pending],0
.ack:
        mov     rdx,[net_irq_regs]
        net_port_irqs ack
        cmp     dword [net_driver_kind],NET_CARD_AR81XX
        jne     .nv
        mov     eax,[rdx+ALX_ISR]
        cmp     eax,-1
        je      .stop
        and     eax,ALX_IRQ_EVENTS
        jz      .unclaimed
        test    eax,ALX_ISR_PHY
        jz      .alx_ack
        mov     qword [alx_link_due],0
.alx_ack:
        ; Keep fatal bits latched for alx_pump to detect and reset.
        and     eax,not ALX_ISR_FATAL
        or      eax,ALX_ISR_DIS
        mov     [rdx+ALX_ISR],eax
        mov     rax,[net_ops]
        call    qword [rax+16]
        mov     rdx,[net_irq_regs]
        cmp     dword [rdx+ALX_IMR],0
        je      .rearm
        mov     dword [rdx+ALX_ISR],0
        mov     eax,[rdx+ALX_ISR]
        jmp     .rearm
.nv:
        cmp     dword [net_driver_kind],NET_CARD_FORCEDETH
        jne     .other
        mov     eax,[rdx]
        cmp     eax,-1
        je      .stop
        and     eax,NVNET_IRQ_EVENTS
        jz      .unclaimed
        mov     [rdx],eax              ; acknowledge only observed RX/TX events
        mov     eax,[rdx]
        jmp     .drain
.other:
        lea     rax,[intel_net_ops]
        cmp     [net_ops],rax
        jne     .rtl
        mov     eax,[rdx+0xc0]
        cmp     eax,-1
        je      .stop
        test    eax,NET_INTEL_EVENTS
        jz      .unclaimed
        jmp     .drain
.rtl:
        add     rdx,0x3e
        rtl_read ax
        cmp     ax,-1
        je      .stop
        test    ax,NET_RTL_EVENTS
        jz      .unclaimed
        rtl_write ax
        rtl_read ax
.drain:
        cmp     dword [pci_intx_index],0
        je      .poll
        mov     rax,[net_ops]
        call    qword [rax+16]
.rearm:
        cmp     dword [pci_intx_index],0 ; failed ring restart may release INTx
        je      .done
        call    pci_intx_rearm
.done:
        add     rsp,40
        ret
.unclaimed:
        ; A coalesced MSI can be stale. An unknown level interrupt cannot
        ; be safely unmasked because another device may hold it asserted.
        cmp     dword [pci_msi_function],0
        jne     .poll
.stop:
        call    net_irq_stop
.poll:
        mov     rax,[net_ops]
        add     rsp,40
        jmp     qword [rax+16]
