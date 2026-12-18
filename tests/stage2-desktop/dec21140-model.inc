; Single-port EEPROMs containing compact, MII and serial or SYM leaves.
; Each MII leaf selects the second responding PHY.
tulip_fixture_srom:
        db 20 dup 0
        db 0x52,0x54,0,0x12,0x34,0x56
        db 0,30,0,0
if TULIP_FIXTURE_FIXED = 1
        dw 4                       ; fixed 10BASE-T full duplex
        db 3
        db 0x88,4,3                ; competing SYM and MII records
        dw 0x0801,1,0x0071
        db 0x88,3,0,0,0
        dw 0x7800,0x01e1
        db 0x8c,2,0x44             ; explicit CSR13, CSR14 and CSR15 lows
        dw 0x1231,0x7fbd,0x0028,0x0804,0x0004
else if TULIP_FIXTURE_FIXED = 2
        dw 5                       ; fixed 100BASE-TX full duplex
        db 2
        db 0x88,4,5
        dw 0x0801,0x0001,0x00e3  ; CSR6 and active-low GEP pin 1
        db 0x86,5,2
        dw 0x0806,0x0002           ; shared reset executes before selecting SYM
        db 0
else if TULIP_FIXTURE_FIXED = 3
        dw 1                       ; BNC using the defaults from the 21143
        db 1
        db 0x86,2,1
        dw 0x0801,0
else if TULIP_FIXTURE_FIXED = 4
        dw 0x0800                   ; autosense with the built-in NWay PHY
        db 3
        db 0x86,2,0
        dw 0x0801,0
        db 0x88,4,3
        dw 0x0801,0,0x8061
        db 0x88,4,5
        dw 0x0801,0,0x8061
else if TULIP_FIXTURE_CSR15
        dw 0x0800
        db 1
        db 0x90,3,1,2
        dw 0x08a5,0x0c5a
        db 2
        dw 0x000a,0x0480
        dw 0x01e1,0x0141
else if TULIP_FIXTURE_MII
        dw 0x0800
        db 0x0f,1
        db 0x8c,1,1,2,0x08,0x0c,2,0,4
        dw 0x01e1,0x0141
        db 0                        ; serial ROM exposes complete 16-bit words
else
        dw 5                        ; fixed 100BASE-TX full duplex
        db 0x0f,2
        db 3,0x05,0x71,0
        db 5,0x0c,0x04,0
end if
.end:

dc21140_fixture_gpio:
        push    r11
        movzx   r11d,byte [fixture_gpio_step]
        cmp     r11d, (dc21140_fixture_steps.end-dc21140_fixture_steps)/4
        jae     .error
        cmp     eax,[dc21140_fixture_steps+r11*4]
        jne     .error
        inc     byte [fixture_gpio_step]
        pop     r11
        ret
.error:
        mov     byte [fixture_gpio_step],0xff
        pop     r11
        ret

dc21140_fixture_steps:
if TULIP_FIXTURE_FIXED = 1
        dd 0x08040028,0x00040028
else if TULIP_FIXTURE_FIXED = 2
        dd 0x08060000,0x00020000,0x08010008,0x00010008
else if TULIP_FIXTURE_FIXED = 3
        dd 0x08010006,0x00000006
else if TULIP_FIXTURE_CSR15
        dd 0x000a0000,0x04800000,0x08a50000,0x0c5a0000
else if TULIP_FIXTURE_MII
        dd 0x10f,0,4,8,0x0c
else
        dd 0x10f,0x0c
end if
.end:

if TULIP_FIXTURE_FIXED > 0 & TULIP_FIXTURE_FIXED < 4
tulip_fixture_fixed_registers:
        cmp     byte [fixture_gpio_step],(dc21140_fixture_steps.end-dc21140_fixture_steps)/4
        jne     .bad
        tulip_read 13
if TULIP_FIXTURE_FIXED = 1
        cmp     eax,0x1231
else if TULIP_FIXTURE_FIXED = 2
        cmp     eax,1
else
        cmp     eax,9
end if
        jne     .bad
        tulip_read 14
if TULIP_FIXTURE_FIXED = 1
        cmp     eax,0x7f3d
else if TULIP_FIXTURE_FIXED = 2
        test    eax,eax
else
        cmp     eax,0x0705
end if
        jne     .bad
        tulip_read 6
        and     eax,not TULIP_ENGINES
if TULIP_FIXTURE_FIXED = 1
        cmp     eax,0x82420200
else if TULIP_FIXTURE_FIXED = 2
        cmp     eax,0x83860200
else
        cmp     eax,0x82420000
end if
        jne     .bad
        clc
        ret
.bad:
        stc
        ret
end if

if TULIP_FIXTURE_FIXED = 4
; CSR6 must keep pass-all-multicast across negotiation and every restart.
TULIP_FIXTURE_PM = 1 shl 7
tulip_fixture_nway_start:
        inc     byte [fixture_nway_cycles]
        cmp     byte [fixture_nway_cycles],3
        ja      tulip_fixture_nway_bad
        tulip_read 6
        cmp     eax,0x82422002 or TULIP_FIXTURE_PM
        jne     tulip_fixture_nway_bad
        tulip_read 14
        cmp     eax,0x0003ffff        ; 10-half, 100-half and 100-full
        jne     tulip_fixture_nway_bad
        mov     byte [fixture_nway_samples],0
        ret

