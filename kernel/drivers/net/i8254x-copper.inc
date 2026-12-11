; Original NetConfig copper devices using legacy rings.
; ECX = PCI device ID. Return variant flags or zero.
i8254x_match_copper:
        lea     r10, [intel_copper_devices]
i8254x_find_variant:
.next:
        movzx   eax, word [r10]
        test    eax, eax
        jz      .out
        cmp     eax, ecx
        je      .found
        add     r10, 4
        jmp     .next
.found:
        movzx   eax, word [r10 + 2]
.out:
        ret

INTEL_COPPER_NVM = INTEL_DEVICE_PRESENT or INTEL_DEVICE_NVM_GRANT
intel_copper_devices:
        dw 0x1004, INTEL_DEVICE_PRESENT or INTEL_COPPER_82543      ; 82543GC
        dw 0x1008, INTEL_DEVICE_PRESENT or INTEL_DEVICE_82544      ; 82544EI
        dw 0x100c, INTEL_DEVICE_PRESENT or INTEL_DEVICE_82544      ; 82544GC
        dw 0x100d, INTEL_DEVICE_PRESENT or INTEL_DEVICE_82544      ; 82544GC LOM
        dw 0x1107, INTEL_DEVICE_PRESENT or INTEL_DEVICE_82544      ; 82544EI MAC default
        dw 0x1112, INTEL_DEVICE_PRESENT or INTEL_DEVICE_82544      ; 82544GC MAC default
        dw 0x100a, INTEL_COPPER_NVM                               ; 82540EM
        dw 0x100e, INTEL_COPPER_NVM                               ; 82540EM
        dw 0x1015, INTEL_COPPER_NVM                               ; 82540EM LOM
        dw 0x1016, INTEL_COPPER_NVM                               ; 82540EP LOM
        dw 0x1017, INTEL_COPPER_NVM                               ; 82540EP
        dw 0x101e, INTEL_COPPER_NVM                               ; 82540EP LP
        dw 0x100f, INTEL_COPPER_NVM                               ; 82545EM
        dw 0x1013, INTEL_DEVICE_PRESENT or INTEL_COPPER_IGP_EARLY  ; 82541EI
        dw 0x1014, INTEL_DEVICE_PRESENT or INTEL_COPPER_IGP_EARLY  ; 82541ER LOM
        dw 0x1018, INTEL_DEVICE_PRESENT or INTEL_COPPER_IGP_EARLY  ; 82541EI Mobile
        dw 0x1076, INTEL_DEVICE_PRESENT or INTEL_COPPER_IGP_REV2   ; 82541GI
        dw 0x1077, INTEL_DEVICE_PRESENT or INTEL_COPPER_IGP_REV2   ; 82541GI Mobile
        dw 0x1078, INTEL_DEVICE_PRESENT or INTEL_COPPER_IGP_REV2   ; 82541ER
        dw 0x107c, INTEL_DEVICE_PRESENT or INTEL_COPPER_IGP_REV2   ; 82541PI
        dw 0x1019, INTEL_DEVICE_PRESENT or INTEL_COPPER_IGP_EARLY or INTEL_COPPER_82547
        dw 0x101a, INTEL_DEVICE_PRESENT or INTEL_COPPER_IGP_EARLY or INTEL_COPPER_82547
        dw 0x1075, INTEL_DEVICE_PRESENT or INTEL_COPPER_IGP_REV2 or INTEL_COPPER_82547
        dw 0x1026, INTEL_COPPER_NVM or INTEL_DEVICE_SHADOW_RESET  ; 82545GM
        dw 0x1010, INTEL_COPPER_NVM or INTEL_DEVICE_DUAL_PORT     ; 82546EB
        dw 0x101d, INTEL_COPPER_NVM or INTEL_DEVICE_DUAL_PORT     ; 82546EB quad
        dw 0x105b, INTEL_COPPER_NVM or INTEL_DEVICE_DUAL_PORT or INTEL_DEVICE_SHADOW_RESET
        dw 0x1079, INTEL_COPPER_NVM or INTEL_DEVICE_DUAL_PORT or INTEL_DEVICE_SHADOW_RESET
        dw 0x10b5, INTEL_COPPER_NVM or INTEL_DEVICE_DUAL_PORT or INTEL_DEVICE_SHADOW_RESET
        dw 0, 0

; RDI = BAR0, R13D = copper variant flags. CF on failure.
i8254x_init_copper:
        sub     rsp, 40
        mov     ecx, 5966
        test    r13d, INTEL_COPPER_IGP
        jz      .check_ee_reset
        mov     ecx, 23864              ; 82541 reloads EEPROM after MAC reset
.check_ee_reset:
        test    r13d, INTEL_COPPER_82543 or INTEL_DEVICE_82544
        jz      .reload_wait
        or      dword [rdi + 0x18], 1 shl 13  ; 82544 needs explicit EE_RST
.reload_wait:
        mov     eax, [rdi + 8]
        call    pit_poll_delay
        jc      .out
        mov     dword [rdi + 0xd8], -1
        mov     eax, [rdi + 0xc0]
        test    r13d, INTEL_DEVICE_NVM_GRANT or INTEL_COPPER_IGP
        jz      .address
        and     dword [rdi + 0x5820], not (1 shl 13) ; MANC.ARP_EN
.address:
        test    r13d, INTEL_COPPER_IGP
        jnz     .loaded_address
        call    i8254x_read_station
        jmp     .filters
.loaded_address:
        call    i8254x_read_loaded_station
.filters:
        jc      .out
        lea     r9, [rdi + I8254X_RAR]
        lea     r10, [rdi + I8254X_MTA]
        call    i8254x_program_filters

        test    r13d, INTEL_COPPER_82543
        jz      .auto_speed
        call    i82543_init_phy
        jc      .out
        jmp     .advertise
.auto_speed:
        mov     eax, [rdi]
        and     eax, not (0x18c0 or (1 shl 3) or (3 shl 27) or (3 shl 30))
        or      eax, 0x60               ; ASDE, SLU, no forced speed or duplex
        mov     [rdi], eax
        test    r13d, INTEL_COPPER_IGP
        jz      .m88
        call    i82541_init_phy
        jc      .out
        jmp     .advertise
.m88:
        mov     eax, 0x08220000         ; PHY 1, reg 2: identifier high word
        call    i8254x_mdic
        jc      .out
        cmp     ax, 0x0141              ; Marvell M88
        jne     .bad
.advertise:
        mov     eax, 0x042401e1         ; reg 4: 10/100 half/full, no PAUSE
        call    i8254x_copper_phy
        jc      .out
        mov     eax, 0x08290000         ; reg 9: preserve master/slave policy
        call    i8254x_copper_phy
        jc      .out
        and     eax, 0xfcff
        or      eax, 0x04290200         ; 1000BASE-T full duplex
        call    i8254x_copper_phy
        jc      .out
        mov     eax, 0x08200000         ; BMCR
        call    i8254x_copper_phy
        jc      .out
        and     eax, 0x217f              ; clear reset, loopback, sleep, isolation
        or      eax, 0x04201200         ; enable and restart auto-negotiation
        call    i8254x_copper_phy
        jmp     .out
.bad:
        stc
.out:
        lea     rsp, [rsp + 40]
        ret

i8254x_copper_phy:
        test    r13d, INTEL_COPPER_82543
        jnz     i82543_mdio
        jmp     i8254x_mdic
