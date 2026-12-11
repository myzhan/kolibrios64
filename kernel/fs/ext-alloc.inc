; Allocate and initialize one file block on an already selected clean,
; non-journaled volume. EXT writes are serialized on the BSP.
; RCX logical block, RDX data, R8 offset in block, R9 byte count,
; R10 new visible end for this write. Return EAX and RDX bytes committed.
fs_ext_allocate_data:
        fs_enter
        sub     rsp,32
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r9
        mov     r15,r10
        mov     [rsp+32],r8
        mov     qword [rsp+40],0
        mov     qword [rsp+48],0       ; external mapping byte offset
        mov     dword [rsp+60],0       ; set for an external extent leaf
        mov     eax,FS_ENOTSUP
        test    dword [fs_ext_ro_features],0x100 ; quota accounting
        jnz     .out
        test    dword [fs_ext_inode+32],EXT_INODE_EXTENTS
        jnz     .find_block
        cmp     r12,12
        jb      .find_block
        mov     rcx,r12
        call    fs_ext_indirect_slot
        test    eax,eax
        jnz     .out
        mov     [rsp+48],rdx
.find_block:
        call    fs_ext_find_free_block
        test    eax,eax
        jnz     .out
        mov     rbp,rdx
        cmp     qword [rsp+48],0
        je      .inode_mapping
        mov     eax,FS_ENOTSUP
        mov     ecx,0xffffffff
        cmp     rbp,rcx
        ja      .out
        mov     [rsp+56],ebp
        jmp     .account
.inode_mapping:
        mov     rcx,r12
        call    fs_ext_link_data_block
        cmp     eax,FS_ENOMEM
        je      .grow_extent
        test    eax,eax
        jnz     .out
        mov     [rsp+48],rdx
        test    rdx,rdx
        setnz   byte [rsp+60]
.account:
        mov     r8d,1
        call    fs_ext_account_inode_block
        test    eax,eax
        jnz     .out

        call    fs_ext_clear_alloc_data
        lea     rdi,[fs_ext_alloc_data]
        add     rdi,[rsp+32]
        mov     rsi,r13
        mov     rcx,r14
        rep     movsb

        mov     rcx,rbp
        call    fs_ext_commit_block
        test    eax,eax
        jnz     .out
        mov     rcx,[rsp+48]
        test    rcx,rcx
        jz      .publish
        cmp     byte [rsp+60],0
        jne     .extent_leaf
        lea     rdx,[rsp+56]
        mov     r8d,4
        call    fs_ext_store_bytes
        jmp     .mapping_status
.extent_leaf:
        call    fs_ext_store_extent_leaf
        test    eax,eax
        jnz     .failed
        mov     ecx,r12d
        call    fs_ext_extent_rekey
.mapping_status:
        test    eax,eax
        jnz     .failed
.publish:
        mov     rcx,[fs_ext_size]
        cmp     r15,rcx
        cmova   rcx,r15
        call    fs_ext_publish_length
        test    eax,eax
        jnz     .failed
        mov     [rsp+40],r14
        call    fs_ext_finish_allocation
        test    eax,eax
        jnz     .failed
        jmp     .out
.grow_extent:
        mov     ecx,r12d
        mov     edx,1                  ; the caller still needs a data block
        call    fs_ext_grow_extent_leaf
        test    eax,eax
        jnz     .out
        jmp     .find_block
.failed:
        mov     byte [fs_write_failed],1
.out:
        mov     rdx,[rsp+40]
        add     rsp,32
        fs_leave
        ret

fs_ext_clear_alloc_data:
        lea     rdi,[fs_ext_alloc_data]
        xor     eax,eax
        mov     ecx,[fs_ext_block_size]
        shr     ecx,3
        rep     stosq
        ret

