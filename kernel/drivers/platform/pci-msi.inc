; One fixed-delivery message to the BSP, owned by the active NIC.
; EBX = CF8 address. Device events are masked, IF is clear. EAX = 1 if
; enabled. Leave firmware-owned MSI/MSI-X and malformed layouts untouched.
PCI_MSI_VECTOR = 0x2e
pci_msi_enable:
        app_enter
        cmp     dword [pci_msi_function],0
        jne     .fail
        cmp     dword [pci_intx_index],0
        jne     .fail
        cmp     dword [irq_bsp_apic_id],255
        jae     .fail
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        test    ax,0x400
        jz      .fail
        mov     r8d,0x11
        call    pci_find_capability
        jc      .find
        test    eax,1 shl 31
        jnz     .fail
.find:
        mov     r8d,5
        call    pci_find_capability
        jc      .fail
        test    eax,1 shl 16
        jnz     .fail
        mov     r12d,ecx
        mov     r13d,eax
        movzx   edx,cl
        lea     r14d,[rdx+8]
        test    eax,1 shl 23
        jz      .layout
        add     r14d,4
.layout:
        lea     esi,[r14+4]
        test    eax,1 shl 24
        jz      .bounds
        add     esi,8                  ; per-vector mask and pending bits
.bounds:
        cmp     esi,256
        ja      .fail
        movzx   ecx,ah
        and     ecx,0xfc
        cmp     ecx,edx
        je      .fail
        jb      .save
        cmp     ecx,esi
        jb      .fail
.save:
        add     r14d,ebx
        mov     [pci_msi_cap],r12d
        mov     [pci_msi_header],r13d
        mov     [pci_msi_data_reg],r14d
        lea     ecx,[r12+4]
        call    pci_cfg_read
        mov     [pci_msi_old_low],eax
        test    r13d,1 shl 23
        jz      .data
        lea     ecx,[r12+8]
        call    pci_cfg_read
        mov     [pci_msi_old_high],eax
.data:
        mov     ecx,r14d
        call    pci_cfg_read
        mov     [pci_msi_old_data],eax
        test    r13d,1 shl 24
        jz      .address
        lea     ecx,[r14+4]
        call    pci_cfg_read
        mov     [pci_msi_old_mask],eax
.address:
        mov     edx,[irq_bsp_apic_id]
        shl     edx,12
        or      edx,0xfee00000
        lea     ecx,[r12+4]
        call    .write
        jne     .undo
        test    r13d,1 shl 23
        jz      .vector
        lea     ecx,[r12+8]
        xor     edx,edx
        call    .write
        jne     .undo
.vector:
        mov     ecx,r14d
        mov     edx,PCI_MSI_VECTOR
        call    .write
        jne     .undo
        test    r13d,1 shl 24
        jz      .on
        lea     ecx,[r14+4]
        mov     edx,[pci_msi_old_mask]
        and     edx,-2
        call    .write
        jne     .undo
.on:
        mov     ecx,r12d
        mov     edx,r13d
        and     edx,not (0x470 shl 16) ; one vector, standard message data
        or      edx,1 shl 16
        call    .write
        jne     .undo
        mov     qword [pci_msi_count],0
        mov     byte [pci_msi_pending],0
        mov     [pci_msi_function],ebx
        mov     eax,1
        jmp     .out
.undo:
        call    pci_msi_restore
.fail:
        xor     eax,eax
.out:
        app_leave
        ret
.write:
        sub     rsp,40
        mov     r15d,edx
        call    pci_cfg_write
        call    pci_cfg_read
        add     rsp,40
        cmp     eax,r15d
        ret

; Caller has disabled the NIC's interrupt causes. Disable delivery before
; restoring the original destination and vector, keeping the mask intact.
pci_msi_restore:
        app_enter
        mov     r12d,[pci_msi_cap]
        mov     r13d,[pci_msi_header]
        mov     ecx,r12d
        mov     edx,r13d
        call    pci_cfg_write
        call    pci_cfg_read
        test    eax,1 shl 16
        jnz     .clear
        lea     ecx,[r12+4]
        mov     edx,[pci_msi_old_low]
        call    pci_cfg_write
        test    r13d,1 shl 23
        jz      .data
        lea     ecx,[r12+8]
        mov     edx,[pci_msi_old_high]
        call    pci_cfg_write
.data:
        mov     ecx,[pci_msi_data_reg]
        mov     edx,[pci_msi_old_data]
        call    pci_cfg_write
        test    r13d,1 shl 24
        jz      .clear
        add     ecx,4
        mov     edx,[pci_msi_old_mask]
        call    pci_cfg_write
.clear:
        mov     dword [pci_msi_function],0
        mov     byte [pci_msi_pending],0
        app_leave
        ret

pci_msi_irq:
        cmp     dword [pci_msi_function],0
        je      .out
        inc     qword [pci_msi_count]
        mov     byte [pci_msi_pending],1
.out:
        ret
