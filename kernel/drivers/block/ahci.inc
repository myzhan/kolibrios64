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
        test    sil, 2                  ; only use a firmware-configured MMIO aperture
        jz      .unmap_one
        mov     eax, [rdi + 0x0c]      ; implemented ports
        test    eax, eax
        jz      .unmap_one
        bsr     eax, eax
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
        test    byte [rdi + 0x24], 1
        jz      .enable
        or      dword [rdi + 0x28], 2  ; request OS ownership, never force BOS clear
        mov     ecx, 2000000
.ownership:
        test    dword [rdi + 0x28], 0x11
        jz      .enable
        pause
        loop    .ownership
        jmp     .unmap
.enable:
        lea     ecx, [rbx + 4]
        mov     edx, esi
        or      edx, 0x406
        call    pci_cfg_write
        mov     eax, [rdi + 4]
        and     eax, -3                 ; no HBA interrupts
        or      eax, 0x80000000
        mov     [rdi + 4], eax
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
        mov     ecx, 2000000
.idle:
        test    dword [r11 + AHCI_TFD], 0x88
        jnz     .busy
        mov     eax, [r11 + AHCI_CI]
        or      eax, [r11 + AHCI_SACT]
        jz      .build
.busy:
        pause
        loop    .idle
        jmp     .error
.build:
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
        mov     rax, [r10]
        mov     [r15 + AHCI_DMA_TABLE + 64], rax
        mov     rax, [r10 + 8]
        mov     [r15 + AHCI_DMA_TABLE + 72], rax
        test    r13d, r13d
        jz      .packet_header
        mov     al, [ata_packet_features]
        mov     [r15 + AHCI_DMA_TABLE + 3], al
        test    al, 1
        jnz     .packet_header
        mov     word [r15 + AHCI_DMA_TABLE + 5], r13w
.packet_header:
        mov     eax, 5 or 0x20          ; five DWORDs, with an ATAPI packet
.prdt:
        test    r13d, r13d
        jz      .publish
        or      eax, 0x10000
        mov     rdx, [r14 + AHCI_DEVICE_PHYS]
        add     rdx, AHCI_DMA_BUFFER
        mov     qword [r15 + AHCI_DMA_TABLE + 128], rdx
        lea     edx, [r13 - 1]
        mov     dword [r15 + AHCI_DMA_TABLE + 140], edx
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
        mov     ecx, 2000000
.wait:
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
        pause
        loop    .wait
.error:
        mov     byte [r14 + AHCI_DEVICE_LIVE], 0
        mov     eax, BLK_EIO
        jmp     .out
.taskfile_error:
        cmp     bl, ATAPI_PACKET
        je      .recover_command
        cmp     bl, ATA_SMART
        jne     .error
.recover_command:
        test    dword [r11 + AHCI_TFD], 0x88
        jnz     .error
        ; A rejected packet or SMART command can leave CI set. Restart
        ; the engine so regular data I/O can continue on the same port.
        call    ahci_stop
        test    eax, eax
        jnz     .error
        cmp     dword [r11 + AHCI_CI], 0
        jne     .error
        call    ahci_check_link
        jc      .error
        mov     dword [r11 + AHCI_IS], -1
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
        jnz     .error
        lfence
        test    ebp, ebp
        jnz     .success               ; AHCI does not define PRDBC for NCQ
        cmp     dword [r15 + AHCI_DMA_COMMANDS + 4], r13d
        jne     .error
.success:
        xor     eax, eax
.out:
        blk_leave
        ret

; RCX = CDB, RDX = destination, R8D = byte count. DMA targets only the
; private pinned buffer allocated to the selected AHCI port.
atapi_sata_packet:
        blk_enter
        mov     r12, rcx
        mov     r13, rdx
        mov     r14d, r8d
        call    ahci_medium
        cmp     byte [rax + AHCI_DEVICE_LIVE], 0
        je      .unavailable
        lea     r15, [rdx + AHCI_DMA_BUFFER]
        mov     eax, ATAPI_PACKET
        xor     ecx, ecx
        mov     r8d, r14d
        xor     r9d, r9d
        mov     r10, r12
        call    ahci_issue
        test    eax, eax
        jnz     .out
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
        lea     rbp, [rdx + AHCI_DMA_BUFFER]
        cmp     byte [rax + AHCI_DEVICE_LIVE], 0
        je      .unavailable
        movzx   eax, byte [rax + AHCI_DEVICE_NCQ]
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
.next:
        mov     ebx, 8
        cmp     r14, rbx
        cmovb   ebx, r14d
        mov     ecx, ebx
        shl     ecx, 6
        test    r15d, r15d
        jz      .opcode
        mov     rdi, rbp
        mov     rsi, r13
        rep movsq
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
        mov     ecx, ebx
        shl     ecx, 6
        test    r15d, r15d
        jnz     .advance
        mov     rsi, rbp
        mov     rdi, r13
        rep movsq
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

include 'ahci-hotplug.inc'
