; SPDX-License-Identifier: GPL-2.0-only
; MAC signatures follow KolibriOS drivers/ethernet/RTL8169.asm. The PHY
; command formats and RXDV gate are described by Linux r8169_main.c.
RTL_PCIE_GIGABIT = 1
RTL_PCIE_FAST = 2

; EAX = TxConfig, R13D = family selected by the PCI ID. A different
; family or an unrecognized revision must never enter the DMA setup.
rtl_pcie_identify:
        lea     rcx,[rtl_pcie_signatures]
.next:
        mov     edx,eax
        and     edx,[rcx]
        cmp     edx,[rcx+4]
        jne     .advance
        cmp     r13d,[rcx+12]
        je      .found
.advance:
        add     rcx,16
        cmp     rcx,rtl_pcie_signatures_end
        jb      .next
        xor     eax,eax
        ret
.found:
        mov     eax,[rcx+8]
        ret

; R12D = revision and R13D = family. Advertise only modes provided by
; the PCI function and restart negotiation without waiting for a cable.
rtl_pcie_phy:
        sub     rsp,40
        mov     eax,0x00040000         ; read ANAR
        call    rtl_pcie_mdio
        jc      .out
        and     eax,0x0c1f             ; preserve selector and pause bits
        or      eax,0x800401e0         ; 10/100, full and half duplex
        call    rtl_pcie_mdio
        jc      .out
        cmp     r13d,RTL_PCIE_GIGABIT
        jne     .restart
        mov     eax,0x80090200          ; 1000BASE-T full duplex
        call    rtl_pcie_mdio
        jc      .out
.restart:
        mov     eax,0x80001200
        call    rtl_pcie_mdio
.out:
        lea     rsp,[rsp+40]
        ret

; EAX = PHYAR-form command on the standard MII page. From generation G
; onward PHY management uses a different register and address encoding.
rtl_pcie_mdio:
        cmp     r12d,27
        je      rtl_dp_mdio
        sub     rsp,40
        mov     r10d,eax
        cmp     r12d,40
        jb      .phyar
        and     eax,0x801fffff
        or      eax,0x52000000         ; standard OCP base 0xa400 << 15
        rtl_reg 0xb8
        jmp     .transaction
.phyar:
        cmp     r12d,28
        jne     .port
        rtl_reg 0xd0                  ; RTL8168DP revision 28 MDIO gate
        rtl_read eax
        mov     [rsp+32],eax
        and     eax,not 0x20000
        rtl_write eax
        mov     eax,r10d
.port:
        rtl_reg 0x60
.transaction:
        test    r10d,r10d
        jns     .read
        call    rtl8169_phy_write
        jmp     .completed
.read:
        call    rtl8169_phy_read
.completed:
        setc    r11b
        mov     r9d,eax
        cmp     r12d,28
        jne     .delay
        rtl_reg 0xd0
        mov     eax,[rsp+32]
        or      eax,0x20000
        rtl_write eax
.delay:
        cmp     r12d,40
        jae     .result
        mov     ecx,24                 ; 20 microseconds between PHYAR commands
        call    pit_poll_delay
        jnc     .result
        mov     r11b,1
.result:
        mov     eax,r9d
        shr     r11b,1                 ; restore the saved timeout in CF
        lea     rsp,[rsp+40]
        ret

; The first DP revision stages data and the MII register in OCPDR,
; then strobes OCPAR. A read requires a second command after settling.
rtl_dp_mdio:
        sub     rsp,40
        mov     [rsp+32],eax
        rtl_reg 0xb0
        rtl_write eax
        mov     eax,0x8000f060
        call    rtl_dp_command
        jc      .out
        test    dword [rsp+32],0x80000000
        jnz     .out
        mov     ecx,1194               ; allow the DP PHY to settle for 1 ms
        call    pit_poll_delay
        jc      .out
        mov     eax,0x0000f060
        call    rtl_dp_command
        jc      .out
        rtl_reg 0xb0
        rtl_read eax
        clc
.out:
        lea     rsp,[rsp+40]
        ret

rtl_dp_command:
        sub     rsp,40
        mov     r11d,eax
        rtl_reg 0xb4
        rtl_write eax
        rtl_reg 0x7c
        xor     eax,eax
        rtl_write eax
        rtl_reg 0xb4
        mov     r9d,1000
.wait:
        rtl_read eax
        xor     eax,r11d
        js      .ready                 ; completion changes the high bit
        mov     ecx,120
        call    pit_poll_delay
        jc      .out
        dec     r9d
        jnz     .wait
        stc
        jmp     .out
