app_h_disk_info:
        app_enter
        sub     rsp, DISK_INFO_SIZE
        mov     r12, [rcx + CPU_FRAME_RSI]
        mov     r14, [rcx + CPU_FRAME_RDX]
        mov     r15d, [blk_active_medium]
        cmp     r14, BLK_MAX_MEDIA - 1
        ja      .absent
        mov     ecx, r14d
        call    blk_select_medium
        cmp     qword [blk_ready], 0
        je      .absent
        mov     rcx, r12
        mov     edx, DISK_INFO_SIZE
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .out

        lea     r13, [rsp + 32]
        mov     rdi, r13
        xor     eax, eax
        mov     ecx, DISK_INFO_SIZE / 8
        rep     stosq
        mov     rax, [blk_capacity]
        mov     [r13 + DISK_SECTORS], rax
        mov     dword [r13 + DISK_SECTOR_BYTES], BLK_SECTOR_SIZE
        mov     eax, DISK_TRANSPORT_VIRTIO
        mov     ecx, DISK_TRANSPORT_RAMDISK
        lea     rdx, [blk_ramdisk_read]
        cmp     [blk_backend], rdx
        cmove   eax, ecx
        lea     rdx, [blk_usb_read]
        mov     ecx, DISK_TRANSPORT_USB
        cmp     [blk_backend], rdx
        cmove   eax, ecx
        lea     rdx, [ata_read]
        mov     ecx, DISK_TRANSPORT_ATA
        cmp     [blk_backend], rdx
        cmove   eax, ecx
        lea     rdx, [ahci_read]
        mov     ecx, DISK_TRANSPORT_AHCI
        cmp     [blk_backend], rdx
        cmove   eax, ecx
        cmp     qword [blk_backend],nvme_read
        jne     .sd_type
        imul    ebx,r14d,NVME_MEDIA_SIZE
        mov     ecx,[nvme_media+rbx+nm_id]
        mov     [r13+DISK_NVME_NSID],ecx
        mov     ecx,[nvme_media+rbx+nm_shift]
        mov     eax,BLK_SECTOR_SIZE
        shl     eax,cl
        mov     [r13+DISK_NVME_LBA_BYTES],eax
        mov     rbx,[nvme_media+rbx+nm_host]
        mov     ecx,[rbx+nh_pci]
        shr     ecx,8
        and     ecx,0xffff
        mov     [r13+DISK_BDF],ecx
        mov     dword [r13+DISK_QUEUE],NVME_DEPTH
        mov     eax,DISK_TRANSPORT_NVME
        jmp     .transport
.sd_type:
        cmp     qword [blk_backend], sdhci_read
        jne     .optical_type
        mov     eax, DISK_TRANSPORT_SDHCI
        mov     ecx, [sdhci_pci]
        shr     ecx, 8
        and     ecx, 0xffff
        mov     [r13 + DISK_BDF], ecx
        cmp     byte [sdhci_adma], 0
        je      .optical_type
        or      dword [r13 + DISK_FLAGS], DISK_FLAG_SDHCI_ADMA
.optical_type:
        cmp     qword [blk_backend], atapi_read
        jne     .transport
        mov     eax, DISK_TRANSPORT_AHCI
        mov     ecx, DISK_TRANSPORT_ATA
        cmp     qword [ata_packet_exec], atapi_pio_packet
        cmove   eax, ecx
        or      dword [r13 + DISK_FLAGS], DISK_FLAG_OPTICAL
.transport:
        mov     [r13 + DISK_TRANSPORT], eax
        cmp     qword [blk_backend],ata_read
        jne     .access
        cmp     word [ata_dma_port],0
        je      .access
        or      dword [r13 + DISK_FLAGS],DISK_FLAG_ATA_DMA
.access:
        xor     eax, eax
        cmp     byte [blk_readonly], 0
        setne   al
        or      [r13 + DISK_FLAGS], eax
        cmp     dword [r13 + DISK_TRANSPORT], DISK_TRANSPORT_VIRTIO
        je      .virtio
        cmp     dword [r13 + DISK_TRANSPORT], DISK_TRANSPORT_ATA
        je      .ata_bdf
        cmp     dword [r13 + DISK_TRANSPORT], DISK_TRANSPORT_AHCI
        jne     .volumes