; Commit the selected block and its bytes before publishing any mapping.
; RCX physical block. The caller marks the superblock clean after publishing.
fs_ext_commit_block:
        fs_enter
        mov     rbp,rcx
        xor     edx,edx
        call    fs_ext_store_super
        test    eax,eax
        jnz     .out
        mov     ecx,[fs_ext_block_size]
        mov     r8d,ecx
        imul    rcx,rbp
        lea     rdx,[fs_ext_alloc_data]
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .failed

        mov     eax,[fs_ext_alloc_bit]
        lea     rbx,[fs_ext_alloc_bitmap_data]
        bts     dword [rbx],eax
        dec     word [fs_ext_desc+12]
        call    fs_ext_store_group_bitmap
        test    eax,eax
        jnz     .failed
        sub     dword [fs_ext_super_buf+0xc],1
        test    dword [fs_ext_features],EXT_INCOMPAT_64BIT
        jz      .publish
        cmp     dword [fs_ext_super_buf+0xc],0xffffffff
        jne     .publish
        dec     dword [fs_ext_super_buf+0x158]
.publish:
        xor     edx,edx
        call    fs_ext_store_super
        test    eax,eax
        jz      .out
.failed:
        mov     byte [fs_write_failed],1
.out:
        fs_leave
        ret

fs_ext_finish_allocation:
        mov     edx,EXT_STATE_CLEAN
        xor     ecx,ecx
        cmp     byte [fs_ext_namespace_dirty],0
        cmovne  edx,ecx
        jmp     fs_ext_store_super

; RCX logical block. Return the byte offset of its vacant on-disk slot.
; Before allocating a missing branch, verify capacity for all its tables
; and the data block. Ancestor tracking rejects circular disk pointers.
fs_ext_indirect_slot:
        fs_enter
        sub     rsp,32
        call    fs_ext_indirect_path
        test    eax,eax
        jnz     .out
        mov     r15,rdx
        mov     r13,r8
        mov     r14d,r9d
        mov     r12,r10
        mov     ebx,[fs_ext_block_size]
        mov     edx,[r15]
        xor     ebp,ebp                ; root pointer lives in the inode
        xor     esi,esi
        xor     edi,edi
.step:
        test    edx,edx
        jnz     .verify
        test    edi,edi
        jnz     .create
        lea     ecx,[r14+1]
        call    fs_ext_find_nth_free_block
        test    eax,eax
        jnz     .out
        mov     ecx,0xffffffff
        cmp     rdx,rcx
        ja      .unsupported
        mov     edi,1
.create:
        mov     rcx,r15
        mov     edx,ebp
        call    fs_ext_create_indirect
        test    eax,eax
        jnz     .out
        jmp     .position
.verify:
        cmp     esi,0
        je      .check_block
        cmp     edx,[rsp+32]
        je      .invalid
        cmp     esi,1
        je      .check_block
        cmp     edx,[rsp+36]
        je      .invalid
.check_block:
        call    fs_ext_prepare_release
        test    eax,eax
        jnz     .out
.position:
        mov     [rsp+32+rsi*4],edx
        inc     esi
        imul    rdx,rbx
        mov     r15,rdx
        mov     rax,r13
        xor     edx,edx
        mov     rcx,rbx
        shr     rcx,2
        div     rcx
        mov     r13,rax
        mov     rax,r12
        xor     edx,edx
        div     r13
        mov     r12,rdx
        lea     r15,[r15+rax*4]
        mov     rcx,r15
        lea     rdx,[fs_ext_pointer]
        mov     r8d,4
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        mov     edx,[fs_ext_pointer]
        mov     ebp,1
        dec     r14d
        jnz     .step
        test    edx,edx
        jnz     .invalid
        mov     rdx,r15
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        add     rsp,32
        fs_leave
        ret

; RCX pointer to update, EDX 0 for inode memory or 1 for a disk offset.
; Return the allocated physical block in RDX.
fs_ext_create_indirect:
        fs_enter
        mov     r13,rcx
        mov     r14d,edx
        call    fs_ext_find_free_block
        test    eax,eax
        jnz     .out
        mov     ecx,0xffffffff
        cmp     rdx,rcx
        ja      .unsupported
        mov     r12,rdx
        mov     r8d,1
        call    fs_ext_account_inode_block
        test    eax,eax
        jnz     .out
        call    fs_ext_clear_alloc_data
        mov     rcx,r12
        call    fs_ext_commit_block
        test    eax,eax
        jnz     .out
        test    r14d,r14d
        jnz     .disk_pointer
        mov     [r13],r12d
        jmp     .stamp
