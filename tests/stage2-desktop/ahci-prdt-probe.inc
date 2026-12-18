; Private QEMU images carry 137 sectors of test space after the FAT32 volume.
; Require a marker from that space before issuing a write. Check both a
; failed PMM reservation and normal two-command, scatter/gather transfers.
ahci_fixture_prdt:
        blk_enter
        mov     rbp,[ata_capacity]
        sub     rbp,137
        jc      .fail
        mov     byte [ahci_fixture_batch],1
        call    .read
        test    eax,eax
        jnz     .fail
        cmp     dword [ahci_fixture_calls],18   ; 17 full pages and a sector
        jne     .fail
        cmp     dword [ahci_fixture_data],'KPRD'
        jne     .fail
        lea     rdi,[ahci_fixture_data]
        mov     ecx,137*128
        mov     eax,0x31415926
.fill:
        stosd
        add     eax,0x1789ab
        loop    .fill
        mov     byte [ahci_fixture_batch],2
        mov     dword [ahci_fixture_calls],0
        mov     rcx,rbp
        lea     rdx,[ahci_fixture_data]
        mov     r8d,137
        call    ahci_write
        test    eax,eax
        jnz     .fail
        cmp     dword [ahci_fixture_calls],2
        jne     .fail
        lea     rdi,[ahci_fixture_data]
        mov     ecx,137*128
        xor     eax,eax
        rep stosd
        call    .read
        test    eax,eax
        jnz     .fail
        cmp     dword [ahci_fixture_calls],4
        jne     .fail
        cmp     dword [ahci_fixture_multi],4
        jne     .fail
        lea     rsi,[ahci_fixture_data]
        mov     ecx,137*128
        mov     edx,0x31415926
.verify:
        lodsd
        cmp     eax,edx
        jne     .fail
        add     edx,0x1789ab
        loop    .verify
        lea     rsi,[.marker]
        call    com1_puts
        xor     eax,eax
        jmp     .out
.fail:
        mov     eax,BLK_EIO
.out:
        mov     byte [ahci_fixture_batch],0
        mov     dword [ahci_fixture_calls],0
        mov     dword [ahci_fixture_multi],0
        blk_leave
        ret
.read:
        mov     rcx,rbp
        lea     rdx,[ahci_fixture_data]
        mov     r8d,137
        jmp     ahci_read
.marker db 'K64-AHCI-PRDT-OK',13,10,0
