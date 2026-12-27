; Lynx Point I218-V (2) and Cannon Point I219-LM/V integrated MACs.
I218_EXTCNF = 0x0f00
I218_SWFLAG = 1 shl 5
I218_FWSM = 0x5b54
I218_FW_VALID = 1 shl 15
I218_FW_RESET_ALLOWED = 1 shl 6
I218_FORCE_SMBUS = 1 shl 11
I218_PCH_BANK = 768 shl 5
I218_PORT_BANK = 769 shl 5

i218_init:
        app_enter
        sub     rsp, I218_NVM_PLAN_BYTES
        mov     dword [rdi + 0xd8], -1
        mov     dword [rdi + 0x100], 0
        mov     dword [rdi + 0x400], 8  ; pad short packets, TX disabled
        or      dword [rdi], 1 shl 2   ; stop bus mastering before MAC reset
        mov     r12d, 100
.drain:
        test    dword [rdi + 8], 1 shl 19
        jz      .reset
        mov     ecx, 1193
        call    pit_poll_delay
        jc      .out
        dec     r12d
        jnz     .drain
        jmp     .bad
.reset:
        call    i218_acquire_phy
        jc      .out
        mov     dword [rdi + 0x1000], 26 ; PBA, KiB assigned to receive
        mov     eax, [rdi]
        and     eax, not (1 shl 31)    ; leave board-specific PHY settings intact
        or      eax, 1 shl 26
        mov     [rdi], eax
        ; Reset drops SWFLAG. Avoid a posted write flush while reset is active.
        mov     ecx, 23864
        call    pit_poll_delay
        jc      .out
        test    dword [rdi], 1 shl 26
        jnz     .bad
        mov     dword [rdi + 0xd8], -1
        mov     eax, [rdi + 0xc0]
        cmp     r14d, NET_CARD_I219
        jne     .station
        ; Keep the IOSF sideband awake while the driver polls the MAC.
        or      dword [rdi + 0xe4], 4
        or      dword [rdi + 0x5bb4], 0x1800
        mov     byte [i219_link_mode], 0
        mov     qword [intel_phy_due], 0
.station:
        call    i8254x_read_loaded_station ; RAL0/RAH0 populated by the PCH flash
        setc    byte [rsp + 32 + I218_NVM_NEEDS_MAC]
        lea     rcx, [rsp + 32]
        call    i218_load_board_nvm
        jc      .out
        mov     eax, [net_mac]
        mov     [rdi + I8254X_RAR], eax
        movzx   eax, word [net_mac + 4]
        or      eax, 1 shl 31
        mov     [rdi + I8254X_RAR + 4], eax
        ; PCH has 32 multicast registers. Preserve ME-owned shared addresses.
        lea     rsi, [rdi + I8254X_MTA]
        mov     ecx, 32
.clear_mta:
        mov     dword [rsi], 0
        add     rsi, 4
        loop    .clear_mta
        or      dword [rdi + 0x3004], 0x00050000 ; KABGTXD buffer bias
        or      dword [rdi + 0x100c], 1 shl 16   ; packet buffer ECC
        or      dword [rdi + 0x18], 1 shl 22
        or      dword [rdi + 0x3840], 0x0d800000 ; TARC0 required bits
        and     dword [rdi + 0x3828], not 0x003f003f
        or      dword [rdi + 0x3828], 0x0141001f ; count descriptors, write back promptly
        and     dword [rdi + 0x5008], not (1 shl 15) ; legacy RX descriptors
        or      dword [rdi + 0x5008], 0xc0          ; disable NFS header parsing
        mov     dword [rdi + 0x5000], 0            ; software checksums
        mov     dword [rdi + 0x5818], 0            ; queue zero, no RSS
        mov     eax, [rdi]
        and     eax, not (0x188c or (3 shl 27) or (3 shl 30))
        or      eax, 0x00080040        ; memory errors enabled, allow PHY link
        mov     [rdi], eax
        lea     rcx, [rsp + 32]
        call    i218_configure_phy
        jmp     .out
