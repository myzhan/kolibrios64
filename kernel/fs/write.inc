; Single-mount FAT32 mutations. Publish data and its FAT chain before
; publishing the directory entry. The old chain is freed after commit.
FS_FD_ENTRY_LBA = 40
FS_FD_ENTRY_OFFSET = 48

virtual at 0
        fs_staged_head  dq ?
        fs_staged_tail  dq ?
        fs_staged_size  dq ?
        FS_STAGED_SIZE = $
end virtual
FS_STREAM_PATH = FS_STAGED_SIZE
FS_STREAM_CREATE_ONLY = FS_STREAM_PATH + FS_PATH_MAX
FS_STREAM_VOLUME = FS_STREAM_CREATE_ONLY + 4
FS_STREAM_SIZE = FS_STREAM_CREATE_ONLY + 8

macro fs_init_staged address
        mov     qword [address + fs_staged_head], 0
        mov     qword [address + fs_staged_tail], 0
        mov     qword [address + fs_staged_size], 0
end macro

; RCX = path. Return its lookup status; the parent and normalised name
; are retained even when the last component does not yet exist.
fs_write_find:
        fs_enter
        mov     byte [fs_write_lfn_count], 0
        mov     qword [fs_free_lba], 0
        mov     qword [fs_parent], -1
        cmp     dword [fs_xfs_version],0
        jne     .denied
        cmp     dword [fs_ext_inodes],0
        jne     .denied
        cmp     dword [fs_iso_blocks], 0
        jne     .denied
        cmp     dword [fs_exfat_active],0
        jne     .denied
        cmp     dword [fs_ntfs_active],0
        jne     .denied
        mov     rsi, rcx
        xor     ebx, ebx
        xor     r12d, r12d
.length:
        mov     al, [rsi + rbx]
        test    al, al
        jz      .split
        inc     ebx
        cmp     ebx, FS_PATH_MAX
        jae     .invalid
        cmp     al, '/'
        cmove   r12d, ebx
        jmp     .length
.split:
        mov     r13d, ebx
        sub     r13d, r12d
        jz      .invalid
        lea     r14, [rsi + r12]
        mov     rcx, r14
        mov     edx, r13d
        call    fs_lfn_write_component
        test    eax, eax
        js      .out
        mov     r15d, eax
        lea     rdi, [fs_parent_path]
        mov     ecx, r12d
        cld
        rep     movsb
        mov     byte [rdi], 0
        lea     rcx, [fs_parent_path]
        call    fs_resolve
        test    eax, eax
        jnz     .out
        test    byte [fs_ent_buf + 11], FS_ATTR_DIRECTORY
        jz      .denied
        movzx   ebx, word [fs_ent_buf + 20]
        shl     ebx, 16
        mov     bx, [fs_ent_buf + 26]
        and     ebx, FS_FAT32_MASK
        mov     [fs_parent], rbx
        mov     rcx, r14
        mov     edx, r13d
        call    fs_norm_comp
        xor     ebp, ebp
        test    eax, eax
        lea     rcx, [fs_name_buf]
        cmovz   rbp, rcx
        mov     rcx, r14
        mov     edx, r13d
        call    fs_lfn_prepare
        test    eax, eax
        jnz     .out
        mov     rcx, rbx
        mov     rdx, rbp
        mov     r8d, 3
        call    fs_dir_find
        test    eax, eax
        jz      .existing
        cmp     eax, FS_ENOENT
        jne     .out
        test    rbp, rbp
        jz      .alias
        test    r15d, r15d
        jnz     .alias
        mov     rsi, rbp
        jmp     .save_name
.existing:
        lea     rsi, [fs_ent_buf]
.save_name:
        lea     rdi, [fs_write_name]
        mov     ecx, 11
        rep movsb
        jmp     .out
.alias:
        mov     rcx, r14
        mov     edx, r13d
        call    fs_lfn_choose_alias
        jmp     .out
.invalid:
        mov     eax, FS_EINVAL
        jmp     .out
.denied:
        mov     eax, FS_EPERM
.out:
        fs_leave
        ret

; Clear the optional allocation hints before the first FAT mutation of
; a volume. Unknown hints survive a reset even if a later write fails.
fs_prepare_hints:
        fs_enter
        mov     ebx, [fs_active_volume]
        xor     eax, eax
        cmp     byte [fs_volume_hints_clear + rbx], 0
        jne     .out
        mov     rcx, [fs_info_lba]
        call    fs_clear_info
        test    eax, eax
        jnz     .out
        mov     rcx, [fs_backup_info_lba]
        call    fs_clear_info
        test    eax, eax
        jnz     .out
        mov     byte [fs_volume_hints_clear + rbx], 1
.out:
        fs_leave
        ret

; RCX = FSInfo LBA, or zero if absent. Keep unrecognised sectors intact.
fs_clear_info:
        fs_enter
        xor     eax, eax
        test    rcx, rcx
        jz      .out
        mov     rbx, rcx
        lea     rsi, [fs_bpb_buf]
        mov     rdx, rsi
        mov     r8d, 1
        call    blk_read
        test    eax, eax
        jnz     .out
        cmp     dword [rsi], 0x41615252
        jne     .out
        cmp     dword [rsi + 484], 0x61417272
        jne     .out
        cmp     dword [rsi + 508], 0xaa550000
        jne     .out
        cmp     qword [rsi + 488], -1
        je      .out
        mov     qword [rsi + 488], -1  ; free count and next free cluster
        mov     rcx, rbx
        mov     rdx, rsi
        mov     r8d, 1
        call    blk_write
