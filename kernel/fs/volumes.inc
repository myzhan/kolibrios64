; Filesystem geometry for the boot medium and discovered external media.
; Directory and sector scratch are shared in ring 0.
FS_MAX_VOLUMES = BLK_MAX_MEDIA
FS_IMAGE_FIRST = FS_MAX_VOLUMES + TMPDISK_COUNT
FS_IMAGE_PARTS = 4
FS_VOLUME_SLOTS = FS_IMAGE_FIRST + IMAGE_DISK_COUNT * FS_IMAGE_PARTS
FS_VOLUME_GEOMETRY = fs_sec_tag - fs_ready
FS_FD_VOLUME = 56
FS_FD_DEVICE_DIRECTORY = 2      ; synthetic partition directory
FS_DEVICE_RAM = 1
FS_DEVICE_IDE = 0x10000
FS_DEVICE_SATA = 0x20000
FS_DEVICE_USB = 0x30000
FS_DEVICE_VIRTIO = 0x40000
FS_DEVICE_MMC = 0x50000
FS_DEVICE_NVME = 0x60000

fs_init:
        fs_enter
        call    fs_scan_medium
        test    eax, eax
        jnz     .out
        mov     r13, [blk_backend]
        xor     r12d, r12d
        call    .next_medium
        jc      .first

.virtio:
        call    fs_find_virtio_disk
        test    eax, eax
        jnz     .usb
        call    fs_scan_medium
        test    eax, eax
        jnz     .virtio_discard
        call    .next_medium
        jnc     .virtio
        jmp     .first
.virtio_discard:
        call    blk_virtio_discard
        jmp     .virtio
.usb:
        call    blk_usb_init
        test    eax,eax
        jnz     .ahci
        call    fs_scan_medium
        test    eax,eax
        jnz     .usb_unmountable
        call    .next_medium
        jnc     .usb
        jmp     .first
.usb_unmountable:
        mov     eax,[blk_active_medium]
        mov     rcx,[blk_usb_context+rax*8]
        call    blk_usb_unbind
        jmp     .usb
.ahci:
        lea     rcx, [fs_ata_candidate]
        mov     edx, 1
        call    ahci_find
        test    eax, eax
        jnz     .ide
        ; Once the HBA is started, its DMA slot stays reserved for this
        ; disk, even when the full filesystem mount rejects it.
        call    fs_scan_medium
        call    .next_medium
        jnc     .ahci
        jmp     .first
.ide:
        lea     rcx, [fs_ata_candidate]
        mov     edx, 1
        call    ata_find
        test    eax, eax
        jnz     .nvme
        ; An accepted IDE candidate has its own slot, even if the full
        ; filesystem mount rejects its geometry. Advance past the disk.
        call    fs_scan_medium
        call    .next_medium
        jnc     .ide
        jmp     .first
.nvme:
        call    nvme_find
        test    eax,eax
        jnz     .sdcard
        call    fs_scan_medium
        call    .next_medium
        jnc     .nvme
        jmp     .first
.sdcard:
        cmp     r13, sdhci_read
        je      .first
        call    sdhci_init
        test    eax, eax
        jnz     .first
        call    fs_scan_medium         ; leave the removable block slot registered
.first:
        xor     eax, eax
        call    fs_select_volume
        xor     eax, eax
.out:
        fs_leave
        ret

.next_medium:
        cmp     dword [fs_volume_count], FS_MAX_VOLUMES
        jae     .full
        lea     ecx, [r12 + 1]
        cmp     ecx, BLK_MAX_MEDIA
        jae     .full
        sub     rsp, 40
        inc     r12d
        call    blk_select_medium
        add     rsp, 40
        clc
        ret
.full:
        stc
        ret

; Skip unformatted or unreadable VirtIO devices even when the root volume
; itself is external. Share the filesystem probe with ATA and AHCI.
fs_find_virtio_disk:
        fs_enter
        sub     rsp, FS_SECTOR_SIZE
