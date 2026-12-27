; Read the Lynx Point GbE region through the hardware flash sequencer.
I218_FLASH_VA = I8254X_VA + 0x6000
I218_FLASH_GFPREG = 0
I218_FLASH_STS = 4
I218_FLASH_CTL = 6
I218_FLASH_ADDR = 8
I218_FLASH_DATA = 0x10
I218_FLASH_BUSY = 1 shl 5
I218_FLASH_DESC_VALID = 1 shl 14
I218_FLASH_READ_WORD = 0x0101        ; byte count 2, read cycle, go
I218_NVM_NEEDS_MAC = 0
I218_NVM_INTEGRATED = 1
I218_NVM_TABLE_DWORD = 4
I218_NVM_TABLE_COUNT = 8
I218_NVM_TABLE = 12
I218_NVM_PLAN_BYTES = 1040           ; plan and at most 255 four-byte records
I218_PHY_PAGE_SELECT = 31
I218_WAKE_PAGE = 800 shl 5

; RCX = plan, RBX = PCI config address, RDI = MAC. The normal D0 path
; leaves the flash registers untouched unless a fallback or table is needed.
i218_load_board_nvm:
        app_enter
        mov     r15, rcx
        cmp     r14d, NET_CARD_I219
        sete    byte [r15 + I218_NVM_INTEGRATED]
        xor     ecx, ecx
        test    dword [rdi + I218_FWSM], I218_FW_VALID
        jnz     .plan
        test    dword [rdi + 0x28], 1 shl 27 ; FEXTNVM.SW_CONFIG
        jz      .plan
        mov     ecx, [rdi + 0x0f08]    ; EXTCNF_SIZE.EXT_PCIE_LENGTH
        shr     ecx, 16
        and     ecx, 0xff
.plan:
        mov     [r15 + I218_NVM_TABLE_COUNT], ecx
        mov     eax, [rdi + I218_EXTCNF]
        shr     eax, 16
        and     eax, 0x0fff
        mov     [r15 + I218_NVM_TABLE_DWORD], eax
        or      cl, [r15 + I218_NVM_NEEDS_MAC]
        jz      .out
        call    i218_acquire_phy
        jc      .out
        call    i218_map_flash
        jc      .unlock
        mov     r14, rax
        call    i218_flash_bank
        jc      .unmap
        cmp     byte [r15 + I218_NVM_NEEDS_MAC], 0
        je      .table
        mov     eax, r8d              ; words 0-2 from the verified bank
        test    al, 1
        jnz     .bad
        movzx   edx, r9w
        mov     ecx, eax
        or      ecx, edx
        jz      .bad
        mov     [net_mac], eax
        mov     [net_mac + 4], dx
.table:
        imul    ebx, [r15 + I218_NVM_TABLE_DWORD], 4
        mov     ecx, [r15 + I218_NVM_TABLE_COUNT]
        test    ecx, ecx
        jz      .ok
        lea     eax, [rbx + rcx*4]
        cmp     eax, r13d               ; bank length in bytes
        ja      .bad
        add     ebx, r12d               ; absolute linear flash address
        imul    r12d, ecx, 4
        xor     r13d, r13d
.record:
        mov     edx, ebx
        call    i218_flash_word
        jc      .unmap
        mov     [r15 + I218_NVM_TABLE + r13], ax
        lea     edx, [rbx + 2]
        call    i218_flash_word
        jc      .unmap
        cmp     eax, I218_PHY_PAGE_SELECT
        jne     .store
        test    word [r15 + I218_NVM_TABLE + r13], 31
        jnz     .bad                   ; page selector must be page-aligned
.store:
        mov     [r15 + I218_NVM_TABLE + r13 + 2], ax
        add     r13d, 4
        add     ebx, 4
        cmp     r13d, r12d
        jb      .record
.ok:
        clc
        jmp     .unmap
.bad:
        stc
.unmap:
        setc    r12b
        mov     rcx, r14
        call    vmm_unmap_page
        test    eax, eax
        jz      .read_result
        mov     r12b, 1
.read_result:
        shr     r12b, 1
.unlock:
        pushfq
        and     dword [rdi + I218_EXTCNF], not I218_SWFLAG
        mov     eax, [rdi + I218_EXTCNF]
        popfq