.out:
        fs_leave
        ret

; RCX = affected cluster, EDX = next link. Write through all FAT mirrors.
fs_fat_store:
        fs_enter
        mov     rbx, rcx
        mov     r15d, edx
        call    fs_prepare_hints
        test    eax, eax
        jnz     .out
        mov     rcx, rbx
        shr     rcx, 7
        add     rcx, [fs_current_fat_lba]
        mov     r12, rcx
        call    fs_fat_sector
        test    eax, eax
        jnz     .failed
        lea     r13, [fs_fat_window]
        mov     edi, ebx
        and     edi, 127
        mov     eax, [r13 + rdi*4]
        xor     ecx, ecx
        test    eax, FS_FAT32_MASK
        setz    cl
        and     eax, not FS_FAT32_MASK
        and     r15d, FS_FAT32_MASK
        xor     edx, edx
        test    r15d, r15d
        setz    dl
        sub     edx, ecx
        mov     [rsp+32], edx           ; new free flag minus old free flag
        or      eax, r15d
        mov     [r13 + rdi*4], eax
        mov     r14, [fs_nfats]
.mirror:
        mov     rcx, r12
        mov     rdx, r13
        mov     r8d, 1
        call    blk_write
        test    eax, eax
        jnz     .failed
        add     r12, [fs_spf]
        dec     r14
        jnz     .mirror
        mov     ecx,[fs_active_volume]
        cmp     rbx,[fs_space_cursor+rcx*8]
        jae     .out
        movsxd  rdx,dword [rsp+32]
        add     [fs_space_free+rcx*8],rdx
        jmp     .out
.failed:
        mov     qword [fs_fat_sector_tag], -1
        mov     byte [fs_write_failed], 1
.out:
        fs_leave
        ret

; Return an allocated EOC cluster in RDX.
fs_alloc_cluster:
        fs_enter
        mov     r13d, [fs_active_volume]
        mov     ebx, [fs_volume_scan + r13*4]
        mov     r14, [fs_clusters]
        lea     r12, [r14 + 2]
.scan:
        mov     rcx, rbx
        call    fs_fat_entry
        test    eax, eax
        jnz     .out
        test    edx, edx
        jz      .claim
        inc     ebx
        cmp     rbx, r12
        jb      .advance
        mov     ebx, 2
.advance:
        dec     r14
        jnz     .scan
        mov     eax, FS_ENOMEM
        jmp     .out
.claim:
        mov     rcx, rbx
        mov     edx, FS_FAT32_MASK
        call    fs_fat_store
        test    eax, eax
        jnz     .out
        lea     ecx, [rbx + 1]
        cmp     rcx, r12
        jb      .save_cursor
        mov     ecx, 2
.save_cursor:
        mov     [fs_volume_scan + r13*4], ecx
        mov     rdx, rbx
.out:
        fs_leave
        ret

; Free a detached chain. Never modify reserved or out-of-range entries.
fs_release_chain:
        fs_enter
        mov     rbx, rcx
        mov     r12, [fs_clusters]
        test    rbx, rbx
        jz      .ok
.link:
        mov     rcx, rbx
        call    fs_fat_entry
        test    eax, eax
        jnz     .out
        mov     r13d, edx
        cmp     r13d, FS_FAT32_EOC_MIN
        jae     .free_link
        cmp     r13d, 2
        jb      .bad
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     r13, rax
        jae     .bad
.free_link:
        mov     rcx, rbx
        xor     edx, edx
        call    fs_fat_store
        test    eax, eax
        jnz     .out
        cmp     r13d, FS_FAT32_EOC_MIN
        jae     .ok
        mov     ebx, r13d
        dec     r12
        jnz     .link
.bad:
        mov     eax, FS_EIO
        jmp     .out
.ok:
        xor     eax, eax
.out:
        fs_leave
        ret

; RCX = cluster, RDX = source, R8 = bytes belonging to this cluster.
; Zero the unused tail so a new directory or a short file starts clean.
fs_fill_cluster:
        fs_enter
        mov     rsi, rdx
        mov     r12, r8
        call    fs_cluster_lba
        mov     r13, rax
        mov     r14, [fs_spc]
        cld
.sector:
        lea     rdi, [fs_write_sector]
        mov     ebx, FS_SECTOR_SIZE
        cmp     r12, rbx
        cmovb   rbx, r12
        mov     rcx, rbx
        rep     movsb
        sub     r12, rbx
        mov     ecx, FS_SECTOR_SIZE
        sub     ecx, ebx
        xor     eax, eax
        rep     stosb
        mov     rcx, r13
        lea     rdx, [fs_write_sector]
        mov     r8d, 1
        call    blk_write
        test    eax, eax
        jnz     .out
        inc     r13
        dec     r14
        jnz     .sector
.out:
        fs_leave
        ret

