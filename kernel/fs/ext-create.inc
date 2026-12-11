; New EXT regular files use the same offset-write path as existing files.
; The directory entry for an empty inode is committed before writing data.
fs_ext_write_file:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        mov     r15d,r9d
        call    fs_ext_resolve_nofollow
        cmp     eax,FS_ENOENT
        je      .create
        test    eax,eax
        jnz     .out
        cmp     r15d,1
        je      .exists
        cmp     r15d,2
        jne     .replace
        mov     rcx,r12
        call    fs_ext_prepare_write
        test    eax,eax
        jnz     .out
        mov     r9,[fs_ext_size]
        jmp     .write
.create:
        mov     rcx,r12
        call    fs_ext_create_file
        test    eax,eax
        jnz     .out
        test    r14,r14
        jz      .out
        xor     r9d,r9d
.write:
        mov     rcx,r12
        mov     rdx,r13
        mov     r8,r14
        call    fs_ext_write_at
        jmp     .out
.exists:
        mov     eax,FS_EEXIST
        jmp     .out
.replace:
        mov     eax,FS_EPERM           ; preserve existing data for save fallback
.out:
        fs_leave
        ret

fs_ext_touch:
        fs_enter
        mov     r12,rcx
        call    fs_ext_prepare_write
        cmp     eax,FS_ENOENT
        je      .create
        test    eax,eax
        jnz     .out
        call    fs_ext_stamp_inode
        jmp     .out
.create:
        mov     rcx,r12
        call    fs_ext_create_file
.out:
        fs_leave
        ret

; RCX path. Publish a new inode in an existing linear directory block.
fs_ext_create_file:
        mov     edx,1                   ; EXT_FT_REG_FILE
        jmp     fs_ext_create_node

fs_ext_make_dir:
        mov     edx,2                   ; EXT_FT_DIR
        jmp     fs_ext_create_node

; RCX new pathname, RDX verbatim NUL-terminated target.
fs_ext_make_symlink:
        mov     r9,rdx
        mov     edx,7                   ; EXT_FT_SYMLINK
fs_ext_create_node:
        fs_enter
        sub     rsp,16
        mov     ebp,edx
        mov     qword [rsp+32],0       ; symlink target and byte length
        mov     qword [rsp+40],0       ; second dword: child needs a block
        cmp     dword [fs_ext_can_overwrite],0
        je      .denied
        test    dword [fs_ext_ro_features],0x100 ; quota accounting
        jnz     .unsupported
        mov     r12,rcx
        cmp     ebp,2
        jne     .check_symlink
        mov     dword [rsp+44],1
        jmp     .lookup
.check_symlink:
        cmp     ebp,7
        jne     .lookup
        mov     [rsp+32],r9
        xor     eax,eax
.target_length:
        cmp     eax,[fs_ext_block_size]
        jae     .invalid_target
        cmp     byte [r9+rax],0
        je      .target_length_ready
        inc     eax
        jmp     .target_length
.target_length_ready:
        test    eax,eax
        jz      .invalid_target
        mov     [rsp+40],eax
        cmp     eax,EXT_LINK_INLINE
        setae   byte [rsp+44]
.lookup:
        mov     rcx,r12
        call    fs_ext_resolve_nofollow
        cmp     eax,FS_ENOENT
        je      .missing
        test    eax,eax
        jnz     .out
        mov     eax,FS_EEXIST
        jmp     .out
.missing:
        mov     rcx,r12
        call    fs_ext_namespace_parent
        test    eax,eax
        jnz     .out
        mov     r13,r8
        mov     r14d,edx
        mov     r15d,r9d
        cmp     ebp,2
        jne     .find_slot
        cmp     word [fs_ext_inode+26],2
        jb      .unsupported
        cmp     word [fs_ext_inode+26],65000
        jae     .unsupported
.find_slot:
        mov     ecx,r15d
        mov     rdx,[fs_ext_size]
        mov     r8,r13
        mov     r9d,r14d
        call    fs_ext_find_dir_slot
        cmp     eax,FS_ENOMEM
        je      .grow_parent
        test    eax,eax
        jnz     .out
        cmp     dword [rsp+44],0
        je      .find_inode
