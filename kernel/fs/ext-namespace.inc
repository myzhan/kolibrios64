; Resolve the parent of RCX and validate the last component. Return the
; component in R8/EDX and the parent inode number in R9D.
fs_ext_namespace_parent:
        fs_enter
        mov     r12,rcx
        mov     r13,rcx
        xor     ebx,ebx
.scan:
        mov     al,[r12+rbx]
        test    al,al
        jz      .name
        inc     ebx
        cmp     ebx,FS_PATH_MAX
        jae     .invalid
        cmp     al,'/'
        jne     .scan
        lea     r13,[r12+rbx]
        jmp     .scan
.name:
        lea     r14,[r12+rbx]
        sub     r14,r13
        jz      .invalid
        cmp     r14,255
        ja      .invalid
        cmp     byte [r13],'.'
        jne     .parent
        cmp     r14,1
        je      .invalid
        cmp     r14,2
        jne     .parent
        cmp     byte [r13+1],'.'
        je      .invalid
.parent:
        mov     rsi,r12
        lea     rdi,[fs_ext_parent_path]
        mov     rcx,r13
        sub     rcx,r12
        rep     movsb
        mov     byte [rdi],0
        lea     rcx,[fs_ext_parent_path]
        call    fs_ext_resolve
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jz      .denied
        test    dword [fs_ext_inode+32],EXT_INODE_IMMUTABLE or EXT_INODE_APPEND
        jnz     .denied
        movzx   r9d,word [fs_ent_buf+20]
        shl     r9d,16
        mov     r9w,[fs_ent_buf+26]
        mov     r8,r13
        mov     edx,r14d
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
.out:
        fs_leave
        ret

; ECX parent, RDX size, R8 name, R9D length. Leave the matching
; directory block and physical location in scratch and return EDX inode.
fs_ext_locate_dir_entry:
        fs_enter
        mov     r12d,ecx
        mov     r13,rdx
        mov     r14,r8
        mov     r15d,r9d
        xor     r8d,r8d
.next:
        mov     ecx,r12d
        mov     rdx,r13
        call    fs_ext_next
        test    eax,eax
        jnz     .out
        test    edx,edx
        jz      .missing
        cmp     r15d,[fs_ext_name_size]
        jne     .next
        mov     rsi,r14
        lea     rdi,[fs_ext_name]
        mov     ecx,r15d
        repe    cmpsb
        jne     .next
        mov     ebp,edx
        mov     r13,r9
        mov     rcx,r9
        call    fs_ext_dir_entry_location
        mov     edx,ebp
        mov     r8,r13
        jmp     .out
.missing:
        mov     eax,FS_ENOENT
        jmp     .out
.out:
        fs_leave
        ret

; RCX verified byte position in the cached linear directory block.
fs_ext_dir_entry_location:
        fs_enter
        mov     rax,rcx
        mov     ebx,[fs_ext_block_size]
        xor     edx,edx
        div     rbx
        mov     [fs_ext_dir_slot],edx
        movzx   ecx,word [fs_ext_dir_data+rdx+4]
        mov     [fs_ext_dir_slot_len],ecx
        mov     rcx,rax
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        imul    rdx,rbx
        mov     [fs_ext_create_dir],rdx
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX parent, EDX child, R8 record position, R9D directory flag. Re-read
; the entry and its checksum before feeding it to the normal unlink path.
fs_ext_unlink_record:
        fs_enter
        sub     rsp,16
        mov     [rsp+36],ecx
        mov     [rsp+40],r9d
        mov     r12d,edx
        mov     r15,r8
        call    fs_ext_object
        test    eax,eax
        jnz     fs_ext_unlink.out
        movzx   ebx,word [fs_ext_inode+26]
        mov     dword [fs_ext_dir_inode],0
        mov     ecx,[rsp+36]
        mov     rdx,[fs_ext_size]
        mov     r8,r15
        call    fs_ext_next
        test    eax,eax
        jnz     fs_ext_unlink.out
        cmp     edx,r12d
        jne     fs_ext_unlink.invalid_counts
        cmp     r9,r15
        jne     fs_ext_unlink.invalid_counts
        mov     rcx,r9
        call    fs_ext_dir_entry_location
        test    eax,eax
        jnz     fs_ext_unlink.out
        jmp     fs_ext_unlink.entry