.out:
        intel_leave_status
        ret

i218_map_flash:
        sub     rsp, 40
        cmp     byte [r15 + I218_NVM_INTEGRATED], 0
        je      .separate
        ; RSI retains the decoded physical base of the 128 KiB MAC BAR.
        lea     r9, [rsi + 0xe000]
        jmp     .map
.separate:
        lea     ecx, [rbx + 0x10]
        call    pci_cfg_read
        test    eax, 4                  ; BAR1 must not be BAR0's upper word
        jnz     .bad
        lea     ecx, [rbx + 0x14]
        call    pci_cfg_read
        mov     r9d, eax
        and     r9d, -16
        jz      .bad
        test    r9d, MM_PAGE_SIZE - 1
        jnz     .bad
        and     eax, 7
        jz      .map
        cmp     eax, 4
        jne     .bad
        lea     ecx, [rbx + 0x18]
        call    pci_cfg_read
        shl     rax, 32
        or      r9, rax
.map:
        mov     rcx, I218_FLASH_VA
        mov     rdx, r9
        call    vmm_map_mmio
        test    eax, eax
        jnz     .bad
        mov     rax, I218_FLASH_VA
        jmp     .out
.bad:
        stc
.out:
        lea     rsp, [rsp + 40]
        ret

; R14 = flash register page. Return R12D = active bank base, R13D = bytes.
; R8D/R9W return the checked station address.
i218_flash_bank:
        sub     rsp, 40
        cmp     byte [r15 + I218_NVM_INTEGRATED], 0
        je      .gfpreg
        ; STRAP.NVMS encodes the whole GbE region in 4 KiB sectors.
        ; Integrated NVM addresses start at zero, with two equal banks.
        xor     r12d, r12d
        mov     eax, [rdi + 0x0c]
        shr     eax, 1
        and     eax, 31
        inc     eax
        shl     eax, 11
        jmp     .banks
.gfpreg:
        mov     eax, [r14 + I218_FLASH_GFPREG]
        mov     r12d, eax
        and     r12d, 0x1fff
        shl     r12d, 12
        shr     eax, 16
        and     eax, 0x1fff
        inc     eax
        shl     eax, 12
        cmp     eax, 1 shl 24          ; FADDR supports 24 linear address bits
        ja      .bad
        sub     eax, r12d
        jc      .bad
        shr     eax, 1
        cmp     eax, 4096
        jb      .bad
.banks:
        mov     r13d, eax
        call    i218_flash_check_bank
        jc      .out
        test    eax, eax
        jnz     .address
        add     r12d, r13d
        call    i218_flash_check_bank
        jc      .out
        test    eax, eax
        jz      .bad
.address:
        clc
.out:
        lea     rsp, [rsp + 40]
        ret
.bad:
        stc
        jmp     .out

; Check the bank marker and checksum. EAX = 1 for usable contents, zero
; for an invalid image. CF reports an I/O failure. R8D/R9W return the MAC.
i218_flash_check_bank:
        app_enter
        lea     edx, [r12 + 0x26]
        call    i218_flash_word
        jc      .out
        and     eax, 0xc000
        cmp     eax, 0x8000
        jne     .invalid
        xor     ebx, ebx
        xor     esi, esi
.sum:
        lea     edx, [r12 + rbx]
        call    i218_flash_word
        jc      .out
        mov     [rsp + 32 + rbx], ax
        add     esi, eax
        add     ebx, 2
        cmp     ebx, 6
        jb      .sum
.sum_tail:
        lea     edx, [r12 + rbx]
        call    i218_flash_word
        jc      .out
        add     esi, eax
        add     ebx, 2
        cmp     ebx, 128
        jb      .sum_tail
        cmp     si, 0xbaba
        jne     .invalid
        mov     r8d, [rsp + 32]
        movzx   r9d, word [rsp + 36]
        mov     eax, 1
        clc
        jmp     .out
.invalid:
        xor     eax, eax
.out:
        intel_leave_status
        ret

