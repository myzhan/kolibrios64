; Three vectors for the single bound PCI network function. The requesting
; driver supplies a verified, page-aligned table physical address in RDX.
; EBX = CF8 function, ECX = MSI-X capability address, EAX = original header.
; Device causes must be masked throughout setup and teardown.
PCI_MSIX_VA = 0xffffc00023030000
PCI_MSIX_FIRST = 0x30
PCI_MSIX_COUNT = 3
PCI_MSIX_MASK = 1 shl 30
PCI_MSIX_ENABLE = 1 shl 31

pci_msix_prepare:
        app_enter
        mov     r12d,ecx
        mov     r13d,eax
        test    eax,PCI_MSIX_ENABLE
        jnz     .fail
        shr     eax,16
        and     eax,0x7ff
        cmp     eax,PCI_MSIX_COUNT-1
        jb      .fail
        cmp     dword [irq_bsp_apic_id],255
        jae     .fail
        cmp     dword [pci_msix_function],0
        jne     .fail
        cmp     dword [pci_intx_index],0
        jne     .fail
        cmp     dword [pci_msi_function],0
        jne     .fail
        test    rdx,rdx
        jz      .fail
        test    edx,4095
        jnz     .fail
        mov     r14,PCI_MSIX_VA
        mov     rcx,r14
        call    vmm_map_mmio
        test    eax,eax
        jnz     .fail
        mov     [pci_msix_cap],r12d
        mov     [pci_msix_header],r13d
        mov     ecx,r12d
        mov     edx,r13d
        or      edx,PCI_MSIX_ENABLE or PCI_MSIX_MASK
        call    pci_cfg_write
        call    pci_cfg_read
        shr     eax,30
        cmp     eax,3
        jne     .disable
        lea     rdi,[pci_msix_saved]
        xor     ecx,ecx
.save:
        mov     eax,[r14+rcx]
        mov     [rdi+rcx],eax
        add     ecx,4
        cmp     ecx,PCI_MSIX_COUNT*16
        jb      .save
        mov     eax,[irq_bsp_apic_id]
        shl     eax,12
        or      eax,0xfee00000
        mov     edx,PCI_MSIX_FIRST
        mov     rsi,r14
.entry:
        mov     dword [rsi+12],1
        mov     [rsi],eax
        mov     dword [rsi+4],0
        mov     [rsi+8],edx
        mov     dword [rsi+12],0
        cmp     dword [rsi+12],0
        jne     .undo
        cmp     [rsi],eax
        jne     .undo
        cmp     dword [rsi+4],0
        jne     .undo
        cmp     [rsi+8],edx
        jne     .undo
        add     rsi,16
        inc     edx
        cmp     edx,PCI_MSIX_FIRST+PCI_MSIX_COUNT
        jb      .entry
        mov     dword [pci_msix_pending],0
        mov     dword [pci_msix_seen],0
        mov     [pci_msix_function],ebx
        mov     eax,1
        jmp     .out
.undo:
        call    pci_msix_restore
        jmp     .fail
.disable:
        mov     ecx,r12d
        mov     edx,r13d
        call    pci_cfg_write
        mov     rcx,r14
        call    vmm_unmap_page
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

pci_msix_activate:
        sub     rsp,40
        mov     ecx,[pci_msix_cap]
        mov     edx,[pci_msix_header]
        and     edx,not PCI_MSIX_MASK
        or      edx,PCI_MSIX_ENABLE
        call    pci_cfg_write
        call    pci_cfg_read
        shr     eax,30
        cmp     eax,2
        sete    al
        movzx   eax,al
        add     rsp,40
        ret

pci_msix_restore:
        app_enter
        mov     r12d,[pci_msix_cap]
        mov     r13d,[pci_msix_header]
        mov     ecx,r12d
        mov     edx,r13d
        or      edx,PCI_MSIX_MASK or PCI_MSIX_ENABLE
        call    pci_cfg_write
        call    pci_cfg_read
        shr     eax,30
        cmp     eax,3
        jne     .disable
        mov     rdi,PCI_MSIX_VA
        lea     rsi,[pci_msix_saved]
        mov     ecx,PCI_MSIX_COUNT
.entry:
        mov     dword [rdi+12],1
        movsd
        movsd
        movsd
        movsd
        loop    .entry
        mov     eax,[rdi-4]
.disable:
        mov     ecx,r12d
        mov     edx,r13d
        call    pci_cfg_write
        call    pci_cfg_read
        mov     rcx,PCI_MSIX_VA
        call    vmm_unmap_page
        mov     dword [pci_msix_function],0
        mov     dword [pci_msix_pending],0
        app_leave
        ret

; EAX = delivered vector. BSP only, IF clear. No MMIO in interrupt context.
pci_msix_irq:
        cmp     dword [pci_msix_function],0
        je      .done
        sub     eax,PCI_MSIX_FIRST
        bts     dword [pci_msix_pending],eax
        bts     dword [pci_msix_seen],eax
.done:
        ret