.check_child_block:
        ; Establish that the directory can allocate its first data block.
        call    fs_ext_find_free_block
        test    eax,eax
        jnz     .out
        jmp     .find_inode
.grow_parent:
        ; Check the inode and initial block demand before growing the parent.
        call    fs_ext_find_free_inode
        test    eax,eax
        jnz     .out
        cmp     dword [rsp+44],0
        je      .append
        mov     ecx,2
        call    fs_ext_find_nth_free_block
        test    eax,eax
        jnz     .out
.append:
        mov     ecx,r15d
        mov     r8,r13
        mov     r9d,r14d
        call    fs_ext_grow_dir_slot
        test    eax,eax
        jnz     .out
        cmp     dword [rsp+44],0
        jne     .check_child_block
.find_inode:
        call    fs_ext_find_free_inode
        test    eax,eax
        jnz     .out
        cmp     ebp,2
        jne     .prepare
        movzx   ecx,word [fs_ext_desc+16]
        cmp     ecx,[fs_ext_inodes_group]
        jae     .invalid_counts
        cmp     dword [fs_ext_desc_size],32
        je      .prepare
        cmp     word [fs_ext_desc+48],0
        jne     .invalid_counts
.prepare:
        mov     rcx,r13
        mov     edx,r14d
        mov     r8d,ebp
        call    fs_ext_prepare_dir_entry
        xor     edx,edx
        call    fs_ext_store_super
        test    eax,eax
        jnz     .out
        mov     byte [fs_ext_namespace_dirty],1
        cmp     ebp,2
        jne     .inode_bitmap
        inc     word [fs_ext_desc+16]
.inode_bitmap:
        call    fs_ext_store_new_inode_bitmap
        test    eax,eax
        jnz     .failed
        mov     ecx,ebp
        mov     rdx,[rsp+32]
        mov     r8d,[rsp+40]
        call    fs_ext_initialize_inode
        test    eax,eax
        jnz     .failed
        dec     dword [fs_ext_super_buf+0x10]
        cmp     dword [rsp+44],0
        je      .parent
        ; The block allocator reloads the superblock from disk.
        xor     edx,edx
        call    fs_ext_store_super
        test    eax,eax
        jnz     .failed
        mov     ecx,[fs_ext_new_number]
        call    fs_ext_object
        test    eax,eax
        jnz     .failed
        cmp     ebp,2
        jne     .write_target
        mov     ecx,r15d
        call    fs_ext_initialize_directory
        jmp     .check_child
.write_target:
        xor     ecx,ecx
        mov     rdx,[rsp+32]
        xor     r8d,r8d
        mov     r9d,[rsp+40]
        mov     r10d,r9d
        call    fs_ext_allocate_data
.check_child:
        test    eax,eax
        jnz     .failed
.parent:
        mov     ecx,r15d
        call    fs_ext_object
        test    eax,eax
        jnz     .failed
        cmp     ebp,2
        jne     .stamp
        inc     word [fs_ext_inode+26]
.stamp:
        call    fs_ext_stamp_inode
        test    eax,eax
        jnz     .failed
        mov     rcx,[fs_ext_create_dir]
        lea     rdx,[fs_ext_dir_data]
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_store_bytes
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
        jmp     .out
.invalid_counts:
        mov     eax,FS_EIO
        jmp     .out
.invalid_target:
        mov     eax,FS_EINVAL
.out:
        mov     byte [fs_ext_namespace_dirty],0
        add     rsp,16
        fs_leave
        ret

; ECX parent inode, RDX directory length, R8 name, R9D name length.
; Keep the selected block, its location, and record layout in scratch.
fs_ext_find_dir_slot:
        fs_enter
        mov     r12d,ecx
        mov     r13,rdx
        lea     r14d,[r9+11]
        and     r14d,not 3
        mov     r15d,[fs_ext_block_size]
        xor     ebx,ebx
        mov     dword [fs_ext_dir_inode],0
        test    dword [fs_ext_inode+32],EXT_INODE_INDEX
        jz      .block
        call    fs_ext_index_leaf_for_name
        test    eax,eax
        jnz     .out
        mov     rbx,rdx