; Return an available directory entry in fs_entry_lba/offset. The
; append a cluster when a directory has no free entries.
fs_choose_entry:
        cmp     byte [fs_write_lfn_count], 0
        jne     fs_lfn_choose_entry
        fs_enter
        mov     rax, [fs_free_lba]
        test    rax, rax
        jnz     .free
        mov     r12, [fs_dir_tail]
        test    r12, r12
        jz      .full
        call    fs_alloc_cluster
        test    eax, eax
        jnz     .out
        mov     r13, rdx
        mov     rcx, r13
        xor     edx, edx
        xor     r8d, r8d
        call    fs_fill_cluster
        test    eax, eax
        jnz     .release
        mov     rcx, r12
        mov     rdx, r13
        call    fs_fat_store
        test    eax, eax
        jnz     .out
        mov     rcx, r13
        call    fs_cluster_lba
        mov     [fs_free_lba], rax
        mov     qword [fs_free_offset], 0
        mov     qword [fs_free_next_lba], 0
.free:
        mov     [fs_entry_lba], rax
        mov     rax, [fs_free_offset]
        mov     [fs_entry_offset], rax
        xor     eax, eax
        jmp     .out
.release:
        mov     ebx, eax
        mov     rcx, r13
        call    fs_release_chain
        mov     eax, ebx
        jmp     .out
.full:
        mov     eax, FS_ENOMEM
.out:
        fs_leave
        ret

; Publish fs_write_entry at the selected directory location.
fs_commit_entry:
        cmp     byte [fs_write_lfn_count], 0
        jne     fs_lfn_commit
        fs_enter
.read:
        mov     rcx, [fs_entry_lba]
        call    fs_sec_read
        test    eax, eax
        jnz     .out
        lea     rdi, [fs_sec_cache]
        add     rdi, [fs_entry_offset]
        cmp     byte [rdi], FS_DIR_END
        jne     .replace
        cmp     qword [fs_entry_offset], FS_SECTOR_SIZE - FS_ENTRY_SIZE
        je      .next_sector
        mov     byte [rdi + FS_ENTRY_SIZE], FS_DIR_END
        jmp     .replace
.next_sector:
        mov     rbx, [fs_free_next_lba]
        test    rbx, rbx
        jz      .replace
        mov     qword [fs_free_next_lba], 0
        mov     rcx, rbx
        call    fs_sec_read
        test    eax, eax
        jnz     .out
        cmp     byte [fs_sec_cache], FS_DIR_END
        je      .read
        mov     byte [fs_sec_cache], FS_DIR_END
        mov     rcx, rbx
        lea     rdx, [fs_sec_cache]
        mov     r8d, 1
        call    blk_write
        test    eax, eax
        jz      .read
        jmp     .failed
.replace:
        lea     rsi, [fs_write_entry]
        mov     ecx, FS_ENTRY_SIZE / 8
        rep     movsq
        mov     rcx, [fs_entry_lba]
        lea     rdx, [fs_sec_cache]
        mov     r8d, 1
        call    blk_write
        test    eax, eax
        jz      .out
.failed:
        mov     qword [fs_sec_valid], 0
        mov     byte [fs_write_failed], 1
.out:
        fs_leave
        ret

; RAX/RCX = directory location, RDX = descriptor table. R9/R10
; optionally identify a nonempty chain by first cluster and volume.
; R13 = one validated stream descriptor to exclude, or zero.
fs_entry_in_table:
        mov     r8d, FS_MAX_FDS
.next:
        cmp     rdx,r13
        je      .advance
        cmp     qword [rdx + FS_FD_IN_USE], 0
        je      .advance
        cmp     [rdx + FS_FD_VOLUME], r10
        jne     .advance
        cmp     [rdx + FS_FD_ENTRY_LBA], rax
        jne     .chain
        cmp     dword [fs_exfat_active],0
        jne     .busy
        cmp     [rdx + FS_FD_ENTRY_OFFSET], rcx
        je      .busy
.chain:
        test    r9, r9
        jz      .advance
        cmp     [rdx + FS_FD_CLUSTER], r9
        jne     .advance
        jmp     .busy
.advance:
        add     rdx, FS_FD_SIZE
        dec     r8d
        jnz     .next
        xor     edx, edx
        ret
.busy:
        mov     edx, FS_EBUSY
        ret

; Existing open descriptors pin their on-disk directory slot.
fs_entry_check_access:
        xor     r9d, r9d
fs_tree_root_access:
        mov     rax, [fs_entry_lba]
        mov     rcx, [fs_entry_offset]
        movzx   r8d, byte [fs_ent_buf + 11]
        mov     r10d, [fs_active_volume]
; RAX = directory LBA, RCX = slot offset, R8B = entry attributes.
fs_check_entry_access:
        xor     edx,edx
fs_check_entry_except_fd:
        fs_enter
        mov     r13,rdx
        test    r8b, FS_ATTR_READ_ONLY
        jnz     .readonly
        cmp     dword [fs_ntfs_active],0
        jne     .descriptors
        cmp     dword [fs_exfat_active],0
        jne     .descriptors
        call    fs_image_pin
        test    edx, edx
        jnz     .result
.descriptors:
        lea     rdx, [fs_fd_table]
        call    fs_entry_in_table
        test    edx, edx
        jnz     .result
        lea     rbx, [app_task_slots]
        mov     r12d, APP_PROCESS_LIMIT
.task:
        cmp     rbx, [app_task_running]
        je      .advance
        cmp     byte [rbx + task_status], APP_TASK_LIVE
        jne     .advance
        lea     rdx, [rbx + task_fds]
        call    fs_entry_in_table
        test    edx, edx
        jnz     .result