.disk_pointer:
        mov     [rsp+32],r12d
        mov     rcx,r13
        lea     rdx,[rsp+32]
        mov     r8d,4
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .failed
.stamp:
        call    fs_ext_stamp_inode
        test    eax,eax
        jnz     .failed
        call    fs_ext_finish_allocation
        test    eax,eax
        jnz     .failed
        mov     rdx,r12
        jmp     .out
.failed:
        mov     byte [fs_write_failed],1
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; Locate a free block in an initialized group. Leave its descriptor,
; bitmap, and primary superblock in scratch for validation and commit.
fs_ext_find_free_block:
        mov     ecx,1
; ECX one-based index in allocation order.
fs_ext_find_nth_free_block:
        fs_enter
        mov     rbp,rcx
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .out
        lea     rbx,[fs_ext_super_buf]
        mov     eax,[rbx+0xc]
        test    dword [fs_ext_features],EXT_INCOMPAT_64BIT
        jz      .check_free
        or      eax,[rbx+0x158]
.check_free:
        test    eax,eax
        jz      .full
        mov     r14d,[rbx+0x20]
        test    r14d,7
        jnz     .unsupported
        mov     r13d,[rbx+0x14]
        mov     r15,[fs_ext_blocks]
        xor     r12d,r12d
.group:
        cmp     r13,r15
        jae     .full
        mov     ecx,r12d
        call    fs_ext_read_group_desc
        test    eax,eax
        jnz     .out
        test    word [fs_ext_desc+18],2 ; BLOCK_UNINIT
        jnz     .advance
        movzx   eax,word [fs_ext_desc+12]
        cmp     dword [fs_ext_desc_size],32
        je      .space
        cmp     word [fs_ext_desc+44],0
        jne     .io
.space:
        cmp     rax,r14
        ja      .io
        test    eax,eax
        jz      .advance
        call    fs_ext_read_group_bitmap
        test    eax,eax
        jnz     .out
        mov     rdx,r15
        sub     rdx,r13
        cmp     rdx,r14
        cmova   rdx,r14
        xor     eax,eax
        movzx   esi,word [fs_ext_desc+12]
        lea     rbx,[fs_ext_alloc_bitmap_data]
.bit:
        cmp     rax,rdx
        jae     .io
        bt      dword [rbx],eax
        jnc     .candidate
.next_bit:
        inc     eax
        jmp     .bit
.candidate:
        dec     ebp
        jz      .found
        dec     esi
        jz      .advance
        jmp     .next_bit
.found:
        mov     [fs_ext_alloc_bit],eax
        mov     [fs_ext_alloc_group],r12d
        lea     rdx,[r13+rax]
        call    fs_ext_check_data_block
        jmp     .out
.advance:
        add     r13,r14
        inc     r12d
        jnz     .group
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.full:
        mov     eax,FS_ENOMEM
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; Reload and verify the primary superblock before changing allocation.
fs_ext_load_primary_super:
        fs_enter
        mov     ecx,1024
        lea     rdx,[fs_ext_super_buf]
        mov     r8d,1024
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        lea     rbx,[fs_ext_super_buf]
        mov     eax,EXT_STATE_CLEAN
        xor     edx,edx
        cmp     byte [fs_ext_namespace_dirty],0
        cmovne  eax,edx
        cmp     [rbx+0x3a],ax
        jne     .invalid
        mov     eax,[rbx+0x20]
        test    eax,eax
        jz      .invalid
        mov     edx,[fs_ext_block_size]
        shl     edx,3
        cmp     eax,edx
        ja      .invalid
        test    dword [rbx+0x64],EXT_RO_METADATA_CSUM
        jz      .valid
        mov     eax,-1
        mov     rdx,rbx
        mov     ecx,1020
        call    fs_ext_crc32c
        cmp     eax,[rbx+1020]
        jne     .invalid
