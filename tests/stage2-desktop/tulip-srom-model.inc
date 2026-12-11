; Eight-address-bit serial ROM clock used by the Tulip fixtures.
tulip_fixture_clock_bit:
        movzx   r11d,byte [tulip_fixture_clock]
        inc     byte [tulip_fixture_clock]
        cmp     r11d,11
        jae     .data
        bt      eax,2                 ; DI
        ; Build the command MSB first. The dummy bit is driven low after
        ; the first three opcode bits and all eight address bits.
        setc    r8b
        shl     dword [tulip_fixture_command],1
        movzx   eax,r8b
        or      dword [tulip_fixture_command],eax
        xor     eax,eax
        cmp     r11d,10
        setb    al
        shl     eax,3
        ret
.data:
        movzx   eax,byte [tulip_fixture_command]
        cmp     eax,(tulip_fixture_srom.end-tulip_fixture_srom)/2
        jae     .zero
        movzx   eax,word [tulip_fixture_srom+rax*2]
        neg     r11d
        add     r11d,26
        bt      eax,r11d
        setc    al
        movzx   eax,al
        shl     eax,3
        ret
.zero:
        xor     eax,eax
        ret