.bad:
        stc
.out:
        lea     rsp, [rsp + I218_NVM_PLAN_BYTES]
        intel_leave_status
        ret

; The Ethernet core runs on the BSP, but firmware can also own MDIO.
i218_acquire_phy:
        sub     rsp, 40
        mov     r10d, 100
.wait_free:
        test    dword [rdi + I218_EXTCNF], I218_SWFLAG
        jz      .request
        mov     ecx, 1193
        call    pit_poll_delay
        jc      .out
        dec     r10d
        jnz     .wait_free
        stc
        jmp     .out
.request:
        or      dword [rdi + I218_EXTCNF], I218_SWFLAG
        mov     r10d, 1000
.wait_grant:
        test    dword [rdi + I218_EXTCNF], I218_SWFLAG
        jnz     .granted
        mov     ecx, 1193
        call    pit_poll_delay
        jc      .cancel
        dec     r10d
        jnz     .wait_grant
.cancel:
        and     dword [rdi + I218_EXTCNF], not I218_SWFLAG
        stc
        jmp     .out
.granted:
        clc
.out:
        lea     rsp, [rsp + 40]
        ret

; RCX = the staged board NVM plan.
i218_configure_phy:
        app_enter
        mov     rbx, rcx
        call    i218_acquire_phy
        jc      .out
        call    i218_probe_phy
        jc      .release
        test    dword [rdi + I218_FWSM], I218_FW_VALID
        jz      .unmanaged
        test    dword [rdi + I218_FWSM], I218_FW_RESET_ALLOWED
        jz      .release_flag         ; keep the firmware-negotiated link
        jmp     .advertise            ; preserve the firmware's OEM settings
.unmanaged:
        mov     rcx, rbx
        call    i218_apply_phy_table
        jc      .release
        mov     ecx, I218_PCH_BANK + 25 ; OEM bits: clear low speed power policy
        call    i218_phy_read
        jc      .release
        movzx   edx, ax
        and     edx, not 0x44          ; LPLU and gigabit disable
        mov     ecx, I218_PCH_BANK + 25
        call    i218_phy_write
        jc      .release
        mov     ecx, I218_PORT_BANK + 17 ; disable host wakeup in D0
        call    i218_phy_read
        jc      .release
        movzx   edx, ax
        and     edx, not 0x10
        mov     ecx, I218_PORT_BANK + 17
        call    i218_phy_write
        jc      .release
.advertise:
        mov     ecx, 22               ; PHY configuration: CRS and downshift
        call    i218_phy_read
        jc      .release
        movzx   edx, ax
        or      edx, 0x8c00
        mov     ecx, 22
        call    i218_phy_write
        jc      .release
        mov     ecx, 18               ; automatic MDI/MDIX
        call    i218_phy_read
        jc      .release
        movzx   edx, ax
        and     edx, not 0x0600
        or      edx, 0x0400
        mov     ecx, 18
        call    i218_phy_write
        jc      .release
        mov     ecx, 4
        mov     edx, 0x01e1           ; 10/100 half/full, no pause
        call    i218_phy_write
        jc      .release
        mov     ecx, 9
        call    i218_phy_read
        jc      .release
        movzx   edx, ax
        and     edx, not 0x1300        ; automatic master/slave, no 1000 half
        or      edx, 0x0200
        mov     ecx, 9
        call    i218_phy_write
        jc      .release
        xor     ecx, ecx
        call    i218_phy_read
        jc      .release
        movzx   edx, ax
        and     edx, 0x217f            ; remove isolation, power-down and loopback
        or      edx, 0x1200
        xor     ecx, ecx
        call    i218_phy_write
.release:
        pushfq
        mov     eax, 0x043f0000       ; restore the normal page selector
        call    i8254x_mdic
        popfq