; RCX path. Remove an entry from a linear directory.
fs_ext_delete_file:
        xor     edx,edx
        jmp     fs_ext_unlink

fs_ext_remove_dir:
        mov     edx,1
fs_ext_unlink:
        fs_enter
        sub     rsp,16
        mov     [rsp+40],edx
        cmp     dword [fs_ext_can_overwrite],0
        je      .denied
        test    dword [fs_ext_ro_features],0x100 ; quota accounting
        jnz     .unsupported
        call    fs_ext_namespace_parent
        test    eax,eax
        jnz     .out
        mov     [rsp+36],r9d
        movzx   ebx,word [fs_ext_inode+26]
        mov     ecx,r9d
        mov     r9d,edx
        mov     rdx,[fs_ext_size]
        call    fs_ext_locate_dir_entry
        test    eax,eax
        jnz     .out
        mov     r12d,edx
.entry:
        mov     r13,[fs_ext_create_dir]
        mov     ebp,[fs_ext_dir_slot]
        mov     r14d,[fs_ext_inode_seed]
        mov     ecx,r12d
        mov     edx,[rsp+40]
        mov     r8d,1
        call    fs_ext_check_unlink
        test    eax,eax
        jnz     .out
        mov     [rsp+32],r8d
        cmp     dword [rsp+40],0
        je      .check_last
        cmp     ebx,2
        jbe     .invalid_counts
        mov     ecx,r12d
        mov     edx,[rsp+36]
        call    fs_ext_check_empty_dir
        test    eax,eax
        jnz     .out
.check_last:
        xor     ebx,ebx
        cmp     word [fs_ext_inode+26],1
        sete    bl
        or      ebx,[rsp+40]
        mov     r15d,[fs_ext_inode_seed]
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .out
        test    ebx,ebx
        jz      .begin
        mov     ecx,r12d
        call    fs_ext_prepare_inode_release
        test    eax,eax
        jnz     .out
        cmp     dword [rsp+40],0
        je      .begin
        movzx   ecx,word [fs_ext_desc+16]
        test    ecx,ecx
        jz      .invalid_counts
        cmp     ecx,[fs_ext_inodes_group]
        ja      .invalid_counts
        cmp     dword [fs_ext_desc_size],32
        je      .begin
        cmp     word [fs_ext_desc+48],0
        jne     .invalid_counts
.begin:
        xor     edx,edx
        call    fs_ext_store_super
        test    eax,eax
        jnz     .out
        mov     byte [fs_ext_namespace_dirty],1
        mov     dword [fs_ext_dir_data+rbp],0
        mov     [fs_ext_inode_seed],r14d
        call    fs_ext_reseal_directory
        mov     [fs_ext_inode_seed],r15d
        mov     rcx,r13
        lea     rdx,[fs_ext_dir_data]
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .failed
        test    ebx,ebx
        jz      .link_count
        cmp     dword [rsp+32],0
        je      .release_inode
        xor     ecx,ecx
        call    fs_ext_trim_data
        test    eax,eax
        jnz     .failed
.release_inode:
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .failed
        mov     ecx,r12d
        call    fs_ext_prepare_inode_release
        test    eax,eax
        jnz     .failed
        call    fs_ext_rtc_seconds
        test    rax,rax
        js      .clear_size
        mov     [fs_ext_inode+20],eax
.clear_size:
        mov     dword [fs_ext_inode+4],0
        mov     dword [fs_ext_inode+108],0
        cmp     dword [rsp+40],0
        je      .link_count
        dec     word [fs_ext_desc+16]
        mov     word [fs_ext_inode+26],1
