; Host file pins are independent of application handles. The sector/offset
; identify the directory entry; the first cluster also catches file aliases.
; RAX entry LBA, RCX offset, R9 cluster (0 omits alias check), R10 volume.
; Return EDX status. Preserve EAX and the entry coordinates.
fs_image_pin:
        lea     rdx, [image_disks]
        mov     r11d, IMAGE_DISK_COUNT
.next:
        cmp     dword [rdx+image_parts], 0
        je      .advance
        cmp     [rdx+image_host_vol], r10
        jne     .advance
        cmp     [rdx+image_entry], rax
        jne     .cluster
        cmp     [rdx+image_offset], rcx
        je      .busy
.cluster:
        test    r9,r9
        jz      .advance
        cmp     [rdx+image_first], r9
        je      .busy
.advance:
        add     rdx, IMAGE_DISK_BYTES
        dec     r11d
        jnz     .next
        xor     edx, edx
        ret
.busy:
        mov     edx, FS_EBUSY
        ret

; RCX = kernel path, EDX bit 0 requests write access, bit 1 requires ISO.
; Return EAX = allocated device ID or a signed error. No filesystem calls
; occur inside the driver after its cluster map has been published.
fs_image_attach:
        fs_enter
        sub     rsp, 16
        mov     [rsp+40], rcx
        mov     [rsp+32], edx
        mov     [rsp+52], edx
        mov     dword [rsp+48],0
        mov     r15d, [fs_active_volume]
        call    fs_path_volume
        test    eax,eax
        jnz     .out
        cmp     edx, FS_MAX_VOLUMES
        jae     .unsupported            ; never recurse through another virtual device
        mov     eax, edx
        call    fs_select_volume
        cmp     dword [fs_xfs_version],0
        jne     .unsupported
        cmp     dword [fs_ext_inodes],0
        jne     .unsupported
        cmp     dword [fs_exfat_active],0
        jne     .unsupported
        cmp     dword [fs_ntfs_active],0
        jne     .unsupported
        cmp     qword [blk_backend], atapi_read
        je      .optical_source
        call    fs_resolve
        test    eax,eax
        jnz     .restore
        test    byte [fs_ent_buf+11], FS_ATTR_DIRECTORY
        jnz     .denied
        test    dword [rsp+32],1
        je      .length
        test    byte [fs_ent_buf+11], FS_ATTR_READ_ONLY
        jnz     .host_readonly
        cmp     byte [blk_readonly], 0
        jne     .host_readonly
        cmp     byte [fs_write_failed], 0
        je      .length
        mov     dword [rsp+48],FS_EIO
        jmp     .length
.host_readonly:
        mov     dword [rsp+48],FS_EPERM
.length:
        mov     ebp, [fs_ent_buf+28]
        test    ebp, ebp
        jz      .invalid
        test    ebp, FS_SECTOR_SIZE-1
        jnz     .invalid
        movzx   r12d, word [fs_ent_buf+20]
        shl     r12d, 16
        mov     r12w, [fs_ent_buf+26]
        and     r12d, FS_FAT32_MASK
        cmp     r12d, 2
        jb      .io
        mov     rax, [fs_entry_lba]
        mov     rcx, [fs_entry_offset]
        xor     r8d, r8d
        mov     r9, r12
        mov     r10d, [fs_active_volume]
        call    fs_check_entry_access
        test    eax, eax
        jnz     .restore

        xor     r14d,r14d
        lea     rbx,[image_disks]
.slot:
        cmp     qword [rbx+image_map],0
        je      .allocate
        add     rbx, IMAGE_DISK_BYTES
        inc     r14d
        cmp     r14d, IMAGE_DISK_COUNT
        jb      .slot
        mov     eax, FS_ENOMEM
        jmp     .restore
.allocate:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .restore
        mov     [rbx+image_map],rdx
        shr     ebp,FS_SECTOR_SHIFT
        mov     [rbx+image_sectors],rbp
        mov     [rbx+image_first],r12
        mov     rax,[fs_spc]
        mov     [rbx+image_spc],rax
        mov     eax,[fs_active_volume]
        mov     [rbx+image_host_vol],rax
        mov     eax,[blk_active_medium]
        mov     [rbx+image_host_dev],rax
        mov     rax,[fs_entry_lba]
        mov     [rbx+image_entry],rax
        mov     rax,[fs_entry_offset]
        mov     [rbx+image_offset],rax
        test    dword [rsp+32],1
        sete    byte [rbx+image_ro]
        mov     rsi, [rsp+40]
        lea     rdi, [rbx+image_name]
        cld
