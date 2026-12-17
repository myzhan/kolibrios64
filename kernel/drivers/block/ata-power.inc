; Fixed non-data commands only. The caller has selected a live ATA disk.
ATA_CHECK_POWER = 0xe5
ATA_STANDBY_NOW = 0xe0
ATA_IDLE_NOW = 0xe1
ATA_CACHE_FLUSH = 0xe7

; ECX = 0 query, 1 standby, 2 idle.
; Return raw Sector Count for CHECK POWER MODE, zero for a completed
; transition. Never infer the current state from an earlier command.
ata_power:
        blk_enter
        lea     rdi,[ata_pio_power]
        cmp     qword [blk_backend],ata_read
        je      .transport
        lea     rdi,[ata_ahci_power]
.transport:
        test    ecx,ecx
        je      .query
        cmp     byte [blk_readonly],0
        jne     .denied
        cmp     ecx,2
        je      .idle
        cmp     byte [ata_flush],0
        jne     .flush
        ; Do not spin down a drive with volatile write caching and no
        ; advertised flush operation.
        test    word [ata_ident+85*2],1 shl 5
        jnz     .unsupported
        jmp     .standby
.flush:
        mov     eax,ATA_CACHE_FLUSH
        call    rdi
        test    eax,eax
        jnz     .out
.standby:
        mov     eax,ATA_STANDBY_NOW
        jmp     .send
.idle:
        mov     eax,ATA_IDLE_NOW
        jmp     .send
.query:
        mov     eax,ATA_CHECK_POWER
.send:
        mov     ebx,eax
        call    rdi
        test    eax,eax
        js      .out
        cmp     ebx,ATA_STANDBY_NOW
        je      .spinup
        cmp     ebx,ATA_CHECK_POWER
        jne     .out
        test    eax,eax
        jnz     .out
.spinup:
        ; The first media access may need a full spindle start.
        mov     byte [ata_spinup],1
        jmp     .out
.denied:
        mov     eax,BLK_EPERM
        jmp     .out
.unsupported:
        mov     eax,BLK_ENOTSUP
.out:
        blk_leave
        ret

ata_pio_power:
        blk_enter
        mov     ebx,eax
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
        xor     eax,eax
        mov     ecx,5
.clear:
        out     dx,al
        inc     dx
        loop    .clear
        inc     dx
        mov     al,bl
        out     dx,al
        call    ata_delay
        call    ata_wait_flush
        test    eax,eax
        jnz     .out
        cmp     bl,ATA_CHECK_POWER
        jne     .out
        mov     dx,[ata_io]
        add     dx,2
        in      al,dx
.out:
        blk_leave
        ret

ata_ahci_power:
        blk_enter
        mov     ebx,eax
        call    ahci_medium
        cmp     byte [rax+AHCI_DEVICE_LIVE],0
        je      .absent
        mov     rsi,rdx
        mov     byte [rsi+AHCI_DMA_RECEIVED+0x40],0
        mov     eax,ebx
        xor     ecx,ecx
        xor     r8d,r8d
        xor     r9d,r9d
        call    ahci_issue
        test    eax,eax
        jnz     .out
        cmp     bl,ATA_CHECK_POWER
        jne     .out
        ; D2H Register FIS offset 12 holds the returned Sector Count.
        cmp     byte [rsi+AHCI_DMA_RECEIVED+0x40],0x34
        jne     .error
        movzx   eax,byte [rsi+AHCI_DMA_RECEIVED+0x4c]
        jmp     .out
.error:
        mov     eax,BLK_EIO
        jmp     .out
.absent:
        mov     eax,BLK_ENOTREADY
.out:
        blk_leave
        ret
