; CardBus function status is on BAR2, separate from the MAC port window.
XL_CB_VA = 0xffffc00023020000

; RBX PCI function. EAX is one if its function aperture is usable.
xl_cardbus_map:
        app_enter
        mov     ecx,0x18
        mov     edx,ecx
        mov     r8d,8
        call    pci_find_memory_bar
        test    rdx,rdx
        jz      .fail
        mov     edi,edx
        and     edi,MM_PAGE_SIZE-1
        mov     rcx,XL_CB_VA
        and     rdx,-MM_PAGE_SIZE
        call    vmm_map_mmio
        test    eax,eax
        jnz     .fail
        mov     rax,XL_CB_VA
        add     rax,rdi
        mov     [xl_cb_regs],rax
        lea     ecx,[rbx+4]
        call    pci_cfg_read
        movzx   edx,ax
        or      edx,2                  ; BAR is mapped before memory decoding
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,2
        jz      .fail
        mov     eax,1
        jmp     .out
.fail:
        xor     eax,eax
.out:
        app_leave
        ret

xl_cardbus_unmap:
        xor     eax,eax
        xchg    rax,[xl_cb_regs]
        test    rax,rax
        jz      .out
        mov     rcx,XL_CB_VA
        jmp     vmm_unmap_page
.out:
        ret

; Reset can clear the power wiring options. Program them before PHY access.
xl_cardbus_power:
        test    byte [xl_flags],XL_CB_FUNCS
        jz      .out
        xl_command XL_SELECT or 2
        xl_read ax, 0x0c
        and     ax,not 0x4010
        test    byte [xl_flags],XL_LED_INVERT
        jz      .mii
        or      ax,0x0010
.mii:
        test    byte [xl_flags],XL_MII_INVERT
        jz      .program
        or      ax,0x4000
.program:
        xl_write ax, 0x0c
        test    word [xl_flags],XL_XCVR_POWER
        jz      .out
        xl_command XL_SELECT
        xl_read ax, 0
        or      ax,0x0800
        xl_write ax, 0
.out:
        ret

xl_cardbus_ack:
        mov     rdx,[xl_cb_regs]
        test    rdx,rdx
        jz      .out
        mov     dword [rdx+4],0x8000
.out:
        ret