.ata_bdf:
        mov     eax, [ata_pci]
        shr     eax, 8
        and     eax, 0xffff
        mov     [r13 + DISK_BDF], eax
        jmp     .volumes
.virtio:
        cmp     qword [blk_modern_common], 0
        je      .virtio_bdf
        or      dword [r13 + DISK_FLAGS], DISK_FLAG_VIRTIO_MODERN
.virtio_bdf:
        mov     eax, [blk_pci_addr]
        shr     eax, 8
        and     eax, 0xffff
        mov     [r13 + DISK_BDF], eax
        mov     eax, [blk_qnum]
        mov     [r13 + DISK_QUEUE], eax
.volumes:
        xor     ebx, ebx

        lea     rsi, [fs_volume_geometry]
        lea     rdi, [r13 + DISK_VOLUMES]
.volume:
        cmp     ebx, [fs_volume_count]
        jae     .serial
        cmp     [fs_volume_medium+rbx], r14b
        jne     .advance
        cmp     r14d, [sdhci_medium]
        jne     .installed
        cmp     qword [rsi], 0
        je      .advance
.installed:
        ; The global volume table can outgrow this legacy per-disk reply.
        cmp     dword [r13 + DISK_VOLUME_COUNT], DISK_INFO_PARTITIONS
        jae     .serial
        inc     dword [r13 + DISK_VOLUME_COUNT]
        mov     rax, [rsi + fs_fat_lba - fs_ready]
        sub     rax, [rsi + fs_reserved - fs_ready]
        cmp     dword [rsi + fs_ext_inodes - fs_ready],0
        cmovne  rax,[rsi + fs_ext_base - fs_ready]
        mov     [rdi + DISK_VOLUME_LBA], rax
        mov     rax, [rsi + fs_total - fs_ready]
        mov     [rdi + DISK_VOLUME_SECTORS], rax
        mov     eax, [rsi + fs_spc - fs_ready]
        mov     [rdi + DISK_VOLUME_SPC], eax
        add     rdi, DISK_VOLUME_SIZE
.advance:
        add     rsi, FS_VOLUME_GEOMETRY
        inc     ebx
        jmp     .volume

.serial:
        mov     eax, [r13 + DISK_TRANSPORT]
        cmp     eax,DISK_TRANSPORT_NVME
        jne     .other_serial
        imul    ebx,r14d,NVME_MEDIA_SIZE
        mov     rsi,[nvme_media+rbx+nm_host]
        add     rsi,nh_serial
        lea     rdi,[r13+DISK_SERIAL]
        mov     ecx,DISK_SERIAL_BYTES
        rep     movsb
        mov     ecx,DISK_SERIAL_BYTES
        jmp     .trim
.other_serial:
        cmp     eax, DISK_TRANSPORT_ATA
        je      .ata_serial
        cmp     eax, DISK_TRANSPORT_AHCI
        je      .ata_serial
        cmp     dword [r13 + DISK_TRANSPORT], DISK_TRANSPORT_VIRTIO
        jne     .result
        lea     rdx, [r13 + DISK_SERIAL]
        call    blk_get_id
        jmp     .result
.ata_serial:
        lea     rsi, [ata_ident + 10*2]
        lea     rdi, [r13 + DISK_SERIAL]
        mov     ecx, DISK_SERIAL_BYTES / 2
.word:
        lodsw
        xchg    al, ah
        stosw
        loop    .word
        mov     ecx, DISK_SERIAL_BYTES  ; trim ATA's space padding
.trim:
        dec     rdi
        cmp     byte [rdi], ' '
        jne     .result
        mov     byte [rdi], 0
        loop    .trim
.result:
        cmp     qword [blk_ready], 0
        je      .absent
        mov     rcx, r12
        mov     rdx, r13
        mov     r8d, DISK_INFO_SIZE
        call    fsys_copy_to_user
        jmp     .out