.link_count:
        dec     word [fs_ext_inode+26]
        call    fs_ext_stamp_inode
        test    eax,eax
        jnz     .failed
        cmp     word [fs_ext_inode+26],0
        jne     .clean
        mov     ecx,[fs_ext_alloc_bit]
        lea     rdx,[fs_ext_alloc_bitmap_data]
        btr     dword [rdx],ecx
        inc     word [fs_ext_desc+14]
        call    fs_ext_store_inode_bitmap
        test    eax,eax
        jnz     .failed
        inc     dword [fs_ext_super_buf+0x10]
.clean:
        mov     ecx,[rsp+36]
        call    fs_ext_object
        test    eax,eax
        jnz     .failed
        cmp     dword [rsp+40],0
        je      .stamp_parent
        dec     word [fs_ext_inode+26]
.stamp_parent:
        call    fs_ext_stamp_inode
        test    eax,eax
        jnz     .failed
        mov     edx,EXT_STATE_CLEAN
        call    fs_ext_store_super
        test    eax,eax
        jnz     .failed
        jmp     .out
.failed:
        mov     byte [fs_write_failed],1
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.invalid_counts:
        mov     eax,FS_EIO
.out:
        mov     byte [fs_ext_namespace_dirty],0
        add     rsp,16
        fs_leave
        ret

; ECX inode, EDX directory flag, R8D number of references to remove.
; Return R8D = data needs reclaiming.
fs_ext_check_unlink:
        fs_enter
        mov     r12d,ecx
        mov     ebp,edx
        mov     r15d,r8d
        call    fs_ext_object
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        setnz   al
        cmp     eax,ebp
        jne     .denied
        test    dword [fs_ext_inode+32],EXT_INODE_IMMUTABLE or EXT_INODE_APPEND
        jnz     .denied
        movzx   eax,word [fs_ext_inode+26]
        cmp     eax,r15d
        jb      .invalid
        mov     r13d,[fs_active_volume]
        lea     rdx,[fs_fd_table]
        call    .open_inode
        test    eax,eax
        jnz     .out
        lea     rbx,[app_task_slots]
        mov     r14d,APP_PROCESS_LIMIT
.tasks:
        cmp     rbx,[app_task_running]
        je      .advance
        cmp     byte [rbx+task_status],APP_TASK_LIVE
        jne     .advance
        lea     rdx,[rbx+task_fds]
        call    .open_inode
        test    eax,eax
        jnz     .out
.advance:
        add     rbx,APP_TASK_SIZE
        dec     r14d
        jnz     .tasks
        xor     r8d,r8d
        test    ebp,ebp
        jnz     .check_mapping
        movzx   eax,word [fs_ext_inode+26]
        cmp     eax,r15d
        ja      .ok
.check_mapping:
        cmp     dword [fs_ext_inode+104],0
        jne     .unsupported            ; external extended attributes
        cmp     word [fs_ext_inode+118],0
        jne     .unsupported
        test    byte [fs_ent_buf+11],FS_ATTR_SYMLINK
        jz      .mapping
        mov     eax,[fs_ext_inode+28]
        movzx   edx,word [fs_ext_inode+116]
        or      eax,edx
        test    eax,eax
        jnz     .mapping
        cmp     qword [fs_ext_size],EXT_LINK_INLINE
        jbe     .ok                     ; fast symlink has no block pointers
        jmp     .invalid
.mapping:
        mov     r8d,1
        test    dword [fs_ext_inode+32],EXT_INODE_EXTENTS
        jz      .ok
        cmp     word [fs_ext_inode+46],0
        je      .ok
        call    fs_ext_tail_block
        test    eax,eax
        jnz     .out
        mov     r8d,1
.ok:
        xor     eax,eax
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
.open_inode:
        mov     ecx,FS_MAX_FDS
.fd:
        cmp     qword [rdx+FS_FD_IN_USE],0
        je      .next
        cmp     [rdx+FS_FD_VOLUME],r13
        jne     .next
        cmp     [rdx+FS_FD_CLUSTER],r12
        je      .busy
.next:
        add     rdx,FS_FD_SIZE
        dec     ecx
        jnz     .fd
        xor     eax,eax
        ret
.busy:
        mov     eax,FS_EBUSY
        ret

