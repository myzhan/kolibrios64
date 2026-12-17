; Build a directory tree on detached chains. A memory-only log owns the
; chains until the final directory entry is published. Directory traversal
; uses page-backed frames so its depth does not consume the syscall stack.
virtual at 0
        tree_frame_parent  dq ?
        tree_frame_chain   dq ?
        tree_frame_first   dq ?
        tree_frame_cluster dq ?
        tree_frame_hops    dq ?
        tree_frame_sector  dq ?
        tree_frame_left    dq ?
        tree_frame_offset  dq ?
        tree_frame_skip    dq ?
        tree_frame_pending dq ?
        tree_frame_room    dq ?
        tree_frame_data    rb FS_SECTOR_SIZE
        tree_frame_output  rb FS_SECTOR_SIZE
end virtual

TREE_RECORD_SOURCE = FS_STAGED_SIZE
TREE_RECORD_SIZE = FS_STAGED_SIZE + 8
TREE_COPY = 0
TREE_MOVE = 1
TREE_REMOVE = 2
FS_MOVE_REPLACE_FAT = 1
FS_MOVE_REPLACE_NTFS = 2

; Validate the FAT32 source resolved by fs_stat. R14 points at the caller's
; source descriptor. Leave its pin in place until publication succeeds.
fs_stream_move_check:
        fs_enter
        mov     eax,FS_EPERM
        cmp     byte [blk_readonly],0
        jne     .out
        cmp     byte [fs_write_failed],0
        jne     .out
        mov     eax,FS_EINVAL
        cmp     qword [r14+FS_FD_IN_USE],1
        jne     .out
        cmp     qword [r14+FS_FD_IS_DIR],0
        jne     .out
        mov     r10d,[fs_active_volume]
        cmp     [r14+FS_FD_VOLUME],r10
        jne     .out
        mov     rcx,[fs_entry_lba]
        cmp     [r14+FS_FD_ENTRY_LBA],rcx
        jne     .out
        mov     rcx,[fs_entry_offset]
        cmp     [r14+FS_FD_ENTRY_OFFSET],rcx
        jne     .out
        mov     edx,[fs_ent_buf+28]
        cmp     [r14+FS_FD_SIZE_OFF],rdx
        jne     .out
        cmp     [r14+FS_FD_POS],rdx
        jne     .out
        call    fs_tree_root_cluster
        cmp     [r14+FS_FD_CLUSTER],r9
        jne     .out
        mov     rax,[fs_entry_lba]
        movzx   r8d,byte [fs_ent_buf+11]
        mov     rdx,r14
        call    fs_check_entry_except_fd
        test    eax,eax
        jnz     .out
        call    fs_tree_save_source
        mov     rcx,[r14+FS_FD_CLUSTER]
        mov     rdx,[r14+FS_FD_SIZE_OFF]
        call    fs_validate_copy_chain
.out:
        fs_leave
        ret

; A published destination is never rolled back. Report partial completion
; separately if the destination cannot be flushed or source retirement fails.
fs_stream_move_finish:
        fs_enter
        mov     rbx,[r14+FS_FD_CLUSTER]
        mov     qword [r14+FS_FD_IN_USE],0
        call    blk_can_flush
        test    eax,eax
        jz      .detach
        call    blk_flush
        test    eax,eax
        jnz     .partial
.detach:
        mov     eax,r15d
        call    fs_select_volume
        call    fs_tree_detach_source
        test    eax,eax
        jnz     .partial
        mov     rcx,rbx
        call    fs_release_chain
        test    eax,eax
        jz      .out
.partial:
        mov     eax,1
.out:
        fs_leave
        ret