.block:
        mov     r9,rbx
        imul    r9,r15
        cmp     r9,r13
        jae     .full
        mov     ecx,r12d
        lea     rdx,[fs_ext_dir_data]
        mov     r8,r15
        call    fs_ext_read_data
        test    eax,eax
        jnz     .out
        mov     ebp,r15d
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .plain_leaf
        mov     rcx,rbx
        call    fs_ext_directory_leaf_csum
        test    eax,eax
        jnz     .out
        sub     ebp,12                 ; checksum tail is never reusable
        jmp     .entries
.plain_leaf:
        test    dword [fs_ext_inode+32],EXT_INODE_INDEX
        jz      .entries
        cmp     dword [fs_ext_dir_data],0
        jne     .entries
        cmp     word [fs_ext_dir_data+4],r15w
        jne     .entries
        cmp     word [fs_ext_dir_data+6],0
        jne     .entries
        lea     eax,[r15-8]
        shr     eax,3
        cmp     word [fs_ext_dir_data+8],ax
        je      .invalid                ; fake record of an internal node
.entries:
        lea     rsi,[fs_ext_dir_data]
        xor     edi,edi
.next:
        cmp     edi,ebp
        je      .next_block
        lea     eax,[rdi+8]
        cmp     eax,ebp
        ja      .invalid
        movzx   ecx,word [rsi+rdi+4]
        cmp     ecx,8
        jb      .invalid
        test    ecx,3
        jnz     .invalid
        lea     eax,[rdi+rcx]
        cmp     eax,ebp
        ja      .invalid
        xor     edx,edx
        cmp     dword [rsi+rdi],0
        je      .room
        movzx   edx,byte [rsi+rdi+6]
        add     edx,11
        and     edx,not 3
        cmp     edx,ecx
        ja      .invalid
.room:
        sub     ecx,edx
        cmp     ecx,r14d
        jae     .found
        mov     edi,eax
        jmp     .next
.next_block:
        test    dword [fs_ext_inode+32],EXT_INODE_INDEX
        jnz     .indexed_full
        inc     rbx
        jmp     .block
.indexed_full:
        jmp     .full
.found:
        mov     [fs_ext_dir_slot],edi
        mov     [fs_ext_dir_slot_len],ecx
        mov     [fs_ext_dir_previous],edx
        mov     rcx,rbx
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        imul    rdx,r15
        mov     [fs_ext_create_dir],rdx
        jmp     .out
.full:
        mov     eax,FS_ENOMEM
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX directory inode, R8 name, R9D length. Make room and find a slot.
fs_ext_grow_dir_slot:
        test    dword [fs_ext_inode+32],EXT_INODE_INDEX
        jnz     fs_ext_split_dir_slot
        fs_enter
        mov     ebp,ecx
        mov     r15,r8
        mov     ebx,r9d
        call    fs_ext_object
        test    eax,eax
        jnz     .out
        mov     eax,[fs_ext_block_size]
        cmp     [fs_ext_size],rax
        jne     .linear
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_super_buf+0x5c],EXT_COMPAT_DIR_INDEX
        jz      .linear
        cmp     byte [fs_ext_super_buf+0xfc],2
        ja      .linear
        mov     ecx,ebp
        mov     r8,r15
        mov     r9d,ebx
        call    fs_ext_convert_htree
        jmp     .out
.linear:
        mov     r12,[fs_ext_size]
        test    r12,r12
        jz      .invalid
        mov     r13d,[fs_ext_block_size]
        lea     r14,[r12+r13]
        test    dword [fs_ext_features],EXT_INCOMPAT_LARGEDIR
        jnz     .linear_position
        mov     eax,0xffffffff
        cmp     r14,rax
        ja      .unsupported
