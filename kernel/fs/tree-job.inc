; One suspended FAT32 traversal per process. Between calls the job owns its frames and
; allocation log, not the scratch buffers used by ordinary filesystem calls.
; A write between slices invalidates cached directory slots and FAT links.
; RCX = local source, RDX = local target or zero for removal.
; R8D = target volume, R9D = TREE_COPY, TREE_MOVE or TREE_REMOVE.
fs_job_begin:
        fs_enter
        mov     eax,FS_EBUSY
        mov     r14,[app_task_running]
        cmp     byte [r14+task_tree_live],0
        jne     .out
        mov     r12,rdx
        mov     r13d,r8d
        mov     [fs_job_mode],r9b
        test    r9d,r9d
        jz      .resolve
        mov     eax,FS_ENOTSUP
        cmp     dword [fs_ext_inodes],0
        jne     .out
        call    fs_write_find
        jmp     .resolved
.resolve:
        call    fs_resolve
.resolved:
        test    eax,eax
        jnz     .out
        mov     eax,FS_EINVAL
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jz      .out
        mov     eax,FS_ENOTSUP
        mov     edx,[fs_iso_blocks]
        or      edx,[fs_ext_inodes]
        or      edx,[fs_ntfs_active]
        or      edx,[fs_exfat_active]
        or      edx,[fs_xfs_version]
        jnz     .out
        call    fs_job_check_media
        test    eax,eax
        jnz     .out
        mov     rax,[fs_media_generation]
        mov     [fs_job_media],rax
        mov     qword [fs_job_bytes],0
        mov     qword [fs_job_remaining],0
        mov     byte [fs_job_lost],0
        cmp     byte [fs_job_mode],TREE_COPY
        je      .destination
        call    fs_tree_root_cluster
        mov     ebx,r9d
        mov     eax,FS_EINVAL
        cmp     ebx,2
        jb      .out
        cmp     rbx,[fs_root_cluster]
        je      .out
        call    fs_tree_root_access
        test    eax,eax
        jnz     .out
        ; Preserve the complete source name independently of the shared
        ; lookup and rename scratch used by other tasks between slices.
        mov     rax,[fs_entry_lba]
        mov     [fs_job_slot],rax
        mov     rax,[fs_entry_offset]
        mov     [fs_job_slot+8],rax
        movzx   ecx,byte [fs_entry_lfn_count]
        mov     [fs_job_lfns],cl
        add     ecx,ecx
        lea     rsi,[fs_entry_lfn_slots]
        lea     rdi,[fs_job_lfn_slots]
        rep movsq
        cmp     byte [fs_job_mode],TREE_REMOVE
        jne     .destination
        mov     [fs_tree_source],r13d
        mov     [fs_tree_target],r13d
        mov     byte [fs_tree_mode],TREE_REMOVE
        mov     rcx,rbx
        xor     edx,edx
        xor     r8d,r8d
        call    fs_tree_start_dir
        test    eax,eax
        jnz     .remove_error
        call    fs_job_suspend
        jmp     .out
.remove_error:
        mov     ebx,eax
        xor     ecx,ecx
        call    fs_tree_cleanup
        mov     eax,ebx
        jmp     .out
.destination:
        mov     rsi,r12
        lea     rdi,[r14+task_tree_path]
.path:
        lodsb
        stosb
        test    al,al
        jnz     .path
        lea     rsi,[fs_ent_buf]
        lea     rdi,[fs_job_metadata]
        mov     ecx,FS_ENTRY_SIZE/8
        rep movsq
        mov     byte [fs_job_running],1
        mov     rcx,r12
        mov     edx,r13d
        movzx   r8d,byte [fs_job_mode]
        call    fs_copy_directory
        mov     byte [fs_job_running],0
.out:
        fs_leave
        ret

if BLK_MEDIA_SLOTS > 32
        err
end if
; EAX = logical volume. Include the backing disk of an image so its
; writes cannot invalidate a second traversal of the backing medium.
fs_job_medium_mask:
        movzx   ecx,byte [fs_volume_medium+rax]
        xor     eax,eax
        bts     eax,ecx
        cmp     ecx,IMAGE_MEDIUM_FIRST
        jb      .out
        sub     ecx,IMAGE_MEDIUM_FIRST
        imul    ecx,IMAGE_DISK_BYTES
        mov     ecx,dword [image_disks+rcx+image_host_dev]
        bts     eax,ecx
.out:
        ret

; Check before allocating anything. Two copies may read the same source.
; Only a write overlapping another reader or writer requires waiting.
fs_job_check_media:
        fs_enter
        mov     eax,[fs_active_volume]
        call    fs_job_medium_mask
        mov     [fs_job_read_mask],eax
        mov     eax,r13d
        call    fs_job_medium_mask
        cmp     byte [fs_job_mode],TREE_COPY
        je      .target_only
        or      eax,[fs_job_read_mask]