.ready:
        clc
.out:
        lea     rsp,[rsp+40]
        ret

rtl_pcie_carrier:
        rtl_reg 0x6c
        rtl_read al
        test    al,2
        setz    cl
        jmp     net_set_carrier

rtl_pcie_pump:
        sub     rsp,40
        call    rtl_pcie_carrier
        add     rsp,40
        jmp     rtl_desc_pump

rtl_pcie_signatures:
        ; 8168E+ family
        dd 0x7cf00000, 0x50200000, 51, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x50100000, 50, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x50000000, 49, RTL_PCIE_GIGABIT

        ; 8168H family
        dd 0x7cf00000, 0x54100000, 46, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x54000000, 45, RTL_PCIE_GIGABIT

        ; 8168G family
        dd 0x7cf00000, 0x5c800000, 44, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x50900000, 42, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x4c100000, 41, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x4c000000, 40, RTL_PCIE_GIGABIT

        ; 8168F family
        dd 0x7c800000, 0x48800000, 38, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x48100000, 36, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x48000000, 35, RTL_PCIE_GIGABIT

        ; 8168E family
        dd 0x7c800000, 0x2c800000, 34, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x2c200000, 33, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x2c100000, 32, RTL_PCIE_GIGABIT
        dd 0x7c800000, 0x2c000000, 33, RTL_PCIE_GIGABIT

        ; 8168D family
        dd 0x7cf00000, 0x28300000, 26, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x28100000, 25, RTL_PCIE_GIGABIT
        dd 0x7c800000, 0x28000000, 26, RTL_PCIE_GIGABIT

        ; 8168D+ family
        dd 0x7cf00000, 0x28800000, 27, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x28a00000, 28, RTL_PCIE_GIGABIT

        ; 8168C family
        dd 0x7cf00000, 0x3cb00000, 24, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x3c900000, 23, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x3c800000, 18, RTL_PCIE_GIGABIT
        dd 0x7c800000, 0x3c800000, 24, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x3c000000, 19, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x3c200000, 20, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x3c300000, 21, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x3c400000, 22, RTL_PCIE_GIGABIT
        dd 0x7c800000, 0x3c000000, 22, RTL_PCIE_GIGABIT

        ; 8168B family
        dd 0x7cf00000, 0x38000000, 12, RTL_PCIE_GIGABIT
        dd 0x7cf00000, 0x38500000, 17, RTL_PCIE_FAST
        dd 0x7c800000, 0x38000000, 17, RTL_PCIE_FAST
        dd 0x7c800000, 0x30000000, 11, RTL_PCIE_GIGABIT

        ; 8101 family
        dd 0x7cf00000, 0x44900000, 39, RTL_PCIE_FAST
        dd 0x7c800000, 0x44800000, 39, RTL_PCIE_FAST
        dd 0x7c800000, 0x44000000, 37, RTL_PCIE_FAST
        dd 0x7cf00000, 0x40b00000, 30, RTL_PCIE_FAST
        dd 0x7cf00000, 0x40a00000, 30, RTL_PCIE_FAST
        dd 0x7cf00000, 0x40900000, 29, RTL_PCIE_FAST
        dd 0x7c800000, 0x40800000, 30, RTL_PCIE_FAST
        dd 0x7cf00000, 0x34a00000,  9, RTL_PCIE_FAST
        dd 0x7cf00000, 0x24a00000,  9, RTL_PCIE_FAST
        dd 0x7cf00000, 0x34900000,  8, RTL_PCIE_FAST
        dd 0x7cf00000, 0x24900000,  8, RTL_PCIE_FAST
        dd 0x7cf00000, 0x34800000,  7, RTL_PCIE_FAST
        dd 0x7cf00000, 0x24800000,  7, RTL_PCIE_FAST
        dd 0x7cf00000, 0x34000000, 13, RTL_PCIE_FAST
        dd 0x7cf00000, 0x34300000, 10, RTL_PCIE_FAST
        dd 0x7cf00000, 0x34200000, 16, RTL_PCIE_GIGABIT
        dd 0x7c800000, 0x34800000,  9, RTL_PCIE_FAST
        dd 0x7c800000, 0x24800000,  9, RTL_PCIE_FAST
        dd 0x7c800000, 0x34000000, 16, RTL_PCIE_GIGABIT
        dd 0xfc800000, 0x38800000, 15, RTL_PCIE_FAST
        dd 0xfc800000, 0x30800000, 14, RTL_PCIE_FAST
rtl_pcie_signatures_end:
