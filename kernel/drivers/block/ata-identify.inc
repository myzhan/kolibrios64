; Decode the shared 256-word ATA IDENTIFY record. EAX = block status.
ata_decode_identify:
        test    word [ata_ident], 0x8000
        jnz     .bad
        test    word [ata_ident + 49*2], 1 shl 9
        jz      .bad
        mov     ax, word [ata_ident + 106*2]
        and     ax, 0xd000
        cmp     ax, 0x5000
        jne     .capacity
        cmp     dword [ata_ident + 117*2], 256
        jne     .bad                    ; block ABI has 512-byte logical sectors
.capacity:
        mov     byte [ata_spinup], 0
        mov     byte [ata_lba48], 0
        mov     byte [ata_flush], 0
        mov     eax, dword [ata_ident + 60*2]
        mov     dx, word [ata_ident + 83*2]
        mov     cx, dx
        and     cx, 0xc000
        cmp     cx, 0x4000
        jne     .short
        test    dx, 0x1000
        setnz   [ata_flush]
        test    dx, 0x0400
        jz      .short
        mov     rax, qword [ata_ident + 100*2]
        mov     rcx, 1 shl 48
        cmp     rax, rcx
        ja      .bad
        mov     byte [ata_lba48], 1
        jmp     .store
.short:
        cmp     eax, 1 shl 28
        ja      .bad
.store:
        test    rax, rax
        jz      .bad
        mov     [ata_capacity], rax
        xor     eax, eax
        jmp     .out
.bad:
        mov     eax, BLK_ENOENT
.out:
        ret
