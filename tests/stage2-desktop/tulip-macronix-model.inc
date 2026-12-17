; Only the chip-specific registers and the PHY are synthetic. QEMU still owns DMA.
tulip_fixture_mx_mii_ready:
        cmp     byte [tulip_phy],5
        jne     .out
        cmp     word [fixture_bmcr],0x1200
        jne     .out
        cmp     word [fixture_advert],0x0141
        jne     .out
        tulip_read 6
        and     eax,TULIP_MX_MODE_100 or TULIP_FULL_DUPLEX or TULIP_TX_AT_10
        cmp     eax,TULIP_MX_MODE_100 or TULIP_FULL_DUPLEX
        jne     .out
        mov     byte [fixture_mx_ready],1
.out:
        ret

tulip_fixture_mx_trigger:
        inc     byte [fixture_mx_cycles]
        tulip_read 6
        cmp     eax,TULIP_MX_MODE_NWAY or TULIP_ENGINES
        jne     tulip_fixture_mx_fault
        tulip_read 13
        test    eax,1
        jz      tulip_fixture_mx_fault
        tulip_read 14
        cmp     eax,0x3ffff
        jne     tulip_fixture_mx_fault
        ret

tulip_fixture_mx_status:
        cmp     byte [fixture_mx_cycles],1
        jne     .legacy
        cmp     byte [tulip_link_mask],0
        jne     .lose_link
        mov     eax,0x01e1d004       ; a partner with all four abilities
        ret
.lose_link:
        cmp     byte [tulip_link_mask],TULIP_MX_FAIL_100
        jne     tulip_fixture_mx_fault
        tulip_read 6
        cmp     eax,TULIP_MX_MODE_100 or TULIP_FULL_DUPLEX or TULIP_ENGINES
        jne     tulip_fixture_mx_fault
        cmp     byte [net_carrier_down],0
        jne     tulip_fixture_mx_fault
        mov     eax,6
        ret
.legacy:
        cmp     byte [fixture_mx_cycles],2
        jne     tulip_fixture_mx_fault
        cmp     byte [tulip_link_mask],0
        jne     .check_legacy
        cmp     byte [net_carrier_down],1
        jne     tulip_fixture_mx_fault
        mov     eax,0x5002           ; legacy 10BASE-T with no partner codeword
        ret
.check_legacy:
        cmp     byte [tulip_link_mask],TULIP_MX_FAIL_10
        jne     tulip_fixture_mx_fault
        tulip_read 6
        cmp     eax,TULIP_MX_MODE_10 or TULIP_ENGINES
        jne     tulip_fixture_mx_fault
        mov     byte [fixture_mx_ready],1
        mov     eax,2
        ret

tulip_fixture_mx_fault:
        mov     byte [fixture_mx_fault],1
        mov     eax,6
        ret