.release_flag:
        pushfq
        and     dword [rdi + I218_EXTCNF], not I218_SWFLAG
        mov     eax, [rdi + I218_EXTCNF]
        popfq
.out:
        intel_leave_status
        ret

i218_probe_phy:
        sub     rsp, 40
        call    i218_check_phy_id
        jnc     .out
        test    dword [rdi + I218_FWSM], I218_FW_VALID
        jnz     .bad
        or      dword [rdi + 0x18], I218_FORCE_SMBUS
        mov     ecx, 59659             ; allow the PHY interface to settle
        call    pit_poll_delay
        jc      .clear_smbus
        call    i218_check_phy_id
        jc      .clear_smbus
        mov     ecx, I218_PORT_BANK + 23
        call    i218_phy_read
        jc      .clear_smbus
        movzx   edx, ax
        and     edx, not 1             ; clear PHY-side Force SMBus
        mov     ecx, I218_PORT_BANK + 23
        call    i218_phy_write         ; switching the interface can report MDIO error
.clear_smbus:
        and     dword [rdi + 0x18], not I218_FORCE_SMBUS
        call    i218_check_phy_id
        jnc     .out
        test    dword [rdi + I218_FWSM], I218_FW_RESET_ALLOWED
        jz      .bad
        and     dword [rdi + 0x3c], not 0x0c000000
        or      dword [rdi + 0x3c], 0x08000000  ; 50 ms PHY config counter
        mov     eax, [rdi]
        and     eax, not (1 shl 17)    ; LANPHYPC low under software control
        or      eax, 1 shl 16
        mov     [rdi], eax
        mov     eax, [rdi + 8]
        mov     ecx, 24
        call    pit_poll_delay
        pushfq
        and     dword [rdi], not (1 shl 16)
        popfq
        jc      .out
        mov     r11d, 20
.power_cycle:
        mov     ecx, 5966
        call    pit_poll_delay
        jc      .out
        test    dword [rdi + 0x18], 4   ; LCD power cycle done
        jnz     .settle
        dec     r11d
        jnz     .power_cycle
.settle:
        mov     ecx, 35796
        call    pit_poll_delay
        jc      .out
        call    i218_check_phy_id
        jmp     .out
.bad:
        stc
.out:
        lea     rsp, [rsp + 40]
        ret

i218_check_phy_id:
        sub     rsp, 40
        mov     ecx, 2
        call    i218_phy_read
        jc      .out
        cmp     ax, 0x0154
        jne     .bad
        mov     ecx, 3
        call    i218_phy_read
        jc      .out
        and     eax, 0xfff0
        cmp     eax, 0x00a0            ; I217/I218 PHY identifier
        jne     .bad
        clc
        jmp     .out
.bad:
        stc
.out:
        lea     rsp, [rsp + 40]
        ret

; ECX = page * 32 + register. The caller holds the PHY semaphore.
; Basic PHY registers use address 2. PCH banks use address 1.
i218_phy_read:
        mov     edx, 1 shl 27
        jmp     i218_phy_access
i218_phy_write:
        or      edx, 1 shl 26
i218_phy_access:
        app_enter
        mov     ebx, ecx
        mov     esi, edx
        mov     r12d, 2 shl 21
        cmp     ecx, I218_PCH_BANK
        jb      .select
        mov     r12d, 1 shl 21
.select:
        and     ecx, 31
        cmp     ecx, 15
        jbe     .access
        mov     eax, ebx
        and     eax, not 31
        cmp     eax, I218_PCH_BANK
        jne     .page
        xor     eax, eax              ; port-control page 768 aliases page zero
.page:
        or      eax, 0x043f0000
        call    i8254x_mdic
        jc      .out
.access:
        mov     eax, ebx
        and     eax, 31
        shl     eax, 16
        or      eax, r12d
        or      eax, esi
        call    i8254x_mdic
.out:
        intel_leave_status
        ret

include 'i218-nvm.inc'
