; Standard PCI IDE bus-master registers (BAR4, eight bytes per channel).
ATA_BM_STATUS = 2
ATA_BM_PRD = 4
ATA_BM_ACTIVE = 1
ATA_BM_ERROR = 2
ATA_BM_INTERRUPT = 4
ATA_BM_FROM_DISK = 8
ATA_DMA_SECTORS = 64
ATA_DMA_PRD_OFFSET = ATA_DMA_SECTORS * BLK_SECTOR_SIZE
ATA_DMA_STRIDE = ATA_DMA_PRD_OFFSET + BLK_PAGE_SIZE

; EDX = channel number, ata_pci and IDENTIFY already filled. Use the
; firmware-selected transfer mode; generic PCI IDE has no timing registers
; for programming a new drive/controller mode.
ata_dma_probe:
        blk_enter
        mov     r12d,edx
        test    word [ata_ident+49*2],1 shl 8
        jz      .out
        test    word [ata_ident+53*2],1 shl 2
        jz      .mwdma
        mov     ax,[ata_ident+88*2]
        and     al,ah
        test    al,0x7f
        jnz     .pci
.mwdma:
        mov     ax,[ata_ident+63*2]
        and     al,ah
        test    al,7
        jz      .out
.pci:
        mov     r13d,[ata_pci]
        lea     ecx,[r13+8]
        call    pci_cfg_read
        test    eax,0x8000               ; programming interface bit 7
        jz      .out
        lea     ecx,[r13+0x20]
        call    pci_cfg_read
        test    al,1
        jz      .out
        and     eax,-4
        jz      .out
        cmp     eax,0xfff0
        ja      .out
        lea     r12d,[rax+r12*8]
        mov     dx,r12w
        add     dx,ATA_BM_STATUS
        in      al,dx
        test    al,ATA_BM_ACTIVE
        jnz     .out
        call    ata_dma_area
        mov     rcx,rax
        sub     rsp,96
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        mov     rdx,[rsp+80]
        add     rsp,96
        test    eax,eax
        jnz     .out
        lea     rax,[rdx+ATA_DMA_STRIDE-1]
        shr     rax,32
        jnz     .out
        mov     [ata_dma_phys],edx
        lea     ecx,[r13+4]
        call    pci_cfg_read
        movzx   edx,ax                  ; PCI status bits are write-one-to-clear
        or      edx,4
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,4
        jz      .out
        mov     [ata_dma_port],r12w
        xor     ecx,ecx
        lea     rdx,[ata_dma_probe_sector]
        mov     r8d,1
        call    ata_read
        test    eax,eax
        jnz     .disable
        lea     rsi,[ata_sector]
        lea     rdi,[ata_dma_probe_sector]
        mov     ecx,BLK_SECTOR_SIZE/8
        cld
        repe cmpsq
        je      .out
.disable:
        mov     word [ata_dma_port],0
.out:
        blk_leave
        ret

include 'ata-dma-pages.inc'

ata_dma_area:
        imul    eax,[blk_active_medium],ATA_DMA_STRIDE
        lea     rax,[ata_dma_buffers+rax]
        ret

; Called by ata_transfer after its range checks. One ATA command per burst.
ata_dma_transfer:
        blk_enter
        movzx   esi,word [ata_dma_port]
        mov     ebp,ATA_DMA_SECTORS
        cmp     r14,rbp
        jbe     .next
        call    ata_dma_reserve
        mov     ebp,eax
.next:
        mov     ebx,ebp
        cmp     r14,rbx
        cmovb   rbx,r14
        mov     rcx,r12
        mov     rdx,r13
        mov     r8d,ebx
        mov     r9d,r15d
        call    ata_dma_command
        test    eax,eax
        jnz     .out
        add     r12,rbx
        sub     r14,rbx
        shl     ebx,9
        add     r13,rbx
        test    r14,r14
        jnz     .next
.out:
        cmp     ebp,ATA_DMA_SECTORS
        jbe     .done
        mov     edi,eax
        test    eax,eax
        jz      .release
        ; Recovery may have disabled an unresponsive bus master. Never
        ; recycle its pages while the channel can still be writing.
        lea     edx,[rsi+ATA_BM_STATUS]
        in      al,dx
        test    al,ATA_BM_ACTIVE
        jnz     .pinned
.release:
        call    ata_dma_release
.pinned:
        mov     eax,edi
.done:
        blk_leave
        ret

; RCX LBA, RDX buffer, R8D sector count, R9D write flag.
ata_dma_command:
        blk_enter
        mov     rbx,rcx
        mov     rbp,rdx
        mov     r12d,r8d
        mov     r13d,r9d
        call    ata_dma_area
        mov     r15,rax
        mov     r14d,r12d
        shl     r14d,9
        test    r13d,r13d
        jz      .descriptors
        call    ata_dma_copy
.descriptors:
        ; A physical page is always contained within a 64 KiB window.
        lea     rdi,[r15+ATA_DMA_PRD_OFFSET]
        lea     rsi,[r15+ATA_DMA_EXTRA]
        mov     ecx,r14d
        xor     r8d,r8d
.next:
        cmp     r8d,ATA_DMA_PRD_OFFSET
        jae     .borrowed
        mov     eax,[ata_dma_phys]
        add     eax,r8d
        jmp     .size
.borrowed:
        mov     eax,[rsi]
        add     rsi,4
.size:
        mov     edx,BLK_PAGE_SIZE
        cmp     ecx,edx
        cmovb   edx,ecx
        sub     ecx,edx
        jnz     .store
        or      edx,1 shl 31             ; end of table