.name:
        lodsb
        stosb
        test    al, al
        jnz     .name

        ; Build the immutable map and require the directory size to agree
        ; with the end of the chain. A cyclic chain cannot pass this test.
        xor     r13d,r13d
.map:
        mov     rcx,r12
        call    fs_fat_entry
        test    eax,eax
        jnz     .discard
        mov     [rsp+32],edx
        mov     rcx,[rbx+image_map]
        mov     edx,r13d
        mov     r8d,1
        call    blk_image_map_slot
        test    rax,rax
        jz      .map_oom
        mov     rdi,rax
        mov     rcx,r12
        call    fs_cluster_lba
        mov     [rdi],rax
        mov     r12d,[rsp+32]
        sub     rbp,[rbx+image_spc]
        jle     .end_chain
        inc     r13d
        jmp     .map
.end_chain:
        cmp     r12d, FS_FAT32_EOC_MIN
        jb      .map_error
        lea     ecx,[r14+IMAGE_MEDIUM_FIRST]
        imul    eax,ecx,BLK_MEDIUM_BYTES
        lea     rdi,[blk_media+rax]
        mov     qword [rdi+BLK_MEDIUM_READY],1
        lea     rax,[blk_image_read]
        mov     [rdi+BLK_MEDIUM_READ],rax
        lea     rax,[blk_image_write]
        mov     [rdi+BLK_MEDIUM_WRITE],rax
        mov     rax,[rbx+image_sectors]
        mov     [rdi+BLK_MEDIUM_CAPACITY],rax
        mov     al,[rbx+image_ro]
        mov     [rdi+BLK_MEDIUM_READONLY],al

        ; Park the currently selected volume before changing geometry.
        imul    eax,r14d,FS_IMAGE_PARTS
        add     eax,FS_IMAGE_FIRST
        mov     [fs_volume_medium+rax],cl
        call    fs_select_volume
        mov     ecx,r14d
        mov     edx,[rsp+52]
        call    fs_image_scan
        test    eax,eax
        jnz     .detach
        cmp     dword [fs_iso_blocks],0
        jne     .attached
        mov     eax,[rsp+48]
        test    eax,eax
        jnz     .detach
.attached:
        inc     qword [fs_media_generation]
        mov     eax,r14d
        jmp     .restore

.map_oom:
        mov     eax,FS_ENOMEM
        jmp     .discard
.map_error:
        mov     eax,FS_EIO
.discard:
        mov     ebp,eax
        mov     rcx,[rbx+image_map]
        mov     edx,2
        call    blk_image_free_map
        mov     qword [rbx+image_map],0
        mov     eax,ebp
        jmp     .restore
.detach:
        mov     ebp,eax
        mov     eax,r15d
        call    fs_select_volume
        mov     ecx,r14d
        call    fs_image_reset
        mov     eax,ebp
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
        jmp     .restore
.denied:
        mov     eax,FS_EPERM
        jmp     .restore
.io:
        mov     eax,FS_EIO
        jmp     .restore
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .restore
.optical_source:
        mov     eax,FS_ENOTSUP
.restore:
        mov     ebp,eax
        mov     eax,r15d
        call    fs_select_volume
        mov     eax,ebp
.out:
        add     rsp, 16
        fs_leave
        ret

; ECX = disk ID, EDX = mount flags, first volume slot selected. Populate
; the disk's own partition slots with the existing MBR/GPT scanners.
fs_image_scan:
        fs_enter
        sub     rsp, FS_SECTOR_SIZE
        mov     r15d,ecx
        mov     r13d,edx
        imul    eax,ecx,IMAGE_DISK_BYTES
        lea     r14,[image_disks+rax]
        xor     ecx,ecx
        call    fs_iso_mount
        test    eax,eax
        jz      .iso
        test    r13d,2
        jnz     .out
        xor     ecx,ecx
        lea     rdx,[rsp+32]
        mov     r8d,1
        call    blk_read
        test    eax,eax
        jnz     .out
        lea     rsi,[rsp+32]
        call    fs_has_protective_mbr
        test    eax,eax
        jnz     .gpt

        xor     ecx,ecx
        mov     rdx,[blk_capacity]
        call    fs_image_partition
        test    dword [r14+image_parts], -1
        jnz     .ok
        mov     rcx,[blk_capacity]
        lea     rdx,[blk_read]
        lea     r8,[fs_image_partition]
        call    fs_mbr_scan
        jmp     .scanned
