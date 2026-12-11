; Early 1000BASE-X devices use Microwire NVM and PCS auto-negotiation.
I82542_RAR = 0x0040
I82542_MTA = 0x0200
I8254X_RAR = 0x5400
I8254X_MTA = 0x5200
INTEL_EECD = 0x10
INTEL_EECD_CLOCK = 1
INTEL_EECD_SELECT = 2
INTEL_EECD_DI = 4
INTEL_EECD_DO = 8

; Early Intel PCI/PCI-X devices cannot acknowledge certain MMIO reset writes.
; RBX is the PCI function; RDI is BAR0. CF is set if no I/O BAR is assigned.
i8254x_io_reset:
        mov     r9d, 0x14
.bar:
        lea     ecx, [rbx + r9]
        call    pci_cfg_read
        test    al, 1
        jz      .next
        and     eax, -4
        jz      .next
        cmp     eax, 0xfff8
        jbe     .reset
.next:
        add     r9d, 4
        cmp     r9d, 0x24
        jbe     .bar
        stc
        ret
.reset:
        mov     edx, eax
        xor     eax, eax               ; I/O address register selects CTRL
        out     dx, eax
        add     edx, 4
        mov     eax, [rdi]
        or      eax, 1 shl 26
        out     dx, eax
        clc
        ret

i8254x_match_fiber:
        lea     r10, [intel_fiber_devices]
        jmp     i8254x_find_variant

INTEL_OPTICAL_GM = INTEL_OPTICAL_LATE or INTEL_DEVICE_SHADOW_RESET
INTEL_OPTICAL_GB = INTEL_OPTICAL_GM or INTEL_DEVICE_DUAL_PORT
intel_fiber_devices:
        dw 0x1001, INTEL_DEVICE_PRESENT
        dw 0x1009, INTEL_DEVICE_PRESENT or INTEL_DEVICE_82544
        dw 0x1011, INTEL_OPTICAL_LATE
        dw 0x1012, INTEL_OPTICAL_LATE or INTEL_DEVICE_DUAL_PORT
        dw 0x1027, INTEL_OPTICAL_GM
        dw 0x1028, INTEL_OPTICAL_GM or INTEL_OPTICAL_SERDES
        dw 0x107a, INTEL_OPTICAL_GB
        dw 0x107b, INTEL_OPTICAL_GB or INTEL_OPTICAL_SERDES
        dw 0, 0

; RDI = BAR0, R12D = PCI ID, R13D = variant flags.
i8254x_init_fiber:
        sub     rsp, 40
        mov     ecx, 5966                ; later controllers reload automatically
        test    r13d, INTEL_DEVICE_NVM_GRANT
        jnz     .reload
        or      dword [rdi + 0x18], 1 shl 13 ; CTRL_EXT.EE_RST
        mov     ecx, 2387
.reload:
        mov     eax, [rdi + 8]
        call    pit_poll_delay
        jc      .out
        mov     dword [rdi + 0xd8], -1
        mov     eax, [rdi + 0xc0]

        call    i8254x_read_station
        jc      .out
        cmp     r12d, 0x10018086
        jne     .filters
        mov     eax, 15                  ; 82543 board-specific optical pin direction
        call    i8254x_microwire_read
        jc      .out
        and     eax, 0xf0
        shl     eax, 4
        and     dword [rdi + 0x18], not 0xf00
        or      [rdi + 0x18], eax
.filters:
        lea     r9, [rdi + I8254X_RAR]
        lea     r10, [rdi + I8254X_MTA]
        cmp     r14d, NET_CARD_I82542
        jne     .program_filters
        lea     r9, [rdi + I82542_RAR]
        lea     r10, [rdi + I82542_MTA]
        mov     dword [rdi + 0x100], 1   ; program filters in receiver reset
        mov     eax, [rdi + 8]
        mov     ecx, 1194
        call    pit_poll_delay
        jc      .disable_rx
.program_filters:
        call    i8254x_program_filters
        cmp     r14d, NET_CARD_I82542
        jne     .negotiate
        mov     dword [rdi + 0x100], 0
        mov     eax, [rdi + 8]
        mov     ecx, 1194
        call    pit_poll_delay
        jc      .out
.negotiate:
        test    r13d, INTEL_DEVICE_NVM_GRANT
        jz      .pcs
        and     dword [rdi + 0x5820], not (1 shl 13) ; MANC.ARP_EN
        test    r13d, INTEL_OPTICAL_SERDES
        jz      .vco
        call    i8254x_serdes_amplitude
        jc      .out
.vco:
        test    r13d, INTEL_DEVICE_SHADOW_RESET
        jz      .pcs
        call    i8254x_optical_vco
        jc      .out
.pcs:
        mov     dword [rdi + 0x178], 0x80000020 ; TXCW.ANE, full duplex
        and     dword [rdi], not ((1 shl 3) or (1 shl 6) or (1 shl 7) or \
                                 (1 shl 27) or (1 shl 28) or (1 shl 30) or (1 shl 31))
        mov     eax, [rdi + 8]          ; flush CTRL and TXCW
        clc
        jmp     .out
