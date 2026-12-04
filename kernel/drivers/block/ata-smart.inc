; Shared ATA SMART subcommands. Only the disk diagnostics service dispatches
; these leaves, never an arbitrary task-file supplied by a caller.
ATA_SMART = 0xb0
ATA_SMART_ATTRS = 0xd0
ATA_SMART_THRESHOLDS = 0xd1
ATA_SMART_ENABLE = 0xd8
ATA_SMART_DISABLE = 0xd9
ATA_SMART_STATUS = 0xda
ATA_SMART_SIGNATURE = 0xc24f
ATA_SMART_FAIL_SIGNATURE = 0x2cf4

; ECX feature, RDX 512-byte kernel buffer or zero for a non-data command.
; EAX block status. For RETURN STATUS, EDX is the returned cylinder pair.
ata_pio_smart:
        blk_enter
        mov     ebx,ecx
        mov     rdi,rdx
        mov     dx,[ata_io]
        add     dx,6
        mov     al,[ata_drive]
        or      al,0xa0
        out     dx,al
        call    ata_delay
        call    ata_wait_idle
        test    eax,eax
        jnz     .out
        mov     dx,[ata_io]
        inc     dx
        mov     al,bl
        out     dx,al
        inc     dx
        test    rdi,rdi
        setnz   al
        out     dx,al
        inc     dx
        xor     eax,eax
        out     dx,al
        inc     dx
        mov     al,ATA_SMART_SIGNATURE and 0xff
        out     dx,al
        inc     dx
        mov     al,ATA_SMART_SIGNATURE shr 8
        out     dx,al
        add     dx,2
        mov     al,ATA_SMART
        out     dx,al
        call    ata_delay
        test    rdi,rdi
        jz      .finish
        mov     ah,8
        call    ata_wait
        test    eax,eax
        jnz     .out
        mov     dx,[ata_io]
        mov     ecx,BLK_SECTOR_SIZE/2
        cld
        rep insw
        call    ata_delay
.finish:
        xor     ah,ah
        call    ata_wait
        test    eax,eax
        jnz     .out
        cmp     bl,ATA_SMART_STATUS
        jne     .out
        mov     dx,[ata_io]
        add     dx,4
        in      al,dx
        mov     ah,al
        inc     dx
        in      al,dx
        xchg    al,ah
        movzx   edx,ax
        xor     eax,eax
.out:
        blk_leave
        ret

; Same interface over the AHCI register FIS and per-medium bounce buffer.
ata_ahci_smart:
        blk_enter
        mov     r12d,ecx
        mov     r13,rdx
        call    ahci_medium
        cmp     byte [rax+AHCI_DEVICE_LIVE],0
        je      .unavailable
        mov     r14,rdx
        mov     eax,ATA_SMART
        mov     ecx,r12d
        xor     r8d,r8d
        test    r13,r13
        setnz   r8b
        xor     r9d,r9d
        call    ahci_issue
        test    eax,eax
        jnz     .out
        test    r13,r13
        jz      .registers
        lea     rsi,[r14+AHCI_DMA_BUFFER]
        mov     rdi,r13
        mov     ecx,BLK_SECTOR_SIZE/8
        cld
        rep movsq
        jmp     .out
.registers:
        cmp     r12d,ATA_SMART_STATUS
        jne     .out
        cmp     byte [r14+AHCI_DMA_RECEIVED+0x40],0x34
        jne     .no_status
        movzx   edx,word [r14+AHCI_DMA_RECEIVED+0x45]
        jmp     .out
.no_status:
        mov     eax,BLK_EIO
        jmp     .out
.unavailable:
        mov     eax,BLK_ENOTREADY
.out:
        blk_leave
        ret
