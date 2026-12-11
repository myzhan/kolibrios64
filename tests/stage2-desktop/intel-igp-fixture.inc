; Provide IGP PHY registers on top of the QEMU e1000 MAC. Its EEPROM
; autoload and DMA remain active, as do the standard PHY advertisement regs.
fixture_igp_mdic:
        mov     edx, eax
        shr     edx, 16
        and     edx, 31
        cmp     edx, 15
        ja      .paged
        bt      eax, 27
        jnc     .standard_write
        cmp     edx, 2
        je      .id_high
        cmp     edx, 3
        je      .id_low
        jmp     fixture_mac_mdic
.standard_write:
        cmp     edx, 4
        jne     fixture_mac_mdic
        mov     cl, 3                   ; TX restored and port control configured
        test    r13d, INTEL_COPPER_IGP_REV2
        jz      .early
        or      cl, 4                   ; newer PHY must also clear D3 flex speed
        jmp     .verify
.early:
        test    r13d, INTEL_COPPER_82547
        jz      .verify
        or      cl, 8                   ; 82547EI enables software fuse trim
.verify:
        cmp     [fixture_igp_config], cl
        jne     .bad
        jmp     fixture_mac_mdic
.id_high:
        mov     eax, 0x02a8
        clc
        ret
.id_low:
        mov     eax, 0x0381
        clc
        ret
.paged:
        cmp     edx, 31
        je      .select
        movzx   ecx, word [fixture_igp_page]
        mov     r8d, ecx
        and     r8d, 31
        cmp     edx, r8d
        jne     .bad
        cmp     ecx, 0x2f5b
        je      .transmitter
        cmp     ecx, 0x12
        je      .port_control
        cmp     ecx, 0x14
        je      .gmii_fifo
        cmp     ecx, 0x20d1
        je      .spare_fuse
        cmp     ecx, 0x20d0
        je      .fuse_status
        cmp     ecx, 0x20dc
        je      .fuse_trim
        cmp     ecx, 0x20de
        je      .fuse_bypass
        bt      eax, 26
        jnc     .bad
        test    r13d, INTEL_COPPER_IGP_REV2
        jnz     .rev2
        cmp     byte [fixture_igp_writes], 0
        jne     .early_next
        cmp     ecx, 0x1f95
        jne     .bad
        cmp     ax, 1
        jne     .bad
.early_next:
        cmp     byte [fixture_igp_writes], 8
        jne     .record
        cmp     ecx, 0x2010
        jne     .bad
        cmp     ax, 8
        jne     .bad
        jmp     .record
.rev2:
        cmp     ecx, 0x1f73
        jne     .bad
        cmp     ax, 0x99
        jne     .bad
.record:
        inc     byte [fixture_igp_writes]
        jmp     .success
.select:
        bt      eax, 26
        jnc     .bad
        mov     [fixture_igp_page], ax
        jmp     .success
.transmitter:
        bt      eax, 27
        jc      .tx_read
        cmp     ax, 3
        je      .tx_write
        cmp     ax, 0x4100
        jne     .bad
        mov     dl, 9
        test    r13d, INTEL_COPPER_IGP_REV2
        jz      .count
        mov     dl, 1
.count:
        cmp     [fixture_igp_writes], dl
        jne     .bad
        cmp     word [fixture_igp_tx], 3
        jne     .bad
        or      byte [fixture_igp_config], 1
.tx_write:
        mov     [fixture_igp_tx], ax
        jmp     .success
.tx_read:
        movzx   eax, word [fixture_igp_tx]
        clc
        ret
.port_control:
        bt      eax, 27
        jc      .control_read
        mov     edx, 0x0004
        test    r13d, INTEL_COPPER_IGP_REV2
        jz      .check_mdi
        or      edx, 0x1000
.check_mdi:
        cmp     ax, dx
        jne     .bad
        or      byte [fixture_igp_config], 2
        jmp     .success
.control_read:
        mov     eax, 0x3004
        clc
        ret
.gmii_fifo:
        bt      eax, 27
        jc      .fifo_read
        cmp     ax, 0x20
        jne     .bad
        or      byte [fixture_igp_config], 4
        jmp     .success
.fifo_read:
        mov     eax, 0x30
        clc
        ret
.spare_fuse:
        xor     eax, eax
        ret
.fuse_status:
        mov     eax, 0xa0d0
        clc
        ret
.fuse_trim:
        cmp     ax, 0xa040
        jne     .bad
        mov     byte [fixture_igp_trim], 1
        jmp     .success
.fuse_bypass:
        cmp     ax, 2
        jne     .bad
        cmp     byte [fixture_igp_trim], 1
        jne     .bad
        or      byte [fixture_igp_config], 8
.success:
        clc
        ret
.bad:
        stc
        ret

fixture_igp_page dw 0
fixture_igp_tx dw 0x4100
fixture_igp_writes db 0
fixture_igp_config db 0
fixture_igp_trim db 0
