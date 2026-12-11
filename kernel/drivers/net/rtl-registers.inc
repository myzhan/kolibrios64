; Realtek's first usable memory BAR exposes the same register bank as I/O.
RTL_MMIO_VA = 0xffffc00023010000
RTL_REGISTER_BYTES = 0x100

; RDX is either a port number or a kernel virtual address. Keep the access
; width and address across PHY polling, including a 64-bit MMIO address.
macro rtl_reg offset
        mov     edx,offset
        add     rdx,[rtl_desc_regs]
end macro

macro rtl_read reg
        local port, done
        test    rdx,rdx
        jns     port
        mov     reg,[rdx]
        jmp     done
port:
        in      reg,dx
done:
end macro

macro rtl_write reg
        local port, done
        test    rdx,rdx
        jns     port
        mov     [rdx],reg
        jmp     done
port:
        out     dx,reg
done:
end macro

; RBX = PCI function, R14D = driver kind. EAX = PCI decode bit, or zero.
; PCIe prefers MMIO. Older devices keep using their I/O BAR when assigned.
rtl_desc_select_regs:
        app_enter
        xor     esi,esi
        lea     ecx,[rbx+0x10]
        call    pci_cfg_read
        test    al,1
        jz      .choose
        and     eax,-4
        cmp     eax,0x10000-RTL_REGISTER_BYTES
        ja      .choose
        mov     esi,eax
.choose:
        mov     [net_iobase],si
        cmp     r14d,NET_CARD_RTL8168
        je      .memory
        cmp     r14d,NET_CARD_RTL810X
        je      .memory
        test    esi,esi
        jnz     .port
.memory:
        mov     ecx,0x10
        mov     edx,0x24
        mov     r8d,RTL_REGISTER_BYTES
        call    pci_find_memory_bar
        test    rdx,rdx
        jz      .port
        mov     rdi,rdx
        and     edi,MM_PAGE_SIZE-1
        mov     rcx,RTL_MMIO_VA
        and     rdx,-MM_PAGE_SIZE
        call    vmm_map_mmio
        test    eax,eax
        jnz     .port
        mov     rdx,RTL_MMIO_VA
        add     rdx,rdi
        mov     [rtl_desc_regs],rdx
        mov     eax,2
        jmp     .out
.port:
        mov     [rtl_desc_regs],rsi
        xor     eax,eax
        test    esi,esi
        setnz   al
.out:
        app_leave
        ret