; RCX = source path, RDX = destination path, R8D = destination volume,
; R9D = zero to create only on FAT32, or FS_MOVE_REPLACE_* to select
; the destination writer. The move can detach a FAT32 entry or an NTFS file.
; Publish a complete copy before detaching the source name.
fs_move_between_volumes:
        fs_enter
        mov     [rsp+32],r9d
        mov     r12, rcx
        mov     r13, rdx
        mov     r14d, r8d
        mov     r15d, [fs_active_volume]
        mov     eax,[fs_ntfs_active]
        mov     [rsp+36],eax
        test    eax,eax
        jne     .check_ntfs_source
        call    fs_write_find
        test    eax, eax
        jnz     .out
        call    fs_tree_root_cluster
        mov     ebx, r9d
        call    fs_tree_root_access
        test    eax, eax
        jnz     .out
        call    fs_tree_save_source
        test    byte [fs_ent_buf + 11], FS_ATTR_DIRECTORY
        jnz     .directory
.copy:
        mov     rcx, r12
        mov     rdx, r13
        mov     r8d, r14d
        cmp     dword [rsp+32],FS_MOVE_REPLACE_NTFS
        je      .replace_ntfs
        cmp     dword [rsp+32],0
        jne     .replace
        call    fs_copy_path
        jmp     .copied
.replace:
        call    fs_copy_replace
        jmp     .copied
.replace_ntfs:
        call    fs_ntfs_copy_replace
.copied:
        test    eax, eax
        jnz     .out
        cmp     dword [rsp+36],0
        je      .detach
        cmp     dword [rsp+32],FS_MOVE_REPLACE_FAT
        jne     .detach
        call    blk_can_flush
        test    eax,eax
        jz      .detach
        call    blk_flush
        test    eax,eax
        jnz     .out
.detach:
        mov     eax, r15d
        call    fs_select_volume
        cmp     dword [rsp+36],0
        jne     .detach_ntfs_source
        call    fs_tree_detach_source
        test    eax, eax
        jnz     .out
        mov     rcx, rbx
        call    fs_release_chain
        jmp     .out
.check_ntfs_source:
        mov     eax,FS_EPERM          ; preserve the legacy FAT32-only operation
        cmp     dword [rsp+32],0
        je      .out
        cmp     r14d,r15d
        je      .unsupported
        call    fs_ntfs_check_move_source
        test    eax,eax
        jnz     .out
        jmp     .copy
.detach_ntfs_source:
        mov     rcx,r12
        xor     edx,edx
        call    fs_ntfs_delete
        jmp     .out
.directory:
        cmp     dword [rsp+32],FS_MOVE_REPLACE_NTFS
        je      .unsupported
        cmp     ebx, 2
        jb      .bad
        cmp     rbx, [fs_root_cluster]
        je      .bad
        mov     rcx, r13
        mov     edx, r14d
        mov     r8d, TREE_MOVE
        call    fs_copy_directory
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.bad:
        mov     eax, FS_EIO
.out:
        fs_leave
        ret

; RCX = path. Verify the entire tree before withdrawing its root.
fs_delete_tree:
        cmp     dword [fs_ext_inodes],0
        jne     fs_ext_delete_tree
        fs_enter
        mov     r12, rcx
        call    fs_write_find
        test    eax, eax
        jnz     .out
        test    byte [fs_ent_buf + 11], FS_ATTR_DIRECTORY
        jnz     .directory
        mov     rcx, r12
        call    fs_delete_path
        jmp     .out
.directory:
        call    fs_tree_root_cluster
        mov     ebx, r9d
        cmp     ebx, 2
        jb      .bad
        cmp     rbx, [fs_root_cluster]
        je      .bad
        call    fs_tree_root_access
        test    eax, eax
        jnz     .out
        call    fs_tree_save_source
        mov     eax, [fs_active_volume]
        mov     [fs_tree_source], eax
        mov     [fs_tree_target], eax
        mov     byte [fs_tree_mode], TREE_REMOVE
        mov     rcx, rbx
        xor     edx, edx
        xor     r8d, r8d
        call    fs_tree_start_dir
        test    eax, eax
        jnz     .forget
        call    fs_tree_walk
        test    eax, eax
        jnz     .forget
        call    fs_tree_detach_source
        test    eax, eax
        jnz     .forget
        mov     ecx, 2
        call    fs_tree_cleanup
        jmp     .out
