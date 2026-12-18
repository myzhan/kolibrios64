; PCI class 01:06:01. The synchronous block API uses slot zero only.
; All DMA is confined to permanently pinned kernel memory, including on error.
AHCI_VA = 0xffffc00024000000
AHCI_VA_STRIDE = 8192
AHCI_CMD = 0x18
AHCI_TFD = 0x20
AHCI_IS  = 0x10
AHCI_CI  = 0x38
AHCI_SIG = 0x24
AHCI_SSTS = 0x28
AHCI_SCTL = 0x2c
AHCI_SERR = 0x30
AHCI_SACT = 0x34
AHCI_CAP_NCQ = 1 shl 30
AHCI_READ_FPDMA = 0x60
AHCI_WRITE_FPDMA = 0x61
AHCI_LINK_CHANGE = (1 shl 16) or (1 shl 26) ; SATA SError PhyRdy / exchanged
AHCI_BUSY_ERROR = 0x7d000000            ; fatal/taskfile/overflow causes
AHCI_ATA_SIG = 0x101
AHCI_SEMB_SIG = 0xc33c0101
AHCI_PM_SIG = 0x96690101

; Resume the controller scan after publishing a disk. The block layer
; selects a fresh medium slot before discovery resumes.
; EDX enables optical media after the boot filesystem is known.
ahci_find:
        blk_enter
        cmp     byte [ahci_scan_failed], 0
        jne     .error
        mov     rbp, rcx
        mov     [rsp + 32], edx
        call    ahci_prepare_medium
        test    eax,eax
        jnz     .absent
        call    ahci_medium
        mov     r12,rax
        mov     r14,[ahci_scan_hba]
        test    r14,r14
        jz      .scan
        mov     rdi,[r14+AHCI_HBA_ABAR]
        cmp     dword [rsp+32],0
        je      .port
        xor     eax,eax
        xchg    eax,[ahci_scan_deferred]
        or      [ahci_scan_pending],eax
        jmp     .port
.scan:
        call    ahci_scan_next
        test    rax,rax
        jz      .absent
        mov     [ahci_scan_hba],rax
        mov     r14,rax
        mov     rdi,[r14+AHCI_HBA_ABAR]
        mov     eax,[rdi+0x0c]
        mov     [ahci_scan_pending],eax
        mov     dword [ahci_scan_deferred],0
.port:
        mov     ecx,[ahci_scan_pending]
        test    ecx,ecx
        jz      .finish_controller
        bsf     eax,ecx
        btr     [ahci_scan_pending],eax
        mov     [rsp+36],eax
        shl     eax,7
        lea     r11,[rdi+rax+0x100]
        mov     eax,[r11+AHCI_CI]
        or      eax,[r11+AHCI_SACT]
        jnz     .port                   ; leave firmware commands alone
        mov     rdx,r14
        call    ahci_spinup_port
        test    eax,eax
        jz      .candidate
        mov     ecx,59660               ; settle staggered spin-up for 50 ms
        call    pit_poll_delay
        jc      .port
        mov     ecx,59660
        call    pit_poll_delay
        jc      .port
.candidate:
        call    ahci_link_candidate
        test    eax,eax
        jz      .port
        cmp     dword [r11+AHCI_SIG],AHCI_SEMB_SIG
        je      .port
        cmp     dword [r11+AHCI_SIG],AHCI_PM_SIG
        je      .port
        cmp     dword [r11+AHCI_SIG],ATAPI_SATA_SIGNATURE
        jne     .probe
        cmp     dword [rsp+32],0
        jne     .probe
        mov     r10d,[rsp+36]
        bts     dword [ahci_scan_deferred],r10d
        jmp     .port