.target_only:
        mov     [fs_job_write_mask],eax
        mov     edx,eax
        or      edx,[fs_job_read_mask]
        lea     rbx,[app_task_slots]
        mov     ecx,APP_PROCESS_LIMIT
.task:
        cmp     byte [rbx+task_status],APP_TASK_LIVE
        jne     .next
        cmp     byte [rbx+task_tree_live],0
        je      .next
        test    [rbx+task_tree_write_mask],edx
        jnz     .wait
        test    [rbx+task_tree_read_mask],eax
        jnz     .wait
.next:
        add     rbx,APP_TASK_SIZE
        dec     ecx
        jnz     .task
        xor     eax,eax
        jmp     .out
.wait:
        mov     eax,TREE_WAIT
.out:
        fs_leave
        ret

; A suspended traversal depends on these two media. A different disk's
; write cannot change either its unread source slots or its pending chains.
fs_job_serials:
        mov     eax,[fs_job_source]
        movzx   eax,byte [fs_volume_medium+rax]
        mov     rcx,[blk_write_serial+rax*8]
        mov     eax,[fs_job_target]
        movzx   eax,byte [fs_volume_medium+rax]
        mov     rdx,[blk_write_serial+rax*8]
        ret

fs_job_suspend:
        fs_enter
        mov     eax,[fs_tree_source]
        mov     [fs_job_source],eax
        mov     eax,[fs_tree_target]
        mov     [fs_job_target],eax
        xor     eax,eax
        xchg    rax,[fs_tree_frames]
        mov     [fs_job_frames],rax
        xor     eax,eax
        xchg    rax,[fs_tree_log]
        mov     [fs_job_log],rax
        xor     eax,eax
        xchg    rax,[fs_tree_seen]
        mov     [fs_job_seen],rax
        call    fs_job_serials
        mov     [fs_job_input_serial],rcx
        mov     [fs_job_output_serial],rdx
        mov     byte [fs_job_running],0
        mov     rbx,[app_task_running]
        lea     rsi,[fs_job_context]
        lea     rdi,[rbx+task_fs_job]
        mov     ecx,FS_JOB_CONTEXT_SIZE
        rep movsb
        mov     byte [rbx+task_tree_live],1
        mov     eax,1
        fs_leave
        ret

; RCX is the owning process. Exit cleanup may run after a context switch.
fs_job_restore:
        fs_enter
        mov     byte [rcx+task_tree_live],0
        lea     rsi,[rcx+task_fs_job]
        lea     rdi,[fs_job_context]
        mov     ecx,FS_JOB_CONTEXT_SIZE
        rep movsb
        mov     eax,[fs_job_source]
        mov     [fs_tree_source],eax
        mov     eax,[fs_job_target]
        mov     [fs_tree_target],eax
        mov     rax,[fs_job_frames]
        mov     [fs_tree_frames],rax
        mov     rax,[fs_job_log]
        mov     [fs_tree_log],rax
        mov     rax,[fs_job_seen]
        mov     [fs_tree_seen],rax
        mov     al,[fs_job_mode]
        mov     [fs_tree_mode],al
        fs_leave
        ret

; The caller has verified ownership. A removed volume's old cluster numbers
; cannot be released on its replacement, even if the slot was reused.
fs_job_cancel:
        fs_enter
        call    fs_job_restore
        call    fs_job_rollback
        fs_leave
        ret

fs_job_rollback:
        xor     ecx,ecx
        cmp     byte [fs_job_mode],TREE_REMOVE
        je      fs_tree_cleanup
        cmp     byte [fs_job_lost],0
        sete    cl
        jmp     fs_tree_cleanup

fs_job_step:
        fs_enter
        call    fs_job_restore
        mov     eax,FS_EIO
        mov     rcx,[fs_media_generation]
        cmp     rcx,[fs_job_media]
        jne     .discard
        cmp     byte [fs_job_lost],0
        jne     .discard
        call    fs_job_serials
        mov     eax,FS_EIO
        cmp     rcx,[fs_job_input_serial]
        jne     .discard
        cmp     rdx,[fs_job_output_serial]
        jne     .discard
        mov     byte [fs_job_running],1
        mov     dword [fs_job_budget],32
        call    fs_tree_walk
        mov     byte [fs_job_running],0
        cmp     eax,1
        je      .pause
        test    eax,eax
        jnz     .discard
        cmp     byte [fs_job_mode],TREE_COPY
        je      .publish
        mov     eax,[fs_job_source]
        call    fs_select_volume
        call    fs_job_check_pins
        test    eax,eax
        jnz     .discard
        cmp     byte [fs_job_mode],TREE_REMOVE
        je      .detach