.linear_position:
        mov     rax,r12
        xor     edx,edx
        div     r13
        mov     r12,rax
        mov     rcx,r12
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .unsupported
        test    r9d,r9d
        jnz     .unsupported

        lea     rbx,[fs_ext_dir_data]
        mov     rdi,rbx
        mov     ecx,r13d
        shr     ecx,3
        xor     eax,eax
        rep     stosq
        mov     eax,r13d
        call    fs_ext_make_dir_tail
        mov     [rbx+4],ax
        mov     [fs_ext_dir_slot_len],eax
        mov     dword [fs_ext_dir_slot],0
        mov     dword [fs_ext_dir_previous],0
        mov     dword [fs_ext_dir_inode],0
        mov     rcx,rbx
        call    fs_ext_reseal_directory_buffer
        mov     rcx,r12
        mov     rdx,rbx
        xor     r8d,r8d
        mov     r9d,r13d
        mov     r10,r14
        call    fs_ext_allocate_data
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        imul    rdx,r13
        mov     [fs_ext_create_dir],rdx
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; RCX name, EDX length, R8D file type. Use the active parent checksum seed.
fs_ext_prepare_dir_entry:
        fs_enter
        mov     rsi,rcx
        mov     r12d,edx
        mov     eax,[fs_ext_dir_slot]
        lea     rdi,[fs_ext_dir_data+rax]
        mov     eax,[fs_ext_dir_previous]
        test    eax,eax
        jz      .record
        mov     [rdi+4],ax
        add     rdi,rax
.record:
        mov     rbx,rdi
        mov     ecx,[fs_ext_dir_slot_len]
        shr     ecx,2
        xor     eax,eax
        rep     stosd
        mov     eax,[fs_ext_new_number]
        mov     [rbx],eax
        mov     eax,[fs_ext_dir_slot_len]
        mov     [rbx+4],ax
        mov     [rbx+6],r12b
        test    dword [fs_ext_features],2 ; FILETYPE
        jz      .name
        mov     [rbx+7],r8b
.name:
        lea     rdi,[rbx+8]
        mov     ecx,r12d
        rep     movsb
        call    fs_ext_reseal_directory
        fs_leave
        ret

fs_ext_reseal_directory:
        lea     rcx,[fs_ext_dir_data]
fs_ext_reseal_directory_buffer:
        fs_enter
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .out
        mov     rbx,rcx
        mov     r12d,[fs_ext_block_size]
        lea     ecx,[r12-12]
        mov     rdx,rbx
        mov     eax,[fs_ext_inode_seed]
        call    fs_ext_crc32c
        mov     [rbx+r12-4],eax
.out:
        fs_leave
        ret

; ECX parent inode. The new directory inode and its seed are in scratch.
fs_ext_initialize_directory:
        fs_enter
        mov     r12d,ecx
        lea     rbx,[fs_ext_rename_dotdot]
        mov     r13d,[fs_ext_block_size]
        mov     rdi,rbx
        mov     ecx,r13d
        shr     ecx,3
        xor     eax,eax
        rep     stosq
        mov     eax,[fs_ext_new_number]
        mov     [rbx],eax
        mov     word [rbx+4],12
        mov     byte [rbx+6],1
        mov     byte [rbx+8],'.'
        mov     [rbx+12],r12d
        mov     byte [rbx+18],2
        mov     word [rbx+20],'..'
        test    dword [fs_ext_features],2 ; FILETYPE
        jz      .length
        mov     byte [rbx+7],2
        mov     byte [rbx+19],2
.length:
        lea     eax,[r13-12]
        call    fs_ext_make_dir_tail
        mov     [rbx+16],ax
        mov     rcx,rbx
        call    fs_ext_reseal_directory_buffer
        xor     ecx,ecx
        mov     rdx,rbx
        xor     r8d,r8d
        mov     r9d,r13d
        mov     r10d,r13d
        call    fs_ext_allocate_data
        fs_leave
        ret

; RBX zeroed directory block, R13D block size, EAX final record length.
fs_ext_make_dir_tail:
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .out
        mov     word [rbx+r13-8],12
        mov     byte [rbx+r13-5],0xde
        sub     eax,12
.out:
        ret