.probe:
        mov     r10d,[rsp+36]
        bts     dword [r14+AHCI_HBA_SEEN],r10d
        mov     [r12+AHCI_DEVICE_HBA],r14
        mov     [r12+AHCI_DEVICE_PORT],r11
        call    ahci_start_fis
        test    eax,eax
        jnz     .reject
        call    ahci_boot_link
        test    eax,eax
        jz      .retry_runtime
        cmp     eax,ATAPI_SATA_SIGNATURE
        jne     .identify
        cmp     dword [rsp+32],0
        jne     .identify
        ; An unknown signature recovered as ATAPI. Finish it in the
        ; second pass, when the filesystem is ready for optical media.
        mov     r10d,[rsp+36]
        bts     dword [ahci_scan_deferred],r10d
.retry_runtime:
        mov     r10d,[rsp+36]
        btr     dword [r14+AHCI_HBA_SEEN],r10d
        jmp     .reject
.identify:
        call    ahci_probe_device
        test    eax,eax
        jnz     .reject
        cmp     qword [ata_packet_exec],atapi_sata_packet
        je      .found
        xor     ecx,ecx
        lea     rdx,[ata_sector]
        mov     r8d,1
        call    ahci_read
        test    eax,eax
        jnz     .reject
        lea     rdx,[ata_sector]
        lea     r8,[ahci_read]
        mov     r9,[ata_capacity]
        call    rbp
        test    eax,eax
        jnz     .found
.reject:
        call    ahci_release_port
        test    eax,eax
        jz      .port
        mov     byte [ahci_scan_failed],1
        jmp     .error
.finish_controller:
        mov     qword [ahci_scan_hba],0
        jmp     .scan
.found:
        call    ahci_publish
        jmp     .out
.error:
        mov     eax,BLK_EIO
        jmp     .out
.absent:
        mov     eax,BLK_ENOENT
.out:
        blk_leave
        ret

; Find and retain one controller, even when none of its ports have a disk.
; RAX is the retained controller record, or zero when discovery is exhausted.
ahci_scan_next:
        blk_enter
.scan:
        cmp     dword [ahci_scan_aperture], BLK_MAX_MEDIA
        jae     .absent
        mov     ecx, [ahci_scan_cursor]
        call    pci_next_function
        test    eax, eax
        jz      .absent
        inc     edx
        mov     [ahci_scan_cursor], edx
        mov     ebx, r8d
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        shr     eax, 8
        cmp     eax, 0x010601
        jne     .scan
        lea     ecx, [rbx + 0x24]      ; the standard ABAR is 32-bit memory BAR5
        call    pci_cfg_read
        test    al, 7
        jnz     .scan
        and     eax, -16
        jz      .scan
        test    eax,0x3ff               ; at least 1 KiB, never cross a page in HBA registers
        jnz     .scan
        mov     r13d, eax
        mov     edi, eax
        and     edi, 4095
        call    ahci_aperture
        add     rdi, rax                ; start of the actual aperture within the mapping
        and     r13d, -4096
        mov     rcx, rax
        mov     edx, r13d
        call    vmm_map_mmio
        test    eax, eax
        jnz     .scan
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        movzx   esi, ax
        test    sil,2
        jnz     .mapped
        ; BAR5 has a firmware assignment but decoding is off. Only enable
        ; memory accesses until the controller is owned and reset.
        mov     edx,esi
        and     edx,not 4
        or      edx,0x402
        call    pci_cfg_write
        call    pci_cfg_read
        test    al,2
        jz      .unmap_one
.mapped:
        cmp     dword [rdi],-1          ; no responding HBA
        je      .unmap_one
        mov     r12d,[rdi+0x0c]         ; save implemented ports before reset
        test    r12d,r12d
        jz      .unmap_one
        bsr     eax,r12d
        shl     eax, 7
        lea     r9, [rdi + rax + 0x17f]
        call    ahci_aperture
        lea     rcx, [rax + 4096]
        xor     r15d, r15d
        cmp     r9, rcx
        jb      .handoff
        mov     edx, r13d
        add     edx, 4096
        jc      .unmap_one
        call    vmm_map_mmio
        test    eax, eax
        jnz     .unmap_one
        mov     r15d, 1