.forget:
        mov     ebx, eax
        xor     ecx, ecx
        call    fs_tree_cleanup
        mov     eax, ebx
        jmp     .out
.bad:
        mov     eax, FS_EIO
.out:
        fs_leave
        ret

fs_tree_root_cluster:
        movzx   r9d, word [fs_ent_buf + 20]
        shl     r9d, 16
        mov     r9w, [fs_ent_buf + 26]
        and     r9d, FS_FAT32_MASK
        ret

fs_tree_save_source:
        mov     rax, [fs_entry_lba]
        mov     [fs_tree_source_slot], rax
        mov     rax, [fs_entry_offset]
        mov     [fs_tree_source_slot + 8], rax
        movzx   ecx, byte [fs_entry_lfn_count]
        mov     [fs_tree_source_lfns], cl
        push    rsi
        push    rdi
        add     ecx, ecx
        lea     rsi, [fs_entry_lfn_slots]
        lea     rdi, [fs_rename_old_slots]
        rep movsq
        pop     rdi
        pop     rsi
        ret

; The target path lookup and traversal leave other slot metadata behind.
fs_tree_detach_source:
        mov     rax, [fs_tree_source_slot]
        mov     [fs_entry_lba], rax
        mov     rax, [fs_tree_source_slot + 8]
        mov     [fs_entry_offset], rax
        movzx   ecx, byte [fs_tree_source_lfns]
        mov     [fs_entry_lfn_count], cl
        test    ecx, ecx
        jz      fs_lfn_retire_entry
        push    rsi
        push    rdi
        add     ecx, ecx
        lea     rsi, [fs_rename_old_slots]
        lea     rdi, [fs_entry_lfn_slots]
        rep movsq
        pop     rdi
        pop     rsi
        jmp     fs_lfn_retire_entry

; RCX = destination path, EDX = destination volume, R8D = move flag.
; The source entry has already been resolved on the active volume.
fs_copy_directory:
        fs_enter
        sub     rsp, 32
        mov     r12, rcx
        mov     r13d, edx
        mov     [fs_tree_mode], r8b
        mov     eax, [fs_active_volume]
        mov     [fs_tree_source], eax
        mov     [fs_tree_target], edx
        lea     rsi, [fs_ent_buf]
        lea     rdi, [rsp + 32]
        mov     ecx, FS_ENTRY_SIZE / 8
        rep movsq
        movzx   r14d, word [fs_ent_buf + 20]
        shl     r14d, 16
        mov     r14w, [fs_ent_buf + 26]
        and     r14d, FS_FAT32_MASK
        test    r14, r14
        cmovz   r14, [fs_root_cluster]
        mov     eax, r13d
        call    fs_select_volume
        mov     eax, FS_EIO
        cmp     byte [fs_write_failed], 0
        jne     .out
        mov     rcx, r12
        call    fs_write_find
        test    eax, eax
        jz      .exists
        cmp     eax, FS_ENOENT
        jne     .out
        mov     r15, [fs_parent]
        cmp     r15, -1
        je      .out
        cmp     r13d, [fs_tree_source]
        jne     .root
        mov     rcx, r14
        mov     rdx, r15
        call    fs_check_other_subtree
        test    eax, eax
        jnz     .out
.root:
        cmp     byte [fs_job_running],0
        je      .parent_ready
        mov     [fs_job_parent],r15
.parent_ready:
        xor     eax, eax
        cmp     r15, [fs_root_cluster]
        cmove   r15, rax
        mov     rcx, r14
        xor     edx, edx
        mov     r8, r15
        call    fs_tree_start_dir
        test    eax, eax
        jnz     .discard
        mov     r14, rdx                ; new directory's first cluster
        cmp     byte [fs_job_running],0
        je      .walk
        mov     [fs_job_root],rdx
        call    fs_job_suspend
        jmp     .out