.next:
        mov     rcx, [mm_boot_state + MM_BOOT_STATE.bootinfo_phys]
        call    blk_init
        test    eax, eax
        jnz     .init_failed
        xor     ecx, ecx
        lea     rdx, [rsp + 32]
        mov     r8d, 1
        call    blk_read
        test    eax, eax
        jnz     .discard
        lea     rdx, [rsp + 32]
        lea     r8, [blk_virtio_read]
        mov     r9, [blk_capacity]
        call    fs_ata_candidate
        test    eax, eax
        jz      .discard
        xor     eax, eax
        jmp     .out
.discard:
        call    blk_virtio_discard
        jmp     .next
.init_failed:
        cmp     eax, BLK_EIO
        jne     .out
        cmp     dword [blk_virtio_next_bdf], PCI_BDF_LIMIT
        jb      .next
        mov     eax, BLK_ENOENT
.out:
        add     rsp, FS_SECTOR_SIZE
        fs_leave
        ret

; Boot discovery probes a whole filesystem or partition without publishing
; it. Unformatted namespaces must not hide the next usable boot namespace.
fs_find_nvme_disk:
        fs_enter
        sub     rsp,FS_SECTOR_SIZE
.next:
        call    nvme_find
        test    eax,eax
        jnz     .out
        xor     ecx,ecx
        lea     rdx,[rsp+32]
        mov     r8d,1
        call    nvme_read
        test    eax,eax
        jnz     .discard
        lea     rdx,[rsp+32]
        lea     r8,[nvme_read]
        mov     r9,[blk_capacity]
        call    fs_ata_candidate
        test    eax,eax
        jnz     .found
.discard:
        mov     qword [blk_ready],0
        mov     qword [blk_backend],0
        mov     qword [blk_write_backend],0
        jmp     .next
.found:
        xor     eax,eax
.out:
        add     rsp,FS_SECTOR_SIZE
        fs_leave
        ret

; Partition records use native device LBAs, filesystem APIs use 512-byte
; sectors. R12 is the reader. A file-backed image has its own geometry.
fs_partition_scale:
        mov     eax,1
        cmp     r12,nvme_read
        je      .nvme
        cmp     r12,blk_read
        jne     .done
        cmp     qword [blk_backend],nvme_read
        jne     .done
.nvme:
        push    rcx
        imul    ecx,[blk_active_medium],NVME_MEDIA_SIZE
        mov     ecx,[nvme_media+rcx+nm_shift]
        shl     eax,cl
        pop     rcx
.done:
        ret

; A device without supported data partitions is not a USB boot volume.
fs_find_usb_disk:
        fs_enter
        sub     rsp,FS_SECTOR_SIZE
.next:
        call    blk_usb_init
        test    eax,eax
        jnz     .out
        xor     ecx,ecx
        lea     rdx,[rsp+32]
        mov     r8d,1
        call    blk_read
        test    eax,eax
        jnz     .discard
        lea     rdx,[rsp+32]
        lea     r8,[blk_usb_read]
        mov     r9,[blk_capacity]
        call    fs_ata_candidate
        test    eax,eax
        jz      .discard
        xor     eax,eax
        jmp     .out
.discard:
        mov     eax,[blk_active_medium]
        mov     rcx,[blk_usb_context+rax*8]
        call    blk_usb_unbind
        jmp     .next
.out:
        add     rsp,FS_SECTOR_SIZE
        fs_leave
        ret

; A firmware ESP may occupy the first IDE position. Choose a data disk
; using the same FAT32 partition types the mount code understands.
fs_find_ata_disk:
        sub     rsp, 40
        lea     rcx, [fs_ata_candidate]
        xor     edx, edx
        call    ahci_find
        add     rsp, 40
        cmp     eax, BLK_ENOENT
        jne     .out
        lea     rcx, [fs_ata_candidate]
        xor     edx, edx
        jmp     ata_find