.absent:
        mov     eax, APP_ENOTREADY
.out:
        mov     ecx, r15d
        call    blk_select_medium
        cdqe
        add     rsp, DISK_INFO_SIZE
        app_leave
        ret

assert DISK_VOLUMES + DISK_INFO_PARTITIONS * DISK_VOLUME_SIZE = DISK_INFO_SIZE
if DISK_SERIAL_BYTES <> VIRTIO_BLK_ID_BYTES | DISK_MAX_VOLUMES <> FS_MAX_VOLUMES | DISK_MAX_MEDIA <> BLK_MAX_MEDIA
        err 'disk information ABI does not match the kernel backends'
end if

app_h_ramdisk_read:
        app_enter
        mov     r12, rcx
        mov     rbx, [blk_ramdisk_bytes]
        test    rbx, rbx
        jz      .absent
        mov     r13, [r12 + CPU_FRAME_RSI]
        test    r13, r13
        jnz     .read
        xor     edx, edx
        xor     r13d, r13d
        mov     r14d, [blk_active_medium]
.volume:
        cmp     r13d, [fs_volume_count]
        jae     .query_done
        imul    eax,r13d,FS_VOLUME_GEOMETRY
        cmp     qword [fs_volume_geometry+rax],0
        je      .next
        cmp     dword [fs_volume_geometry+rax+fs_ext_inodes-fs_ready],0
        jne     .next
        cmp     dword [fs_volume_geometry+rax+fs_iso_blocks-fs_ready],0
        jne     .next
        movzx   ecx,byte [fs_volume_medium+r13]
        ; Only mounted firmware images occupy medium zero.
        cmp     qword [blk_ramdisk_bytes], BLK_FLOPPY_BYTES
        je      .external
        test    ecx, ecx
        jz      .next
.external:
        call    blk_select_medium
        cmp     byte [blk_readonly], 0
        jne     .next
        cmp     qword [blk_ready], 0
        je      .next
        bts     edx, r13d
.next:
        inc     r13d
        jmp     .volume
.query_done:
        mov     ecx, r14d
        call    blk_select_medium
        mov     [r12 + CPU_FRAME_R8], rdx
        mov     rax, [blk_ramdisk_generation]
        mov     [r12 + CPU_FRAME_RDX], rax
        mov     rax, rbx
        jmp     .out
.read:
        mov     rax, [r12 + CPU_FRAME_R8]
        cmp     rax, [blk_ramdisk_generation]
        jne     .busy
        mov     r14, [r12 + CPU_FRAME_RDX]
        mov     r15, [r12 + CPU_FRAME_R10]
        test    r15, r15
        jz      .invalid
        cmp     r15, RAMDISK_READ_MAX
        ja      .invalid
        cmp     r14, rbx
        ja      .invalid
        sub     rbx, r14
        cmp     r15, rbx
        ja      .invalid
        mov     rcx, r13
        mov     rdx, r15
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rbx, r15
.span:
        mov     rcx, r14
        mov     r8, rbx
        call    blk_ramdisk_span
        mov     rcx, r13
        mov     rdx, rax
        mov     r8, r10
        add     r13, r10
        add     r14, r10
        sub     rbx, r10
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .signed
        test    rbx, rbx
        jnz     .span
        mov     eax, r15d
.signed:
        cdqe
        jmp     .out
.busy:
        mov     rax, FS_EBUSY
        jmp     .out
.absent:
        mov     rax, APP_ENOTREADY
        jmp     .out
.invalid:
        mov     rax, APP_EINVAL
.out:
        app_leave
        ret

