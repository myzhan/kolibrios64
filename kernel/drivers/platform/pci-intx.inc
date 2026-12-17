; One BSP-owned PCI INTx line. Only use a direct ACPI route on the
; controller already mapped by the input layer. Never change active RTEs.
PCI_INTX_VECTOR = 0x2d
PCI_INTX_MASK = 1 shl 16
PCI_INTX_LOW = PCI_INTX_VECTOR or (1 shl 13) or (1 shl 15)
PCI_INTX_PARKED = PCI_INTX_LOW or PCI_INTX_MASK

; EBX = CF8 address. Caller runs with IF clear and device IMR disabled.
; Return EAX = 1 with the line masked and ready, 0 for polling.
pci_intx_prepare:
        app_enter
        cmp     dword [pci_intx_index],0
        jne     .fail
        cmp     dword [irq_bsp_apic_id],255
        jae     .fail
        mov     r8d,5
        call    pci_find_capability
        jc      .msix
        test    eax,1 shl 16
        jnz     .fail
.msix:
        mov     r8d,0x11
        call    pci_find_capability
        jc      .pin
        test    eax,1 shl 31
        jnz     .fail
.pin:
        lea     ecx,[rbx+0x3c]
        call    pci_cfg_read
        movzx   edx,ah
        mov     ecx,ebx
        shr     ecx,8
        and     ecx,0xffff
        call    platform_pci_intx
        test    edx,edx
        jz      .fail
        cmp     eax,16                 ; leave all ISA inputs alone
        jb      .fail
        cmp     eax,120                ; 8-bit indirect register selector
        jae     .fail
        cmp     rax,[input_ioapic_max]
        jae     .fail
        mov     r12d,eax
        mov     ecx,[acpi_info_count]
        lea     rsi,[acpi_info_records]
        xor     edi,edi
.record:
        test    ecx,ecx
        jz      .controller
        cmp     dword [rsi+ACPI_INFO_KIND],ACPI_INFO_TRUNCATED
        jae     .fail
        cmp     dword [rsi+ACPI_INFO_KIND],ACPI_INFO_ENTRY
        jne     .next
        cmp     byte [rsi+ACPI_INFO_DATA],1
        jne     .next
        cmp     dword [rsi+ACPI_INFO_DATA+8],r12d
        ja      .next
        cmp     dword [rsi+ACPI_INFO_DATA+8],0
        jne     .fail
        cmp     dword [rsi+ACPI_INFO_DATA+4],INPUT_IOAPIC_PA
        jne     .fail
        inc     edi
.next:
        add     rsi,ACPI_INFO_SIZE
        dec     ecx
        jmp     .record
.controller:
        cmp     edi,1
        jne     .fail
        lea     r12d,[r12*2+0x10]
        mov     ecx,r12d
        call    input_ioapic_read
        test    eax,PCI_INTX_MASK
        jz      .fail
        test    eax,0x5000             ; delivery pending or remote IRR
        jnz     .fail
        mov     [pci_intx_saved_low],eax
        lea     ecx,[r12+1]
        call    input_ioapic_read
        mov     [pci_intx_saved_high],eax
        mov     edx,[irq_bsp_apic_id]
        shl     edx,24
        call    input_ioapic_write
        call    input_ioapic_read
        mov     edx,[irq_bsp_apic_id]
        shl     edx,24
        cmp     eax,edx
        jne     .undo
        mov     ecx,r12d
        mov     edx,PCI_INTX_PARKED
        call    input_ioapic_write
        call    input_ioapic_read
        cmp     eax,PCI_INTX_PARKED
        jne     .undo
        mov     qword [pci_intx_count],0
        mov     [pci_intx_function],ebx
        mov     [pci_intx_index],r12d
        mov     eax,1
        jmp     .out
.undo:
        mov     ecx,r12d
        call    pci_intx_restore
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

; ECX = masked RTE index. Restore the saved masked firmware entry.
pci_intx_restore:
        sub     rsp,40
        inc     ecx
        mov     edx,[pci_intx_saved_high]
        call    input_ioapic_write
        dec     ecx
        mov     edx,[pci_intx_saved_low]
        call    input_ioapic_write
        mov     dword [pci_intx_index],0
        mov     dword [pci_intx_function],0
        mov     byte [pci_intx_pending],0
        add     rsp,40
        ret

; Mask before the dispatcher sends EOI. The desktop pump services the
; device with IF clear and rearms only after verifying the interrupt source.
pci_intx_irq:
        mov     ecx,[pci_intx_index]
        test    ecx,ecx
        jz      .done
        inc     qword [pci_intx_count]
        mov     byte [pci_intx_pending],1
        mov     edx,PCI_INTX_PARKED
        jmp     input_ioapic_write
.done:
        ret

pci_intx_rearm:
        mov     byte [pci_intx_pending],0
        mov     ecx,[pci_intx_index]
        mov     edx,PCI_INTX_LOW
        jmp     input_ioapic_write