.out:
        ret
; RDX sector zero, R8 transport read routine, R9 disk capacity in sectors.
fs_ata_candidate:
        fs_enter
        mov     rsi, rdx
        mov     r12, r8
        mov     r13, r9
        xor     eax, eax
        cmp     word [rsi + FS_BPB_SIG], FS_BPB_SIG_VALUE
        jne     .whole_ext
        call    fs_has_protective_mbr
        test    eax, eax
        jnz     .gpt
        mov     rdi, r13
        call    fs_fat32_probe
        test    eax, eax
        jnz     .out
        mov     rcx, r13
        mov     rdx, r12
        lea     r8, [fs_probe_partition]
        call    fs_mbr_scan
        test    eax,eax
        jnz     .out
.whole_ext:
        xor     ecx,ecx
        mov     rdx,r13
        mov     r8,r12
        call    fs_exfat_probe
        test    eax,eax
        jnz     .out
        xor     ecx,ecx
        mov     rdx,r13
        mov     r8,r12
        call    fs_ntfs_probe
        test    eax,eax
        jnz     .out
        xor     ecx,ecx
        mov     rdx,r13
        mov     r8,r12
        call    fs_ext_probe
        test    eax,eax
        jnz     .out
        xor     ecx,ecx
        mov     rdx,r13
        mov     r8,r12
        call    fs_xfs_probe
        jmp     .out
.gpt:
        mov     rcx, r13
        mov     rdx, r12
        lea     r8, [fs_probe_partition]
        call    fs_gpt_scan
        cmp     eax, 1
        sete    al
        movzx   eax, al
.out:
        fs_leave
        ret
fs_fat32_probe:
        xor     eax, eax
        cmp     word [rsi + FS_BPB_SIG], FS_BPB_SIG_VALUE
        jne     .return
        cmp     word [rsi + FS_BPB_BPS], FS_SECTOR_SIZE
        jne     .return
        cmp     word [rsi + FS_BPB_ROOT_ENTRIES], 0
        jne     .return
        cmp     word [rsi + FS_BPB_SPF_LEGACY], 0
        jne     .return
        cmp     dword [rsi + FS_BPB_SPF], 0
        je      .return
        mov     edx, [rsi + FS_BPB_TOTAL32]
        test    edx, edx
        jz      .return
        cmp     rdx, rdi
        setbe   al
.return:
        ret

fs_scan_medium:
        fs_enter
        sub     rsp, FS_SECTOR_SIZE
        mov     ebp, [fs_volume_publish_count]
        mov     qword [fs_sec_valid], 0
        mov     qword [fs_fat_sector_tag], -1
        mov     qword [fs_iso_cached], -1
        mov     dword [fs_iso_blocks], 0
        cmp     qword [blk_ready], 0
        je      .notready
        cmp     qword [blk_backend], atapi_read
        je      .optical
        xor     ecx, ecx
        lea     rdx, [rsp + 32]
        mov     r8d, 1
        call    blk_read
        test    eax, eax
        jnz     .error
        cmp     word [rsp + 32 + FS_BPB_SIG], FS_BPB_SIG_VALUE
        jne     .whole_ext
        lea     rsi, [rsp + 32]
        call    fs_has_protective_mbr
        test    eax, eax
        jnz     .gpt
        xor     ecx, ecx
        mov     rdx, [blk_capacity]
        call    fs_mount_at
        test    eax, eax
        jz      .superfloppy
        mov     rcx, [blk_capacity]
        lea     rdx, [blk_read]
        lea     r8, [fs_mount_partition]
        call    fs_mbr_scan
        jmp     .scanned
.whole_ext:
        xor     ecx,ecx
        mov     rdx,[blk_capacity]
        call    fs_mount_at
        test    eax,eax
        jz      .superfloppy
        jmp     .error
