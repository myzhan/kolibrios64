; Return one PCI function through the validated native output record.
app_h_pci_next:
        app_enter
        sub     rsp, PCI_DETAIL_BATCH
        mov     r14d, PCI_DETAIL_BATCH
        cmp     qword [rcx+CPU_FRAME_RDI], SYSTEM_PCI_DETAILS
        je      .cursor
        mov     r14d, PCI_RECORD_SIZE
        cmp     qword [rcx+CPU_FRAME_RDI], SYSTEM_PCI_RESOURCES
        jne     .cursor
        mov     r14d, PCI_RES_BATCH
.cursor:
        mov     r12, [rcx + CPU_FRAME_RSI]
        mov     r13, [rcx + CPU_FRAME_RDX]
        cmp     r13, PCI_BDF_END
        ja      .invalid

        mov     rcx, r12
        mov     edx, r14d
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
if defined K64_RUNTIME
        test    r13d,r13d
        jnz     .resume
        call    pci_refresh_topology
.resume:
end if
        mov     ecx, r13d
        call    pci_next_function
        test    eax, eax
        jz      .out

        lea     r13d, [rdx + 1]
        mov     ebx, r8d
        lea     rdi, [rsp + 32]
        cmp     r14d, PCI_RES_BATCH
        jb      .summary
        mov     r15d,eax
        xor     eax,eax
        mov     ecx,r14d
        shr     ecx,3
        rep stosq
        lea     rdi,[rsp+32]
        mov     eax,r15d
        call    pci_resources
if defined K64_RUNTIME
        movzx   ecx,byte [rdi+PCI_RES_BDF+1]
        bt      qword [pci_ari_buses],rcx
        setc    byte [rdi+PCI_RES_FLAGS]
        lea     rdx,[pci_bus_parent]
        mov     eax,[rdx+rcx*4]
        dec     eax
        cmp     eax,PCI_BDF_END
        jae     .no_parent
        mov     [rdi+PCI_RES_PARENT],ax
        or      byte [rdi+PCI_RES_FLAGS],PCI_FUNC_PARENT
.no_parent:
        movzx   ecx,word [rdi+PCI_RES_BDF]
        movzx   edx,byte [rdi+PCI_RES_IRQ+1]
        call    platform_pci_intx
        cmp     eax,65535
        ja      .no_route
        mov     [rdi+PCI_RES_GSI],ax
        or      byte [rdi+PCI_RES_FLAGS],PCI_FUNC_GSI
        cmp     [pci_intx_function],ebx
        jne     .no_route
        lea     ecx,[rax*2+0x10]
        cmp     [pci_intx_index],ecx
        jne     .no_route
        or      byte [rdi+PCI_RES_FLAGS],PCI_FUNC_INTX_ARMED
        cmp     qword [pci_intx_count],0
        je      .no_route
        or      byte [rdi+PCI_RES_FLAGS],PCI_FUNC_INTX_SEEN
.no_route:
end if
        cmp     r14d,PCI_DETAIL_BATCH
        jne     .copy
        call    pci_resource_caps
if defined K64_RUNTIME
        mov     r8d,5
        cmp     [pci_msi_function],ebx
        je      .messages
        mov     r8d,0x11
        cmp     [pci_msix_function],ebx
        jne     .copy
.messages:
        movzx   ecx,byte [rdi+PCI_RES_COUNT]
        mov     rdx,rdi
.msi_row:
        cmp     byte [rdx+PCI_RES_KIND],PCI_RES_CAP
        jne     .next_row
        cmp     [rdx+PCI_CAP_HEADER],r8b
        jne     .next_row
        or      byte [rdx+PCI_RES_FLAGS],PCI_CAP_MSI_ARMED
        cmp     r8b,5
        je      .single
        mov     eax,[pci_msix_seen]
        mov     [rdx+PCI_CAP_VECTORS],eax
        jmp     .copy