.advance:
        add     rbx, APP_TASK_SIZE
        dec     r12d
        jnz     .task
.result:
        mov     eax, edx
        jmp     .out
.readonly:
        mov     eax, FS_EPERM
.out:
        fs_leave
        ret

; RCX = path, EDX = create-only. Prepare the directory entry and
; return any chain being replaced in RDX. R8D is 1 for a new entry.
fs_prepare_file:
        fs_enter
        mov     ebx, edx
        call    fs_write_find
        cmp     eax, FS_ENOENT
        je      .new
        test    eax, eax
        jnz     .out
        test    ebx, ebx
        jnz     .exists
        test    byte [fs_ent_buf + 11], FS_ATTR_DIRECTORY
        jnz     .denied
        call    fs_entry_check_access
        test    eax, eax
        jnz     .out
        movzx   ebx, word [fs_ent_buf + 20]
        shl     ebx, 16
        mov     bx, [fs_ent_buf + 26]
        and     ebx, FS_FAT32_MASK
        lea     rsi, [fs_ent_buf]
        lea     rdi, [fs_write_entry]
        mov     ecx, FS_ENTRY_SIZE / 8
        rep movsq
        xor     r8d,r8d
        jmp     .ready
.new:
        cmp     qword [fs_parent], -1
        je      .out
        call    fs_choose_entry
        test    eax, eax
        jnz     .out
        xor     ebx, ebx
        call    fs_prepare_entry
        mov     r8d,1
.ready:
        mov     edx, ebx
        xor     eax, eax
        jmp     .out
.exists:
        mov     eax, FS_EEXIST
        jmp     .out
.denied:
        mov     eax, FS_EPERM
.out:
        fs_leave
        ret

; RCX = staged chain, RDX = buffer (NULL for zeros), R8 = bytes. Extend a detached
; chain in sector-sized pieces. Read back the tail on unaligned appends.
; The caller discards the staged write if an append fails.
fs_append_write:
        fs_enter
        mov     rbp, rcx
        mov     rsi, rdx
        mov     r12, r8
        mov     r13, [fs_spc]
        shl     r13, FS_SECTOR_SHIFT
        mov     rax, [rbp + fs_staged_size]
        add     rax, r12
        jc      .large
        shr     rax, 32
        jnz     .large
.next:
        test    r12, r12
        jz      .done
        lea     r15, [r13 - 1]
        and     r15, [rbp + fs_staged_size]
        jnz     .locate
        call    fs_alloc_cluster
        test    eax, eax
        jnz     .out
        mov     rbx, rdx
        mov     rcx, [rbp + fs_staged_tail]
        test    rcx, rcx
        jnz     .link
        mov     [rbp + fs_staged_head], rbx
        jmp     .tail
.link:
        call    fs_fat_store
        test    eax, eax
        jnz     .out
.tail:
        mov     [rbp + fs_staged_tail], rbx
.locate:
        mov     rcx, [rbp + fs_staged_tail]
        call    fs_cluster_lba
        mov     r14, r15
        shr     r14, FS_SECTOR_SHIFT
        add     r14, rax
        and     r15d, FS_SECTOR_SIZE - 1
        jz      .fill
        mov     rcx, r14
        lea     rdx, [fs_write_sector]
        mov     r8d, 1
        call    blk_read
        test    eax, eax
        jnz     .out
.fill:
        lea     rdi, [fs_write_sector + r15]
        mov     ebx, FS_SECTOR_SIZE
        sub     ebx, r15d
        cmp     r12, rbx
        cmovb   rbx, r12
        mov     ecx, ebx
        test    rsi,rsi
        jz      .zero_bytes
        rep     movsb
        jmp     .pad_sector
.zero_bytes:
        xor     eax,eax
        rep     stosb
.pad_sector:
        mov     ecx, FS_SECTOR_SIZE
        sub     ecx, r15d
        sub     ecx, ebx
        xor     eax, eax
        rep     stosb
        mov     qword [fs_sec_valid], 0
        mov     rcx, r14
        lea     rdx, [fs_write_sector]
        mov     r8d, 1
        call    blk_write
        test    eax, eax
        jnz     .out
        add     [rbp + fs_staged_size], rbx
        sub     r12, rbx
        jmp     .next
.done:
        xor     eax, eax
        jmp     .out
.large:
        mov     eax, FS_EOVERFLOW
.out:
        fs_leave
        ret

; RCX = staged chain, RDX = old chain. Publish only a completed write.
fs_publish_write:
        fs_enter
        mov     rbx, rcx
        mov     r12, rdx
        mov     rax, [rbx + fs_staged_head]
        mov     [fs_write_entry + 26], ax
        shr     eax, 16
        mov     [fs_write_entry + 20], ax
        mov     rax, [rbx + fs_staged_size]
        mov     [fs_write_entry + 28], eax
        call    fs_commit_entry
        test    eax, eax
        jnz     .out
        fs_init_staged rbx
        mov     rcx, r12
        call    fs_release_chain
.out:
        fs_leave
        ret

; RCX = staged chain. Forget the state even if the volume is fail-stop.
fs_discard_write:
        mov     rdx, rcx
        mov     rcx, [rdx + fs_staged_head]
        fs_init_staged rdx
        cmp     byte [fs_write_failed], 0
        jne     .failed
        jmp     fs_release_chain
