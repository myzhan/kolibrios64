; Return one PCI function through the validated native output record.
app_h_pci_next:
        app_enter
        sub     rsp, 32
        mov     r12, [rcx + CPU_FRAME_RSI]
        mov     r13, [rcx + CPU_FRAME_RDX]
        cmp     r13, PCI_BDF_END
        ja      .invalid

        mov     rcx, r12
        mov     edx, PCI_RECORD_SIZE
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     ecx, r13d
        call    pci_next_function
        test    eax, eax
        jz      .out

        lea     r13d, [rdx + 1]
        mov     ebx, r8d
        lea     rdi, [rsp + 32]
        mov     [rdi + PCI_RECORD_BDF], edx
        mov     [rdi + PCI_RECORD_ID], eax
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        mov     [rdi + PCI_RECORD_CLASS], eax
        lea     ecx, [rbx + 0x3c]
        call    pci_cfg_read
        mov     [rdi + PCI_RECORD_IRQ], eax

        mov     rcx, r12
        mov     rdx, rdi
        mov     r8d, PCI_RECORD_SIZE
        call    fsys_copy_to_user
        test    eax, eax
        cmovz   eax, r13d
        jmp     .signed
.invalid:
        mov     eax, APP_EINVAL
.signed:
        cdqe
.out:
        add     rsp, 32
        app_leave
        ret
