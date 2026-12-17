; Separate PNIC EEPROM and MDIO commands. The modeled PHY sits at address 7.
pnic_fixture_write:
        push    rcx
        push    rdx
        sub     dx,[net_iobase]
        cmp     dx,0x98
        je      .eeprom
        cmp     dx,0xa0
        je      .mii
        cmp     eax,0x0001b078
        je      .pulse
        cmp     eax,0x0201b078
        je      .start
        cmp     eax,0x0201f078
        je      .restart
        cmp     eax,0x0001f868
        jne     .fault
        cmp     byte [pnic_fixture_cycles],1
        jne     .fault
        mov     byte [pnic_fixture_hundred],1
        jmp     .done
.eeprom:
        sub     eax,0x600
        cmp     al,2
        ja      .fault
        mov     [pnic_fixture_word],al
        mov     byte [pnic_fixture_eeprom_busy],2
        jmp     .done
.mii:
        mov     byte [pnic_fixture_mii_busy],3
        mov     [pnic_fixture_mii_cmd],eax
        mov     ecx,eax
        shr     ecx,23
        and     ecx,31
        cmp     ecx,7
        jne     .done
        test    eax,0x10000000
        jz      .done
        mov     ecx,eax
        shr     ecx,18
        and     ecx,31
        cmp     ecx,4
        je      .advert
        test    ecx,ecx
        jnz     .fault
        mov     [pnic_fixture_bmcr],ax
        jmp     .done
.advert:
        mov     [pnic_fixture_advert],ax
        jmp     .done
.pulse:
        mov     byte [pnic_fixture_pulse],1
        jmp     .done
.start:
        cmp     byte [pnic_fixture_pulse],1
        jne     .fault
        mov     byte [pnic_fixture_pulse],0
        cmp     byte [pnic_fixture_cycles],0
        jne     .fault
        mov     byte [pnic_fixture_cycles],1
        jmp     .done
.restart:
        cmp     byte [pnic_fixture_hundred],1
        jne     .fault
        cmp     byte [pnic_fixture_cycles],1
        jne     .fault
        mov     byte [pnic_fixture_cycles],2
        jmp     .done
.fault:
        mov     byte [pnic_fixture_fault],1
.done:
        pop     rdx
        pop     rcx
        ret

pnic_fixture_eeprom:
        cmp     byte [pnic_fixture_eeprom_busy],0
        je      .complete
        dec     byte [pnic_fixture_eeprom_busy]
        mov     eax,0x80000000
        ret
.complete:
        movzx   eax,byte [pnic_fixture_word]
        movzx   eax,word [pnic_fixture_mac+rax*2]
        ret
pnic_fixture_mac dw 0x5452,0x1200,0x5634

pnic_fixture_mii:
        cmp     byte [pnic_fixture_mii_busy],0
        je      .complete
        dec     byte [pnic_fixture_mii_busy]
        mov     eax,0x80000000
        ret
.complete:
if PNIC_FIXTURE_EXTERNAL
        mov     eax,[pnic_fixture_mii_cmd]
        mov     r10d,eax
        shr     r10d,23
        and     r10d,31
        cmp     r10d,7
        jne     .missing
        shr     eax,18
        and     eax,31
        cmp     eax,1
        je      .status
        cmp     eax,4
        je      .advert
        cmp     eax,5
        je      .partner
        test    eax,eax
        jne     .missing
        movzx   eax,word [pnic_fixture_bmcr]
        ret
.status:
        mov     eax,0x782d
        ret
.advert:
        movzx   eax,word [pnic_fixture_advert]
        ret
.partner:
        mov     eax,0x0101
        ret
end if
.missing:
        mov     eax,0xffff
        ret

pnic_fixture_nway:
        cmp     byte [pnic_fixture_cycles],2
        je      .ten
        cmp     byte [pnic_fixture_hundred],0
        jne     .remote_fault
        mov     eax,PNIC_100_FULL or PNIC_100_HALF
        ret
.remote_fault:
        mov     eax,PNIC_NWAY_FAULT
        ret
.ten:
        mov     eax,PNIC_10_FULL or PNIC_10_HALF
        ret

pnic_fixture_ready:
        cmp     byte [pnic_fixture_fault],0
        jne     .pending
if PNIC_FIXTURE_EXTERNAL
        cmp     byte [tulip_phy],7
        jne     .pending
        cmp     word [pnic_fixture_bmcr],0x1200
        jne     .pending
        cmp     word [pnic_fixture_advert],0x01e1
        jne     .pending
        tulip_read 6
        and     eax,not TULIP_ENGINES
        cmp     eax,0x810c0200
else
        cmp     byte [pnic_fixture_cycles],2
        jne     .pending
        cmp     byte [pnic_nway_mode],2
        jne     .pending
        tulip_read 6
        and     eax,not TULIP_ENGINES
        cmp     eax,PNIC_MODE_10 or TULIP_FULL_DUPLEX
end if
        jne     .pending
        cmp     byte [pnic_fixture_rx_checked],1
        je      .ready
        call    pnic_fixture_rx_check
        jc      .pending
        mov     byte [pnic_fixture_rx_checked],1
.ready:
        clc
        ret
.pending:
        stc
        ret

; Verify an orphan and a corrupted multi-buffer transfer are discarded.
; Then salvage a valid frame whose FCS has trailing zero padding.
pnic_fixture_rx_check:
        app_enter
        mov     r12,[net_rx_packets]
        mov     ecx,PNIC_FIXTURE_LAST
        lea     rsi,[fixture_pnic_tail]
        call    tulip_pnic_rx_fragment
        mov     ecx,0x200
        lea     rsi,[fixture_pnic_head]
        call    tulip_pnic_rx_fragment
        mov     ecx,PNIC_FIXTURE_LAST
        lea     rsi,[fixture_pnic_bad_tail]
        call    tulip_pnic_rx_fragment
        cmp     r12,[net_rx_packets]
        jne     .bad
        mov     ecx,0x200
        lea     rsi,[fixture_pnic_head]
        call    tulip_pnic_rx_fragment
        mov     ecx,PNIC_FIXTURE_LAST
        lea     rsi,[fixture_pnic_tail]
        call    tulip_pnic_rx_fragment
        inc     r12
        cmp     r12,[net_rx_packets]
        jne     .bad
        cmp     byte [pnic_rx_parts],0
        jne     .bad
        clc
        jmp     .out
.bad:
        mov     byte [pnic_fixture_fault],1
        stc
.out:
        app_leave
        ret
