; Decode the real pin writes, connecting the 82543 bit stream to the PHY
; on QEMU's later e1000. MMIO, NVM and DMA still run through QEMU.
fixture_mdio_sample:
        mov     r9d, I82543_MDIO       ; idle/pull-up
        cmp     byte [fixture_mdio_bad], 0
        jne     .out
        test    r15d, I82543_MDC_OUT
        jz      .bad
        test    r15d, I82543_MDIO_OUT
        jz      .input
        cmp     byte [fixture_mdio_input], 0
        jne     .bad
        bt      r15d, 20
        rcl     dword [fixture_mdio_bits], 1
        inc     byte [fixture_mdio_count]
        cmp     byte [fixture_mdio_count], 32
        je      .preamble
        cmp     byte [fixture_mdio_count], 64
        je      .write
.out:
        ret
.preamble:
        cmp     dword [fixture_mdio_bits], -1
        jne     .bad
        ret
.write:
        mov     eax, [fixture_mdio_bits]
        and     eax, 0xff830000
        cmp     eax, 0x50820000
        jne     .bad
        mov     eax, [fixture_mdio_bits]
        shr     eax, 18
        and     eax, 31
        cmp     eax, 16
        je      .crs
        cmp     eax, 20
        je      .clock
        shl     eax, 16
        mov     ax, word [fixture_mdio_bits]
        or      eax, 0x04200000
        call    i8254x_mdic
        jc      .bad
        jmp     .clear
.crs:
        test    word [fixture_mdio_bits], 0x0800
        jz      .bad
        or      byte [fixture_mdio_config], 1
        jmp     .clear
.clock:
        mov     ax, word [fixture_mdio_bits]
        and     ax, 0x0070
        cmp     ax, 0x0070
        jne     .bad
        or      byte [fixture_mdio_config], 2
.clear:
        mov     byte [fixture_mdio_count], 0
        mov     byte [fixture_mdio_input], 0
        ret
.input:
        cmp     byte [fixture_mdio_count], 46
        jne     .bad
        movzx   ecx, byte [fixture_mdio_input]
        inc     byte [fixture_mdio_input]
        test    ecx, ecx
        jz      .read_start
        cmp     ecx, 16
        ja      .clear
        mov     eax, 16
        sub     eax, ecx
        bt      [fixture_mdio_reply], eax
        jc      .out
        xor     r9d, r9d
        ret
.read_start:
        mov     eax, [fixture_mdio_bits]
        and     eax, 0x3fe0
        cmp     eax, 0x1820
        jne     .bad
        mov     eax, [fixture_mdio_bits]
        and     eax, 31
        cmp     eax, 3
        je      .phy_id
        cmp     eax, 17
        je      .link
        shl     eax, 16
        or      eax, 0x08200000
        call    i8254x_mdic
        jc      .bad
        jmp     .ack
.phy_id:
        mov     eax, 0x0c51
        jmp     .ack
.link:
        cmp     byte [fixture_mdio_config], 3
        jne     .bad
        xor     eax, eax
        test    dword [rdi + 8], 2
        jz      .ack
        mov     eax, 0xac00            ; 1000BASE-T full duplex, resolved
.ack:
        mov     [fixture_mdio_reply], eax
        xor     r9d, r9d
        ret
.bad:
        mov     byte [fixture_mdio_bad], 1
        mov     r9d, I82543_MDIO
        ret

fixture_mdio_bits dd 0
fixture_mdio_reply dd 0
fixture_mdio_count db 0
fixture_mdio_input db 0
fixture_mdio_config db 0
fixture_mdio_bad db 0