.gpt:
        mov     rcx, [blk_capacity]
        lea     rdx, [blk_read]
        lea     r8, [fs_mount_partition]
        call    fs_gpt_scan
.scanned:
        cmp     [fs_volume_publish_count], ebp
        je      .error
        jmp     .ok
.superfloppy:
        call    fs_save_geometry
        test    eax, eax
        jnz     .error
.ok:
        xor     eax, eax
        jmp     .out
.optical:
        mov     ecx,[ata_disc_session]
        call    fs_iso_mount
        test    eax, eax
        jz      .superfloppy
        jmp     .error
.notready:
        mov     eax, FS_ENOTREADY
        jmp     .out
.error:
        mov     eax, FS_EIO
.out:
        add     rsp, FS_SECTOR_SIZE
        fs_leave
        ret

fs_mount_partition:
        sub     rsp, 56
        call    fs_mount_at
        test    eax, eax
        jnz     .skip
        mov     [rsp + 32], rdi
        mov     [rsp + 40], rsi
        call    fs_save_geometry
        mov     rdi, [rsp + 32]
        mov     rsi, [rsp + 40]
        test    eax, eax
        jnz     .stop
.skip:
        xor     eax, eax
        cmp     qword [blk_backend], sdhci_read
        je      .return
        cmp     qword [blk_backend],blk_usb_read
        je      .return
        cmp     dword [fs_volume_count], FS_MAX_VOLUMES
        setae   al
.return:
        add     rsp, 56
        ret
.stop:
        mov     eax, 1
        jmp     .return

fs_probe_partition:
        fs_enter
        sub     rsp, FS_SECTOR_SIZE
        mov     r12,rcx
        mov     r13,r8
        mov     rdi, rdx
        lea     rsi, [rsp + 32]
        mov     rdx, rsi
        mov     r8d, 1
        call    r13
        test    eax, eax
        jnz     .try_ext
        call    fs_fat32_probe
        test    eax,eax
        jnz     .out
.try_ext:
        mov     rcx,r12
        mov     rdx,rdi
        mov     r8,r13
        call    fs_exfat_probe
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     rdx,rdi
        mov     r8,r13
        call    fs_ntfs_probe
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     rdx,rdi
        mov     r8,r13
        call    fs_ext_probe
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     rdx,rdi
        mov     r8,r13
        call    fs_xfs_probe
.out:
        add     rsp, FS_SECTOR_SIZE
        fs_leave
        ret

fs_save_geometry:
        cmp     qword [blk_backend], sdhci_read
        je      .removable
        cmp     qword [blk_backend],blk_usb_read
        je      .removable
        cmp     qword [blk_backend],ahci_read
        je      .removable
        cmp     qword [blk_backend],atapi_read
        jne     .append
        cmp     qword [ata_packet_exec],atapi_sata_packet
        jne     .append
.removable:
        xor     eax, eax
        mov     edx, [blk_active_medium]
        lea     rcx, [fs_volume_geometry]
.next:
        cmp     eax, [fs_volume_count]
        jae     .append
        cmp     [fs_volume_medium + rax], dl
        jne     .advance
        cmp     qword [rcx], 0         ; vacant partition slot for this medium
        je      .publish
.advance:
        inc     eax
        add     rcx, FS_VOLUME_GEOMETRY
        jmp     .next
.append:
        mov     eax, [fs_volume_count]
        cmp     eax, FS_MAX_VOLUMES
        jae     .full
        inc     dword [fs_volume_count]
.publish:
        inc     dword [fs_volume_publish_count]
        btr     dword [fs_volume_removable],eax
        cmp     qword [blk_backend],sdhci_read
        je      .mark_removable
        cmp     qword [blk_backend],blk_usb_read
        je      .mark_removable
        cmp     qword [blk_backend],ahci_read
        je      .mark_removable
        cmp     qword [blk_backend],atapi_read
        jne     .device_name
        cmp     qword [ata_packet_exec],atapi_sata_packet
        jne     .device_name