; ECX directory to remove, EDX expected parent. Preserve the staged
; parent block while verifying the child's dot records and remaining entries.
fs_ext_check_empty_dir:
        fs_enter
        mov     r12d,ecx
        mov     r13d,edx
        mov     r14d,[fs_ext_block_size]
        shr     r14d,3
        mov     ecx,r14d
        lea     rsi,[fs_ext_dir_data]
        lea     rdi,[fs_ext_rename_dir]
        rep     movsq
        mov     ecx,r12d
        call    fs_ext_get_dotdot
        test    eax,eax
        jnz     .out
        cmp     edx,r13d
        jne     .invalid
        movzx   ecx,word [fs_ext_dir_data+r8+4]
        test    ecx,3
        jnz     .invalid
        add     r8,rcx
        mov     ecx,r12d
        mov     rdx,[fs_ext_size]
        call    fs_ext_next
        test    eax,eax
        jnz     .out
        test    edx,edx
        jnz     .busy
        cmp     word [fs_ext_inode+26],2
        jne     .invalid
        mov     dword [fs_ext_dir_inode],0
        mov     ecx,r14d
        lea     rsi,[fs_ext_rename_dir]
        lea     rdi,[fs_ext_dir_data]
        rep     movsq
        jmp     .out
.busy:
        mov     eax,FS_EBUSY
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX target inode. Verify the allocation bitmap before clearing its bit.
fs_ext_prepare_inode_release:
        fs_enter
        mov     ebx,ecx
        mov     eax,11
        cmp     dword [fs_ext_super_buf+0x4c],0
        je      .reserved
        cmp     eax,[fs_ext_super_buf+0x54]
        cmovb   eax,[fs_ext_super_buf+0x54]
.reserved:
        cmp     ebx,eax
        jb      .invalid
        mov     eax,[fs_ext_super_buf+0x10]
        cmp     eax,[fs_ext_inodes]
        jae     .invalid
        mov     r12d,[fs_ext_inodes_group]
        test    r12d,7
        jnz     .invalid
        lea     eax,[rbx-1]
        xor     edx,edx
        div     r12d
        mov     [fs_ext_alloc_group],eax
        mov     [fs_ext_alloc_bit],edx
        mov     ecx,eax
        call    fs_ext_read_group_desc
        test    eax,eax
        jnz     .out
        test    word [fs_ext_desc+18],1
        jnz     .invalid
        cmp     dword [fs_ext_desc_size],32
        je      .count
        cmp     word [fs_ext_desc+46],0
        jne     .invalid
.count:
        movzx   eax,word [fs_ext_desc+14]
        cmp     eax,r12d
        jae     .invalid
        call    fs_ext_read_inode_bitmap
        test    eax,eax
        jnz     .out
        mov     ecx,[fs_ext_alloc_bit]
        lea     rdx,[fs_ext_alloc_bitmap_data]
        bt      dword [rdx],ecx
        jnc     .invalid
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX source, RDX destination on the selected volume. Both parents use
; linear directories; a directory moved between parents also updates "..".
fs_ext_rename_file:
        fs_enter
        sub     rsp,80
        mov     [rsp+80],rcx
        mov     qword [rsp+64],0       ; changed dotdot block, if present
        cmp     dword [fs_ext_can_overwrite],0
        je      .denied
        mov     r12,rdx
        call    fs_ext_namespace_parent
        test    eax,eax
        jnz     .out
        mov     r13d,r9d
        mov     ecx,r9d
        mov     r9d,edx
        mov     rdx,[fs_ext_size]
        call    fs_ext_locate_dir_entry
        test    eax,eax
        jnz     .out
        mov     r14d,edx
        mov     rax,[fs_ext_create_dir]
        mov     [rsp+32],rax
        mov     [rsp+72],r8
        mov     eax,[fs_ext_dir_slot]
        mov     [rsp+40],eax
        mov     ecx,[fs_ext_dir_slot_len]
        mov     [rsp+44],ecx
        movzx   eax,byte [fs_ext_dir_data+rax+7]
        mov     [rsp+48],eax
        lea     rsi,[fs_ext_dir_data]
        lea     rdi,[fs_ext_rename_dir]
        mov     ecx,[fs_ext_block_size]
        shr     ecx,3
        rep     movsq

        mov     ecx,r14d
        call    fs_ext_object
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        setnz   byte [rsp+52]
        test    dword [fs_ext_inode+32],EXT_INODE_IMMUTABLE or EXT_INODE_APPEND
        jnz     .denied
        mov     rcx,r12
        call    fs_ext_resolve_nofollow
        cmp     eax,FS_ENOENT
        je      .destination
        test    eax,eax
        jnz     .out
        mov     eax,FS_EEXIST
        jmp     .out