; Pick a bit from an initialized inode bitmap. The parent's inode and
; the selected directory block remain in their separate scratch buffers.
fs_ext_find_free_inode:
        fs_enter
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .out
        lea     rbx,[fs_ext_super_buf]
        cmp     dword [rbx+0x10],0       ; free inode count
        je      .full
        mov     r14d,[fs_ext_inodes_group]
        test    r14d,7
        jnz     .unsupported
        mov     ebp,11                 ; first non-reserved inode of rev 0
        cmp     dword [rbx+0x4c],0
        je      .first
        cmp     ebp,[rbx+0x54]
        cmovb   ebp,[rbx+0x54]
.first:
        dec     ebp                    ; convert to a zero-based inode index
        mov     r15d,[fs_ext_inodes]
        xor     r12d,r12d
        xor     r13d,r13d
.group:
        cmp     r13,r15
        jae     .full
        mov     ecx,r12d
        call    fs_ext_read_group_desc
        test    eax,eax
        jnz     .out
        test    word [fs_ext_desc+18],1  ; INODE_UNINIT
        jnz     .advance
        cmp     dword [fs_ext_desc_size],32
        je      .count
        cmp     word [fs_ext_desc+46],0
        jne     .invalid
.count:
        movzx   eax,word [fs_ext_desc+14]
        test    eax,eax
        jz      .advance
        cmp     rax,r14
        ja      .invalid
        call    fs_ext_read_inode_bitmap
        test    eax,eax
        jnz     .out
        mov     rdx,r15
        sub     rdx,r13
        cmp     rdx,r14
        cmova   rdx,r14
        xor     eax,eax
        cmp     r13,rbp
        jae     .search
        mov     rax,rbp
        sub     rax,r13
.search:
        lea     rbx,[fs_ext_alloc_bitmap_data]
.bit:
        cmp     rax,rdx
        jae     .advance
        bt      dword [rbx],eax
        jnc     .found
        inc     eax
        jmp     .bit
.found:
        mov     [fs_ext_alloc_bit],eax
        lea     edx,[r13+rax+1]
        mov     [fs_ext_new_number],edx
        mov     [fs_ext_alloc_group],r12d
        mov     ecx,[fs_ext_desc+8]
        cmp     dword [fs_ext_desc_size],32
        je      .table
        mov     edx,[fs_ext_desc+40]
        shl     rdx,32
        or      rcx,rdx
.table:
        test    rcx,rcx
        jz      .invalid
        cmp     rcx,[fs_ext_blocks]
        jae     .invalid
        mov     edx,[fs_ext_block_size]
        imul    rcx,rdx
        mov     edx,[fs_ext_inode_size]
        imul    rax,rdx
        add     rcx,rax
        lea     rax,[rcx+rdx-1]
        shr     rax,FS_SECTOR_SHIFT
        cmp     rax,[fs_total]
        jae     .invalid
        mov     [fs_ext_new_inode],rcx
        xor     eax,eax
        jmp     .out
.advance:
        inc     r12d
        add     r13,r14
        jmp     .group
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.full:
        mov     eax,FS_ENOMEM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

fs_ext_read_inode_bitmap:
        fs_enter
        mov     ecx,[fs_ext_desc+4]
        cmp     dword [fs_ext_desc_size],32
        je      .bitmap
        mov     eax,[fs_ext_desc+36]
        shl     rax,32
        or      rcx,rax
.bitmap:
        test    rcx,rcx
        jz      .invalid
        cmp     rcx,[fs_ext_blocks]
        jae     .invalid
        mov     r8d,[fs_ext_block_size]
        imul    rcx,r8
        mov     [fs_ext_alloc_bitmap],rcx
        lea     rdx,[fs_ext_alloc_bitmap_data]
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .valid
        call    fs_ext_inode_bitmap_checksum
        cmp     ax,[fs_ext_desc+26]
        jne     .invalid
        cmp     dword [fs_ext_desc_size],32
        je      .valid
        shr     eax,16
        cmp     ax,[fs_ext_desc+58]
        jne     .invalid
.valid:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