tulip_fixture_nway_status:
        cmp     byte [fixture_nway_fault],0
        jne     tulip_fixture_nway_bad
        inc     byte [fixture_nway_samples]
        cmp     byte [fixture_nway_cycles],3
        je      .detect              ; a forced 100BASE-TX peer sends no FLPs
        cmp     byte [fixture_nway_samples],1
        je      .detect
        cmp     byte [fixture_nway_cycles],1
        jne     .legacy
        mov     eax,0x01e1d000       ; common 100-full with a negotiable peer
        ret
.legacy:
        mov     eax,0x5002           ; legacy 10BASE-T after link loss
        ret
.detect:
        mov     eax,0x2006           ; arbitration has yet to complete
        ret

tulip_fixture_nway_link:
        cmp     byte [fixture_nway_fault],0
        jne     tulip_fixture_nway_bad
        tulip_read 6
        cmp     byte [fixture_nway_cycles],1
        jne     .legacy
        cmp     eax,0x83862202 or TULIP_FIXTURE_PM
        jne     tulip_fixture_nway_bad
        xor     eax,eax
        cmp     byte [fixture_nway_samples],2
        sete    al
        inc     byte [fixture_nway_samples]
        xor     al,1
        shl     eax,1               ; good 100 Mbps sample, then loss of link
        ret
.legacy:
        cmp     byte [fixture_nway_cycles],2
        jne     .forced_100
        cmp     eax,0x82422002 or TULIP_FIXTURE_PM
        jne     tulip_fixture_nway_bad
        xor     eax,eax
        cmp     byte [fixture_nway_samples],2
        sete    al
        inc     byte [fixture_nway_samples]
        xor     al,1
        shl     eax,2
        ret
.forced_100:
        cmp     eax,0x83862002 or TULIP_FIXTURE_PM
        jne     tulip_fixture_nway_bad
        mov     byte [fixture_nway_ready],1
        xor     eax,eax
        ret

tulip_fixture_nway_bad:
        mov     byte [fixture_nway_fault],1
        mov     byte [fixture_nway_ready],0
        mov     eax,6
        ret
end if

dc21140_fixture_clock:
        movzx   r11d,byte [fixture_mdio_step]
        inc     byte [fixture_mdio_step]
        cmp     r11d,32
        jb      .zero
        test    eax,TULIP_MII_INPUT
        jnz     .input
        bt      eax,17
        setc    r8b
        shl     dword [fixture_mdio_command],1
        movzx   eax,r8b
        or      [fixture_mdio_command],eax
        jmp     .zero
.input:
        cmp     r11d,64
        je      .last
        cmp     byte [fixture_gpio_step],(dc21140_fixture_steps.end-dc21140_fixture_steps)/4
        jne     .high
        mov     eax,[fixture_mdio_command]
        shr     eax,5
        and     eax,31
        cmp     eax,1
        je      .first_phy
        cmp     eax,5
        jne     .high
        cmp     r11d,46
        je      .high                 ; first turnaround bit stays floating
        cmp     r11d,47
        je      .zero                 ; second turnaround is the ACK
        mov     eax,[fixture_mdio_command]
        and     eax,31
        cmp     eax,1
        je      .linked_phy
        cmp     eax,4
        je      .advertised
        cmp     eax,5
        je      .partner
        test    eax,eax
        jnz     .zero
        movzx   eax,word [fixture_bmcr]
        jmp     .sample
.first_phy:
        cmp     r11d,46
        je      .high
        cmp     r11d,47
        je      .zero
        mov     eax,0x7809
        jmp     .sample
.linked_phy:
        mov     eax,0x7809
        cmp     word [fixture_bmcr],0x1200
        jne     .sample
        cmp     word [fixture_advert],0x0141
        jne     .sample
        or      eax,0x24
        jmp     .sample
.advertised:
        movzx   eax,word [fixture_advert]
        jmp     .sample
.partner:
        mov     eax,0x0101
.sample:
        neg     r11d
        add     r11d,63
        bt      eax,r11d
        setc    al
        movzx   eax,al
        shl     eax,19
        ret
.last:
        ; A write sends all 32 bits before releasing MDIO, while a read
        ; leaves only the 14-bit header in the command accumulator.
        mov     eax,[fixture_mdio_command]
        mov     r8d,eax
        and     r8d,not 0x007cffff
        cmp     r8d,0x52820000        ; Clause 22 write for PHY address 5
        jne     .zero
        mov     r8d,eax
        shr     r8d,18
        and     r8d,31
        test    r8d,r8d
        jnz     .advert_write
        mov     [fixture_bmcr],ax
        jmp     .zero
.advert_write:
        cmp     r8d,4
        jne     .zero
        mov     [fixture_advert],ax
.zero:
        xor     eax,eax
        ret
.high:
        mov     eax,TULIP_MII_DIN
        ret