; R14 = flash registers, EDX = checked linear address. No write or erase
; cycles are issued. Wait for the sequencer without stealing a live cycle.
i218_flash_word:
        cmp     byte [r15 + I218_NVM_INTEGRATED], 0
        jne     i219_flash_word
        sub     rsp, 40
        mov     r11d, edx
        mov     r10d, 3
.retry:
        mov     r9d, 10000
.idle:
        movzx   eax, word [r14 + I218_FLASH_STS]
        test    eax, I218_FLASH_DESC_VALID
        jz      .bad
        test    eax, I218_FLASH_BUSY
        jz      .start
        mov     ecx, 1193
        call    pit_poll_delay
        jc      .out
        dec     r9d
        jnz     .idle
        jmp     .bad
.start:
        mov     word [r14 + I218_FLASH_STS], 7  ; acknowledge previous status
        mov     [r14 + I218_FLASH_ADDR], r11d
        mov     word [r14 + I218_FLASH_CTL], I218_FLASH_READ_WORD
        mov     r9d, 10000
.done:
        movzx   eax, word [r14 + I218_FLASH_STS]
        test    eax, 1
        jnz     .result
        mov     ecx, 1193
        call    pit_poll_delay
        jc      .out
        dec     r9d
        jnz     .done
        jmp     .bad
.result:
        test    eax, 4
        jnz     .bad
        test    eax, 2
        jz      .word
        dec     r10d
        jnz     .retry
.bad:
        stc
        jmp     .out
.word:
        mov     eax, [r14 + I218_FLASH_DATA]
        movzx   eax, ax
        clc
.out:
        lea     rsp, [rsp + 40]
        ret

i218_apply_phy_table:
        app_enter
        lea     rsi, [rcx + I218_NVM_TABLE]
        mov     r12d, [rcx + I218_NVM_TABLE_COUNT]
        xor     ebx, ebx
.entry:
        test    r12d, r12d
        jz      .out
        movzx   ecx, word [rsi + 2]
        movzx   edx, word [rsi]
        cmp     ecx, I218_PHY_PAGE_SELECT
        jne     .write
        mov     ebx, edx
        jmp     .next
.write:
        and     ecx, 31
        or      ecx, ebx
        call    i218_phy_table_write
        jc      .out
.next:
        add     rsi, 4
        dec     r12d
        jmp     .entry
.out:
        intel_leave_status
        ret

; Board tables can also address the HV debug window and the host wake bank.
i218_phy_table_write:
        cmp     ecx, 32
        jb      i218_phy_write
        cmp     ecx, I218_PCH_BANK
        jb      .debug
        lea     eax, [rcx - I218_WAKE_PAGE]
        cmp     eax, 31
        ja      i218_phy_write
        jmp     i218_phy_wake_write
.debug:
        sub     rsp, 40
        mov     [rsp + 32], edx
        mov     eax, ecx
        and     eax, 0x3f
        or      eax, 0x04500000        ; PHY 2, register 16: debug address
        call    i8254x_mdic
        jc      .out
        mov     eax, [rsp + 32]
        or      eax, 0x04510000        ; PHY 2, register 17: debug data
        call    i8254x_mdic
.out:
        lea     rsp, [rsp + 40]
        ret

i218_phy_wake_write:
        app_enter
        lea     ebx, [rcx - I218_WAKE_PAGE]
        mov     esi, edx
        mov     ecx, I218_PORT_BANK + 17
        call    i218_phy_read
        jc      .out
        movzx   r12d, ax
        mov     edx, r12d
        and     edx, not 0x30          ; pause firmware/host wake while changing the bank
        or      edx, 4
        mov     ecx, I218_PORT_BANK + 17
        call    i218_phy_write
        jc      .restore
        mov     eax, 0x043f0000 or I218_WAKE_PAGE
        call    i8254x_mdic
        jc      .restore
        mov     eax, ebx
        or      eax, 0x04310000        ; wake register address
        call    i8254x_mdic
        jc      .restore
        mov     eax, esi
        or      eax, 0x04320000        ; wake register data
        call    i8254x_mdic
.restore:
        setc    bl
        mov     ecx, I218_PORT_BANK + 17
        mov     edx, r12d
        call    i218_phy_write
        jc      .out
        shr     bl, 1
.out:
        intel_leave_status
        ret