.walk:
        call    fs_tree_walk
        test    eax, eax
        jnz     .discard
        mov     eax, [fs_tree_target]
        call    fs_select_volume
        lea     rcx,[rsp+32]
        mov     rdx,r14
        call    fs_tree_publish
        test    eax, eax
        jnz     .discard
        cmp     byte [fs_tree_mode], TREE_MOVE
        jne     .forget
        mov     eax, [fs_tree_source]
        call    fs_select_volume
        call    fs_tree_detach_source
        test    eax, eax
        jnz     .keep_allocations
        mov     ecx, 2
        call    fs_tree_cleanup
        jmp     .out
.forget:
        xor     ecx, ecx
        call    fs_tree_cleanup
        jmp     .out
.keep_allocations:
        mov     ebx, eax
        xor     ecx, ecx
        call    fs_tree_cleanup
        mov     eax, ebx
        jmp     .out
.discard:
        mov     ebx, eax
        mov     ecx, 1
        call    fs_tree_cleanup
        mov     eax, ebx
        jmp     .out
.exists:
        mov     eax, FS_EEXIST
.out:
        add     rsp, 32
        fs_leave
        ret

fs_tree_walk:
        fs_enter
.entry:
        xor     eax,eax
        mov     rbp, [fs_tree_frames]
        test    rbp, rbp
        jz      .out
        cmp     byte [fs_job_running],0
        je      .slot
        cmp     dword [fs_job_budget],0
        jg      .budget
        mov     eax,1
        jmp     .out
.budget:
        cmp     qword [fs_job_remaining],0
        jne     .job_cluster
        dec     dword [fs_job_budget]
.slot:
        mov     rcx, rbp
        call    fs_tree_next_slot
        test    eax, eax
        jnz     .out
        test    rdx, rdx
        jz      .finish_dir
        mov     r12, rdx
        cmp     byte [r12], FS_DIR_END
        je      .finish_dir
        cmp     byte [r12], FS_DIR_DELETED
        je      .emit
        mov     al, [r12 + 11]
        cmp     al, FS_ATTR_LFN
        je      .emit
        test    al, FS_ATTR_VOLUME_ID
        jnz     .skip_label
        movzx   ebx, word [r12 + 20]
        shl     ebx, 16
        mov     bx, [r12 + 26]
        and     ebx, FS_FAT32_MASK
        cmp     byte [fs_tree_mode], TREE_COPY
        je      .cluster
        movzx   r8d, al
        mov     rax, [rbp + tree_frame_sector]
        dec     rax                     ; frame stores the next unread LBA
        mov     rcx, r12
        sub     rcx, rbp
        sub     rcx, tree_frame_data
        mov     r9d, ebx
        mov     r10d, [fs_tree_source]
        call    fs_check_entry_access
        test    eax, eax
        jnz     .out
        mov     al, [r12 + 11]
.cluster:
        test    al, FS_ATTR_DIRECTORY
        jnz     .subdir
        mov     r13d, [r12 + 28]
        mov     eax, [fs_tree_source]
        call    fs_select_volume
        mov     rcx, rbx
        mov     rdx, r13
        call    fs_validate_copy_chain
        test    eax, eax
        jnz     .out
        xor     edx, edx
        test    r13, r13
        jz      .update
        cmp     byte [fs_tree_mode],TREE_REMOVE
        jne     .log_file
        cmp     byte [fs_job_running],0
        je      .log_file
        add     [fs_job_bytes],r13
.log_file:
        mov     rcx, rbx
        call    fs_tree_log_chain
        test    eax, eax
        jnz     .out
        cmp     byte [fs_tree_mode], TREE_REMOVE
        je      .entry
        mov     r14, rdx
        cmp     byte [fs_job_running],0
        je      .whole_file
        mov     [fs_job_entry],r12
        mov     [fs_job_record],r14
        mov     [fs_job_cluster],rbx
        mov     [fs_job_remaining],r13
        jmp     .entry