.single:
        cmp     qword [pci_msi_count],0
        je      .copy
        or      byte [rdx+PCI_RES_FLAGS],PCI_CAP_MSI_SEEN
        jmp     .copy
.next_row:
        add     rdx,PCI_RES_SIZE
        loop    .msi_row
end if
        jmp     .copy
.summary:
        mov     [rdi + PCI_RECORD_BDF], edx
        mov     [rdi + PCI_RECORD_ID], eax
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        mov     [rdi + PCI_RECORD_CLASS], eax
        lea     ecx, [rbx + 0x3c]
        call    pci_cfg_read
        mov     [rdi + PCI_RECORD_IRQ], eax

.copy:
        mov     rcx, r12
        mov     rdx, rdi
        mov     r8d, r14d
        call    fsys_copy_to_user
        test    eax, eax
        cmovz   eax, r13d
        jmp     .signed
.invalid:
        mov     eax, APP_EINVAL
.signed:
        cdqe
.out:
        add     rsp, PCI_DETAIL_BATCH
        app_leave
        ret

app_h_pci_config:
        mov     rax,[rcx+CPU_FRAME_RSI]
        cmp     rax,PCI_BDF_END
        jae     .invalid
        mov     rdx,[rcx+CPU_FRAME_RDX]
        cmp     rdx,0xfff
        ja      .invalid
        mov     r8,[rcx+CPU_FRAME_R10]
        cmp     r8,1
        je      .access
        cmp     r8,2
        je      .align
        cmp     r8,4
        jne     .invalid
.align:
        lea     r10d,[r8d-1]
        test    edx,r10d
        jnz     .invalid
.access:
        cmp     edx,0xff
        ja      .extended
        shl     eax,8
        or      eax,0x80000000
        or      eax,edx
        mov     r9d,[rcx+CPU_FRAME_R8]
        cmp     qword [rcx+CPU_FRAME_RDI],SYSTEM_PCI_WRITE
        mov     ecx,eax
        je      pci_cfg_write_sized
        jmp     pci_cfg_read_sized
.extended:
if defined K64_RUNTIME
        mov     r9d,[rcx+CPU_FRAME_R8]
        xor     r10d,r10d
        cmp     qword [rcx+CPU_FRAME_RDI],SYSTEM_PCI_WRITE
        sete    r10b
        mov     ecx,eax
        jmp     pci_ecam_access
else
        mov     rax,APP_ENOTSUP
        ret
end if
.invalid:
        mov     rax,APP_EINVAL
        ret

include '../drivers/bus/pci-resources.inc'

app_h_pci_ext_caps:
if defined K64_RUNTIME
        app_enter
        sub     rsp,160
        mov     rbx,[rcx+CPU_FRAME_RDX]
        mov     r12,[rcx+CPU_FRAME_RSI]
        cmp     rbx,PCI_BDF_END
        jae     .invalid
        mov     rcx,r12
        mov     edx,PCI_EXT_BATCH
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     ecx,ebx
        call    pci_ecam_map_function
        test    rax,rax
        js      .out
        mov     rsi,PCI_ECAM_VA
        lea     rdi,[rsp+32]
        mov     ecx,16
        xor     eax,eax
        rep stosq
        lea     rdi,[rsp+32]
        xor     r13d,r13d
        mov     r14d,0x100
.next:
        mov     ecx,r14d
        call    pci_ext_next
        jc      .done
        mov     r14d,ecx
        lea     r8,[rsp+160]
        call    pci_ext_record
        mov     rcx,r12
        lea     rdx,[rsp+160]
        mov     r8d,PCI_RES_SIZE
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .signed
        inc     r13d
        add     r12,PCI_RES_SIZE
        jmp     .next
.done:
        mov     eax,r13d
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.signed:
        cdqe
.out:
        add     rsp,160
        app_leave
        ret
else
        mov     rax,APP_ENOTSUP
        ret
end if

if defined K64_RUNTIME
include '../drivers/bus/pci-extended.inc'
end if
