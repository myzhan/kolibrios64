PCI_ECAM_VA = 0xffffc00038000000
MCFG_HEADER_BYTES = 44
MCFG_ENTRY_BYTES = 16
MCFG_SEGMENT = 8
MCFG_FIRST_BUS = 10
MCFG_LAST_BUS = 11

; User configuration requests run on the BSP. Keep one function page
; mapped in the kernel window and replace it when the BDF changes.
; ECX = BDF, EDX = offset, R8D = width, R9D = data, R10D = write flag.
pci_ecam_access:
        blk_enter
        mov     r12d,edx
        mov     r13d,r8d
        mov     r14d,r9d
        mov     r15d,r10d
        call    pci_ecam_map_function
        test    rax,rax
        js      .out
        mov     rdx,PCI_ECAM_VA
        add     rdx,r12
        test    r15d,r15d
        jnz     .write
        cmp     r13d,1
        je      .read_byte
        cmp     r13d,2
        je      .read_word
        mov     eax,[rdx]
        jmp     .out
.read_byte:
        movzx   eax,byte [rdx]
        jmp     .out
.read_word:
        movzx   eax,word [rdx]
        jmp     .out
.write:
        xor     eax,eax
        cmp     r13d,1
        je      .write_byte
        cmp     r13d,2
        je      .write_word
        mov     [rdx],r14d
        jmp     .out
.write_byte:
        mov     [rdx],r14b
        jmp     .out
.write_word:
        mov     [rdx],r14w
.out:
        blk_leave
        ret

; ECX = BDF. Return zero with PCI_ECAM_VA valid until the next BSP map.
pci_ecam_map_function:
        blk_enter
        call    pci_ecam_find_page
        test    rax,rax
        jz      .unavailable
        mov     rbx,rax
        mov     rbp,PCI_ECAM_VA
        cmp     rbx,[pci_ecam_mapped_page]
        je      .mapped
        cmp     qword [pci_ecam_mapped_page],0
        je      .map
        mov     rcx,rbp
        call    vmm_unmap_page
        test    eax,eax
        jnz     .mapping_error
        mov     qword [pci_ecam_mapped_page],0
.map:
        mov     rcx,rbp
        mov     rdx,rbx
        call    vmm_map_mmio
        test    eax,eax
        jnz     .mapping_error
        mov     [pci_ecam_mapped_page],rbx
.mapped:
        xor     eax,eax
        jmp     .out
.unavailable:
        mov     rax,APP_ENOTSUP
        jmp     .out
.mapping_error:
        mov     rax,APP_EIO
.out:
        blk_leave
        ret

; ECX = BDF in PCI segment zero. Return the physical 4 KiB page or zero.
pci_ecam_find_page:
        mov     r8,[pci_ecam_mcfg_entries]
        test    r8,r8
        jnz     .scan
        sub     rsp,40
        mov     [rsp+32],ecx
        mov     qword [pci_ecam_mcfg_entries],-1
        mov     ecx,'MCFG'
        call    acpi_find_table
        jc      .lookup_done
        sub     ecx,MCFG_HEADER_BYTES
        jbe     .lookup_done
        test    ecx,MCFG_ENTRY_BYTES-1
        jnz     .lookup_done
        lea     r8,[rsi+MCFG_HEADER_BYTES]
        lea     r9,[r8+rcx]
        mov     [pci_ecam_mcfg_entries],r8
        mov     [pci_ecam_mcfg_end],r9
.lookup_done:
        mov     ecx,[rsp+32]
        add     rsp,40
        mov     r8,[pci_ecam_mcfg_entries]
.scan:
        xor     eax,eax
        cmp     r8,-1
        je      .out
        mov     r9,[pci_ecam_mcfg_end]
        mov     r10d,ecx
        shr     r10d,8
.entry:
        cmp     word [r8+MCFG_SEGMENT],0
        jne     .next
        cmp     r10b,[r8+MCFG_FIRST_BUS]
        jb      .next
        cmp     r10b,[r8+MCFG_LAST_BUS]
        ja      .next
        mov     rdx,[r8]
        test    rdx,rdx
        jz      .next
        test    edx,0xfffff
        jnz     .next
        ; Firmware specifies the base for bus zero even when First Bus
        ; is nonzero. All bits of the requesting BDF are used here.
        mov     r11d,ecx
        shl     r11,12
        add     r11,rdx
        jc      .unsupported
        test    rax,rax
        jnz     .unsupported          ; overlapping coverage
        mov     rax,r11
.next:
        add     r8,MCFG_ENTRY_BYTES
        cmp     r8,r9
        jb      .entry
.out:
        ret
.unsupported:
        xor     eax,eax
        ret
