; ATA task-file PIO for PCI IDE controllers. Port discovery follows the PCI
; programming interface per channel (compatibility or native mode).
; RCX = acceptance callback taking RDX -> sector zero. EDX enables ATAPI.
; Identify and inspect
; candidates read-only before publishing one as the active block device.
ata_find:
        blk_enter
        mov     rbp, rcx
        mov     [rsp + 32], edx
        mov     dword [rsp + 36],-1    ; IDE controller ordinal
        xor     r12d, r12d
.scan:
        mov     ecx, r12d
        call    pci_next_function
        test    eax, eax
        jz      .absent
        lea     r12d, [rdx + 1]
        mov     ebx, r8d
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        mov     r13d, eax
        shr     eax, 16
        cmp     eax, 0x0101
        jne     .scan
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        test    al, 1                   ; firmware assigned and enabled port I/O
        jz      .scan
        inc     dword [rsp + 36]
        shr     r13d, 8
        xor     r14d, r14d
.channel:
        test    r13b, 1
        jnz     .native
        mov     eax, 0x1f0
        mov     edx, 0x3f6
        test    r14d, r14d
        jz      .ports
        mov     eax, 0x170
        mov     edx, 0x376
        jmp     .ports
.native:
        lea     ecx, [rbx + r14 * 8 + 0x10]
        call    pci_cfg_read
        test    al, 1
        jz      .next_channel
        and     eax, -4
        jz      .next_channel
        cmp     eax, 0xfff8
        ja      .next_channel
        mov     esi, eax
        add     ecx, 4
        call    pci_cfg_read
        test    al, 1
        jz      .next_channel
        and     eax, -4
        jz      .next_channel
        cmp     eax, 0xfffc
        ja      .next_channel
        lea     edx, [rax + 2]
        mov     eax, esi
.ports:
        mov     [ata_io], ax
        mov     [ata_control], dx
        mov     word [ata_dma_port],0
        xor     r15d, r15d
.drive:
        mov     [ata_drive], r15b
        call    blk_ata_registered
        test    eax, eax
        jnz     .next_drive
        call    ata_identify
        test    eax, eax
        jnz     .packet
        xor     ecx, ecx
        lea     rdx, [ata_sector]
        mov     r8d, 1
        call    ata_read
        test    eax, eax
        jnz     .next_drive
        lea     rdx, [ata_sector]
        lea     r8, [ata_read]
        mov     r9, [ata_capacity]
        call    rbp
        test    eax, eax
        jnz     .found
        jmp     .next_drive
.packet:
        cmp     dword [rsp + 32], 0
        je      .next_drive
        mov     dx, [ata_io]
        add     dx, 4
        in      al, dx
        cmp     al, 0x14
        jne     .next_drive
        inc     dx
        in      al, dx
        cmp     al, 0xeb
        jne     .next_drive
        mov     ecx, ATAPI_IDENTIFY
        call    ata_identify_command
        test    eax, eax
        jnz     .next_drive
        lea     rcx, [atapi_pio_packet]
        call    atapi_setup
        test    eax, eax
        jz      .optical
.next_drive:
        add     r15d, 0x10
        cmp     r15d, 0x10
        jbe     .drive
.next_channel:
        shr     r13d, 2
        inc     r14d
        cmp     r14d, 2
        jb      .channel
        jmp     .scan
.found:
        mov     eax,[rsp+36]
        shl     eax,2
        lea     eax,[rax+r14*2]
        mov     edx,r15d
        shr     edx,4
        add     eax,edx
        mov     [ata_legacy_index],eax
        mov     [ata_pci], ebx
        mov     edx,r14d
        call    ata_dma_probe
        mov     rax, [ata_capacity]
        mov     [blk_capacity], rax
        mov     qword [blk_backend], ata_read
        mov     qword [blk_write_backend], ata_write
        mov     byte [blk_readonly], 0
        mov     qword [blk_ready], 1
        xor     eax, eax
        jmp     .out
.optical:
        mov     [ata_pci], ebx
        call    atapi_publish
        jmp     .out
.absent:
        mov     eax, BLK_ENOENT
.out:
        blk_leave
        ret

; Alternate status allows polling without acknowledging an IRQ. Four reads
; give the selected device time to drive the bus after a task-file change.
ata_delay:
        mov     dx, [ata_control]
        in      al, dx
        in      al, dx
        in      al, dx
        in      al, dx
        ret

; FLUSH CACHE may take longer than other ATA commands.
ata_wait_flush:
        xor     ecx,ecx
        ata_poll_begin 30, 200000
        jmp     ata_wait.poll

; AH is the expected DRQ bit (8 for data, zero for command completion).
ata_wait:
        mov     ch,ah
        ata_poll_begin 5, 200000
.poll:
        mov     dx,[ata_control]
        in      al, dx
        cmp     al, 0xff
        je      .bad
        test    al, al
        jz      .bad
        test    al, 0x80
        jnz     .busy
        test    al, 0x21                ; ERR or device fault
        jnz     .bad
        and     al, 8
        cmp     al,ch
        je      .ok
.busy:
        ata_poll_continue .poll
.bad:
        mov     eax, BLK_EIO
        ret
.ok:
        xor     eax, eax
        ret

ata_identify:
        mov     ecx, 0xec