.job_cluster:
        ; Keep the current slot in its traversal frame until all clusters
        ; have been appended. The source chain was validated at file entry.
        mov     eax,[fs_tree_source]
        call    fs_select_volume
        mov     rbx,[fs_job_cluster]
        mov     rcx,rbx
        call    fs_fat_entry
        test    eax,eax
        jnz     .out
        mov     [fs_job_cluster],rdx
        mov     r13,[fs_spc]
        sub     [fs_job_budget],r13d
        shl     r13,FS_SECTOR_SHIFT
        cmp     r13,[fs_job_remaining]
        cmova   r13,[fs_job_remaining]
        mov     r12,[fs_job_entry]
        mov     r14,[fs_job_record]
.whole_file:
        mov     eax, [fs_tree_target]
        call    fs_select_volume
        mov     rcx, r14
        mov     rdx, rbx
        mov     r8, r13
        mov     r9d, [fs_tree_source]
        call    fs_copy_chain_data
        test    eax, eax
        jnz     .out
        cmp     byte [fs_job_running],0
        je      .copied
        add     [fs_job_bytes],r13
        sub     [fs_job_remaining],r13
        jnz     .entry
.copied:
        mov     rdx, [r14 + fs_staged_head]
        jmp     .update
.subdir:
        mov     r8, [rbp + tree_frame_chain]
        mov     r8, [r8 + fs_staged_head]
        mov     rcx, rbx
        mov     rdx, rbp
        call    fs_tree_start_dir
        test    eax, eax
        jnz     .out
.update:
        cmp     byte [fs_tree_mode], TREE_REMOVE
        je      .entry
        mov     [r12 + 26], dx
        shr     edx, 16
        mov     [r12 + 20], dx
        jmp     .emit
.skip_label:
        mov     byte [r12], FS_DIR_DELETED
.emit:
        cmp     byte [fs_tree_mode], TREE_REMOVE
        je      .entry
        lea     rdi, [rbp + tree_frame_output]
        add     rdi, [rbp + tree_frame_pending]
        mov     rsi, r12
        mov     ecx, FS_ENTRY_SIZE / 8
        rep movsq
        add     qword [rbp + tree_frame_pending], FS_ENTRY_SIZE
        mov     rax, [rbp + tree_frame_pending]
        cmp     rax, [rbp + tree_frame_room]
        jne     .entry
        call    fs_tree_flush_slots
        test    eax, eax
        jz      .entry
        jmp     .out
.finish_dir:
        cmp     byte [fs_tree_mode], TREE_REMOVE
        je      .pop
        call    fs_tree_flush_slots
        test    eax, eax
        jnz     .out
        mov     eax, [fs_tree_target]
        call    fs_select_volume
        mov     rax, [fs_spc]
        shl     rax, FS_SECTOR_SHIFT
        dec     rax
        mov     rcx, [rbp + tree_frame_chain]
        test    [rcx + fs_staged_size], rax
        jz      .pop
        lea     rdx, [fs_tree_end_slot]
        mov     r8d, FS_ENTRY_SIZE
        call    fs_append_write
        test    eax, eax
        jnz     .out
.pop:
        mov     rax, [rbp + tree_frame_parent]
        mov     [fs_tree_frames], rax
        mov     rcx, rbp
        call    pmm_free_page
        test    eax, eax
        jz      .entry
        mov     eax, FS_EIO
.out:
        fs_leave
        ret

; RBP is the active frame. Append complete buffered directory records.
fs_tree_flush_slots:
        sub     rsp, 40
        mov     eax, [fs_tree_target]
        call    fs_select_volume
        mov     r8, [rbp + tree_frame_pending]
        xor     eax, eax
        test    r8, r8
        jz      .out
        mov     rcx, [rbp + tree_frame_chain]
        lea     rdx, [rbp + tree_frame_output]
        call    fs_append_write
        mov     qword [rbp + tree_frame_pending], 0
        mov     qword [rbp + tree_frame_room], FS_SECTOR_SIZE