.destination:
        mov     rcx,r12
        call    fs_ext_namespace_parent
        test    eax,eax
        jnz     .out
        mov     [rsp+56],r9d
        mov     r15,r8
        mov     ebx,edx
        cmp     r9d,r13d
        je      .same_parent
        cmp     byte [rsp+52],0
        je      .relocate
        mov     ecx,r13d
        mov     edx,[rsp+56]
        mov     r8d,r14d
        call    fs_ext_prepare_dotdot
        test    eax,eax
        jnz     .out
        mov     [rsp+64],rdx
        mov     ecx,[rsp+56]
        call    fs_ext_object
        test    eax,eax
        jnz     .out
        jmp     .relocate
.same_parent:
        lea     eax,[rbx+11]
        and     eax,not 3
        cmp     eax,[rsp+44]
        ja      .relocate
        test    dword [fs_ext_inode+32],EXT_INODE_INDEX
        jz      .reuse_source
        mov     ecx,[rsp+56]
        mov     rdx,[fs_ext_size]
        mov     r8,r15
        mov     r9d,ebx
        call    fs_ext_index_leaf_for_name
        test    eax,eax
        jnz     .out
        mov     r8,rdx
        mov     rax,[rsp+72]
        xor     edx,edx
        mov     ecx,[fs_ext_block_size]
        div     rcx
        cmp     rax,r8
        jne     .relocate
.reuse_source:
        lea     rsi,[fs_ext_rename_dir]
        lea     rdi,[fs_ext_dir_data]
        mov     ecx,[fs_ext_block_size]
        shr     ecx,3
        rep     movsq
        mov     rax,[rsp+32]
        mov     [fs_ext_create_dir],rax
        mov     eax,[rsp+40]
        mov     [fs_ext_dir_slot],eax
        mov     eax,[rsp+44]
        mov     [fs_ext_dir_slot_len],eax
        mov     dword [fs_ext_dir_previous],0
        jmp     .write_name
.relocate:
        mov     r8,r15
        mov     r9d,ebx
        mov     ecx,[rsp+56]
        mov     rdx,[fs_ext_size]
        call    fs_ext_find_dir_slot
        cmp     eax,FS_ENOMEM
        jne     .check_slot
        mov     ecx,[rsp+56]
        mov     r8,r15
        mov     r9d,ebx
        call    fs_ext_grow_dir_slot
        test    eax,eax
        jnz     .out
        cmp     r13d,[rsp+56]
        jne     .check_slot

        ; Growth may move the source into a different leaf. Save the
        ; destination slot, then locate the source again by its name.
        mov     rax,[fs_ext_create_dir]
        mov     [rsp+88],rax
        mov     eax,[fs_ext_dir_slot]
        mov     [rsp+96],eax
        mov     eax,[fs_ext_dir_slot_len]
        mov     [rsp+100],eax
        mov     eax,[fs_ext_dir_previous]
        mov     [rsp+104],eax
        lea     rsi,[fs_ext_dir_data]
        lea     rdi,[fs_ext_htree_left]
        mov     ecx,[fs_ext_block_size]
        shr     ecx,3
        rep     movsq
        mov     rcx,[rsp+80]
        call    fs_ext_namespace_parent
        test    eax,eax
        jnz     .out
        mov     ecx,r9d
        mov     r9d,edx
        mov     rdx,[fs_ext_size]
        call    fs_ext_locate_dir_entry
        test    eax,eax
        jnz     .out
        cmp     edx,r14d
        jne     .invalid_source
        mov     rax,[fs_ext_create_dir]
        mov     [rsp+32],rax
        mov     eax,[fs_ext_dir_slot]
        mov     [rsp+40],eax
        lea     rsi,[fs_ext_dir_data]
        lea     rdi,[fs_ext_rename_dir]
        mov     ecx,[fs_ext_block_size]
        shr     ecx,3
        rep     movsq
        lea     rsi,[fs_ext_htree_left]
        lea     rdi,[fs_ext_dir_data]
        mov     ecx,[fs_ext_block_size]
        shr     ecx,3
        rep     movsq
        mov     dword [fs_ext_dir_inode],0
        mov     rax,[rsp+88]
        mov     [fs_ext_create_dir],rax
        mov     eax,[rsp+96]
        mov     [fs_ext_dir_slot],eax
        mov     eax,[rsp+100]
        mov     [fs_ext_dir_slot_len],eax
        mov     eax,[rsp+104]
        mov     [fs_ext_dir_previous],eax
        xor     eax,eax