.handoff:
        call    ahci_handoff
        jc      .unmap
        call    ahci_hba_reset
        jc      .unmap
        cmp     r12d,[rdi+0x0c]         ; mapped span must still cover all ports
        jne     .unmap
.enable:
        lea     ecx, [rbx + 4]
        mov     edx, esi
        or      edx, 0x406
        call    pci_cfg_write
        call    pci_cfg_read
        and     eax,6
        cmp     eax,6
        jne     .unmap
        imul    eax,[ahci_scan_aperture],AHCI_HBA_BYTES
        lea     rax,[ahci_controllers+rax]
        mov     [rax+AHCI_HBA_ABAR],rdi
        mov     [rax+AHCI_HBA_PCI],ebx
        inc     dword [ahci_scan_aperture]
        jmp     .out
.unmap:
        test    r15d,r15d
        jz      .unmap_one
        call    ahci_aperture
        lea     rcx,[rax+4096]
        call    vmm_unmap_page
.unmap_one:
        lea     ecx,[rbx+4]
        mov     edx,esi
        call    pci_cfg_write
        call    ahci_aperture
        mov     rcx,rax
        call    vmm_unmap_page
        jmp     .scan
.absent:
        mov     dword [ahci_scan_cursor],PCI_BDF_LIMIT
        xor     eax,eax
.out:
        blk_leave
        ret

; RDI = ABAR. Follow trunk/blkdev/ahci.inc: up to two seconds for BIOS
; ownership, 30 ms for firmware to assert Busy, then up to two seconds
; for cleanup. Never start DMA on a controller still owned by firmware.
ahci_handoff:
        test    byte [rdi+0x24],1       ; CAP2.BOH
        jz      .ok
        sub     rsp,40
        mov     eax,[rdi+0x28]
        and     eax,not 8               ; OOC is write-one-to-clear
        or      eax,2                   ; OS-owned semaphore
        mov     [rdi+0x28],eax
        mov     r9d,200
.release:
        test    byte [rdi+0x28],1
        jz      .settle
        test    r9d,r9d
        jz      .failed
        call    ahci_controller_tick
        jc      .failed
        dec     r9d
        jmp     .release
.settle:
        mov     r9d,3
.delay:
        call    ahci_controller_tick
        jc      .failed
        dec     r9d
        jnz     .delay
        mov     r9d,200
.cleanup:
        mov     eax,[rdi+0x28]
        and     eax,0x13                ; BB, OOS and BOS
        cmp     eax,2
        je      .owned
        cmp     eax,0x12
        jne     .failed
        test    r9d,r9d
        jz      .failed
        call    ahci_controller_tick
        jc      .failed
        dec     r9d
        jmp     .cleanup
.failed:
        add     rsp,40
        stc
        ret
.owned:
        add     rsp,40
.ok:
        clc
        ret

; Once per controller, never on a port rescan. Like trunk/blkdev/ahci.inc,
; allow one second for GHC.HR and reassert AHCI mode after reset. Keep
; interrupts masked for the synchronous polling backend.
ahci_hba_reset:
        sub     rsp,40
        mov     dword [rdi+4],0x80000000
        test    dword [rdi+4],0x80000000
        jz      .fail
        mov     dword [rdi+4],0x80000001
        mov     r9d,100
.wait:
        test    byte [rdi+4],1
        jz      .ready
        test    r9d,r9d
        jz      .fail
        call    ahci_controller_tick
        jc      .fail
        dec     r9d
        jmp     .wait
.ready:
        mov     dword [rdi+4],0x80000000
        mov     dword [rdi+8],-1        ; acknowledge stale global port status
        call    ahci_controller_tick
        jc      .fail
        call    ahci_controller_tick
        jc      .fail
        mov     eax,[rdi+4]
        and     eax,0x80000003
        cmp     eax,0x80000000
        jne     .fail
        add     rsp,40
        clc
        ret