.mark_removable:
        bts     dword [fs_volume_removable],eax
.device_name:
        xor     ecx,ecx
        cmp     qword [blk_backend],blk_ramdisk_read
        jne     .ide_name
        mov     ecx,FS_DEVICE_RAM
        jmp     .store
.ide_name:
        cmp     qword [blk_backend],ata_read
        jne     .sata_name
        mov     ecx,FS_DEVICE_IDE
        jmp     .disk_name
.sata_name:
        cmp     qword [blk_backend],ahci_read
        jne     .usb_name
        mov     ecx,FS_DEVICE_SATA
        jmp     .disk_name
.usb_name:
        cmp     qword [blk_backend],blk_usb_read
        jne     .native_name
        mov     ecx,[blk_active_medium]
        mov     rcx,[blk_usb_context+rcx*8]
        mov     ecx,[rcx+usb_unit_number]
        or      ecx,FS_DEVICE_USB
        jmp     .store
.native_name:
        ; Native buses without a legacy disk number use their mount's
        ; medium index, shared by every partition on the same disk.
        cmp     qword [blk_backend],blk_virtio_read
        je      .virtio_name
        cmp     qword [blk_backend],nvme_read
        jne     .mmc_name
        ; As with optical devices, number published NVMe namespaces
        ; independently of the boot disk and empty removable slots.
        mov     ecx,FS_DEVICE_NVME
        xor     edx,edx
.nvme_index:
        cmp     edx,[blk_active_medium]
        jae     .store
        imul    r8d,edx,BLK_MEDIUM_BYTES
        inc     edx
        cmp     qword [blk_media+r8+BLK_MEDIUM_READ],nvme_read
        jne     .nvme_index
        inc     ecx
        jmp     .nvme_index
.mmc_name:
        cmp     qword [blk_backend],sdhci_read
        jne     .store
        mov     ecx,FS_DEVICE_MMC
        jmp     .medium
.virtio_name:
        mov     ecx,FS_DEVICE_VIRTIO
.medium:
        or      ecx,[blk_active_medium]
        jmp     .store
.disk_name:
        mov     edx,[ata_legacy_index]
        cmp     edx,0xffff
        ja      .no_name
        or      ecx,edx
        jmp     .store
.no_name:
        xor     ecx,ecx
.store:
        mov     [fs_volume_device+rax*4],ecx
        sub     rsp, 40
        call    fs_store_geometry
        add     rsp, 40
        xor     eax, eax
        ret
.full:
        mov     eax, FS_ENOMEM
        ret

; EAX = volume slot to which the currently mounted geometry belongs.
fs_store_geometry:
        mov     dword [fs_label_lengths+rax*4],-1
        xor     ecx,ecx
        mov     edx,[fs_ntfs_active]
        or      edx,[fs_exfat_active]
        sete    cl
        add     ecx,ecx                ; FAT clusters start at two, bitmap bits at zero
        mov     [fs_space_cursor+rax*8],rcx
        mov     qword [fs_space_free+rax*8],0
        mov     ecx, [blk_active_medium]
        mov     [fs_volume_medium+rax], cl
        imul    eax, FS_VOLUME_GEOMETRY
        lea     rdi, [fs_volume_geometry + rax]
        lea     rsi, [fs_ready]
        mov     ecx, FS_VOLUME_GEOMETRY / 8
        rep     movsq
        ret

; EAX = valid volume index. Preserve all other registers and restore
; the fault state before allowing another write on this volume.
fs_select_volume:
        cmp     eax, [fs_active_volume]
        je      .done
        push    rcx
        push    rsi
        push    rdi
        movsxd  rsi, dword [fs_active_volume]
        test    rsi, rsi
        js      .load
        mov     cl, [fs_write_failed]
        mov     [fs_volume_failed + rsi], cl
