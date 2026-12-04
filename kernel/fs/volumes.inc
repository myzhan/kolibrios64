; FAT32 volumes on the boot medium and discovered external media. Each volume owns its
; geometry and FAT. Directory and sector scratch are shared in ring 0.
FS_MAX_VOLUMES = 4
FS_IMAGE_FIRST = FS_MAX_VOLUMES + TMPDISK_COUNT
FS_IMAGE_PARTS = 4
FS_VOLUME_SLOTS = FS_IMAGE_FIRST + IMAGE_DISK_COUNT * FS_IMAGE_PARTS
FS_VOLUME_GEOMETRY = fs_sec_tag - fs_ready
FS_FD_VOLUME = 56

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
        lea     rax, [blk_usb_read]
        cmp     r13, rax
        je      .ahci
        call    blk_usb_init
        call    .scan_optional
        jc      .first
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
        jnz     .sdcard
        ; An accepted IDE candidate has its own slot, even if the full
        ; FAT32 mount later rejects its geometry. Advance past the disk.
        call    fs_scan_medium
        call    .next_medium
        jnc     .ide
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

; Optional removable media without data volumes do not occupy a slot.
.scan_optional:
        sub     rsp, 40
        test    eax, eax
        jnz     .discard
        call    fs_scan_medium
        test    eax, eax
        jnz     .discard
        call    .next_medium
        jmp     .scanned
.discard:
        mov     qword [blk_ready], 0
        mov     qword [blk_backend], 0
        mov     qword [blk_write_backend], 0
        clc
.scanned:
        lea     rsp, [rsp + 40]       ; retain the capacity carry flag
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
; itself is external. Share the FAT32 candidate test with ATA and AHCI.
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
        jne     .out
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
        jne     .error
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
        mov     rdi, rdx
        lea     rsi, [rsp + 32]
        mov     rdx, rsi
        mov     rax, r8
        mov     r8d, 1
        call    rax
        test    eax, eax
        jnz     .skip
        call    fs_fat32_probe
        jmp     .out
.skip:
        xor     eax, eax
.out:
        add     rsp, FS_SECTOR_SIZE
        fs_leave
        ret

fs_save_geometry:
        cmp     qword [blk_backend], sdhci_read
        jne     .append
        xor     eax, eax
        mov     edx, [blk_active_medium]
        lea     rcx, [fs_volume_geometry]
.next:
        cmp     eax, [fs_volume_count]
        jae     .append
        cmp     [fs_volume_medium + rax], dl
        jne     .advance
        cmp     qword [rcx], 0         ; vacant partition slot for this SD host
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
        mov     eax, [rcx]
        or      eax, 20202000h
        cmp     eax, '/tmp'
        jne     .image
        movzx   eax, byte [rcx+4]
        sub     eax, '0'
        cmp     eax, TMPDISK_COUNT
        jae     .present
        cmp     byte [rcx+5], '/'
        jne     .present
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
        jne     .present
        imul    r8d, eax, IMAGE_DISK_BYTES
        lea     r8, [image_disks+r8]
        xor     edx, edx
        add     rcx, 4
        cmp     byte [rcx+2], '/'
        jne     .image_part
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
        jne     .present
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
        cmp     word [rcx+1], '1/'
        jne     .present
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
        movzx   eax, byte [fs_volume_medium + rdx]
        cmp     eax, [sdhci_medium]
        jne     .ok
        imul    eax, edx, FS_VOLUME_GEOMETRY
        cmp     qword [fs_volume_geometry + rax], 0
        je      .missing
        call    sdhci_check_card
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
include 'optical.inc'
include 'sdcard.inc'