.check_slot:
        test    eax,eax
        jnz     .out
        mov     rax,[rsp+32]
        cmp     rax,[fs_ext_create_dir]
        jne     .write_name
        mov     eax,[rsp+40]
        mov     dword [fs_ext_dir_data+rax],0
.write_name:
        mov     [fs_ext_new_number],r14d
        mov     rcx,r15
        mov     edx,ebx
        mov     r8d,[rsp+48]
        call    fs_ext_prepare_dir_entry
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .out
        xor     edx,edx
        call    fs_ext_store_super
        test    eax,eax
        jnz     .out
        cmp     qword [rsp+64],0
        je      .stamp_destination
        inc     word [fs_ext_inode+26]
.stamp_destination:
        call    fs_ext_stamp_inode
        test    eax,eax
        jnz     .failed
        mov     rcx,[fs_ext_create_dir]
        lea     rdx,[fs_ext_dir_data]
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .failed
        mov     rax,[rsp+32]
        cmp     rax,[fs_ext_create_dir]
        je      .clean
        cmp     qword [rsp+64],0
        je      .source_parent
        mov     ecx,r14d
        call    fs_ext_object
        test    eax,eax
        jnz     .failed
        call    fs_ext_stamp_inode
        test    eax,eax
        jnz     .failed
        mov     rcx,[rsp+64]
        lea     rdx,[fs_ext_rename_dotdot]
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .failed
.source_parent:
        cmp     r13d,[rsp+56]
        je      .remove_source
        mov     ecx,r13d
        call    fs_ext_object
        test    eax,eax
        jnz     .failed
        cmp     qword [rsp+64],0
        je      .stamp_source
        dec     word [fs_ext_inode+26]
.stamp_source:
        call    fs_ext_stamp_inode
        test    eax,eax
        jnz     .failed
.remove_source:
        lea     rsi,[fs_ext_rename_dir]
        lea     rdi,[fs_ext_dir_data]
        mov     ecx,[fs_ext_block_size]
        shr     ecx,3
        rep     movsq
        mov     eax,[rsp+40]
        mov     dword [fs_ext_dir_data+rax],0
        call    fs_ext_reseal_directory
        mov     rcx,[rsp+32]
        lea     rdx,[fs_ext_dir_data]
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .failed
.clean:
        mov     edx,EXT_STATE_CLEAN
        call    fs_ext_store_super
        test    eax,eax
        jnz     .failed
        jmp     .out
.failed:
        mov     byte [fs_write_failed],1
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.invalid_source:
        mov     eax,FS_EIO
.out:
        mov     dword [fs_ext_dir_inode],0
        add     rsp,80
        fs_leave
        ret