.load:
        movzx   ecx, byte [fs_volume_medium+rax]
        cmp     ecx, [blk_active_medium]
        je      .geometry
        call    blk_select_medium
        mov     qword [fs_sec_valid], 0
        mov     qword [fs_fat_sector_tag], -1
        mov     qword [fs_iso_cached], -1
.geometry:
        call    fs_ntfs_mft_reset
        mov     byte [fs_stream_upcase_ready],0
        mov     dword [fs_ext_dir_inode],0
        mov     [fs_active_volume], eax
        mov     cl, [fs_volume_failed + rax]
        mov     [fs_write_failed], cl
        imul    eax, FS_VOLUME_GEOMETRY
        lea     rsi, [fs_volume_geometry + rax]
        lea     rdi, [fs_ready]
        mov     ecx, FS_VOLUME_GEOMETRY / 8
        rep     movsq
        pop     rdi
        pop     rsi
        pop     rcx
.done:
        ret

; RCX = kernel path. Return its volume index in EDX and the local path
; in RCX. Unqualified paths always use volume 0, including the menu apps.
fs_path_volume:
        xor     edx, edx
        cmp     byte [rcx], 0
        je      .present
        call    fs_device_prefix
        test    eax,eax
        jz      .tmpdisk
        cmp     byte [r9],0
        je      .device_directory
        inc     r9
        cmp     byte [r9],0
        je      .device_directory
        movzx   r8d,byte [r9]
        sub     r8d,'1'
        cmp     r8d,FS_MAX_VOLUMES
        jae     .missing
        inc     r9
        cmp     byte [r9],0
        je      .device_partition
        cmp     byte [r9],'/'
        jne     .missing
.device_partition:
        cmp     edx,[fs_volume_count]
        jae     .missing
        cmp     eax,[fs_volume_device+rdx*4]
        jne     .device_next
        test    r8d,r8d
        je      .device_local
        dec     r8d
.device_next:
        inc     edx
        jmp     .device_partition
.device_local:
        mov     rcx,r9
        jmp     .present
.device_directory:
        call    fs_device_partitions
        test    eax,eax
        je      .missing
        mov     eax,FS_EPERM
        ret
.tmpdisk:
        mov     eax, [rcx]
        or      eax, 20202000h
        cmp     eax, '/tmp'
        jne     .image
        movzx   eax, byte [rcx+4]
        sub     eax, '0'
        cmp     eax, TMPDISK_COUNT
        jae     .present
        cmp     byte [rcx+5], '/'
        je      .tmp_root
        cmp     byte [rcx+5], 0
        jne     .present
.tmp_root:
        bt      dword [tmpdisk_present], eax
        jnc     .missing
        lea     edx, [rax+FS_MAX_VOLUMES]
        add     rcx, 5
        xor     eax, eax
        ret
.image:
        mov     eax, dword [rcx]
        or      eax, 00202000h
        and     eax, 00ffffffh
        cmp     eax, '/vd'
        jne     .optical_path
        movzx   eax, byte [rcx+3]
        sub     eax, '0'
        cmp     eax, IMAGE_DISK_COUNT
        jae     .present
        cmp     byte [rcx+4], '/'
        je      .image_root
        cmp     byte [rcx+4], 0
        jne     .present
.image_root:
        imul    r8d, eax, IMAGE_DISK_BYTES
        lea     r8, [image_disks+r8]
        xor     edx, edx
        add     rcx, 4
        cmp     byte [rcx], 0
        je      .image_part
        cmp     byte [rcx+1], 0
        je      .image_part
        cmp     byte [rcx+2], '/'
        je      .image_partition
        cmp     byte [rcx+2], 0
        jne     .image_part
.image_partition:
        movzx   edx, byte [rcx+1]
        sub     edx, '1'
        cmp     edx, FS_IMAGE_PARTS
        jae     .image_default
        add     rcx, 2
        jmp     .image_part
.image_default:
        xor     edx, edx