.valid:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX group number. Keep the verified descriptor and its byte offset.
fs_ext_read_group_desc:
        fs_enter
        mov     r12d,ecx
        mov     ecx,[fs_ext_desc_block]
        mov     eax,[fs_ext_block_size]
        imul    rcx,rax
        mov     eax,[fs_ext_desc_size]
        imul    rax,r12
        add     rcx,rax
        mov     [fs_ext_alloc_desc],rcx
        mov     r8d,[fs_ext_desc_size]
        lea     rdx,[fs_ext_desc]
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM or EXT_RO_GDT_CSUM
        jz      .out
        mov     ecx,r12d
        call    fs_ext_group_csum
.out:
        fs_leave
        ret

; Read the initialized group's block bitmap and verify its checksum.
fs_ext_read_group_bitmap:
        fs_enter
        mov     ecx,[fs_ext_desc]
        cmp     dword [fs_ext_desc_size],32
        je      .bitmap
        mov     eax,[fs_ext_desc+32]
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
        call    fs_ext_block_bitmap_checksum
        cmp     ax,[fs_ext_desc+24]
        jne     .invalid
        cmp     dword [fs_ext_desc_size],32
        je      .valid
        shr     eax,16
        cmp     ax,[fs_ext_desc+56]
        jne     .invalid
.valid:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; Publish the prepared bitmap and descriptor, recalculating their CRCs.
fs_ext_store_group_bitmap:
        fs_enter
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .descriptor_checksum
        call    fs_ext_block_bitmap_checksum
        mov     [fs_ext_desc+24],ax
        cmp     dword [fs_ext_desc_size],32
        je      .descriptor_checksum
        shr     eax,16
        mov     [fs_ext_desc+56],ax
.descriptor_checksum:
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM or EXT_RO_GDT_CSUM
        jz      .store
        mov     ecx,[fs_ext_alloc_group]
        call    fs_ext_group_checksum
        mov     [fs_ext_desc+30],ax
.store:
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
        test    eax,eax
        jnz     .out
.out:
        fs_leave
        ret

; RDX block from the bitmap. Check the primary layout and the selected
; group's own metadata before accepting the bit as allocatable.
fs_ext_check_data_block:
        fs_enter
        mov     r12,rdx
        mov     ebx,[fs_ext_block_size]
        mov     ecx,[fs_ext_super_buf+0x20]
        mov     rax,[fs_ext_blocks]
        mov     edx,[fs_ext_super_buf+0x14]
        sub     rax,rdx
        lea     rax,[rax+rcx-1]
        xor     edx,edx
        div     rcx
        mov     ecx,[fs_ext_desc_size]
        imul    rax,rcx
        lea     rax,[rax+rbx-1]
        xor     edx,edx
        div     rbx
        mov     ecx,[fs_ext_desc_block]
        add     rax,rcx
        test    dword [fs_ext_super_buf+0x5c],0x10 ; RESIZE_INODE
        jz      .descriptor_limit
        movzx   ecx,word [fs_ext_super_buf+0xce]
        add     rax,rcx
.descriptor_limit:
        cmp     r12,rax
        jb      .invalid
        mov     rax,r12
        imul    rax,rbx
        cmp     rax,[fs_ext_alloc_bitmap]
        je      .invalid
        mov     ecx,[fs_ext_desc+4]
        mov     r8d,[fs_ext_desc+8]
        cmp     dword [fs_ext_desc_size],32
        je      .locations
        mov     eax,[fs_ext_desc+36]
        shl     rax,32
        or      rcx,rax
        mov     eax,[fs_ext_desc+40]
        shl     rax,32
        or      r8,rax
.locations:
        cmp     r12,rcx
        je      .invalid
        cmp     r12,r8
        jb      .valid
        mov     eax,[fs_ext_inode_size]
        mov     ecx,[fs_ext_inodes_group]
        imul    rax,rcx
        lea     rax,[rax+rbx-1]
        xor     edx,edx
        div     rbx
        add     r8,rax
        cmp     r12,r8
        jb      .invalid