fs_ext_inode_bitmap_checksum:
        mov     eax,[fs_ext_csum_seed]
        lea     rdx,[fs_ext_alloc_bitmap_data]
        mov     ecx,[fs_ext_inodes_group]
        shr     ecx,3
        jmp     fs_ext_crc32c

fs_ext_store_new_inode_bitmap:
        fs_enter
        mov     eax,[fs_ext_alloc_bit]
        lea     rdx,[fs_ext_alloc_bitmap_data]
        bts     dword [rdx],eax
        dec     word [fs_ext_desc+14]
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM or EXT_RO_GDT_CSUM
        jz      .write
        ; Lazy inode scanning must now include the new inode.
        mov     ecx,[fs_ext_inodes_group]
        sub     ecx,eax
        dec     ecx
        cmp     cx,[fs_ext_desc+28]
        jae     .write
        mov     [fs_ext_desc+28],cx
.write:
        call    fs_ext_store_inode_bitmap
        fs_leave
        ret

fs_ext_store_inode_bitmap:
        fs_enter
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .group_checksum
        call    fs_ext_inode_bitmap_checksum
        mov     [fs_ext_desc+26],ax
        cmp     dword [fs_ext_desc_size],32
        je      .group_checksum
        shr     eax,16
        mov     [fs_ext_desc+58],ax
.group_checksum:
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM or EXT_RO_GDT_CSUM
        jz      .write
        mov     ecx,[fs_ext_alloc_group]
        call    fs_ext_group_checksum
        mov     [fs_ext_desc+30],ax
.write:
        mov     rcx,[fs_ext_alloc_bitmap]
        lea     rdx,[fs_ext_alloc_bitmap_data]
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .out
        mov     rcx,[fs_ext_alloc_desc]
        lea     rdx,[fs_ext_desc]
        mov     r8d,[fs_ext_desc_size]
        call    fs_ext_store_bytes
.out:
        fs_leave
        ret

; ECX entry type, RDX link target, R8D target length. Write a fresh inode.
fs_ext_initialize_inode:
        fs_enter
        mov     r14d,ecx
        mov     r15,rdx
        mov     ebp,r8d
        mov     r12,[fs_ext_new_inode]
        lea     rcx,[r12+100]
        lea     rdx,[fs_ext_pointer]
        mov     r8d,4
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        lea     rbx,[fs_ext_inode]
        mov     r13d,[fs_ext_inode_size]
        mov     ecx,r13d
        shr     ecx,3
        mov     rdi,rbx
        xor     eax,eax
        rep     stosq
        mov     word [rbx],0x81a4     ; regular file, mode 0644
        mov     word [rbx+26],1
        cmp     r14d,2
        jne     .next_generation
        mov     word [rbx],0x41ed     ; directory, mode 0755
        mov     word [rbx+26],2
.next_generation:
        mov     eax,[fs_ext_pointer]
        inc     eax
        jnz     .generation
        inc     eax
.generation:
        mov     [rbx+100],eax
        cmp     r13d,128
        jbe     .mapping
        movzx   eax,word [fs_ext_super_buf+0x15e]
        lea     ecx,[r13d-128]
        cmp     eax,ecx
        cmova   eax,ecx
        and     eax,not 3
        mov     [rbx+128],ax
.mapping:
        cmp     r14d,7
        jne     .extent_mapping
        mov     word [rbx],0xa1ff      ; symbolic link, mode 0777
        cmp     ebp,EXT_LINK_INLINE
        jae     .extent_mapping
        mov     [rbx+4],ebp
        mov     rsi,r15
        lea     rdi,[rbx+40]
        mov     ecx,ebp
        rep     movsb
        jmp     .time
.extent_mapping:
        test    dword [fs_ext_features],0x40 ; EXTENTS
        jz      .time
        mov     dword [rbx+32],EXT_INODE_EXTENTS
        mov     word [rbx+40],0xf30a
        mov     word [rbx+44],4
.time:
        call    fs_ext_rtc_seconds
        test    rax,rax
        js      .checksum
        movsxd  rdx,eax
        mov     rcx,rax
        sub     rcx,rdx
        shr     rcx,32
        cmp     r13d,128
        jbe     .legacy
        cmp     word [rbx+128],16
        jae     .extended