.fail:
        add     rsp,40
        stc
        ret

ahci_controller_tick:
        jmp     ata_wait_10ms

ahci_aperture:
        imul    eax, [ahci_scan_aperture], AHCI_VA_STRIDE
        mov     r10, AHCI_VA
        add     rax, r10
        ret

; Return the active device record in RAX and its DMA virtual base in RDX.
ahci_medium:
        mov     eax, [blk_active_medium]
        imul    edx, eax, AHCI_DMA_BYTES
        imul    eax, AHCI_DEVICE_BYTES
        lea     rdx, [ahci_dma + rdx]
        lea     rax, [ahci_devices + rax]
        ret

; R11 is the selected port.
ahci_stop:
        and     dword [r11 + AHCI_CMD], not 1
        mov     ecx, 2000000
.cr:
        test    dword [r11 + AHCI_CMD], 0x8000
        jz      .fre
        pause
        loop    .cr
        jmp     .fail
.fre:
        and     dword [r11 + AHCI_CMD], not 0x10
        mov     ecx, 2000000
.fr:
        test    dword [r11 + AHCI_CMD], 0x4000
        jz      .ok
        pause
        loop    .fr
.fail:
        mov     eax, BLK_EIO
        ret
.ok:
        xor     eax, eax
        ret

; AL opcode, RCX LBA, R8D sector count (zero for flush), R9D write flag.
; For PACKET, R10 points to the CDB and R8D is the data byte count.
; For SMART, CL is the ATA feature and R8D is zero or one sector.
; The HBA never receives a client virtual address.
ahci_issue:
        blk_enter
        mov     ebx, eax
        xor     ebp, ebp                ; set for an FPDMA command
        mov     r12, rcx
        mov     r13d, r8d
        cmp     bl, ATAPI_PACKET
        je      .medium
        shl     r13d, 9
.medium:
        call    ahci_medium
        mov     r14, rax
        mov     r15, rdx
        mov     r11, [r14 + AHCI_DEVICE_PORT]
        call    ahci_check_link
        jc      .error
        ; blkdev/ahci.inc AHCI_PORT_TIMEOUT is 100 ticks at 100 Hz.
        ; The poll macros use R8 and R10, also the count and PACKET CDB.
        mov     edi,r8d
        mov     rsi,r10
        ata_poll_begin 1, 2000000
.idle:
        test    dword [r11 + AHCI_TFD], 0x88
        jnz     .busy
        mov     eax, [r11 + AHCI_CI]
        or      eax, [r11 + AHCI_SACT]
        jz      .build
.busy:
        ata_poll_continue .idle
        jmp     .error
.build:
        mov     r8d,edi
        mov     r10,rsi
        xor     eax, eax
        lea     rdi, [r15 + AHCI_DMA_TABLE]
        mov     ecx, 32
        rep stosq
        mov     byte [r15 + AHCI_DMA_TABLE], 0x27
        mov     byte [r15 + AHCI_DMA_TABLE + 1], 0x80
        mov     byte [r15 + AHCI_DMA_TABLE + 2], bl
        cmp     bl, ATAPI_PACKET
        je      .packet_fis
        cmp     bl, ATA_SMART
        je      .smart_fis
        cmp     bl, ATAPI_IDENTIFY
        je      .header
        mov     rax, r12
        mov     dword [r15 + AHCI_DMA_TABLE + 4], eax
        shr     rax, 24
        mov     dword [r15 + AHCI_DMA_TABLE + 8], eax
        mov     byte [r15 + AHCI_DMA_TABLE + 7], 0x40
        cmp     bl, 0xc8
        je      .lba28
        cmp     bl, 0xca
        jne     .count