.valid:
        mov     rdx,r12
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

fs_ext_block_bitmap_checksum:
        mov     eax,[fs_ext_csum_seed]
        lea     rdx,[fs_ext_alloc_bitmap_data]
        mov     ecx,[fs_ext_super_buf+0x24] ; clusters per group
        shr     ecx,3
        jmp     fs_ext_crc32c

; ECX logical block, RDX physical block. Set one direct pointer or insert
; into an extent leaf. Return the external leaf byte offset in RDX, or zero
; when the modified mapping resides in the inode.
fs_ext_link_data_block:
        fs_enter
        xor     r14d,r14d
        test    dword [fs_ext_inode+32],EXT_INODE_EXTENTS
        jnz     .extents
        cmp     ecx,12
        jae     .unsupported
        mov     eax,0xffffffff
        cmp     rdx,rax
        ja      .unsupported
        mov     [fs_ext_inode+40+rcx*4],edx
        jmp     .ok
.extents:
        mov     r12d,ecx
        mov     r13,rdx
        call    fs_ext_extent_leaf
        test    eax,eax
        jnz     .out
        mov     r14,rdx
        mov     rbx,r8
        mov     ecx,r12d
        mov     rdx,r13
        movzx   r8d,word [rbx+2]
        mov     r9d,r8d
        imul    eax,r8d,12
        lea     rsi,[rbx+rax+12]
.find:
        test    r9d,r9d
        jz      .insert
        cmp     ecx,[rsi-12]
        ja      .left
        sub     rsi,12
        dec     r9d
        jmp     .find
.left:
        mov     eax,[rsi-12]
        movzx   r10d,word [rsi-8]
        cmp     r10d,32768
        jae     .insert
        add     rax,r10
        cmp     rax,rcx
        jne     .insert
        movzx   eax,word [rsi-6]
        shl     rax,32
        mov     r11d,[rsi-4]
        or      rax,r11
        add     rax,r10
        cmp     rax,rdx
        jne     .insert
        inc     word [rsi-8]
        jmp     .ok
.insert:
        cmp     r8w,[rbx+4]
        jae     .full_leaf
        mov     r10,rsi
        sub     r8d,r9d
        lea     rdi,[rsi+12]
        test    r8d,r8d
        jz      .record
        imul    eax,r8d,12
        add     rsi,rax
        add     rdi,rax
.shift:
        sub     rsi,12
        sub     rdi,12
        mov     rax,[rsi]
        mov     [rdi],rax
        mov     eax,[rsi+8]
        mov     [rdi+8],eax
        dec     r8d
        jnz     .shift
.record:
        mov     [r10],ecx
        mov     word [r10+4],1
        mov     [r10+8],edx
        shr     rdx,32
        mov     [r10+6],dx
        inc     word [rbx+2]
.ok:
        mov     rdx,r14
        xor     eax,eax
        jmp     .out
.full_leaf:
        mov     eax,FS_ENOMEM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

fs_ext_account_inode_block:
        mov     eax,[fs_ext_inode+28]
        mov     rcx,[fs_spc]
        test    dword [fs_ext_ro_features],8 ; HUGE_FILE
        jz      .adjust
        movzx   edx,word [fs_ext_inode+116]
        shl     rdx,32
        or      rax,rdx
        test    dword [fs_ext_inode+32],0x40000
        jz      .adjust
        mov     ecx,1
.adjust:
        movsxd  r8,r8d
        imul    rcx,r8
        add     rax,rcx
        mov     rdx,rax
        shr     rdx,32
        jz      .save
        cmp     edx,0xffff
        ja      .large
        test    dword [fs_ext_ro_features],8
        jz      .large
.save:
        mov     [fs_ext_inode+28],eax
        test    dword [fs_ext_ro_features],8
        jz      .ok
        mov     [fs_ext_inode+116],dx
.ok:
        xor     eax,eax
        ret
.large:
        mov     eax,FS_EOVERFLOW
        ret

