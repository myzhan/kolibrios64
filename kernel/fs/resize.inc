; RCX = resolved local path, RDX = new length. The directory's short
; slot remains in place, including for names with preceding VFAT slots.
fs_resize_file:
        cmp     dword [fs_ext_inodes],0
        jne     fs_ext_resize_file
        cmp     dword [fs_ntfs_active],0
        jne     fs_ntfs_resize_file
        fs_enter
        mov     r12,rdx
        shr     rdx,32
        jnz     .overflow_request
        call    fs_prepare_existing_file
        test    eax,eax
        jnz     .return
        mov     r9d,r12d
        fs_leave
        jmp     fs_resize_prepared
.overflow_request:
        mov     eax,FS_EOVERFLOW
.return:
        fs_leave
        ret

; RCX = local path. Return RCX = tail, RDX = head, R8D = size and
; stage the original short entry. No on-disk changes before validation.
fs_prepare_existing_file:
        fs_enter
        cmp     dword [fs_xfs_version],0
        jne     .denied
        cmp     dword [fs_ext_inodes],0
        jne     .denied
        cmp     dword [fs_exfat_active],0
        jne     .denied
        cmp     dword [fs_ntfs_active],0
        jne     .denied
        cmp     dword [fs_iso_blocks],0
        jne     .denied
        call    fs_resolve
        test    eax,eax
        jnz     .return
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY or FS_ATTR_VOLUME_ID
        jnz     .denied
        call    fs_tree_root_cluster
        mov     r14,r9
        call    fs_tree_root_access
        test    eax,eax
        jnz     .return
        mov     r13d,[fs_ent_buf+28]
        mov     rcx,r14
        mov     rdx,r13
        call    fs_validate_copy_chain
        test    eax,eax
        jnz     .return
        mov     r15,rcx
        cld
        lea     rsi,[fs_ent_buf]
        lea     rdi,[fs_write_entry]
        mov     ecx,FS_ENTRY_SIZE/8
        rep     movsq
        mov     rcx,r15
        mov     rdx,r14
        mov     r8d,r13d
.return:
        fs_leave
        ret
.denied:
        mov     eax,FS_EPERM
        jmp     .return

; RCX = tail, RDX = head, R8D = old length, R9D = new length.
fs_resize_prepared:
        fs_enter
        sub     rsp,32
        lea     rbp,[rsp+32]
        mov     r15,rcx
        mov     r14,rdx
        mov     r13d,r8d
        mov     r12d,r9d
        xor     eax,eax
        cmp     r12,r13
        je      .out
        jb      .shrink

        ; Clear the newly exposed portion of the existing last cluster.
        ; Those bytes are outside the published length until commit.
        mov     r8,[fs_spc]
        shl     r8,FS_SECTOR_SHIFT
        dec     r8
        mov     rax,r13
        neg     rax
        and     r8,rax
        mov     rax,r12
        sub     rax,r13
        cmp     r8,rax
        cmova   r8,rax
        add     r13,r8
        test    r8,r8
        jz      .stage_extension
        mov     [rbp+fs_staged_tail],r15
        mov     eax,[fs_write_entry+28]
        mov     [rbp+fs_staged_size],rax
        mov     rcx,rbp
        xor     edx,edx
        call    fs_append_write
        test    eax,eax
        jnz     .out

.stage_extension:
        fs_init_staged rbp
        mov     rcx,rbp
        xor     edx,edx
        mov     r8,r12
        sub     r8,r13
        call    fs_append_write
        mov     [rsp+56],eax
        test    eax,eax
        jz      .extend_ready
        cmp     eax,FS_ENOMEM
        jne     .discard
.extend_ready:
        add     r13,[rbp+fs_staged_size]
        cmp     r13d,[fs_write_entry+28]
        je      .grow_status
        mov     rdx,[rbp+fs_staged_head]
        test    rdx,rdx
        jz      .publish_grow
        test    r15,r15
        jz      .new_head
        mov     rcx,r15
        call    fs_fat_store
        test    eax,eax
        jnz     .discard
        jmp     .publish_grow
.new_head:
        mov     [fs_write_entry+26],dx
        shr     edx,16
        mov     [fs_write_entry+20],dx
.publish_grow:
        mov     [fs_write_entry+28],r13d
        call    fs_publish_short_entry
        test    eax,eax
        jz      .grow_status
        cmp     byte [fs_write_failed],0
        jne     .out                    ; publication may have reached disk
        mov     [rsp+56],eax
        cmp     qword [rbp+fs_staged_head],0
        je      .grow_status
        test    r15,r15
        jz      .discard_saved
        mov     rcx,r15
        mov     edx,FS_FAT32_MASK
        call    fs_fat_store
        test    eax,eax
        jnz     .out
        jmp     .discard_saved
.discard:
        mov     [rsp+56],eax
.discard_saved:
        mov     rcx,rbp
        call    fs_discard_write
        test    eax,eax
        jnz     .out
.grow_status:
        mov     eax,[rsp+56]
        jmp     .out

.shrink:
        test    r12,r12
        jnz     .retain_prefix
        mov     word [fs_write_entry+20],0
        mov     word [fs_write_entry+26],0
        mov     rbx,r14
        xor     r15d,r15d
        jmp     .publish_shrink
.retain_prefix:
        mov     r8,[fs_spc]
        shl     r8,FS_SECTOR_SHIFT
        lea     r9,[r12-1]
        mov     rcx,r14
.walk:
        call    fs_fat_entry
        test    eax,eax
        jnz     .out
        cmp     r9,r8
        jb      .retained
        sub     r9,r8
        mov     ecx,edx
        jmp     .walk
.retained:
        mov     r15,rcx
        mov     ebx,edx
.publish_shrink:
        ; Publish the shorter length before disconnecting or freeing any
        ; cluster. An interrupted shrink cannot discard reachable data.
        mov     [fs_write_entry+28],r12d
        call    fs_publish_short_entry
        test    eax,eax
        jnz     .out
        cmp     ebx,FS_FAT32_EOC_MIN
        jae     .out
        test    r15,r15
        jz      .free_suffix
        mov     rcx,r15
        mov     edx,FS_FAT32_MASK
        call    fs_fat_store
        test    eax,eax
        jnz     .out
.free_suffix:
        mov     rcx,rbx
        call    fs_release_chain
        jmp     .out
.out:
        add     rsp,32
        fs_leave
        ret