.lba28:
        and     al, 15
        or      byte [r15 + AHCI_DMA_TABLE + 7], al
        mov     dword [r15 + AHCI_DMA_TABLE + 8], 0
.count:
        cmp     bl, 0xec
        je      .header
        cmp     bl, AHCI_READ_FPDMA
        je      .queued_count
        cmp     bl, AHCI_WRITE_FPDMA
        je      .queued_count
        mov     word [r15 + AHCI_DMA_TABLE + 12], r8w
        jmp     .header
.queued_count:
        ; FPDMA carries the count in Features instead of Sector Count.
        ; The tag and priority stay zero in the precleared Sector Count.
        mov     eax, r8d
        mov     byte [r15 + AHCI_DMA_TABLE + 3], al
        shr     eax, 8
        mov     byte [r15 + AHCI_DMA_TABLE + 11], al
        mov     ebp, 1
        jmp     .header
.smart_fis:
        mov     byte [r15 + AHCI_DMA_TABLE + 3], r12b
        mov     word [r15 + AHCI_DMA_TABLE + 5], ATA_SMART_SIGNATURE
        mov     word [r15 + AHCI_DMA_TABLE + 12], r8w
        mov     byte [r15 + AHCI_DMA_RECEIVED + 0x40], 0
.header:
        mov     eax, 5                  ; five DWORDs in the register FIS
        test    r9d, r9d
        jz      .prdt
        or      eax, 0x40
        jmp     .prdt
.packet_fis:
        ; Match blkdev/ahci.inc:ahci_atapi_cmd. IDENTIFY PACKET
        ; selects a 12- or 16-byte CDB. Leave unused ACMD bytes zero.
        mov     rsi, r10
        lea     rdi, [r15 + AHCI_DMA_TABLE + 64]
        movzx   ecx, byte [ata_packet_words]
        rep     movsw
        mov     al, [ata_packet_features]
        test    r13d, r13d
        jnz     .packet_features
        and     al, 1                   ; no DMADIR for a non-data command
.packet_features:
        mov     [r15 + AHCI_DMA_TABLE + 3], al
        test    al, 1
        jnz     .packet_header
        mov     word [r15 + AHCI_DMA_TABLE + 5], r13w
.packet_header:
        mov     eax, 5 or 0x20          ; five DWORDs, with an ATAPI packet
.prdt:
        test    r13d, r13d
        jz      .publish
        call    ahci_build_prdt
        jc      .error
.publish:
        mov     dword [r15 + AHCI_DMA_COMMANDS], eax
        mov     dword [r15 + AHCI_DMA_COMMANDS + 4], 0
        mov     rax, [r14 + AHCI_DEVICE_PHYS]
        add     rax, AHCI_DMA_TABLE
        mov     qword [r15 + AHCI_DMA_COMMANDS + 8], rax
        call    ahci_check_link
        jc      .error
        mov     dword [r11 + AHCI_IS], -1
        sfence
        test    ebp, ebp
        jz      .doorbell
        mov     dword [r11 + AHCI_SACT], 1
.doorbell:
        mov     dword [r11 + AHCI_CI], 1
        ; Keep CHECK POWER MODE from consuming the next spin-up budget.
        cmp     bl,ATA_CHECK_POWER
        je      .short_wait
        cmp     bl,ATA_STANDBY_NOW
        je      .long_wait
        cmp     bl,ATA_CACHE_FLUSH
        je      .long_wait
        cmp     bl,ATA_IDLE_NOW
        je      .long_wait
        cmp     byte [ata_spinup],0
        je      .short_wait
        mov     byte [ata_spinup],0
.long_wait:
        ata_poll_begin 30, 2000000
        jmp     .command_wait
.short_wait:
        ; AHCI_CMD_TIMEOUT is 500 ticks. Keep the iteration cap only
        ; when the boot-time TSC calibration was unavailable.
        ata_poll_begin 5, 2000000
