; Two 4 KiB banks beginning at linear address 0x2000. Both have the
; valid signature. Only bank 1 has a correct checksum and board table.
fixture_i218_flash_regs:
        dd 0x00030002
        dw 0x4000, 0
        dd 0, 0, 0
fixture_i218_flash_retry db 0

fixture_i218_flash_cycle:
        cmp     word [r14 + I218_FLASH_CTL], 0x0101
        jne     .access_error
        cmp     word [r14 + I218_FLASH_STS], 7
        jne     .access_error
        mov     edx, [r14 + I218_FLASH_ADDR]
        cmp     edx, 0x2000
        jb      .access_error
        cmp     edx, 0x4000
        jae     .access_error
        test    edx, 1
        jnz     .access_error
        xor     eax, eax
        cmp     edx, 0x2026
        je      .signature
        cmp     edx, 0x2080
        jb      .done                 ; bank zero has a bad checksum
        cmp     edx, 0x3000
        jb      .access_error
        cmp     edx, 0x3026
        je      .signature
        cmp     edx, 0x307e
        je      .checksum
        cmp     edx, 0x3006
        jb      .mac
        cmp     edx, 0x3080
        jb      .done
        cmp     edx, 0x3100
        jb      .access_error
        cmp     edx, 0x310c
        jae     .access_error
        sub     edx, 0x3100
        lea     rax, [fixture_i218_table]
        movzx   eax, word [rax + rdx]
        jmp     .done
.mac:
        cmp     byte [fixture_i218_flash_retry], 0
        jne     .load_mac
        inc     byte [fixture_i218_flash_retry]
        mov     word [r14 + I218_FLASH_STS], 0x4003 ; retryable cycle error
        ret
.load_mac:
        sub     edx, 0x3000
        lea     rax, [fixture_i218_station]
        movzx   eax, word [rax + rdx]
        jmp     .done
.signature:
        mov     eax, 0x8000
        jmp     .done
.checksum:
        mov     eax, (0xbaba - 0x8000 - 0x5452 - 0x1200 - 0x5734) and 0xffff
.done:
        mov     [r14 + I218_FLASH_DATA], eax
        mov     word [r14 + I218_FLASH_STS], 0x4001
        ret
.access_error:
        mov     word [r14 + I218_FLASH_STS], 0x4005
        ret

fixture_i218_station dw 0x5452, 0x1200, 0x5734
fixture_i218_table dw I218_PORT_BANK, 31, 0x0055, 20, 0x0020, 21