.out:
        add     rsp, 40
        ret

; RCX = source directory, RDX = traversal parent frame (or zero),
; R8 = target parent cluster. Return the new cluster in RDX.
fs_tree_start_dir:
        fs_enter
        mov     r12, rcx
        mov     r13, rdx
        mov     r14, r8
        mov     eax, [fs_tree_source]
        call    fs_select_volume
        mov     rbx, r13
.check:
        test    rbx, rbx
        jz      .dot
        cmp     r12, [rbx + tree_frame_first]
        je      .bad
        mov     rbx, [rbx + tree_frame_parent]
        jmp     .check
.dot:
        xor     r15d, r15d
        cmp     r12, [fs_root_cluster]
        je      .root
        mov     rcx, r12
        call    fs_dir_parent
        test    eax, eax
        jnz     .out
        test    r13, r13
        jz      .skip_dots
        mov     rcx, [r13 + tree_frame_first]
        xor     eax, eax
        cmp     rcx, [fs_root_cluster]
        cmove   rcx, rax
        cmp     rdx, rcx
        jne     .bad
.skip_dots:
        mov     r15d, 2 * FS_ENTRY_SIZE
        jmp     .allocate
.root:
        test    r13, r13
        jnz     .bad
.allocate:
        mov     rcx, r12
        call    fs_tree_log_chain
        test    eax, eax
        jnz     .out
        mov     rbp, rdx
        call    pmm_alloc_page
        test    eax, eax
        jnz     .memory
        mov     rbx, rdx
        mov     [rbx + tree_frame_parent], r13
        mov     [rbx + tree_frame_chain], rbp
        mov     [rbx + tree_frame_first], r12
        mov     [rbx + tree_frame_cluster], r12
        mov     rax, [fs_clusters]
        mov     [rbx + tree_frame_hops], rax
        mov     qword [rbx + tree_frame_sector], 0
        mov     qword [rbx + tree_frame_left], 0
        mov     qword [rbx + tree_frame_offset], FS_SECTOR_SIZE
        mov     [rbx + tree_frame_skip], r15
        mov     qword [rbx + tree_frame_pending], 0
        mov     qword [rbx + tree_frame_room], FS_SECTOR_SIZE - 2 * FS_ENTRY_SIZE
        mov     [fs_tree_frames], rbx
        cmp     byte [fs_tree_mode], TREE_REMOVE
        jne     .create_target
        xor     eax, eax
        jmp     .out
.create_target:
        mov     eax, [fs_tree_target]
        call    fs_select_volume
        call    fs_alloc_cluster
        test    eax, eax
        jnz     .out
        mov     [rbp + fs_staged_head], rdx
        mov     [rbp + fs_staged_tail], rdx
        mov     qword [rbp + fs_staged_size], 2 * FS_ENTRY_SIZE
        lea     rsi, [fs_tree_dots]
        mov     rax, '.       '
        mov     [rsi], rax
        mov     rax, '..      '
        mov     [rsi + FS_ENTRY_SIZE], rax
        mov     eax, '   ' or (FS_ATTR_DIRECTORY shl 24)
        mov     [rsi + 8], eax
        mov     [rsi + FS_ENTRY_SIZE + 8], eax
        mov     [rsi + 26], dx
        mov     rcx, rdx
        shr     edx, 16
        mov     [rsi + 20], dx
        mov     [rsi + FS_ENTRY_SIZE + 26], r14w
        shr     r14d, 16
        mov     [rsi + FS_ENTRY_SIZE + 20], r14w
        mov     rdx, rsi
        mov     r8d, 2 * FS_ENTRY_SIZE
        call    fs_fill_cluster
        mov     rdx, [rbp + fs_staged_head]
        jmp     .out
