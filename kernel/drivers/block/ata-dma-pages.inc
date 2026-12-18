; hd_drv.inc:ide_read_write uses 256 sectors per LBA28 command and larger
; batches for EXT. Bound the native scatter list at 512 sectors. Keep the
; per-port fixed window for common small I/O and PMM exhaustion. Use the
; unused tail of the PRD page to track additional PCI-addressable pages.
ATA_DMA_EXT_SECTORS = 512
ATA_DMA_PAGE_SECTORS = BLK_PAGE_SIZE / BLK_SECTOR_SIZE
ATA_DMA_MAX_PRDS = ATA_DMA_EXT_SECTORS / ATA_DMA_PAGE_SECTORS
ATA_DMA_EXTRA = ATA_DMA_PRD_OFFSET + ATA_DMA_MAX_PRDS * 8
assert ATA_DMA_EXTRA + ATA_DMA_MAX_PRDS * 4 <= ATA_DMA_STRIDE
assert ATA_DMA_PRD_OFFSET mod BLK_PAGE_SIZE = 0

; R14 sector count. EBP fixed capacity, EAX maximum batch for the request.
ata_dma_reserve:
        blk_enter
        mov     ebx,256
        cmp     byte [ata_lba48],0
        je      .limit
        mov     ebx,ATA_DMA_EXT_SECTORS
.limit:
        cmp     r14,rbx
        cmovb   ebx,r14d
        call    ata_dma_area
        lea     rdi,[rax+ATA_DMA_EXTRA]
.next:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .done
        mov     rax,rdx
        shr     rax,32
        jnz     .high
        mov     [rdi],edx
        add     rdi,4
        add     ebp,ATA_DMA_PAGE_SECTORS
        cmp     ebp,ebx
        jb      .next
        jmp     .done
.high:
        mov     rcx,rdx
        call    pmm_free_page
.done:
        mov     eax,ebp
        blk_leave
        ret

; EBP allocated capacity. Release once, after the last completed burst.
ata_dma_release:
        blk_enter
        call    ata_dma_area
        lea     rsi,[rax+ATA_DMA_EXTRA]
.next:
        mov     ecx,[rsi]
        mov     dword [rsi],0
        call    pmm_free_page
        add     rsi,4
        sub     ebp,ATA_DMA_PAGE_SECTORS
        cmp     ebp,ATA_DMA_SECTORS
        ja      .next
        blk_leave
        ret

; R15 fixed DMA window, RBP kernel buffer, R14D bytes, R13D write flag.
; Read results are copied only after status and engine shutdown succeed.
ata_dma_copy:
        blk_enter
        cld
        mov     rdx,r15
        lea     r8,[r15+ATA_DMA_EXTRA]
        mov     ecx,ATA_DMA_PRD_OFFSET
.copy:
        cmp     r14d,ecx
        cmovb   ecx,r14d
        sub     r14d,ecx
        mov     rsi,rdx
        mov     rdi,rbp
        test    r13d,r13d
        jz      .read
        xchg    rsi,rdi
.read:
        add     rbp,rcx
        shr     ecx,3
        rep movsq
        test    r14d,r14d
        jz      .out
        mov     edx,[r8]
        add     r8,4
        mov     ecx,BLK_PAGE_SIZE
        jmp     .copy
.out:
        xor     eax,eax
        blk_leave
        ret
