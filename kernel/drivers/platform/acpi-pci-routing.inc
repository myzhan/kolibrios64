; ECX = segment-zero BDF, EDX = one-based PCI INTx pin.
; EAX = resolved GSI or -1, EDX = direct route flag. The AML reader uses the SysV integer ABI.
platform_pci_intx:
        app_enter
        mov     esi,ecx
        lea     rdi,[platform_aml_registry]
        lea     rcx,[pci_bus_parent]
        lea     r8,[pci_ari_buses]
        call    pci_prt_resolve
        mov     rdx,rax
        shr     rdx,32
        mov     eax,eax
        app_leave
        ret

; SysV EDI = single ISA IRQ from a small _CRS resource descriptor.
; Extended IRQ descriptors and direct _PRT entries already contain GSIs.
pci_isa_gsi:
        mov     eax,edi
        xor     r8d,r8d
        mov     ecx,[acpi_info_count]
        lea     rdx,[acpi_info_records]
.next:
        test    ecx,ecx
        jz      .done
        cmp     dword [rdx+ACPI_INFO_KIND],ACPI_INFO_TRUNCATED
        je      .invalid
        cmp     dword [rdx+ACPI_INFO_KIND],ACPI_INFO_INVALID
        je      .invalid
        cmp     dword [rdx+ACPI_INFO_KIND],ACPI_INFO_ENTRY
        jne     .advance
        cmp     byte [rdx+ACPI_INFO_DATA],2
        jne     .advance
        cmp     byte [rdx+ACPI_INFO_DATA+2],0
        jne     .advance
        cmp     byte [rdx+ACPI_INFO_DATA+3],dil
        jne     .advance
        test    r8d,r8d
        jz      .set
        cmp     eax,[rdx+ACPI_INFO_DATA+4]
        jne     .invalid
.set:
        mov     eax,[rdx+ACPI_INFO_DATA+4]
        inc     r8d
.advance:
        add     rdx,ACPI_INFO_SIZE
        dec     ecx
        jmp     .next
.invalid:
        mov     eax,-1
.done:
        ret