.image_part:
        cmp     edx, [r8+image_parts]
        jae     .missing
        imul    eax, FS_IMAGE_PARTS
        lea     edx, [rax+rdx+FS_IMAGE_FIRST]
        xor     eax, eax
        ret
.optical_path:
        lea     r9, [atapi_pio_packet]
        cmp     eax, '/cd'
        je      .optical_number
        lea     r9, [atapi_sata_packet]
        cmp     eax, '/sr'
        jne     .numeric
.optical_number:
        movzx   r8d, byte [rcx+3]
        sub     r8d, '0'
        cmp     r8d, FS_MAX_VOLUMES
        jae     .present
        cmp     byte [rcx+4], '/'
        je      .optical_root
        cmp     byte [rcx+4], 0
        jne     .present
.optical_root:
        sub     rsp, 56
        mov     [rsp+32], rcx
        mov     [rsp+40], r8
        mov     [rsp+48], r9
        call    fs_optical_discover
        mov     rcx, [rsp+32]
        mov     r8, [rsp+40]
        mov     r9, [rsp+48]
        add     rsp, 56
        xor     edx, edx
.optical_volume:
        cmp     edx, [fs_volume_count]
        jae     .missing
        movzx   eax, byte [fs_volume_medium+rdx]
        imul    eax, BLK_MEDIUM_BYTES
        cmp     qword [blk_media+rax+BLK_MEDIUM_READ], atapi_read
        jne     .optical_next
        cmp     [blk_media+rax+BLK_MEDIUM_ATA+ata_packet_exec-ata_capacity], r9
        jne     .optical_next
        test    r8d, r8d
        jz      .optical_local
        dec     r8d
.optical_next:
        inc     edx
        jmp     .optical_volume
.optical_local:
        add     rcx, 4
        cmp     byte [rcx], '/'
        jne     .present
        cmp     byte [rcx+1], '1'
        jne     .present
        cmp     byte [rcx+2], '/'
        je      .optical_partition
        cmp     byte [rcx+2], 0
        jne     .present
.optical_partition:
        add     rcx, 2
        jmp     .present
.numeric:
        cmp     byte [rcx + 1], ':'
        jne     .present
        movzx   edx, byte [rcx]
        sub     edx, '0'
        cmp     edx, FS_MAX_VOLUMES
        jae     .invalid
        cmp     byte [rcx + 2], '/'
        jne     .invalid
        add     rcx, 2
.present:
        cmp     edx, [fs_volume_count]
        jae     .missing
        bt      dword [fs_volume_removable],edx
        jnc     .ok
        movzx   eax, byte [fs_volume_medium + rdx]
        imul    r10d,eax,BLK_MEDIUM_BYTES
        ; An optical tray keeps its volume while empty so a pathname
        ; lookup can mount the disc when it is reloaded.
        cmp     qword [blk_media+r10+BLK_MEDIUM_READ],atapi_read
        je      .sata_present
        imul    r10d,edx,FS_VOLUME_GEOMETRY
        cmp     qword [fs_volume_geometry+r10],0
        je      .missing
        cmp     eax, [sdhci_medium]
        jne     .sata_present
        call    sdhci_check_card
        jc      .missing
        jmp     .ok
.sata_present:
        imul    r10d,eax,AHCI_DEVICE_BYTES
        cmp     byte [ahci_devices+r10+AHCI_DEVICE_PHASE],AHCI_PHASE_BOUND
        jne     .ok
        call    ahci_check_index
        jc      .missing
.ok:
        xor     eax, eax
        ret
.invalid:
        mov     eax, FS_EINVAL
        ret
.missing:
        mov     eax, FS_ENOENT
        ret

include 'tmpdisk.inc'
include 'image.inc'
include 'iso9660.inc'
include 'ext.inc'
include 'ext-checksum.inc'
include 'ro-copy.inc'
include 'optical.inc'
include 'sdcard.inc'
include 'device-directory.inc'
include 'usb-media.inc'
include 'ahci-media.inc'