.failed:
        mov     eax, FS_EIO
        ret

; RCX = path, RDX = contents, R8 = length.
; R9D mode: 0 replace, 1 create-only, 2 append or create.
fs_write_file:
        cmp     dword [fs_ntfs_active],0
        jne     fs_ntfs_write_file
        cmp     dword [fs_ext_inodes],0
        jne     fs_ext_write_file
        fs_enter
        sub     rsp, 32
        lea     rbp, [rsp + 32]
        fs_init_staged rbp
        mov     r12,rdx
        mov     r13,r8
        mov     r15d,r9d
        mov     edx,r9d
        and     edx,1
        call    fs_prepare_file
        test    eax,eax
        jnz     .out
        mov     r14,rdx
        cmp     r15d,2
        jne     .write
        ; The old data stays reachable until the appended copy commits.
        mov     rcx,r14
        mov     edx,[fs_write_entry+28]
        call    fs_validate_copy_chain
        test    eax,eax
        jnz     .out
        mov     rcx,rbp
        mov     rdx,r14
        mov     r8d,[fs_write_entry+28]
        mov     r9d,[fs_active_volume]
        call    fs_copy_chain_data
        test    eax,eax
        jnz     .discard
.write:
        mov     rcx,rbp
        mov     rdx, r12
        mov     r8, r13
        call    fs_append_write
        test    eax, eax
        jnz     .discard
        mov     rcx, rbp
        mov     rdx, r14
        call    fs_publish_write
        test    eax, eax
        jz      .out
.discard:
        mov     ebx, eax
        mov     rcx, rbp
        call    fs_discard_write
        mov     eax, ebx
.out:
        add     rsp, 32
        fs_leave
        ret

fs_prepare_entry:
        xor     eax, eax
        mov     [fs_write_entry + 16], rax
        mov     [fs_write_entry + 24], rax
        mov     qword [fs_write_entry + 8], 0
        mov     rax, [fs_write_name]
        mov     [fs_write_entry], rax
        mov     ax, [fs_write_name + 8]
        mov     [fs_write_entry + 8], ax
        mov     al, [fs_write_name + 10]
        mov     [fs_write_entry + 10], al
        ret

; RCX = path. Initialise dot entries in a fresh directory cluster.
fs_make_dir:
        cmp     dword [fs_ntfs_active],0
        jne     fs_ntfs_make_dir
        cmp     dword [fs_ext_inodes],0
        jne     fs_ext_make_dir
        fs_enter
        call    fs_write_find
        test    eax, eax
        jz      .exists
        cmp     eax, FS_ENOENT
        jne     .out
        mov     r12, [fs_parent]
        cmp     r12, -1
        je      .out
        call    fs_choose_entry
        test    eax, eax
        jnz     .out
        call    fs_alloc_cluster
        test    eax, eax
        jnz     .out
        mov     r13, rdx
        mov     rcx, r13
        xor     edx, edx
        xor     r8d, r8d
        call    fs_fill_cluster
        test    eax, eax
        jnz     .discard
        lea     rdi, [fs_write_sector]
        mov     rax, '        '
        mov     [rdi], rax
        mov     [rdi + 32], rax
        mov     word [rdi + 8], '  '
        mov     word [rdi + 40], '  '
        mov     byte [rdi + 10], ' '
        mov     byte [rdi + 42], ' '
        mov     byte [rdi], '.'
        mov     word [rdi + 32], '..'
        mov     byte [rdi + 11], FS_ATTR_DIRECTORY
        mov     byte [rdi + 43], FS_ATTR_DIRECTORY
        mov     [rdi + 26], r13w
        mov     eax, r13d
        shr     eax, 16
        mov     [rdi + 20], ax
        mov     [rdi + 58], r12w
        mov     eax, r12d
        shr     eax, 16
        mov     [rdi + 52], ax
        mov     rcx, r13
        call    fs_cluster_lba
        mov     rcx, rax
        lea     rdx, [fs_write_sector]
        mov     r8d, 1
        call    blk_write
        test    eax, eax
        jnz     .discard
        call    fs_prepare_entry
        mov     byte [fs_write_entry + 11], FS_ATTR_DIRECTORY
        mov     [fs_write_entry + 26], r13w
        mov     eax, r13d
        shr     eax, 16
        mov     [fs_write_entry + 20], ax
        call    fs_commit_entry
        jmp     .out
.discard:
        mov     ebx, eax
        mov     rcx, r13
        call    fs_release_chain
        mov     eax, ebx
        jmp     .out
.exists:
        mov     eax, FS_EEXIST
.out:
        fs_leave
        ret

; RCX = path, EDX = packed date/time. Existing data and creation
; metadata stay in place. A new empty file is published with its dates.
fs_touch_path:
        cmp     dword [fs_ntfs_active],0
        jne     fs_ntfs_touch
        cmp     dword [fs_ext_inodes],0
        jne     fs_ext_touch
        cmp     dword [fs_exfat_active],0
        jne     fs_exfat_touch
        fs_enter
        mov     r12d,edx
        xor     edx,edx
        call    fs_prepare_file
        test    eax,eax
        jnz     .out
        mov     [fs_write_entry+22],r12d
        mov     eax,r12d
        shr     eax,16
        mov     [fs_write_entry+18],ax
        test    r8d,r8d
        jnz     .create
        call    fs_publish_short_entry
        jmp     .out