; ECX old parent, EDX new parent, R8D moved directory. Validate the
; parent link counts and prepare a verified replacement ".." block.
; Return its filesystem byte offset in RDX and keep the block in scratch.
fs_ext_prepare_dotdot:
        fs_enter
        mov     r12d,ecx
        mov     r13d,edx
        mov     r14d,r8d
        cmp     word [fs_ext_inode+26],2
        jb      .invalid
        cmp     word [fs_ext_inode+26],65000
        jae     .unsupported
        mov     ecx,r13d
        mov     edx,r14d
        call    fs_ext_check_move_ancestry
        test    eax,eax
        jnz     .out
        mov     ecx,r12d
        call    fs_ext_object
        test    eax,eax
        jnz     .out
        cmp     word [fs_ext_inode+26],2
        jbe     .invalid
        mov     ecx,r14d
        call    fs_ext_get_dotdot
        test    eax,eax
        jnz     .out
        cmp     edx,r12d
        jne     .invalid
        mov     [fs_ext_dir_data+r8],r13d
        test    dword [fs_ext_inode+32],EXT_INODE_INDEX
        jz      .linear
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .map
        call    fs_ext_reseal_index_root
        test    eax,eax
        jnz     .out
        jmp     .map
.linear:
        call    fs_ext_reseal_directory
.map:
        xor     ecx,ecx
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     ecx,[fs_ext_block_size]
        imul    rdx,rcx
        shr     ecx,3
        lea     rsi,[fs_ext_dir_data]
        lea     rdi,[fs_ext_rename_dotdot]
        rep     movsq
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX destination parent, EDX moved inode. Reject moves into a
; descendant. The second cursor detects corrupt cyclic ".." chains.
fs_ext_check_move_ancestry:
        fs_enter
        mov     r12d,ecx
        mov     r13d,edx
        mov     r14d,ecx
.next:
        cmp     r12d,r13d
        je      .descendant
        cmp     r12d,EXT_ROOT_INODE
        je      .ok
        mov     ecx,r12d
        call    fs_ext_get_dotdot
        test    eax,eax
        jnz     .out
        mov     r12d,edx
        cmp     r14d,EXT_ROOT_INODE
        je      .next
        mov     ecx,r14d
        call    fs_ext_get_dotdot
        test    eax,eax
        jnz     .out
        mov     r14d,edx
        cmp     r14d,EXT_ROOT_INODE
        je      .next
        mov     ecx,r14d
        call    fs_ext_get_dotdot
        test    eax,eax
        jnz     .out
        mov     r14d,edx
        cmp     r14d,EXT_ROOT_INODE
        je      .next
        cmp     r12d,r14d
        jne     .next
        mov     eax,FS_EIO
        jmp     .out
.descendant:
        mov     eax,FS_EINVAL
        jmp     .out
.ok:
        xor     eax,eax
.out:
        fs_leave
        ret

; ECX directory. Validate its dot entries. Return EDX = parent inode
; and R8 = position of ".." in the verified first directory block.
fs_ext_get_dotdot:
        fs_enter
        mov     r12d,ecx
        call    fs_ext_object
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jz      .invalid
        mov     r13d,[fs_ext_block_size]
        cmp     [fs_ext_size],r13
        jb      .invalid
        mov     dword [fs_ext_dir_inode],0
        mov     ecx,r12d
        lea     rdx,[fs_ext_dir_data]
        mov     r8,r13
        xor     r9d,r9d
        call    fs_ext_read_data
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .dot
        xor     ecx,ecx
        call    fs_ext_directory_csum
        test    eax,eax
        jnz     .out
.dot:
        lea     rbx,[fs_ext_dir_data]
        cmp     [rbx],r12d
        jne     .invalid
        cmp     byte [rbx+6],1
        jne     .invalid
        cmp     byte [rbx+8],'.'
        jne     .invalid
        movzx   r8d,word [rbx+4]
        cmp     r8d,12
        jb      .invalid
        test    r8d,3
        jnz     .invalid
        sub     r13d,r8d
        cmp     r13d,12
        jl      .invalid
        movzx   eax,word [rbx+r8+4]
        cmp     eax,12
        jb      .invalid
        cmp     eax,r13d
        ja      .invalid
        cmp     byte [rbx+r8+6],2
        jne     .invalid
        cmp     word [rbx+r8+8],'..'
        jne     .invalid
        mov     edx,[rbx+r8]
        test    edx,edx
        jz      .invalid
        cmp     edx,[fs_ext_inodes]
        ja      .invalid
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