.legacy:
        test    ecx,ecx
        jnz     .checksum
        jmp     .seconds
.extended:
        mov     [rbx+132],ecx
        mov     [rbx+136],ecx
        mov     [rbx+140],ecx
        cmp     word [rbx+128],24
        jb      .seconds
        mov     [rbx+144],eax
        mov     [rbx+148],ecx
.seconds:
        mov     [rbx+8],eax
        mov     [rbx+12],eax
        mov     [rbx+16],eax
.checksum:
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .store
        mov     ecx,[fs_ext_new_number]
        call    fs_ext_set_inode_seed
        call    fs_ext_inode_checksum
        mov     [rbx+124],ax
        cmp     r13d,128
        jbe     .store
        cmp     word [rbx+128],4
        jb      .store
        shr     eax,16
        mov     [rbx+130],ax
.store:
        mov     rcx,r12
        mov     rdx,rbx
        mov     r8,r13
        call    fs_ext_store_bytes
.out:
        fs_leave
        ret

; RCX existing name, RDX new name on the same selected EXT volume.
fs_ext_make_hardlink:
        fs_enter
        mov     r12,rdx
        cmp     dword [fs_ext_can_overwrite],0
        je      .denied
        test    dword [fs_ext_ro_features],0x100
        jnz     .unsupported
        call    fs_ext_resolve_nofollow
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jnz     .denied
        test    dword [fs_ext_inode+32],EXT_INODE_IMMUTABLE or EXT_INODE_APPEND
        jnz     .denied
        cmp     word [fs_ext_inode+26],0
        je      .invalid
        cmp     word [fs_ext_inode+26],65000
        jae     .unsupported
        movzx   r13d,word [fs_ent_buf+20]
        shl     r13d,16
        mov     r13w,[fs_ent_buf+26]
        mov     ebx,1                  ; EXT_FT_REG_FILE
        test    byte [fs_ent_buf+11],FS_ATTR_SYMLINK
        jz      .check_destination
        mov     ebx,7                  ; EXT_FT_SYMLINK
.check_destination:
        mov     rcx,r12
        call    fs_ext_resolve_nofollow
        cmp     eax,FS_ENOENT
        je      .missing
        test    eax,eax
        jnz     .out
        mov     eax,FS_EEXIST
        jmp     .out
.missing:
        mov     rcx,r12
        call    fs_ext_namespace_parent
        test    eax,eax
        jnz     .out
        mov     r14,r8
        mov     r15d,edx
        mov     ebp,r9d
        mov     ecx,ebp
        mov     rdx,[fs_ext_size]
        mov     r8,r14
        mov     r9d,r15d
        call    fs_ext_find_dir_slot
        cmp     eax,FS_ENOMEM
        jne     .check_slot
        mov     ecx,ebp
        mov     r8,r14
        mov     r9d,r15d
        call    fs_ext_grow_dir_slot
.check_slot:
        test    eax,eax
        jnz     .out
        mov     [fs_ext_new_number],r13d
        mov     rcx,r14
        mov     edx,r15d
        mov     r8d,ebx
        call    fs_ext_prepare_dir_entry
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .out
        xor     edx,edx
        call    fs_ext_store_super
        test    eax,eax
        jnz     .out
        mov     ecx,r13d
        call    fs_ext_object
        test    eax,eax
        jnz     .failed
        inc     word [fs_ext_inode+26]
        call    fs_ext_stamp_ctime
        test    eax,eax
        jnz     .failed
        mov     ecx,ebp
        call    fs_ext_object
        test    eax,eax
        jnz     .failed
        call    fs_ext_stamp_inode
        test    eax,eax
        jnz     .failed
        mov     rcx,[fs_ext_create_dir]
        lea     rdx,[fs_ext_dir_data]
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .failed
        mov     edx,EXT_STATE_CLEAN
        call    fs_ext_store_super
        test    eax,eax
        jz      .out
.failed:
        mov     byte [fs_write_failed],1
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