.create:
        mov     [fs_write_entry+14],r12d
        call    fs_commit_entry
.out:
        fs_leave
        ret

; RCX = path. Remove a file or an empty directory.
fs_remove_dir:
        cmp     dword [fs_ext_inodes],0
        jne     fs_ext_remove_dir
        mov     edx,1
        jmp     fs_delete_path.format
fs_delete_path:
        cmp     dword [fs_ext_inodes],0
        jne     fs_ext_delete_file
        xor     edx,edx
.format:
        cmp     dword [fs_ntfs_active],0
        jne     fs_ntfs_delete
        cmp     dword [fs_exfat_active],0
        jne     fs_exfat_delete
        fs_enter
        mov     r12d,edx
        call    fs_write_find
        test    eax, eax
        jnz     .out
        call    fs_entry_check_access
        test    eax, eax
        jnz     .out
        movzx   ebx, word [fs_ent_buf + 20]
        shl     ebx, 16
        mov     bx, [fs_ent_buf + 26]
        and     ebx, FS_FAT32_MASK
        test    byte [fs_ent_buf + 11], FS_ATTR_DIRECTORY
        jnz     .directory
        test    r12d,r12d
        jnz     .not_directory
        jmp     .detach
.directory:
        cmp     ebx, 2
        jb      .bad_dir
        mov     rcx, rbx
        lea     rdx, [fs_impossible_name]
        xor     r8d, r8d
        call    fs_dir_find
        cmp     eax, FS_ENOENT
        jne     .out
        cmp     dword [fs_dir_items], 0
        jne     .not_empty
.detach:
        call    fs_lfn_retire_entry
        test    eax, eax
        jnz     .out
        mov     rcx, rbx
        call    fs_release_chain
        jmp     .out
.not_empty:
        mov     eax, FS_EBUSY
        jmp     .out
.bad_dir:
        mov     eax, FS_EIO
        jmp     .out
.not_directory:
        mov     eax, FS_EPERM
.out:
        fs_leave
        ret

; RCX = first cluster, RDX = size. Check that the directory size and
; source chain agree before the destination allocator can claim a free link.
; On success RCX is the last cluster, or zero for an empty file.
fs_validate_copy_chain:
        mov     r9, [fs_spc]
        shl     r9, FS_SECTOR_SHIFT
        mov     r10, rdx
        test    r10, r10
        jz      .empty
        mov     rax, [fs_clusters]
        imul    rax, r9
        cmp     r10, rax
        ja      .bad
.next:
        call    fs_fat_entry
        test    eax, eax
        jnz     .out
        cmp     r10, r9
        jbe     .last
        cmp     edx, FS_FAT32_EOC_MIN
        jae     .bad
        sub     r10, r9
        mov     ecx, edx
        jmp     .next
.last:
        cmp     edx, FS_FAT32_EOC_MIN
        jae     .ok
        jmp     .bad
.empty:
        test    rcx, rcx
        jnz     .bad
.ok:
        xor     eax, eax
.out:
        ret
.bad:
        mov     eax, FS_EIO
        ret

; RCX = local path on the active source volume, RDX = local target
; path, R8D = target volume.
fs_copy_resolved:
        mov     r11d, 1
        jmp     fs_copy_path.begin
fs_copy_replace:
        mov     r11d, 2
        jmp     fs_copy_path.begin
fs_copy_path:
        xor     r11d, r11d
.begin:
        fs_enter
        sub     rsp, 96
        lea     rbp, [rsp + 32]
        fs_init_staged rbp
        mov     [rsp+100],r11d
        mov     qword [rsp+104],0       ; replaced chain
        mov     eax, [fs_active_volume]
        mov     [rbp + FS_STAGED_SIZE], eax
        mov     [rbp + FS_STAGED_SIZE + 4], r8d
        mov     r15, rdx
        test    r11b, 1
        jnz     .resolved
        call    fs_resolve
        test    eax, eax
        jnz     .out
.resolved:
        test    byte [fs_ent_buf + 11], FS_ATTR_DIRECTORY
        jnz     .directory
        lea     rsi, [fs_ent_buf]
        lea     rdi, [rsp + 64]
        mov     ecx, FS_ENTRY_SIZE / 8
        rep movsq
        mov     r12d, [fs_ent_buf + 28]
        movzx   r13d, word [fs_ent_buf + 20]
        shl     r13d, 16
        mov     r13w, [fs_ent_buf + 26]
        mov     eax, [fs_iso_blocks]
        mov     [rsp + 96], eax
        cmp     dword [fs_xfs_version],0
        jne     .stream_file
        cmp     dword [fs_ext_inodes],0
        jne     .ext_file
        cmp     dword [fs_ntfs_active],0
        jne     .stream_file
        cmp     dword [fs_exfat_active],0
        jne     .stream_file
        test    eax, eax
        jne     .iso_file
        mov     rax,[fs_entry_lba]
        mov     [rsp+112],rax
        mov     rax,[fs_entry_offset]
        mov     [rsp+120],rax
        and     r13d, FS_FAT32_MASK
        mov     rcx, r13
        mov     rdx, r12
        call    fs_validate_copy_chain
        test    eax, eax
        jnz     .out
        mov     [rsp+128],rcx           ; last cluster of the FAT source
        jmp     .target
