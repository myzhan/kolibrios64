; RBX = PCI function. Size BAR0 with decoding disabled, restore the BAR
; before re-enabling register access and map only the reported aperture.
xhci_map_bar:
        input_enter
        lea     ecx, [rbx + 0x10]
        call    pci_cfg_read
        mov     esi, eax
        and     eax, 7
        cmp     eax, 4
        je      .wide
        test    eax, eax
        jnz     .bad
        xor     edi, edi
        jmp     .command
.wide:
        lea     ecx, [rbx + 0x14]
        call    pci_cfg_read
        mov     edi, eax
.command:
        mov     r12d, esi
        and     r12d, -16
        mov     eax, edi
        shl     rax, 32
        or      r12, rax
        test    r12, r12
        jz      .bad
        test    r12d, MM_PAGE_SIZE - 1
        jnz     .bad

        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        movzx   edx, ax
        mov     [xhci_pci_command], edx
        ; A D3hot -> D0 transition can reset BAR0. Keep the firmware
        ; address saved above and restore it after sizing with decode off.
        mov     r8d,1
        call    pci_find_capability
        jc      .disable
        cmp     cl,0xf8
        ja      .bad
        add     ecx,4
        mov     r15d,ecx
        call    pci_cfg_read
        test    al,3
        jz      .disable
        mov     r9d,eax
        and     r9d,0x7ffc              ; request D0 without acknowledging PME
        mov     r8d,2
        call    pci_cfg_write_sized
        mov     ecx,11932              ; at least 10 ms before config reads
        call    pit_poll_delay
        jc      .bad
        mov     ecx,r15d
        call    pci_cfg_read
        test    al,3
        jnz     .bad
.disable:
        lea     ecx,[rbx+4]
        mov     edx,[xhci_pci_command]
        and     edx, not (XHCI_PCI_MEMORY or XHCI_PCI_MASTER)
        call    pci_cfg_write
        lea     ecx, [rbx + 0x10]
        mov     edx, -1
        call    pci_cfg_write
        test    esi, 4
        jz      .read_mask
        lea     ecx, [rbx + 0x14]
        mov     edx, -1
        call    pci_cfg_write
.read_mask:
        lea     ecx, [rbx + 0x10]
        call    pci_cfg_read
        mov     r13d, eax
        and     r13d, -16
        mov     r14d, -1
        test    esi, 4
        jz      .restore_low
        lea     ecx, [rbx + 0x14]
        call    pci_cfg_read
        mov     r14d, eax
        mov     edx, edi
        call    pci_cfg_write
.restore_low:
        lea     ecx, [rbx + 0x10]
        mov     edx, esi
        call    pci_cfg_write
        shl     r14, 32
        or      r13, r14
        neg     r13
        cmp     r13, MM_PAGE_SIZE
        jb      .restore_command
        cmp     r13, XHCI_MMIO_MAX
        ja      .restore_command
        lea     rax, [r13 - 1]
        test    rax, r13
        jnz     .restore_command
        test    rax, r12
        jnz     .restore_command

        mov     [xhci_bar_size], r13
        xor     r15d, r15d
.map:
        mov     rcx, XHCI_MMIO_VA
        add     rcx, r15
        lea     rdx, [r12 + r15]
        call    vmm_map_mmio
        test    eax, eax
        jnz     .restore_command
        add     r15d, MM_PAGE_SIZE
        cmp     r15, r13
        jb      .map
        lea     ecx, [rbx + 4]
        mov     edx, [xhci_pci_command]
        or      edx, XHCI_PCI_MEMORY
        call    pci_cfg_write
        xor     eax, eax
        jmp     .out
.restore_command:
        lea     ecx, [rbx + 4]
        mov     edx, [xhci_pci_command]
        call    pci_cfg_write
.bad:
        mov     eax, -1
.out:
        input_leave
        ret

; R12 = capability base. Do not force the BIOS semaphore on timeout.
xhci_take_ownership:
        sub     rsp, 40
        mov     eax, [r12 + XHCI_HCCPARAMS1]
        shr     eax, 16
        shl     eax, 2
        jz      .ok
        cmp     eax, 0x20
        jb      .bad
        mov     r11d, 256
.next:
        lea     rdx, [rax + 8]
        cmp     rdx, [xhci_bar_size]
        ja      .bad
        lea     rcx, [r12 + rax]
        mov     edx, [rcx]
        cmp     dl, XHCI_LEGACY_ID
        je      .legacy
        movzx   edx, dh
        test    edx, edx
        jz      .ok
        lea     eax, [rax + rdx * 4]
        dec     r11d
        jnz     .next
        jmp     .bad
.legacy:
        or      edx, XHCI_OS_OWNED
        mov     [rcx], edx
        mov     edx, XHCI_BIOS_OWNED
        xor     r8d, r8d
        call    xhci_wait
        test    eax, eax
        jnz     .release
        mov     eax, [rcx + 4]
        and     eax, 0x1fff1fee
        or      eax, 0xe0000000
        mov     [rcx + 4], eax
.ok:
        xor     eax, eax
        add     rsp, 40
        ret
.release:
        and     dword [rcx], not XHCI_OS_OWNED
.bad:
        mov     eax, -1
        add     rsp, 40
        ret

; RCX = register, EDX = mask, R8D = desired masked value.
; The masked LAPIC timer is still in divide-by-16 one-shot mode.
xhci_wait:
        mov     r9, IRQ_LAPIC_VA
        mov     eax, [irq_calib_hz]
if defined K64_RUNTIME
        lapic_write r9, IRQ_LAPIC_INIT_COUNT, eax
else
        mov     [r9 + IRQ_LAPIC_INIT_COUNT], eax
end if
        mov     r10d, 0x1000000
.poll:
        mov     eax, [rcx]
        and     eax, edx
        cmp     eax, r8d
        je      .ready
        pause
if defined K64_RUNTIME
        lapic_cmp r9, IRQ_LAPIC_CUR_COUNT, 0
else
        cmp     dword [r9 + IRQ_LAPIC_CUR_COUNT], 0
end if
        je      .timeout
        dec     r10d
        jnz     .poll
.timeout:
        mov     eax, -1
        jmp     .done
.ready:
        xor     eax, eax
.done:
if defined K64_RUNTIME
        lapic_write r9, IRQ_LAPIC_INIT_COUNT, 0
else
        mov     dword [r9 + IRQ_LAPIC_INIT_COUNT], 0
end if
        ret