.store:
        mov     [rdi],eax
        mov     [rdi+4],edx
        add     r8d,BLK_PAGE_SIZE
        add     rdi,8
        test    ecx,ecx
        jnz     .next

        mov     esi,r12d
        call    ata_set_taskfile
        test    eax,eax
        jnz     .error
        mov     r12d,edx                 ; task-file command register
        mov     dx,[ata_dma_port]
        mov     bl,ATA_BM_FROM_DISK
        test    r13d,r13d
        jz      .direction
        xor     ebx,ebx
.direction:
        mov     al,bl
        out     dx,al                   ; direction with start clear
        call    ata_dma_clear_status
        add     dx,ATA_BM_PRD-ATA_BM_STATUS
        mov     eax,[ata_dma_phys]
        add     eax,ATA_DMA_PRD_OFFSET
        out     dx,eax
        mov     dx,[ata_control]
        xor     eax,eax                  ; unmask device IRQ for the BM latch
        out     dx,al
        mov     dx,r12w
        mov     al,0xc8                  ; READ/WRITE DMA
        test    r13d,r13d
        jz      .lba
        mov     al,0xca
.lba:
        cmp     byte [ata_lba48],0
        je      .command
        mov     al,0x25                  ; READ/WRITE DMA EXT
        test    r13d,r13d
        jz      .command
        mov     al,0x35
.command:
        sfence
        out     dx,al
        mov     dx,[ata_dma_port]
        mov     al,bl
        or      al,ATA_BM_ACTIVE
        out     dx,al
        ata_media_poll 10, 2000000
.poll:
        mov     dx,[ata_dma_port]
        add     dx,ATA_BM_STATUS
        in      al,dx
        test    al,ATA_BM_ERROR
        jnz     .error
        and     al,ATA_BM_ACTIVE or ATA_BM_INTERRUPT
        cmp     al,ATA_BM_INTERRUPT
        je      .completed
        mov     dx,[ata_control]
        in      al,dx
        test    al,0x80
        jnz     .pending
        test    al,0x21
        jnz     .error
.pending:
        ata_poll_continue .poll
        jmp     .error
.completed:
        mov     dx,r12w
        in      al,dx                   ; sample ATA status and acknowledge IRQ
        test    al,al
        jz      .error
        test    al,0xa9                 ; BSY, DF, DRQ, ERR
        jnz     .error
        call    ata_dma_quiesce
        test    eax,eax
        jnz     .error
        lfence
        test    r13d,r13d
        jnz     .out
        call    ata_dma_copy
        jmp     .out
.error:
        call    ata_dma_recover
        mov     eax,BLK_EIO
.out:
        blk_leave
        ret

; DX points to the channel's bus-master command register. Keep the two
; software-defined DMA capability bits when clearing interrupt/error.
ata_dma_clear_status:
        add     dx,ATA_BM_STATUS
        in      al,dx
        and     al,0x60
        or      al,ATA_BM_ERROR or ATA_BM_INTERRUPT
        out     dx,al
        ret

ata_dma_quiesce:
        mov     dx,[ata_dma_port]
        xor     eax,eax
        out     dx,al                   ; stop the bus-master engine
        mov     dx,[ata_control]
        mov     al,2
        out     dx,al                   ; mask device interrupts for PIO
        mov     dx,[ata_io]
        add     dx,7
        in      al,dx
        mov     dx,[ata_dma_port]
        call    ata_dma_clear_status
        mov     ecx,10000
.wait:
        in      al,dx
        test    al,ATA_BM_ACTIVE
        jz      .done
        pause
        loop    .wait
        mov     eax,BLK_EIO
        ret
.done:
        xor     eax,eax
        ret

; Never repeat a failed write with PIO. Stop DMA and use PIO for future
; requests. If a channel needs SRST, retire DMA on both drives because reset
; can change the selected transfer mode. Stuck DMA disables PCI mastering.
ata_dma_recover:
        sub     rsp,40
        call    ata_dma_quiesce
        xor     r8d,r8d
        test    eax,eax
        jz      .status
        mov     ecx,[ata_pci]
        add     ecx,4
        call    pci_cfg_read
        movzx   edx,ax
        and     edx,not 4
        call    pci_cfg_write
        mov     r8d,1                   ; disable every channel on this PCI function
.status:
        mov     word [ata_dma_port],0
        mov     dx,[ata_control]
        in      al,dx
        test    al,0x88
        jnz     .reset
        test    r8d,r8d
        jz      .done
        jmp     .retire_related
.reset:
        mov     al,6
        out     dx,al
        mov     ecx,20
.delay:
        call    ata_delay
        loop    .delay
        mov     al,2
        out     dx,al
        call    ata_delay
        mov     ecx,2000000
.ready:
        in      al,dx
        test    al,0x80
        jz      .retire_related
        pause
        loop    .ready
.retire_related:
        lea     rcx,[blk_media]
        mov     r9d,BLK_MAX_MEDIA
.next:
        cmp     qword [rcx+BLK_MEDIUM_READ],ata_read
        jne     .advance
        mov     eax,[ata_pci]
        cmp     [rcx+BLK_MEDIUM_ATA+ata_pci-ata_capacity],eax
        jne     .advance
        test    r8d,r8d
        jnz     .retire
        mov     eax,dword [ata_io]
        cmp     [rcx+BLK_MEDIUM_ATA+ata_io-ata_capacity],eax
        jne     .advance
.retire:
        mov     word [rcx+BLK_MEDIUM_ATA+ata_dma_port-ata_capacity],0
.advance:
        add     rcx,BLK_MEDIUM_BYTES
        dec     r9d
        jnz     .next
.done:
        add     rsp,40
        ret