.ext_file:
        mov     dword [rsp+96],-1
        mov     r12,[fs_ext_size]
        mov     eax,0xffffffff
        cmp     r12,rax
        ja      .too_large
        jmp     .target
.stream_file:
        mov     dword [rsp+96],-1
        mov     r12,[fs_stream_object_bytes]
        mov     eax,0xffffffff
        cmp     r12,rax
        ja      .too_large
        mov     r13,[fs_stream_object_id]
        mov     r14,[fs_stream_valid_bytes]
        jmp     .target
.iso_file:
        mov     r12,[fs_iso_bytes]
        mov     eax,0xffffffff
        cmp     r12,rax
        ja      .too_large             ; FAT32 directory sizes are 32-bit
        mov     r14,[fs_entry_lba]
        mov     rax,[fs_entry_offset]
        test    rax,rax
        cmovs   r13,rax
.target:
        mov     eax, [rbp + FS_STAGED_SIZE + 4]
        call    fs_select_volume
        cmp     byte [fs_write_failed], 0
        jne     .io
        mov     rcx, r15
        xor     edx,edx
        test    byte [rsp+100],2
        setz    dl                      ; existing callers still create only
        call    fs_prepare_file
        test    eax, eax
        jnz     .out
        test    r8d,r8d
        jz      .replace_entry
        cmp     dword [rsp + 96], 0
        jne     .copy
        lea     rcx, [rsp + 64]
        call    fs_copy_entry_metadata
        jmp     .copy
.replace_entry:
        mov     [rsp+104],rdx
        mov     eax,[rbp+FS_STAGED_SIZE]
        cmp     eax,[rbp+FS_STAGED_SIZE+4]
        jne     .validate_old_chain
        mov     rax,[rsp+112]
        cmp     rax,[fs_entry_lba]
        jne     .validate_old_chain
        mov     rax,[rsp+120]
        cmp     rax,[fs_entry_offset]
        je      .same_entry
.validate_old_chain:
        mov     rcx,rdx
        mov     edx,[fs_write_entry+28]
        call    fs_validate_copy_chain
        test    eax,eax
        jnz     .out
        test    rcx,rcx
        jz      .copy
        mov     eax,[rbp+FS_STAGED_SIZE]
        cmp     eax,[rbp+FS_STAGED_SIZE+4]
        jne     .copy
        cmp     rcx,[rsp+128]           ; two FAT chains share a tail if they overlap
        je      .io
.copy:
        mov     rcx, rbp
        mov     rdx, r13
        mov     r8, r12
        mov     r9d, [rbp + FS_STAGED_SIZE]
        cmp     dword [rsp+96],-1
        je      .copy_ext
        test    r13,r13
        js      .copy_sections
        call    fs_copy_chain_data
        jmp     .copy_result
.copy_ext:
        mov     r10,r14
        call    fs_ro_copy_data
        jmp     .copy_result
.copy_sections:
        mov     r8,r14
        call    fs_iso_copy_multi
.copy_result:
        test    eax, eax
        jnz     .discard
        mov     rcx, rbp
        mov     rdx,[rsp+104]
        call    fs_publish_write
        test    eax, eax
        jz      .out
.discard:
        mov     ebx, eax
        mov     rcx, rbp
        call    fs_discard_write
        mov     eax, ebx
        jmp     .out
.directory:
        cmp     dword [fs_xfs_version],0
        jne     .readonly_directory
        cmp     dword [fs_ntfs_active],0
        jne     .readonly_directory
        cmp     dword [fs_exfat_active],0
        jne     .readonly_directory
        cmp     dword [fs_ext_inodes],0
        jne     .readonly_directory
        cmp     dword [fs_iso_blocks], 0
        jne     .readonly_directory
        mov     rcx, r15
        mov     edx, [rbp + FS_STAGED_SIZE + 4]
        xor     r8d, r8d
        call    fs_copy_directory
        jmp     .out
.readonly_directory:
        mov     rcx, r15
        mov     edx, [rbp + FS_STAGED_SIZE + 4]
        call    fs_ro_copy_directory
        jmp     .out
.io:
        mov     eax, FS_EIO
        jmp     .out
.same_entry:
        mov     eax,FS_EEXIST
        jmp     .out
.too_large:
        mov     eax, FS_EOVERFLOW
.out:
        add     rsp, 96
        fs_leave
        ret

; RCX = original FAT short entry. Publish its timestamps and attributes
; with the destination name. The new alias determines its short-name case.
fs_copy_entry_metadata:
        mov     al, [rcx + 11]
        mov     [fs_write_entry + 11], al
        mov     rax, [rcx + 12]
        mov     [fs_write_entry + 12], rax
        and     byte [fs_write_entry + 12], not 0x18
        mov     eax, [rcx + 22]
        mov     [fs_write_entry + 22], eax
        ret

; Copy a validated file chain to a detached chain on the active volume.
; RCX = staged chain, RDX = source cluster or encoded ISO extent,
; R8 = length, R9D = source volume.
fs_copy_chain_data:
        fs_enter
        mov     rbp, rcx
        mov     r13, rdx
        mov     r12, r8
        mov     [rsp + 32], r9d
        mov     eax, [fs_active_volume]
        mov     [rsp + 36], eax
        xor     eax, eax
        test    r12, r12
        jz      .out
