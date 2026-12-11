; SPDX-License-Identifier: GPL-2.0-only
; RTL8169S/SB/SC PHY register sequences from Linux r8169_phy_config.c.
; Copyright (c) 2002 ShuChen <shuchen@realtek.com.tw>
; Copyright (c) 2003 - 2007 Francois Romieu <romieu@fr.zoreil.com>

; ECX = PCI MAC revision 1–6. Return CF on an MDIO or reset timeout.
rtl8169_configure_phy:
        sub     rsp,40
        mov     r10d,ecx
        cmp     ecx,1
        jne     .paged
        rtl_reg 0x6c
        rtl_read al
        test    al,0x80                ; TBI fibre retains its existing SIA link
        jnz     .fibre
        rtl_reg 0x60
        jmp     .advertise
.paged:
        lea     r8,[rtl8169_phy_tables+rcx*8-16]
        mov     r8,[r8]
        rtl_reg 0x60
.register:
        mov     eax,[r8]
        test    eax,eax
        jz      .wait_reset
        add     r8,4
        call    rtl8169_phy_write
        jc      .restore_page
        jmp     .register
.wait_reset:
        cmp     r10d,3
        ja      .advertise
        mov     r9d,4096
.busy:
        xor     eax,eax                ; PHYAR read of BMCR on page zero
        call    rtl8169_phy_read
        jc      .out
        test    ax,0x8000
        jz      .advertise
        pause
        dec     r9d
        jnz     .busy
        stc
        jmp     .out
.advertise:
        mov     eax,0x80090300         ; CTRL1000, advertise full and half
        call    rtl8169_phy_write
        jc      .out
        mov     eax,0x80001200         ; BMCR, restart autonegotiation
        call    rtl8169_phy_write
        jmp     .out
.restore_page:
        mov     eax,0x801f0000
        call    rtl8169_phy_write
        stc
        jmp     .out
.fibre:
        clc
.out:
        lea     rsp,[rsp+40]
        ret

rtl8169_phy_read:
        rtl_write eax
        mov     ecx,65536
.wait:
        rtl_read eax
        test    eax,eax
        js      rtl8169_phy_ready
        pause
        loop    .wait
        stc
        ret

rtl8169_phy_write:
        rtl_write eax
        mov     ecx,65536
.wait:
        rtl_read eax
        test    eax,eax
        jns     rtl8169_phy_ready
        pause
        loop    .wait
        stc
        ret
rtl8169_phy_ready:
        clc
        ret

rtl8169_versions:
        dd 0x00000000,0x00800000,0x04000000,0x10000000,0x18000000,0x98000000
RTL8169_VERSION_COUNT = ($-rtl8169_versions)/4
rtl8169_phy_tables:
        dq rtl8169s_phy,rtl8169s_phy,rtl8169sb_phy,rtl8169scd_phy,rtl8169sce_phy

macro phy reg*, value*
        dd 0x80000000 or (reg shl 16) or value
end macro

rtl8169s_phy:
        phy 0x1f,0x0001
        phy 0x06,0x006e
        phy 0x08,0x0708
        phy 0x15,0x4000
        phy 0x18,0x65c7
        phy 0x1f,0x0001
        phy 0x03,0x00a1
        phy 0x02,0x0008
        phy 0x01,0x0120
        phy 0x00,0x1000
        phy 0x04,0x0800
        phy 0x04,0x0000
        phy 0x03,0xff41
        phy 0x02,0xdf60
        phy 0x01,0x0140
        phy 0x00,0x0077
        phy 0x04,0x7800
        phy 0x04,0x7000
        phy 0x03,0x802f
        phy 0x02,0x4f02
        phy 0x01,0x0409
        phy 0x00,0xf0f9
        phy 0x04,0x9800
        phy 0x04,0x9000
        phy 0x03,0xdf01
        phy 0x02,0xdf20
        phy 0x01,0xff95
        phy 0x00,0xba00
        phy 0x04,0xa800
        phy 0x04,0xa000
        phy 0x03,0xff41
        phy 0x02,0xdf20
        phy 0x01,0x0140
        phy 0x00,0x00bb
        phy 0x04,0xb800
        phy 0x04,0xb000
        phy 0x03,0xdf41
        phy 0x02,0xdc60
        phy 0x01,0x6340
        phy 0x00,0x007d
        phy 0x04,0xd800
        phy 0x04,0xd000
        phy 0x03,0xdf01
        phy 0x02,0xdf20
        phy 0x01,0x100a
        phy 0x00,0xa0ff
        phy 0x04,0xf800
        phy 0x04,0xf000
        phy 0x1f,0x0000
        phy 0x0b,0x0000
        phy 0x00,0x9200
        dd 0

rtl8169sb_phy:
        phy 0x1f,0x0002
        phy 0x01,0x90d0
        phy 0x1f,0x0000
        dd 0

macro rtl8169sc_phy_base
        phy 0x1f,0x0001
        phy 0x04,0x0000
        phy 0x03,0x00a1
        phy 0x02,0x0008
        phy 0x01,0x0120
        phy 0x00,0x1000
        phy 0x04,0x0800
        phy 0x04,0x9000
        phy 0x03,0x802f
        phy 0x02,0x4f02
        phy 0x01,0x0409
        phy 0x00,0xf099
        phy 0x04,0x9800
        phy 0x04,0xa000
        phy 0x03,0xdf01
        phy 0x02,0xdf20
        phy 0x01,0xff95
        phy 0x00,0xba00
        phy 0x04,0xa800
        phy 0x04,0xf000
        phy 0x03,0xdf01
        phy 0x02,0xdf20
        phy 0x01,0x101a
        phy 0x00,0xa0ff
        phy 0x04,0xf800
        phy 0x04,0x0000
        phy 0x1f,0x0000
end macro

rtl8169scd_phy:
        rtl8169sc_phy_base
        phy 0x1f,0x0001
        phy 0x10,0xf41b
        phy 0x14,0xfb54
        phy 0x18,0xf5c7
        phy 0x1f,0x0000
        phy 0x1f,0x0001
        phy 0x17,0x0cc0
        phy 0x1f,0x0000
        dd 0

rtl8169sce_phy:
        rtl8169sc_phy_base
        phy 0x1f,0x0001
        phy 0x0b,0x8480
        phy 0x1f,0x0000
        phy 0x1f,0x0001
        phy 0x18,0x67c7
        phy 0x04,0x2000
        phy 0x03,0x002f
        phy 0x02,0x4360
        phy 0x01,0x0109
        phy 0x00,0x3022
        phy 0x04,0x2800
        phy 0x1f,0x0000
        phy 0x1f,0x0001
        phy 0x17,0x0cc0
        phy 0x1f,0x0000
        dd 0

purge rtl8169sc_phy_base,phy