.bad:
        mov     eax, FS_EIO
        jmp     .out
.memory:
        mov     eax, FS_ENOMEM
.out:
        fs_leave
        ret

; RCX = frame. Return the next raw slot or null at end of the chain.
fs_tree_next_slot:
        fs_enter
        mov     rbx, rcx
        mov     rax, [rbx + tree_frame_offset]
        cmp     rax, FS_SECTOR_SIZE
        jb      .slot
        mov     eax, [fs_tree_source]
        call    fs_select_volume
        cmp     qword [rbx + tree_frame_left], 0
        jne     .load
        mov     rcx, [rbx + tree_frame_cluster]
        cmp     qword [rbx + tree_frame_sector], 0
        je      .cluster
        call    fs_fat_entry
        test    eax, eax
        jnz     .out
        cmp     edx, FS_FAT32_EOC_MIN
        jae     .end
        dec     qword [rbx + tree_frame_hops]
        jz      .bad
        mov     rcx, rdx
        jmp     .cluster
.cluster:
        cmp     rcx, 2
        jb      .bad
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     rcx, rax
        jae     .bad
        mov     [rbx + tree_frame_cluster], rcx
        call    fs_cluster_lba
        mov     [rbx + tree_frame_sector], rax
        mov     rax, [fs_spc]
        mov     [rbx + tree_frame_left], rax
.load:
        mov     rcx, [rbx + tree_frame_sector]
        lea     rdx, [rbx + tree_frame_data]
        mov     r8d, 1
        call    blk_read
        test    eax, eax
        jnz     .out
        inc     qword [rbx + tree_frame_sector]
        dec     qword [rbx + tree_frame_left]
        mov     rax, [rbx + tree_frame_skip]
        mov     qword [rbx + tree_frame_skip], 0
.slot:
        lea     rdx, [rbx + rax + tree_frame_data]
        add     rax, FS_ENTRY_SIZE
        mov     [rbx + tree_frame_offset], rax
        xor     eax, eax
        jmp     .out
.end:
        xor     edx, edx
        xor     eax, eax
        jmp     .out
.bad:
        mov     eax, FS_EIO
.out:
        fs_leave
        ret

; Log pages consist of a previous pointer, used byte count, and the
; detached destination and original source chains. RCX is source head.
fs_tree_log_chain:
        fs_enter
        mov     r12, rcx
        cmp     byte [fs_tree_mode], TREE_COPY
        je      .space
        call    fs_tree_claim_source
        test    eax, eax
        jnz     .out
.space:
        mov     rbx, [fs_tree_log]
        test    rbx, rbx
        jz      .page
        mov     rcx, [rbx + 8]
        cmp     rcx, FS_PAGE_SIZE - TREE_RECORD_SIZE
        jbe     .record
.page:
        call    pmm_alloc_page
        test    eax, eax
        jnz     .memory
        mov     [rdx], rbx
        mov     [fs_tree_log], rdx
        mov     rbx, rdx
        mov     ecx, 16
.record:
        lea     rdx, [rbx + rcx]
        add     rcx, TREE_RECORD_SIZE
        mov     [rbx + 8], rcx
        fs_init_staged rdx
        mov     [rdx + TREE_RECORD_SOURCE], r12
        xor     eax, eax
        jmp     .out
.memory:
        mov     eax, FS_ENOMEM
.out:
        fs_leave
        ret

; The move may only release each source cluster once. A sparse bitmap
; uses bits 24..27 and 15..23 as page indexes and covers FAT32's 28 bits.
fs_tree_claim_source:
        fs_enter
        mov     r12, rcx
        test    r12, r12
        jz      .ok