.command_wait:
        mov     eax, [r11 + AHCI_IS]
        test    eax, AHCI_BUSY_ERROR and not (1 shl 30)
        jnz     .error
        test    eax, 1 shl 30
        jnz     .taskfile_error
        call    ahci_check_link
        jc      .error
        mov     eax, [r11 + AHCI_CI]
        test    ebp, ebp
        jz      .check_slot
        or      eax, [r11 + AHCI_SACT]  ; CI alone only acknowledges delivery
.check_slot:
        test    eax, 1
        jz      .result
        ata_poll_continue .command_wait
.error:
        mov     byte [r14 + AHCI_DEVICE_LIVE], 0
        mov     eax, BLK_EIO
        jmp     .out
.taskfile_error:
        ; Like blkdev/ahci.inc:ahci_port_restart, fail the request but
        ; restart an idle port. Never replay a failed data write or flush.
        ; NCQ errors need queued-error recovery, IDENTIFY must fail probe.
        test    ebp,ebp
        jnz     .error
        cmp     bl,0xec
        je      .error
        cmp     bl,ATAPI_IDENTIFY
        je      .error
        test    dword [r11 + AHCI_TFD], 0xa8    ; BSY, DF or DRQ
        jnz     .error
        call    ahci_stop
        test    eax, eax
        jnz     .error
        mov     eax,[r11 + AHCI_CI]
        or      eax,[r11 + AHCI_SACT]
        jnz     .error
        test    dword [r11 + AHCI_IS], AHCI_BUSY_ERROR and not (1 shl 30)
        jnz     .error
        ; Do not acknowledge a hotplug event racing this recovery.
        mov     dword [r11 + AHCI_SERR], not AHCI_LINK_CHANGE
        mov     dword [r11 + AHCI_IS], -1
        call    ahci_check_link
        jc      .error
        or      dword [r11 + AHCI_CMD], 0x10
        or      dword [r11 + AHCI_CMD], 1
        mov     eax, BLK_EIO
        jmp     .out
.result:
        mov     eax, [r11 + AHCI_IS]
        test    eax, AHCI_BUSY_ERROR and not (1 shl 30)
        jnz     .error
        test    eax, 1 shl 30
        jnz     .taskfile_error
        call    ahci_check_link
        jc      .error
        test    dword [r11 + AHCI_TFD], 0x21
        jnz     .taskfile_error
        lfence
        test    ebp, ebp
        jnz     .success               ; AHCI does not define PRDBC for NCQ
        mov     r8d, [r15 + AHCI_DMA_COMMANDS + 4] ; PRDBC
        cmp     r8d, r13d
        je      .success
        ja      .error
        cmp     bl, ATAPI_PACKET
        jne     .error
        ; The device completed the PACKET. A short reply must not
        ; take the whole port offline or expose an incomplete sector.
        lea     rcx, [r15 + AHCI_DMA_TABLE + 64]
        lea     rdx, [r15 + AHCI_DMA_BUFFER]
        mov     r9d, r13d
        call    atapi_short_packet
        jmp     .out
.success:
        xor     eax, eax
.out:
        blk_leave
        ret

; RCX = CDB, RDX = destination, R8D = byte count. DMA targets only the
; private pinned buffer allocated to the selected AHCI port.
atapi_sata_packet:
        cmp     r8d,AHCI_DMA_BYTES-AHCI_DMA_BUFFER
        jbe     .bounded
        ; Only full data sectors of a READ(10) may span DMA pages.
        cmp     r8d,ATAPI_SATA_MAX_XFER
        ja      .oversize
        test    r8d,BLK_SECTOR_SIZE-1
        jnz     .oversize
        cmp     byte [rcx],ATAPI_MMC_READ10
        je      .bounded
.oversize:
        mov     eax,BLK_EOVERFLOW
        ret