.cluster:
        mov     eax, [rsp + 32]
        call    fs_select_volume
        cmp     dword [fs_iso_blocks], 0
        je      .fat_chain
        xor     r14d,r14d
        mov     r15, -1
        jmp     .sector
.fat_chain:
        mov     rcx, r13
        call    fs_fat_entry
        test    eax, eax
        jnz     .restore
        mov     ebx, edx
        mov     rcx, r13
        call    fs_cluster_lba
        mov     r14, rax
        mov     r15, [fs_spc]
.sector:
        mov     eax, [rsp + 32]         ; the source LBA belongs to this device
        call    fs_select_volume
        mov     rcx, r14
        cmp     dword [fs_iso_blocks],0
        je      .read_sector
        mov     rdx,r13
        call    fs_iso_sector_lba
.read_sector:
        lea     rdx, [fs_copy_sector]
        mov     r8d, 1
        call    blk_read
        test    eax, eax
        jnz     .restore
        mov     eax, [rsp + 36]         ; append/abort operate on the target chain
        call    fs_select_volume
        mov     esi, FS_SECTOR_SIZE
        cmp     r12, rsi
        cmovb   rsi, r12
        mov     rcx, rbp
        lea     rdx, [fs_copy_sector]
        mov     r8, rsi
        call    fs_append_write
        test    eax, eax
        jnz     .out
        sub     r12, rsi
        jz      .out
        inc     r14
        dec     r15
        jnz     .sector
        mov     r13d, ebx
        jmp     .cluster
.restore:
        mov     ebx, eax
        mov     eax, [rsp + 36]
        call    fs_select_volume
        mov     eax, ebx
.out:
        fs_leave
        ret

; RCX = source, RDX = destination on the selected volume.
fs_move_path:
        cmp     dword [fs_ext_inodes],0
        jne     fs_ext_rename_file
        cmp     dword [fs_ntfs_active],0
        jne     fs_ntfs_rename
        fs_enter
        mov     qword [fs_move_parent_lba], 0
        mov     r13, rdx
        call    fs_write_find
        test    eax, eax
        jnz     .out
        call    fs_entry_check_access
        test    eax, eax
        jnz     .out
        mov     r14, [fs_parent]
        mov     r15, [fs_entry_lba]
        mov     rbx, [fs_entry_offset]
        mov     al, [fs_entry_lfn_count]
        mov     [rsp + 32], al
        mov     al, [fs_ent_buf]
        mov     [rsp + 33], al
        movzx   ecx, byte [rsp + 32]
        add     ecx, ecx
        lea     rsi, [fs_entry_lfn_slots]
        lea     rdi, [fs_rename_old_slots]
        rep movsq
        lea     rsi, [fs_ent_buf]
        lea     rdi, [fs_write_entry]
        mov     ecx, FS_ENTRY_SIZE / 8
        rep     movsq
        mov     rcx, r13
        call    fs_write_find
        test    eax, eax
        jz      .exists
        cmp     eax, FS_ENOENT
        jne     .out
        cmp     qword [fs_parent], -1
        je      .out
        cmp     [fs_parent], r14
        jne     .other_parent
        cmp     byte [rsp + 32], 0
        jne     .relocate
        cmp     byte [fs_write_lfn_count], 0
        jne     .relocate
        mov     [fs_entry_lba], r15
        mov     [fs_entry_offset], rbx
        call    fs_set_rename_alias
        call    fs_commit_entry
        jmp     .out
.other_parent:
        test    byte [fs_write_entry + 11], FS_ATTR_DIRECTORY
        jz      .relocate
        mov     rcx, r14
        call    fs_prepare_parent_move
        test    eax, eax
        jnz     .out
.relocate:
        call    fs_lfn_choose_entry
        test    eax, eax
        jnz     .out
        call    fs_set_rename_alias
        call    fs_lfn_stage
        test    eax, eax
        jnz     .fail_stop
        mov     rcx, r15
        mov     rdx, rbx
        movzx   r8d, byte [rsp + 33]
        call    fs_rename_cutover
        test    eax, eax
        jnz     .out
        lea     rcx, [fs_rename_old_slots]
        movzx   edx, byte [rsp + 32]
        call    fs_discard_long_slots
        jmp     .out
.exists:
        mov     eax, FS_EEXIST
        cmp     [fs_entry_lba], r15
        jne     .out
        cmp     [fs_entry_offset], rbx
        jne     .out
        cmp     byte [fs_entry_lfn_matched], 0
        jne     .change_case
        xor     eax, eax
        cmp     byte [rsp + 32], 0
        jne     .out                    ; same alias for an existing long name
        call    fs_lfn_has_lowercase
        test    eax, eax
        jz      .out
        mov     al, [fs_lfn_slots]
        mov     [fs_write_lfn_count], al
        jmp     .relocate
.change_case:
        call    fs_lfn_write_case
        jmp     .out
.fail_stop:
        mov     byte [fs_write_failed], 1
.out:
        fs_leave
        ret

fs_set_rename_alias:
        mov     rax, [fs_write_name]
        mov     [fs_write_entry], rax
        mov     ax, [fs_write_name + 8]
        mov     [fs_write_entry + 8], ax
        mov     al, [fs_write_name + 10]
        mov     [fs_write_entry + 10], al
        and     byte [fs_write_entry + 12], not 0x18 ; FAT short-name case flags
        ret

fs_impossible_name:
        db      11 dup 0
