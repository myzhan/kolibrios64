; Emulate the PCH-specific MDIO addresses and change of PHY transport.
; The QEMU e1000e MAC still fetches its EEPROM and owns the rings and DMA.
fixture_i218_mdic:
        test    dword [rdi + I218_EXTCNF], I218_SWFLAG
        jz      .bad
        mov     edx, eax
        shr     edx, 16
        and     edx, 31                ; register index
        mov     r8d, eax
        shr     r8d, 21
        and     r8d, 31                ; PHY address
        cmp     r8d, 1
        je      .pch_bank
        cmp     r8d, 2
        jne     .bad
        cmp     edx, 2
        je      .id_high
        cmp     edx, 3
        je      .id_low
        cmp     edx, 15
        jbe     .proxy
        cmp     word [fixture_i218_page], 0
        jne     .bad
        cmp     edx, 22
        je      .crs
        cmp     edx, 18
        jne     .bad
        bt      eax, 27
        jc      .mdix_read
        cmp     ax, 0x4400
        jne     .bad
        or      byte [fixture_i218_config], 8
        jmp     .good
.mdix_read:
        mov     eax, 0x4200
        clc
        ret
.crs:
        bt      eax, 27
        jc      .zero
        cmp     ax, 0x8c00
        jne     .bad
        or      byte [fixture_i218_config], 4
        jmp     .good
.proxy:
        test    edx, edx
        jnz     .redirect
        bt      eax, 26
        jnc     .redirect
        mov     r8d, eax
        and     r8d, 0x1200
        cmp     r8d, 0x1200
        jne     .bad
        or      byte [fixture_i218_config], 16
.redirect:
        and     eax, not (31 shl 21)
        or      eax, 1 shl 21
        jmp     fixture_i218_mac_mdic
.id_high:
        cmp     byte [fixture_i218_recovered], 0
        jne     .identifier
        test    dword [rdi + 0x18], I218_FORCE_SMBUS
        jz      .bad
.identifier:
        mov     eax, 0x0154
        clc
        ret
.id_low:
        mov     eax, 0x00a2
        clc
        ret
.pch_bank:
        cmp     edx, 31
        je      .select
        cmp     word [fixture_i218_page], I218_PORT_BANK
        je      .port_bank
        cmp     word [fixture_i218_page], 0
        jne     .bad
        cmp     edx, 25
        jne     .bad
        bt      eax, 27
        jc      .oem_read
        cmp     ax, 0x0800
        jne     .bad
        or      byte [fixture_i218_config], 1
        jmp     .good
.oem_read:
        mov     eax, 0x0844
        clc
        ret
.port_bank:
        cmp     edx, 20
        je      .board_first
        cmp     edx, 21
        je      .board_second
        cmp     edx, 23
        je      .smbus
        cmp     edx, 17
        jne     .bad
        bt      eax, 27
        jc      .wake_read
        cmp     ax, 0x0100
        jne     .bad
        or      byte [fixture_i218_config], 2
        jmp     .good
.wake_read:
        mov     eax, 0x0110
        clc
        ret
.board_first:
        cmp     ax, 0x0055
        jne     .bad
        or      byte [fixture_i218_board], 1
        jmp     .good
.board_second:
        cmp     ax, 0x0020
        jne     .bad
        or      byte [fixture_i218_board], 2
        jmp     .good
.smbus:
        bt      eax, 27
        jc      .smbus_read
        cmp     ax, 0x0200
        jne     .bad
        mov     byte [fixture_i218_recovered], 1
        jmp     .bad                   ; bus changed before the response
.smbus_read:
        mov     eax, 0x0201
        clc
        ret
.select:
        bt      eax, 26
        jnc     .bad
        mov     [fixture_i218_page], ax
.good:
        clc
        ret
.zero:
        xor     eax, eax
        ret
.bad:
        stc
        ret

fixture_i218_page dw 0
fixture_i218_config db 0
fixture_i218_board db 0
fixture_i218_recovered db 1 - I218_TEST_SMBUS