.cluster:
        mov     rcx, r12
        call    fs_fat_entry
        test    eax, eax
        jnz     .out
        mov     r13d, edx
        lea     rcx, [fs_tree_seen]
        call    fs_tree_bitmap_page
        test    eax, eax
        jnz     .out
        mov     ecx, r12d
        shr     ecx, 24
        lea     rcx, [rdx + rcx*8]
        call    fs_tree_bitmap_page
        test    eax, eax
        jnz     .out
        mov     ecx, r12d
        shr     ecx, 15
        and     ecx, 511
        lea     rcx, [rdx + rcx*8]
        call    fs_tree_bitmap_page
        test    eax, eax
        jnz     .out
        mov     ecx, r12d
        and     ecx, 32767
        bts     qword [rdx], rcx
        jc      .shared
        cmp     r13d, FS_FAT32_EOC_MIN
        jae     .ok
        mov     r12d, r13d
        jmp     .cluster
.shared:
        mov     eax, FS_EIO
        jmp     .out
.ok:
        xor     eax, eax
.out:
        fs_leave
        ret

; RCX points at a page link. Return a zeroed page on first use.
fs_tree_bitmap_page:
        fs_enter
        mov     rdx, [rcx]
        xor     eax, eax
        test    rdx, rdx
        jnz     .out
        mov     rbx, rcx
        call    pmm_alloc_page
        test    eax, eax
        jnz     .memory
        mov     [rbx], rdx
        mov     rdi, rdx
        mov     ecx, FS_PAGE_SIZE / 8
        rep stosq
        jmp     .out
.memory:
        mov     eax, FS_ENOMEM
.out:
        fs_leave
        ret

fs_tree_clear_seen:
        fs_enter
        mov     r12, [fs_tree_seen]
        test    r12, r12
        jz      .out
        mov     qword [fs_tree_seen], 0
        xor     r13d, r13d
.branch:
        mov     r14, [r12 + r13*8]
        test    r14, r14
        jz      .next
        xor     ebx, ebx
.leaf:
        mov     rcx, [r14 + rbx*8]
        test    rcx, rcx
        jz      .advance
        call    pmm_free_page
.advance:
        inc     ebx
        cmp     ebx, 512
        jb      .leaf
        mov     rcx, r14
        call    pmm_free_page
.next:
        inc     r13d
        cmp     r13d, 16
        jb      .branch
        mov     rcx, r12
        call    pmm_free_page
.out:
        fs_leave
        ret

; ECX = 0 forget, 1 roll back destination, 2 reclaim detached source.
fs_tree_cleanup:
        fs_enter
        mov     r12d, ecx
        xor     r14d, r14d
        test    ecx,ecx
        jz      .frame
        mov     eax, [fs_tree_target]
        xor     r15d, r15d              ; record's destination head
        cmp     ecx, 2
        jne     .volume
        mov     eax, [fs_tree_source]
        mov     r15d, TREE_RECORD_SOURCE
.volume:
        call    fs_select_volume
.frame:
        mov     rcx, [fs_tree_frames]
        test    rcx, rcx
        jz      .page
        mov     rax, [rcx + tree_frame_parent]
        mov     [fs_tree_frames], rax
        call    pmm_free_page
        jmp     .frame
.page:
        mov     rbx, [fs_tree_log]
        test    rbx, rbx
        jz      .done
        mov     rax, [rbx]
        mov     [fs_tree_log], rax
        mov     r13, [rbx + 8]
.chain:
        test    r12d, r12d
        jz      .free
        cmp     byte [fs_write_failed], 0
        jne     .failed
        cmp     r13, 16
        jbe     .free
        sub     r13, TREE_RECORD_SIZE
        lea     rax, [rbx + r13]
        mov     rcx, [rax + r15]
        call    fs_release_chain
        test    eax, eax
        jz      .chain
        mov     byte [fs_write_failed], 1
.failed:
        mov     r14d, FS_EIO
.free:
        mov     rcx, rbx
        call    pmm_free_page
        jmp     .page
.done:
        call    fs_tree_clear_seen
        mov     eax, r14d
        fs_leave
        ret
