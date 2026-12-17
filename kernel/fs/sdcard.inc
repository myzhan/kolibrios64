; Run in the serialized desktop pump. A removable slot keeps its number
; across cards. The geometry, cached pages and open objects belong to one
; insertion and must be retired before probing the next one.
fs_sdhci_poll:
        cmp     qword [sdhci_host], 0
        je      .idle
        fs_enter
        mov     rbx, [sdhci_host]
        mov     r12d, [rbx + SDHCI_STATUS]
        and     r12d, SDHCI_CARD_CHANGE
        mov     eax, [rbx + SDHCI_PRESENT]
        and     eax, SDHCI_CARD
        xor     r13d, r13d
        cmp     eax, SDHCI_CARD
        sete    r13b
        test    r12d, r12d
        jnz     .change
        cmp     [sdhci_inserted], r13b
        jne     .change
        cmp     byte [sdhci_online], 0
        je      .out
        cmp     byte [sdhci_dead], 0
        je      .out
        xor     ebp, ebp                ; a fault alone does not warrant a retry
        jmp     .detach
.change:
        mov     [rbx + SDHCI_STATUS], r12d
        mov     [sdhci_inserted], r13b
        mov     ebp, r13d                ; probe only stable insertions
.detach:
        mov     r14d, [fs_active_volume]
        test    r14d, r14d
        js      .out
        mov     r15d, [blk_active_medium]
        mov     al, [fs_write_failed]
        mov     [fs_volume_failed + r14], al
        mov     dword [fs_active_volume], -1
        mov     ecx, [sdhci_medium]
        call    blk_select_medium
        cmp     byte [sdhci_online], 0
        je      .probe
        call    sdhci_disconnect
        mov     ecx,[sdhci_medium]
        call    fs_forget_removable_medium
.probe:
        test    ebp, ebp
        jz      .restore
        call    sdhci_connect
        test    eax, eax
        jnz     .restore
        call    fs_scan_medium
.restore:
        mov     qword [fs_sec_valid], 0
        mov     qword [fs_fat_sector_tag], -1
        mov     qword [fs_iso_cached], -1
        mov     eax, r14d
        call    fs_select_volume
        ; An image transfer may have temporarily selected a backing disk.
        mov     ecx, r15d
        call    blk_select_medium
        inc     qword [fs_media_generation]
.out:
        fs_leave
.idle:
        ret

; ECX = physical medium whose files, volumes and image disks are stale.
fs_forget_removable_medium:
        fs_enter
        xor     ebx, ebx
        mov     r14d,ecx
.physical:
        cmp     ebx, [fs_volume_count]
        jae     .images
        cmp     [fs_volume_medium + rbx], r14b
        jne     .next_volume
        mov     ecx, ebx
        call    fs_retire_removable_volume
.next_volume:
        inc     ebx
        jmp     .physical
.images:
        xor     ebx, ebx
        lea     rsi, [image_disks]
.image:
        cmp     qword [rsi + image_map], 0
        je      .next_image
        cmp     [rsi + image_host_dev], r14
        jne     .next_image
        imul    r12d, ebx, FS_IMAGE_PARTS
        add     r12d, FS_IMAGE_FIRST
        mov     r13d, [rsi + image_parts]
.image_volumes:
        test    r13d, r13d
        jz      .reset_image
        mov     ecx, r12d
        call    fs_retire_removable_volume
        inc     r12d
        dec     r13d
        jmp     .image_volumes
.reset_image:
        mov     ecx, ebx
        call    fs_image_reset
.next_image:
        add     rsi, IMAGE_DISK_BYTES
        inc     ebx
        cmp     ebx, IMAGE_DISK_COUNT
        jb      .image
        fs_leave
        ret

; ECX volume. Leave stale handles allocated until their owner closes them.
; Staged FAT chains cannot be freed safely once their medium is gone.
fs_retire_removable_volume:
        fs_enter
        mov     ebx, ecx
        call    fsys_retire_system_dir
        mov     byte [fs_volume_failed + rbx], 0
        mov     byte [fs_volume_hints_clear + rbx], 0
        mov     dword [fs_volume_scan + rbx*4], 2
        cmp     ebx,FS_MAX_VOLUMES
        jae     .clear_geometry
        mov     dword [fs_volume_device+rbx*4],0
.clear_geometry:
        imul    eax, ebx, FS_VOLUME_GEOMETRY
        lea     rdi, [fs_volume_geometry + rax]
        mov     ecx, FS_VOLUME_GEOMETRY / 8
        xor     eax, eax
        cld
        rep     stosq
        lea     rdx, [fs_fd_table]
        call    .retire_fds
        lea     rsi, [app_task_slots]
        mov     r12d, APP_PROCESS_LIMIT
.task:
        cmp     byte [rsi + task_status], APP_TASK_LIVE
        jne     .next_task
        cmp     byte [rsi+task_tree_live],0
        je      .stream
        cmp     ebx,[rsi+task_tree_target]
        jne     .stream
        mov     byte [rsi+task_tree_lost],1
.stream:
        lea     rdi, [rsi + task_fs_stream]
        cmp     byte [rdi + FS_STREAM_PATH], 0
        je      .files
        cmp     [rdi + FS_STREAM_VOLUME], bl
        jne     .files
        fs_init_staged rdi
        mov     byte [rdi + FS_STREAM_PATH], 0
.files:
        lea     rdx, [rsi + task_fds]
        call    .retire_fds
.next_task:
        add     rsi, APP_TASK_SIZE
        dec     r12d
        jnz     .task
        fs_leave
        ret
.retire_fds:
        mov     ecx, FS_MAX_FDS
.fd:
        cmp     qword [rdx + FS_FD_IN_USE], 0
        je      .next_fd
        cmp     [rdx + FS_FD_VOLUME], rbx
        jne     .next_fd
        mov     qword [rdx + FS_FD_VOLUME], -1
.next_fd:
        add     rdx, FS_FD_SIZE
        dec     ecx
        jnz     .fd
        ret

; RBX descriptor. Do not allow cached reads across a pending card change.
fs_select_fd_volume:
        mov     eax, [rbx + FS_FD_VOLUME]
        test    eax, eax
        js      .stale
        sub     rsp, 40
        call    fs_select_volume
        add     rsp, 40
        cmp     qword [blk_backend], sdhci_read
        jne     .sata
        call    sdhci_check_card
        jc      .stale
        jmp     .optical
.sata:
        cmp     qword [blk_backend],ahci_read
        jne     .optical
        mov     eax,[blk_active_medium]
        call    ahci_check_index
        jc      .stale
.optical:
        jmp     fs_optical_validate_fd
.stale:
        mov     eax, FS_EIO
        ret