assert OPTICAL_TOC_BYTES = ATAPI_CD_TABLE_BYTES
assert OPTICAL_FRAMES_PER_SECOND = ATAPI_CD_FPS
app_h_optical_tray:
        app_enter
        mov     r13,[rcx+CPU_FRAME_RSI]
        cmp     r13,OPTICAL_TRAY_LIST
        je      .list
        cmp     r13,OPTICAL_AUDIO_RESUME
        ja      .invalid
        mov     r12,[rcx+CPU_FRAME_R10]
        mov     r14,[rcx+CPU_FRAME_R8]
        mov     rcx,[rcx+CPU_FRAME_RDX]
        cmp     rcx,BLK_MAX_MEDIA
        jae     .invalid
        mov     r15d,[blk_active_medium]
        call    blk_select_medium
        cmp     qword [blk_backend],atapi_read
        jne     .absent
        cmp     r13d,OPTICAL_AUDIO_TOC
        je      .toc
        cmp     r13d,OPTICAL_AUDIO_PLAY
        je      .play
        ja      .audio_control
        mov     ecx,r13d
        sub     ecx,OPTICAL_TRAY_EJECT
        call    atapi_control_tray
        test    eax,eax
        jnz     .restore
        call    fs_optical_forget_medium
        inc     qword [fs_media_generation]
        xor     eax,eax
        jmp     .restore
.toc:
        mov     rcx,r12
        mov     edx,OPTICAL_TOC_BYTES
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .restore
        call    atapi_audio_toc
        test    eax,eax
        js      .restore
        mov     ebx,eax
        mov     rcx,r12
        lea     rdx,[atapi_payload]
        mov     r8d,OPTICAL_TOC_BYTES
        call    fsys_copy_to_user
        test    eax,eax
        cmovz   eax,ebx
        jmp     .restore
.play:
        mov     rcx,r12
        mov     rdx,r14
        call    atapi_audio_play
        jmp     .restore
.audio_control:
        lea     ecx,[r13-OPTICAL_AUDIO_STOP]
        call    atapi_audio_control
        jmp     .restore
.absent:
        mov     eax,APP_ENOENT
.restore:
        mov     ecx,r15d
        call    blk_select_medium
        jmp     .out
.list:
        xor     eax,eax
        xor     ecx,ecx
        lea     rdx,[blk_media]
.next:
        cmp     qword [rdx+BLK_MEDIUM_READ],atapi_read
        jne     .advance
        bts     eax,ecx
.advance:
        add     rdx,BLK_MEDIUM_BYTES
        inc     ecx
        cmp     ecx,BLK_MAX_MEDIA
        jb      .next
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        app_leave
        ret

; Native ATA diagnostics. Transport owns the task-file and the copy to ring 3
; happens only after both SMART sectors have been received.
app_h_ata_diag:
        app_enter
        sub     rsp,2*BLK_SECTOR_SIZE
        mov     r12,[rcx+CPU_FRAME_RSI]
        mov     r13,[rcx+CPU_FRAME_R10]
        mov     r15d,[blk_active_medium]
        cmp     r12,ATA_DIAG_IDLE
        ja      .invalid
        mov     rcx,[rcx+CPU_FRAME_RDX]
        cmp     rcx,BLK_MAX_MEDIA
        jae     .invalid
        call    blk_select_medium
        cmp     qword [blk_ready],0
        je      .absent
        lea     rbx,[ata_pio_smart]
        cmp     qword [blk_backend],ata_read
        je      .supported
        lea     rbx,[ata_ahci_smart]
        cmp     qword [blk_backend],ahci_read
        jne     .unsupported
.supported:
        cmp     r12d,ATA_DIAG_POWER_MODE
        jb      .diagnostic
        je      .power
        ; Bind the user's confirmation to the same media snapshot.
        mov     eax,BLK_EBUSY
        cmp     r13,[fs_media_generation]
        jne     .restore
.power:
        mov     ecx,r12d
        sub     ecx,ATA_DIAG_POWER_MODE
        call    ata_power
        jmp     .restore
.diagnostic:
        cmp     r12d,ATA_DIAG_IDENTIFY
        je      .identify
        test    word [ata_ident+82*2],1
        jz      .unsupported
        cmp     r12d,ATA_DIAG_SMART_ENABLE
        jae     .toggle
        test    word [ata_ident+85*2],1
        jz      .disabled
        cmp     r12d,ATA_DIAG_SMART_STATUS
        je      .status

        mov     rcx,r13
        mov     edx,2*BLK_SECTOR_SIZE
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .restore
        mov     ecx,ATA_SMART_ATTRS
        lea     rdx,[rsp+32]
        call    rbx
        test    eax,eax
        jnz     .restore
        mov     ecx,ATA_SMART_THRESHOLDS
        lea     rdx,[rsp+32+BLK_SECTOR_SIZE]
        call    rbx
        test    eax,eax
        jnz     .restore
        lea     rdx,[rsp+32]
        mov     r8d,2*BLK_SECTOR_SIZE
        jmp     .copy