ata_identify_command:
        blk_enter
        mov     ebx, ecx
        mov     dx, [ata_io]
        add     dx, 6
        mov     al, [ata_drive]
        or      al, 0xa0
        out     dx, al
        call    ata_delay
        test    al, al
        jz      .bad
        cmp     al, 0xff
        je      .bad
        mov     dx, [ata_control]
        mov     al, 2                   ; nIEN, all commands are polled
        out     dx, al
        mov     dx, [ata_io]
        add     dx, 2
        xor     eax, eax
        mov     ecx, 4
.clear:
        out     dx, al
        inc     dx
        loop    .clear
        inc     dx
        mov     al, bl
        out     dx, al
        call    ata_delay
        mov     ah, 8
        call    ata_wait
        test    eax, eax
        jnz     .bad
        mov     dx, [ata_io]
        lea     rdi, [ata_ident]
        mov     ecx, 256
        rep insw
        cmp     bl, ATAPI_IDENTIFY
        je      .out
        call    ata_decode_identify
        jmp     .out
.bad:
        mov     eax, BLK_ENOENT
.out:
        blk_leave
        ret

ata_read:
        xor     r9d, r9d
        jmp     ata_transfer
ata_write:
        mov     r9d, 1
ata_transfer:
        blk_enter
        mov     r12, rcx                ; current LBA
        mov     r13, rdx                ; caller's kernel buffer
        mov     r14, r8                 ; remaining sectors
        mov     r15d, r9d               ; write flag
        test    r13, r13
        jz      .fault
        test    r14, r14
        jz      .invalid
        mov     rax, r12
        add     rax, r14
        jc      .range
        cmp     rax, [ata_capacity]
        ja      .range
        cmp     word [ata_dma_port],0
        je      .batch
        call    ata_dma_transfer
        test    eax,eax
        jnz     .out
        jmp     .flush
; Match hd_drv.inc ide_read_write: preselect the task file once per
; batch. LBA28 encodes 256 as zero, EXT writes both count bytes.
.batch:
        mov     ebp,256
        cmp     byte [ata_lba48],0
        je      .limit
        mov     ebp,0x8000
.limit:
        cmp     r14,rbp
        cmovb   ebp,r14d
        mov     rbx,r12
        mov     esi,ebp
        call    ata_set_taskfile
        test    eax,eax
        jnz     .out
        mov     al, 0x20
        test    r15d, r15d
        jz      .opcode
        mov     al, 0x30
.opcode:
        cmp     byte [ata_lba48], 0
        je      .command
        add     al, 4                   ; READ/WRITE SECTORS EXT
.command:
        out     dx, al
.sector:
        ; READ/WRITE SECTORS asserts DRQ separately for each sector.
        call    ata_delay
        mov     ch,8
        ata_media_poll 5, 200000
        call    ata_wait.poll
        test    eax, eax
        jnz     .out
        mov     dx, [ata_io]
        mov     ecx, 256
        test    r15d, r15d
        jz      .input
        mov     rsi, r13
        rep outsw
        jmp     .advance
.input:
        mov     rdi, r13
        rep insw
.advance:
        add     r13, BLK_SECTOR_SIZE
        inc     r12
        dec     r14
        dec     ebp
        jnz     .sector
        ; Do not publish success or issue another command until the
        ; last sector has completed, including any delayed write error.
        call    ata_delay
        xor     ah, ah
        call    ata_wait
        test    eax, eax
        jnz     .out
        test    r14,r14
        jnz     .batch
.flush:
        test    r15d, r15d
        jz      .out
        cmp     byte [ata_flush], 0
        je      .out
        mov     dx, [ata_io]
        add     dx, 7
        mov     al, 0xe7                ; FLUSH CACHE covers the entire device
        out     dx, al
        call    ata_delay
        call    ata_wait_flush
        jmp     .out
.range:
        mov     eax, BLK_EOVERFLOW
        jmp     .out
.fault:
        mov     eax, BLK_EFAULT
        jmp     .out
.invalid:
        mov     eax, BLK_EINVAL
.out:
        blk_leave
        ret

; RBX = LBA, ESI = sector count. On success DX is the command port.
ata_set_taskfile:
        mov     dx, [ata_io]
        add     dx, 6
        mov     al, [ata_drive]
        or      al, 0xe0
        cmp     byte [ata_lba48], 0
        jne     .select
        mov     rcx, rbx
        shr     rcx, 24
        or      al, cl
.select:
        out     dx, al
        call    ata_delay
        call    ata_wait_idle
        test    eax, eax
        jnz     .done
        cmp     byte [ata_lba48], 0
        je      .low
        mov     dx, [ata_io]
        add     dx, 2
        mov     eax,esi
        shr     eax,8
        out     dx, al                  ; high-order task-file writes come first
        mov     rax, rbx
        shr     rax, 24
        mov     ecx, 3
.high:
        inc     dx
        out     dx, al
        shr     eax, 8
        loop    .high
.low:
        mov     dx, [ata_io]
        add     dx, 2
        mov     eax,esi
        out     dx, al
        mov     eax, ebx
        mov     ecx, 3
.address:
        inc     dx
        out     dx, al
        shr     eax, 8
        loop    .address
        add     dx, 2
        xor     eax,eax
.done:
        ret

; ERR reports the last command until another command is written. Do not
; block a fresh command on that stale status when the task-file is idle.
ata_wait_idle:
        ata_poll_begin 5, 200000
.poll:
        mov     dx,[ata_control]
        in      al,dx
        cmp     al,0xff
        je      .error
        test    al,0x88
        jnz     .pending
        test    al,0x40
        jnz     .ready
.pending:
        ata_poll_continue .poll
.error:
        mov     eax,BLK_EIO
        ret
.ready:
        xor     eax,eax
        ret