.gpt:
        mov     rcx,[blk_capacity]
        lea     rdx,[blk_read]
        lea     r8,[fs_image_partition]
        call    fs_gpt_scan
.scanned:
        cmp     dword [r14+image_parts],0
        jne     .ok
        mov     eax, FS_EIO
        jmp     .out
.iso:
        mov     byte [r14+image_ro],1
        mov     byte [blk_readonly],1
        mov     dword [r14+image_parts],1
        mov     eax,[fs_active_volume]
        call    fs_store_geometry
.ok:
        xor     eax,eax
.out:
        add     rsp, FS_SECTOR_SIZE
        fs_leave
        ret

; Called by the partition scanners with RCX/RDX = start and sectors.
; R14/R15 are scanner locals, so use the selected medium to recover the ID.
fs_image_partition:
        fs_enter
        call    fs_mount_at
        test    eax,eax
        jnz     .skip
        mov     ebx,[blk_active_medium]
        sub     ebx,IMAGE_MEDIUM_FIRST
        imul    eax,ebx,IMAGE_DISK_BYTES
        lea     rbp,[image_disks+rax]
        imul    eax,ebx,FS_IMAGE_PARTS
        add     eax,[rbp+image_parts]
        add     eax,FS_IMAGE_FIRST
        call    fs_store_geometry
        inc     dword [rbp+image_parts]
        cmp     dword [rbp+image_parts],FS_IMAGE_PARTS
        sete    al
        movzx   eax,al
        jmp     .out
.skip:
        xor     eax,eax
.out:
        fs_leave
        ret

; Disk record and cache geometry are removed only after busy checks.
fs_image_detach:
        fs_enter
        cmp     ecx, IMAGE_DISK_COUNT
        jae     .invalid
        mov     r12d,ecx
        imul    eax,ecx,IMAGE_DISK_BYTES
        lea     rbx,[image_disks+rax]
        mov     r13d,[rbx+image_parts]
        test    r13d,r13d
        jz      .missing
        imul    ebp,ecx,FS_IMAGE_PARTS
        add     ebp,FS_IMAGE_FIRST
        xor     edi,edi
.busy:
        lea     ecx,[rbp+rdi]
        call    fs_tmpdisk_busy
        test    eax,eax
        jnz     .out
        inc     edi
        cmp     edi,r13d
        jb      .busy
        mov     eax,[fs_active_volume]
        sub     eax,ebp
        cmp     eax,r13d
        jae     .reset
        xor     eax,eax
        call    fs_select_volume
.reset:
        mov     ecx,r12d
        call    fs_image_reset
        inc     qword [fs_media_generation]
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
        jmp     .out
.missing:
        mov     eax,FS_ENOENT
.out:
        fs_leave
        ret

; ECX = ID. Caller has already switched off this medium.
fs_image_reset:
        fs_enter
        mov     ebx,ecx
        imul    eax,ebx,IMAGE_DISK_BYTES
        lea     rbp,[image_disks+rax]
        mov     rcx,[rbp+image_map]
        mov     edx,2
        call    blk_image_free_map
        mov     rdi,rbp
        mov     ecx,IMAGE_DISK_BYTES/8
        xor     eax,eax
        rep     stosq
        lea     eax,[rbx+IMAGE_MEDIUM_FIRST]
        imul    eax,BLK_MEDIUM_BYTES
        lea     rdi,[blk_media+rax]
        mov     ecx,BLK_MEDIUM_BYTES/8
        xor     eax,eax
        rep     stosq
        imul    ebx,FS_IMAGE_PARTS
        add     ebx,FS_IMAGE_FIRST
        mov     ecx,FS_IMAGE_PARTS
.volume:
        mov     byte [fs_volume_failed+rbx],0
        mov     byte [fs_volume_hints_clear+rbx],0
        mov     dword [fs_volume_scan+rbx*4],2
        imul    eax,ebx,FS_VOLUME_GEOMETRY
        lea     rdi,[fs_volume_geometry+rax]
        push    rcx
        mov     ecx,FS_VOLUME_GEOMETRY/8
        xor     eax,eax
        rep     stosq
        pop     rcx
        inc     ebx
        loop    .volume
        fs_leave
        ret