.identify:
        mov     rcx,r13
        mov     edx,BLK_SECTOR_SIZE
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .restore
        lea     rdx,[ata_ident]
        mov     r8d,BLK_SECTOR_SIZE
.copy:
        mov     rcx,r13
        call    fsys_copy_to_user
        jmp     .restore
.status:
        mov     ecx,ATA_SMART_STATUS
        xor     edx,edx
        call    rbx
        test    eax,eax
        jnz     .restore
        cmp     dx,ATA_SMART_SIGNATURE
        je      .restore
        mov     eax,ATA_HEALTH_FAILED
        cmp     dx,ATA_SMART_FAIL_SIGNATURE
        je      .restore
        mov     eax,APP_EIO
        jmp     .restore
.disabled:
        mov     eax,APP_ENOTREADY
        cmp     r12d,ATA_DIAG_SMART_STATUS
        jne     .restore
        mov     eax,ATA_HEALTH_DISABLED
        jmp     .restore
.toggle:
        cmp     byte [blk_readonly],0
        jne     .denied
        mov     ecx,ATA_SMART_ENABLE
        cmp     r12d,ATA_DIAG_SMART_ENABLE
        je      .apply
        mov     ecx,ATA_SMART_DISABLE
.apply:
        xor     edx,edx
        call    rbx
        test    eax,eax
        jnz     .restore
        movzx   edx,byte [ata_ident+85*2]
        mov     ecx,edx
        and     ecx,not 1
        cmp     r12d,ATA_DIAG_SMART_ENABLE
        sete    al
        or      ecx,eax
        mov     byte [ata_ident+85*2],cl
        cmp     byte [ata_ident+510],0xa5
        jne     .ok
        ; Preserve CHECKSUM for the updated on-demand IDENTIFY copy.
        sub     edx,ecx
        add     byte [ata_ident+511],dl
.ok:
        xor     eax,eax
        jmp     .restore
.invalid:
        mov     eax,APP_EINVAL
        jmp     .restore
.absent:
        mov     eax,APP_ENOENT
        jmp     .restore
.unsupported:
        mov     eax,APP_ENOTSUP
        jmp     .restore
.denied:
        mov     eax,FS_EPERM
.restore:
        mov     ecx,r15d
        call    blk_select_medium
        add     rsp,2*BLK_SECTOR_SIZE
        app_leave
        ret

; Return only the fixed-size controller health log. No caller-selected
; opcode, DMA address or admin command parameters cross this interface.
app_h_nvme_health:
        app_enter
        mov     r14,[rcx+CPU_FRAME_RSI]
        mov     rbx,[rcx+CPU_FRAME_RDX]
        mov     eax,APP_ENOTREADY
        cmp     rbx,BLK_MAX_MEDIA
        jae     .out
        cmp     ebx,[blk_active_medium]
        jne     .saved
        cmp     qword [blk_backend],nvme_read
        jne     .out
        jmp     .validate
.saved:
        imul    edx,ebx,BLK_MEDIUM_BYTES
        cmp     qword [blk_media+rdx+BLK_MEDIUM_READ],nvme_read
        jne     .out
.validate:
        mov     rcx,r14
        mov     edx,NVME_HEALTH_BYTES
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        imul    ebx,NVME_MEDIA_SIZE
        mov     r12,[nvme_media+rbx+nm_host]
        call    nvme_read_health
        test    eax,eax
        jnz     .out
        mov     rcx,r14
        mov     rdx,[r12+nh_buffer]
        mov     r8d,NVME_HEALTH_BYTES
        call    fsys_copy_to_user
.out:
        cdqe
        app_leave
        ret
