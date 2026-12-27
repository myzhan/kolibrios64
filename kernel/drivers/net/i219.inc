; Cannon Point I219-LM/V. The flash sequencer in BAR0 is accessible
; only with dword cycles. HSFCTL shares a dword with W1C status bits.
; R14 = mapped flash page, EDX = bank-checked byte offset, result in AX.
i219_flash_word:
        sub     rsp, 40
        mov     r11d, edx
        mov     r10d, 3
.retry:
        mov     r9d, 1000
.idle:
        mov     eax, [r14 + I218_FLASH_STS]
        test    eax, I218_FLASH_DESC_VALID
        jz      .bad
        test    eax, I218_FLASH_BUSY
        jz      .start
        mov     ecx, 1193
        call    pit_poll_delay
        jc      .out
        dec     r9d
        jnz     .idle
        jmp     .bad
.start:
        mov     dword [r14 + I218_FLASH_STS], 7
        mov     dword [r14 + I218_FLASH_STS], 0x03000000 ; read 4 bytes
        mov     eax, r11d
        and     eax, -4
        mov     [r14 + I218_FLASH_ADDR], eax
        mov     dword [r14 + I218_FLASH_STS], 0x03010000 ; GO
        mov     r9d, 100
.wait:
        mov     eax, [r14 + I218_FLASH_STS]
        test    eax, 4                 ; access denied
        jnz     .bad
        test    eax, 1
        jnz     .result
        mov     ecx, 1193
        call    pit_poll_delay
        jc      .out
        dec     r9d
        jnz     .wait
        jmp     .bad
.result:
        test    eax, 2
        jz      .data
        dec     r10d
        jnz     .retry
.bad:
        stc
        jmp     .out
.data:
        mov     eax, [r14 + I218_FLASH_DATA]
        test    r11b, 2
        jz      .word
        shr     eax, 16
.word:
        movzx   eax, ax
        clc
.out:
        lea     rsp, [rsp + 40]
        ret

; Polling calls this for each batch. Only touch the PHY at a link transition,
; and never take a management-owned PHY away from firmware.
i219_update_link:
        app_enter
        mov     rdi, I8254X_VA
        mov     ebx, [rdi + 8]
        and     ebx, 0xc3               ; STATUS speed, LU and FD
        test    bl, 2
        jnz     .up
        mov     byte [i219_link_mode], 0
        mov     qword [intel_phy_due], 0
        jmp     .out
.up:
        cmp     bl, [i219_link_mode]
        je      .out
        mov     rax, [irq_tick_count]
        cmp     rax, [intel_phy_due]
        jb      .out
        add     rax, IRQ_TICK_HZ
        mov     [intel_phy_due], rax
        or      dword [rdi + 0x24], 7   ; eight microsecond beacon
        mov     eax, [rdi + 0x410]
        and     eax, not 0x3ff
        mov     edx, 8                  ; 1000 or 100 half-duplex
        test    bl, 0x80
        jnz     .ipg
        mov     edx, 12                 ; 10/100 full-duplex
        test    bl, 1
        jnz     .ipg
        mov     edx, 8
        test    bl, 0x40
        jnz     .ipg
        mov     edx, 255                ; 10 half-duplex
.ipg:
        or      eax, edx
        mov     [rdi + 0x410], eax
        test    dword [rdi + I218_FWSM], I218_FW_VALID
        jz      .tune
        test    dword [rdi + I218_FWSM], I218_FW_RESET_ALLOWED
        jz      .remember
.tune:
        call    i218_acquire_phy
        jc      .out
        mov     edx, 0xc023
        test    bl, 0x80
        jz      .write
        mov     ecx, 776 * 32 + 20
        call    i218_phy_read
        jc      .release
        movzx   edx, ax
        and     eax, 0xffc
        cmp     eax, 0x18 shl 2        ; minimum gap for a gigabit link
        jae     .done
        and     edx, not 0xffc
        or      edx, 0x18 shl 2
.write:
        mov     ecx, 776 * 32 + 20
        call    i218_phy_write
        jc      .release
.done:
        mov     [i219_link_mode], bl
.release:
        mov     eax, 0x043f0000
        call    i8254x_mdic
        and     dword [rdi + I218_EXTCNF], not I218_SWFLAG
        mov     eax, [rdi + I218_EXTCNF]
        jmp     .out
.remember:
        mov     [i219_link_mode], bl
.out:
        app_leave
        ret
