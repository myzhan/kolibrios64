; Emulate only the PCH-specific flash and PHY pages. The Ethernet engines,
; BAR0 address, station filter and guest RAM transfers are still QEMU's.
align 4
fixture_i219_regs dd 0, 0x4000, 0, 0, 0
fixture_i219_retry db 0
fixture_i219_mode db 0
fixture_i219_gap dw 0xc023
fixture_i219_bank:
        dw 0x5452, 0x1200, 0x5734
        db 0x26-($-fixture_i219_bank) dup 0
        dw 0x8000
        db 0x7e-($-fixture_i219_bank) dup 0
        dw (0xbaba - 0x8000 - 0x5452 - 0x1200 - 0x5734) and 0xffff
        db 0x100-($-fixture_i219_bank) dup 0
        dw I218_PORT_BANK, 31, 0x0055, 20, 0x0020, 21

fixture_i219_cycle:
        cmp     dword [r14 + I218_FLASH_STS], 0x03010000
        jne     .bad
        mov     edx, [r14 + I218_FLASH_ADDR]
        test    edx, 3
        jnz     .bad
        cmp     edx, 0x24
        je      .empty
        sub     edx, 0x1000
        cmp     edx, 0x108
        ja      .bad
        cmp     byte [fixture_i219_retry], 0
        jne     .read
        inc     byte [fixture_i219_retry]
        mov     dword [r14 + I218_FLASH_STS], 0x4003
        ret
.read:
        lea     rax, [fixture_i219_bank]
        mov     eax, [rax + rdx]
        jmp     .done
.empty:
        xor     eax, eax
.done:
        mov     [r14 + I218_FLASH_DATA], eax
        mov     dword [r14 + I218_FLASH_STS], 0x4001
        ret
.bad:
        mov     dword [r14 + I218_FLASH_STS], 0x4005
        ret

fixture_i219_modes:
        sub     rsp, 40
        mov     byte [fixture_i219_mode], 0x83 ; gigabit full duplex
        call    i219_update_link
        cmp     word [fixture_i219_gap], 0xc063
        jne     .bad
        cmp     byte [rdi + 0x410], 8
        jne     .bad
        mov     byte [fixture_i219_mode], 0x43 ; 100 full duplex
        mov     qword [intel_phy_due], 0
        call    i219_update_link
        cmp     word [fixture_i219_gap], 0xc023
        jne     .bad
        cmp     byte [rdi + 0x410], 12
        jne     .bad
        mov     byte [fixture_i219_mode], 2 ; 10 half duplex
        mov     qword [intel_phy_due], 0
        call    i219_update_link
        cmp     byte [rdi + 0x410], 255
        jne     .bad
        mov     byte [fixture_i219_mode], 1 ; link down
        call    i219_update_link
        cmp     byte [i219_link_mode], 0
        jne     .bad
        cmp     word [fixture_i218_page], 0
        jne     .bad
        mov     byte [fixture_i219_mode], 0
        clc
        jmp     .out
.bad:
        stc
.out:
        lea     rsp, [rsp + 40]
        ret
