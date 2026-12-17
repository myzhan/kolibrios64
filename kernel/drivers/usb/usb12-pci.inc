; PCI MMIO host scan shared by EHCI and OHCI. EDI is the next BDF,
; RBP the next private host context. Return with R12 pointing at BAR0,
; EBX the config address, R15D the original command and [rsp+36] the
; resume cursor. The caller supplies .done and .restore.
macro usb12_scan_mmio pool_,count_,limit_,stride_,bar_,base_,class_,mask_
        lea     rbp,[pool_]
.scan:
        cmp     dword [count_],limit_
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
        cmp     eax,class_
        jne     .scan
        lea     ecx,[rbx+0x10]
        call    pci_cfg_read
        mov     edx,eax
        and     edx,-16
        mov     esi,edx
        and     eax,7
        jz      .bar
        cmp     eax,4
        jne     .scan
        add     ecx,4
        call    pci_cfg_read
        shl     rax,32
        or      rsi,rax
.bar:
        test    rsi,rsi
        jz      .scan
        test    esi,mask_
        jnz     .scan
        ; Compare the full BAR. Two functions may share a physical page.
        lea     rax,[pool_]
.check_bar:
        cmp     rax,rbp
        je      .map
        cmp     [rax+bar_],rsi
        je      .scan
        add     rax,stride_
        jmp     .check_bar
.map:
        mov     [rbp+bar_],rsi
        mov     rdx,rsi
        and     rdx,-4096
        mov     r12,base_
        mov     eax,[count_]
        shl     eax,12
        add     r12,rax
        mov     rcx,r12
        call    vmm_map_mmio
        test    eax,eax
        jnz     .scan
        and     esi,4095
        add     r12,rsi
        mov     [rsp+36],edi
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   r15d,ax
        mov     edx,r15d
        or      edx,2
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,2
        jz      .restore
end macro