.disable_rx:
        mov     dword [rdi + 0x100], 0
        stc
.out:
        lea     rsp, [rsp + 40]
        ret

; The EEPROM low nibble controls the internal SerDes output amplitude.
i8254x_serdes_amplitude:
        sub     rsp, 40
        call    i8254x_nvm_acquire
        jc      .out
        mov     eax, 6
        call    i8254x_nvm_read_word
        call    i8254x_nvm_release
        jc      .out
        cmp     ax, 0xffff             ; no board override
        je      .out
        and     eax, 0xf
        or      eax, 0x043a0000         ; MDIC write, PHY 1, extended control
        call    i8254x_mdic
.out:
        lea     rsp, [rsp + 40]
        ret

; Revision 3 optical VCO erratum. Restore the original page after every
; attempted update, even when a paged MDIC operation fails.
i8254x_optical_vco:
        sub     rsp, 40
        mov     eax, 0x083d0000         ; read PHY page-select register 29
        call    i8254x_mdic
        jc      .out
        mov     [rsp + 32], ax
        mov     eax, 0x043d0005
        call    i8254x_mdic
        jc      .restore_page
        mov     eax, 0x083e0000         ; read PHY general control register 30
        call    i8254x_mdic
        jc      .restore_page
        and     eax, 0xfeff
        or      eax, 0x043e0000
        call    i8254x_mdic
        jc      .restore_page
        mov     eax, 0x043d0004
        call    i8254x_mdic
        jc      .restore_page
        mov     eax, 0x083e0000
        call    i8254x_mdic
        jc      .restore_page
        and     eax, 0xffff
        or      eax, 0x043e0800
        call    i8254x_mdic
.restore_page:
        setc    byte [rsp + 34]
        movzx   eax, word [rsp + 32]
        or      eax, 0x043d0000
        call    i8254x_mdic
        jc      .out
        shr     byte [rsp + 34], 1
.out:
        lea     rsp, [rsp + 40]
        ret

i8254x_program_filters:
        mov     eax, [net_mac]
        mov     [r9], eax
        movzx   eax, word [net_mac + 4]
        bts     eax, 31
        mov     [r9 + 4], eax
        mov     ecx, 15
        xor     eax, eax
.clear_unicast:
        add     r9, 8
        mov     [r9], eax
        mov     [r9 + 4], eax
        loop    .clear_unicast
        mov     ecx, 128
.clear_multicast:
        mov     [r10], eax
        add     r10, 4
        loop    .clear_multicast
        ret

; EAX = six-bit word address. Return the sixteen-bit Microwire word in AX.
i8254x_microwire_read:
        mov     ecx, 6
; EAX = word address, ECX = six or eight address bits.
i8254x_microwire_read_sized:
        sub     rsp, 40
        mov     r9d, eax
        mov     r10d, 6
        shl     r10d, cl
        or      r9d, r10d                ; READ opcode followed by address
        lea     r10d, [rcx + 2]
        mov     edx, [rdi + INTEL_EECD]
        and     edx, not (INTEL_EECD_CLOCK or INTEL_EECD_SELECT or INTEL_EECD_DI)
        mov     [rdi + INTEL_EECD], edx
        or      edx, INTEL_EECD_SELECT
        mov     [rdi + INTEL_EECD], edx
.command:
        and     edx, not INTEL_EECD_DI
        bt      r9d, r10d
        jnc     .shift_out
        or      edx, INTEL_EECD_DI
.shift_out:
        mov     [rdi + INTEL_EECD], edx
        call    i8254x_microwire_clock
        jc      .finish
        dec     r10d
        jns     .command
        and     edx, not INTEL_EECD_DI
        mov     [rdi + INTEL_EECD], edx
        mov     r10d, 16
        xor     r11d, r11d
.receive:
        call    i8254x_microwire_clock
        jc      .finish
        bt      eax, 3                   ; EECD.DO sampled when clock is high
        adc     r11d, r11d
        dec     r10d
        jnz     .receive
        clc
.finish:
        pushfq
        and     edx, not (INTEL_EECD_SELECT or INTEL_EECD_DI)
        mov     [rdi + INTEL_EECD], edx
        mov     eax, [rdi + INTEL_EECD]
        mov     eax, r11d
        popfq
        lea     rsp, [rsp + 40]
        ret

i8254x_microwire_clock:
        sub     rsp, 40
        mov     eax, [rdi + INTEL_EECD]  ; flush data setup before the clock edge
        mov     ecx, 60                  ; 50 µs minimum at 1.193182 MHz
        call    pit_poll_delay
        jc      .out
        lea     eax, [rdx + INTEL_EECD_CLOCK]
        mov     [rdi + INTEL_EECD], eax
        mov     eax, [rdi + INTEL_EECD]
        mov     ecx, 60
        call    pit_poll_delay
        mov     eax, [rdi + INTEL_EECD]
        mov     [rdi + INTEL_EECD], edx
.out:
        lea     rsp, [rsp + 40]
        ret