.publish:
        ; Other readers may have replaced all name and slot scratch data.
        mov     eax,[fs_job_target]
        call    fs_select_volume
        mov     rcx,[app_task_running]
        add     rcx,task_tree_path
        call    fs_write_find
        test    eax,eax
        jz      .exists
        cmp     eax,FS_ENOENT
        jne     .discard
        mov     rdx,[fs_parent]
        cmp     rdx,[fs_job_parent]
        jne     .discard
        lea     rcx,[fs_job_metadata]
        mov     rdx,[fs_job_root]
        call    fs_tree_publish
        test    eax,eax
        jnz     .discard
        cmp     byte [fs_job_mode],TREE_MOVE
        jne     .forget
        call    blk_can_flush
        test    eax,eax
        jz      .source
        call    blk_flush
        test    eax,eax
        jnz     .partial_move
.source:
        mov     eax,[fs_job_source]
        call    fs_select_volume
.detach:
        mov     rax,[fs_job_slot]
        mov     [fs_entry_lba],rax
        mov     rax,[fs_job_slot+8]
        mov     [fs_entry_offset],rax
        movzx   ecx,byte [fs_job_lfns]
        mov     [fs_entry_lfn_count],cl
        add     ecx,ecx
        lea     rsi,[fs_job_lfn_slots]
        lea     rdi,[fs_entry_lfn_slots]
        rep movsq
        call    fs_lfn_retire_entry
        test    eax,eax
        jnz     .detach_failed
        mov     ecx,2
        call    fs_tree_cleanup
        test    eax,eax
        jz      .out
        mov     eax,TREE_REMOVE_PARTIAL
        cmp     byte [fs_job_mode],TREE_MOVE
        jne     .out
        mov     eax,TREE_MOVE_PARTIAL
        jmp     .out
.detach_failed:
        cmp     byte [fs_job_mode],TREE_MOVE
        jne     .discard
.partial_move:
        mov     eax,TREE_MOVE_PARTIAL
.forget:
        mov     ebx,eax
        xor     ecx,ecx
        call    fs_tree_cleanup
        mov     eax,ebx
        jmp     .out
.pause:
        call    fs_job_suspend
        jmp     .out
.exists:
        mov     eax,FS_EEXIST
.discard:
        mov     ebx,eax
        call    fs_job_rollback
        mov     eax,ebx
.out:
        fs_leave
        ret

; RCX = saved root directory entry, RDX = first cluster on the target.
fs_tree_publish:
        fs_enter
        mov     r12,rcx
        mov     r14,rdx
        call    fs_choose_entry
        test    eax,eax
        jnz     .out
        call    fs_prepare_entry
        mov     rcx,r12
        call    fs_copy_entry_metadata
        mov     [fs_write_entry+26],r14w
        shr     r14d,16
        mov     [fs_write_entry+20],r14w
        call    fs_commit_entry
.out:
        fs_leave
        ret

; A reader may have opened an already checked entry while the walker was
; suspended. Recheck all live descriptors against the source bitmap before
; publishing a move or withdrawing a directory. Empty files have no chain,
; so also check the cluster containing each descriptor's directory slot.
fs_job_check_pins:
        fs_enter
        mov     r10d,[fs_job_source]
        lea     r8,[fs_fd_table]
        call    .table
        test    eax,eax
        jnz     .out
        lea     rbx,[app_task_slots]
        mov     r12d,APP_PROCESS_LIMIT
.task:
        cmp     rbx,[app_task_running]
        je      .next
        cmp     byte [rbx+task_status],APP_TASK_LIVE
        jne     .next
        lea     r8,[rbx+task_fds]
        call    .table
        test    eax,eax
        jnz     .out
.next:
        add     rbx,APP_TASK_SIZE
        dec     r12d
        jnz     .task
.out:
        fs_leave
        ret
.table:
        mov     r9d,FS_MAX_FDS
.fd:
        cmp     qword [r8+FS_FD_IN_USE],0
        je      .advance
        cmp     [r8+FS_FD_VOLUME],r10
        jne     .advance
        mov     rax,[r8+FS_FD_CLUSTER]
        call    .member
        jc      .busy
        mov     rax,[r8+FS_FD_ENTRY_LBA]
        sub     rax,[fs_data_lba]
        jc      .advance
        xor     edx,edx
        div     qword [fs_spc]
        add     rax,2
        call    .member
        jc      .busy
.advance:
        add     r8,FS_FD_SIZE
        dec     r9d
        jnz     .fd
        xor     eax,eax
        ret
.busy:
        mov     eax,FS_EBUSY
        ret
; Read only, using the same three indexes as fs_tree_claim_source.
.member:
        cmp     rax,FS_FAT32_MASK
        ja      .absent
        mov     rdx,[fs_tree_seen]
        test    rdx,rdx
        jz      .absent
        mov     ecx,eax
        shr     ecx,24
        mov     rdx,[rdx+rcx*8]
        test    rdx,rdx
        jz      .absent
        mov     ecx,eax
        shr     ecx,15
        and     ecx,511
        mov     rdx,[rdx+rcx*8]
        test    rdx,rdx
        jz      .absent
        and     eax,32767
        bt      qword [rdx],rax
        ret
.absent:
        clc
        ret