; EDX superblock state. Recompute its checksum before writing it.
fs_ext_store_super:
        sub     rsp,40
        mov     [fs_ext_super_buf+0x3a],dx
        mov     r8d,512
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .store
        mov     eax,-1
        lea     rdx,[fs_ext_super_buf]
        mov     ecx,1020
        call    fs_ext_crc32c
        mov     [fs_ext_super_buf+1020],eax
        mov     r8d,1024
.store:
        mov     ecx,1024
        lea     rdx,[fs_ext_super_buf]
        call    fs_ext_store_bytes
        add     rsp,40
        ret

; RCX byte offset from filesystem start, RDX scratch bytes, R8 length.
fs_ext_store_bytes:
        mov     r10,[fs_ext_base]
; R10 physical volume base. EAX status, RDX successfully written bytes.
fs_volume_store_bytes:
        fs_enter
        sub     rsp,16
        mov     [rsp+32],r10
        mov     [rsp+40],rcx
        test    r8,r8
        jz      .empty
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
.next:
        mov     rbx,r12
        shr     rbx,FS_SECTOR_SHIFT
        cmp     rbx,[fs_total]
        jae     .error
        add     rbx,[rsp+32]
        mov     ebp,r12d
        and     ebp,FS_SECTOR_SIZE-1
        mov     r15d,FS_SECTOR_SIZE
        sub     r15d,ebp
        cmp     r15,r14
        cmova   r15,r14
        cmp     r15d,FS_SECTOR_SIZE
        je      .copy
        mov     rcx,rbx
        lea     rdx,[fs_write_sector]
        mov     r8d,1
        call    blk_read
        test    eax,eax
        jnz     .error
.copy:
        mov     rsi,r13
        lea     rdi,[fs_write_sector+rbp]
        mov     rcx,r15
        rep     movsb
        mov     rcx,rbx
        call    fs_ext_write_sector
        test    eax,eax
        jnz     .out
        add     r12,r15
        add     r13,r15
        sub     r14,r15
        jnz     .next
        jmp     .out
.empty:
        xor     eax,eax
        mov     r12,[rsp+40]
        jmp     .out
.error:
        mov     eax,FS_EIO
.out:
        mov     rdx,r12
        sub     rdx,[rsp+40]
        add     rsp,16
        fs_leave
        ret

; RCX byte offset, RDX payload, R8 length. Fill holes using initialized
; blocks. Each successful block publishes its own visible file length.
fs_ext_write_new_range:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        xor     r15d,r15d
.next:
        mov     rax,r12
        mov     ebx,[fs_ext_block_size]
        xor     edx,edx
        div     rbx
        sub     rbx,rdx
        cmp     rbx,r14
        cmova   rbx,r14
        mov     [rsp+32],eax
        mov     [rsp+36],edx
        mov     rcx,rax
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .mapped
        lea     rax,[fs_ext_allocate_data]
        lea     rcx,[fs_ext_convert_unwritten]
        test    r9d,r9d
        cmovnz  rax,rcx
        mov     ecx,[rsp+32]
        mov     r8d,[rsp+36]
        mov     rdx,r13
        mov     r9,rbx
        lea     r10,[r12+rbx]
        call    rax
        add     r15,rdx
        test    eax,eax
        jnz     .out
        jmp     .advance
.mapped:
        mov     rcx,r12
        mov     rdx,r13
        mov     r8,rbx
        call    fs_ext_write_mapped
        test    eax,eax
        jnz     .visible
        lea     rcx,[r12+rbx]
        cmp     rcx,[fs_ext_size]
        jbe     .committed
        call    fs_ext_publish_length
        test    eax,eax
        jz      .committed
        mov     rdx,rbx
.visible:
        mov     rcx,[fs_ext_size]
        sub     rcx,r12
        jbe     .out
        cmp     rdx,rcx
        cmova   rdx,rcx
        add     r15,rdx
        jmp     .out
.committed:
        add     r15,rbx
.advance:
        add     r12,rbx
        add     r13,rbx
        sub     r14,rbx
        jnz     .next
        xor     eax,eax
        jmp     .out
.out:
        mov     rdx,r15
        fs_leave
        ret