.bounded:
        blk_enter
        mov     r12, rcx
        mov     r13, rdx
        mov     r14d, r8d
        call    ahci_medium
        cmp     byte [rax + AHCI_DEVICE_LIVE], 0
        je      .unavailable
        mov     rbp,rax
        lea     r15, [rdx + AHCI_DMA_BUFFER]
        mov     eax, ATAPI_PACKET
        xor     ecx, ecx
        mov     r8d, r14d
        xor     r9d, r9d
        mov     r10, r12
        call    ahci_issue
        test    eax, eax
        jnz     .out
        cmp     r14d,AHCI_DMA_BYTES-AHCI_DMA_BUFFER
        jbe     .one_page
        mov     ebx,r14d
        shr     ebx,ATAPI_SUBBLOCK_SHIFT
        xor     r15d,r15d
        call    ahci_copy_batch
        xor     eax,eax
        jmp     .out
.one_page:
        mov     ecx, r14d
        mov     rdi, r13
        mov     rsi, r15
        rep     movsb
        jmp     .out
.unavailable:
        mov     eax, BLK_ENOTREADY
.out:
        blk_leave
        ret

ahci_read:
        xor     r9d, r9d
        jmp     ahci_transfer
ahci_write:
        mov     r9d, 1
ahci_transfer:
        blk_enter
        mov     r12, rcx
        mov     r13, rdx
        mov     r14, r8
        mov     r15d, r9d
        call    ahci_medium
        mov     rbp,rax
        cmp     byte [rax + AHCI_DEVICE_LIVE], 0
        je      .unavailable
        ; After a nonqueued error, the device can still report ERR in
        ; the first Set Device Bits FIS. Request a full D2H status with
        ; ordinary DMA before using FPDMA again. Never retry failed I/O.
        mov     r11,[rax + AHCI_DEVICE_PORT]
        movzx   eax, byte [rax + AHCI_DEVICE_NCQ]
        test    dword [r11 + AHCI_TFD],1
        jz      .mode
        xor     eax,eax
.mode:
        mov     [rsp + 32], eax
        test    r13, r13
        jz      .fault
        test    r14, r14
        jz      .invalid
        mov     rax, r12
        add     rax, r14
        jc      .range
        cmp     rax, [ata_capacity]
        ja      .range
        call    ahci_reserve_batch
        mov     [rsp+36],eax
.next:
        mov     ebx,[rsp+36]
        cmp     r14, rbx
        cmovb   ebx, r14d
        test    r15d, r15d
        jz      .opcode
        call    ahci_copy_batch
.opcode:
        cmp     dword [rsp + 32], 0
        je      .legacy_dma
        lea     eax, [r15d + AHCI_READ_FPDMA]
        jmp     .execute
.legacy_dma:
        mov     eax, 0xc8               ; READ/WRITE DMA or DMA EXT
        test    r15d, r15d
        jz      .read_opcode
        mov     eax, 0xca
.read_opcode:
        cmp     byte [ata_lba48], 0
        je      .execute
        mov     eax, 0x25
        test    r15d, r15d
        jz      .execute
        mov     eax, 0x35
.execute:
        mov     rcx, r12
        mov     r8d, ebx
        mov     r9d, r15d
        call    ahci_issue
        test    eax, eax
        jnz     .out
        test    r15d, r15d
        jnz     .advance
        call    ahci_copy_batch
.advance:
        mov     eax, ebx
        shl     eax, 9
        add     r13, rax
        add     r12, rbx
        sub     r14, rbx
        jnz     .next
        xor     eax, eax
        test    r15d, r15d
        jz      .out
        cmp     byte [ata_flush], 0
        je      .out
        mov     eax, 0xe7
        xor     ecx, ecx
        xor     r8d, r8d
        xor     r9d, r9d
        call    ahci_issue
        jmp     .out
.unavailable:
        mov     eax, BLK_ENOTREADY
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

include 'ahci-prdt.inc'
include 'ahci-hotplug.inc'
