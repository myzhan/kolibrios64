; Native EXT volumes. Disk addresses below are relative to the
; filesystem, including the group descriptors and extent tree blocks.
EXT_ROOT_INODE = 2
EXT_SUPER_SECTOR = 2
EXT_INCOMPAT_RECOVER = 0x4
EXT_INCOMPAT_64BIT = 0x80
EXT_INCOMPAT_CSUM_SEED = 0x2000
EXT_INCOMPAT_LARGEDIR = 0x4000
EXT_RO_GDT_CSUM = 0x10
EXT_RO_METADATA_CSUM = 0x400
EXT_RO_READONLY = 0x1000
EXT_COMPAT_HAS_JOURNAL = 0x4
EXT_COMPAT_DIR_INDEX = 0x20
EXT_STATE_CLEAN = 1
EXT_INODE_COMPRESSION = 0x4
EXT_INODE_IMMUTABLE = 0x10
EXT_INODE_APPEND = 0x20
EXT_INODE_JOURNAL_DATA = 0x4000
EXT_INODE_INDEX = 0x1000
EXT_INODE_EXTENTS = 0x80000
EXT_MODE_MASK = 0xf000
EXT_MODE_DIR = 0x4000
EXT_MODE_FILE = 0x8000
EXT_MODE_LINK = 0xa000
EXT_LINK_LIMIT = 40
EXT_LINK_INLINE = 60

; RCX first LBA, RDX partition sectors, R8 sector reader.
; EAX = 1 for a supported superblock. Only mount publishes its geometry.
fs_ext_probe:
        xor     r9d,r9d
        jmp     fs_ext_super

fs_mount_at:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        call    fs_fat32_mount_at
        test    eax,eax
        jz      .out
        cmp     eax,FS_ENOTREADY
        je      .out
        mov     rcx,r12
        mov     rdx,r13
        call    fs_exfat_mount
        test    eax,eax
        jz      .out
        mov     rcx,r12
        mov     rdx,r13
        call    fs_ntfs_mount
        test    eax,eax
        jz      .out
        mov     rcx,r12
        mov     rdx,r13
        call    fs_ext_mount
        test    eax,eax
        jz      .out
        mov     rcx,r12
        mov     rdx,r13
        call    fs_xfs_mount
.out:
        fs_leave
        ret

fs_ext_mount:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        xor     r14d,r14d
        movzx   r15d,byte [fs_write_failed]
        mov     dword [fs_ext_dir_inode],0
        lea     rdi,[fs_ready]
        xor     eax,eax
        mov     ecx,FS_VOLUME_GEOMETRY/8
        rep     stosq
.read_super:
        mov     rcx,r12
        mov     rdx,r13
        lea     r8,[blk_read]
        mov     r9d,1
        call    fs_ext_super
        test    eax,eax
        jz      .invalid
        test    dword [fs_ext_features],EXT_INCOMPAT_RECOVER
        jz      .root
        test    r14d,r14d
        jnz     .invalid
        inc     r14d
        call    fs_jbd_recover
        test    eax,eax
        jnz     .invalid
        jmp     .read_super
.root:
        mov     ecx,EXT_ROOT_INODE
        call    fs_ext_inode_read
        test    eax,eax
        jnz     .invalid
        mov     ax,[fs_ext_inode]
        and     ax,EXT_MODE_MASK
        cmp     ax,EXT_MODE_DIR
        jne     .invalid
        mov     qword [fs_ready],1
        xor     eax,eax
        jmp     .out
.invalid:
        mov     dword [fs_ext_inodes],0
        mov     eax,FS_EIO
.out:
        ; Mount recovery must not mark the previously selected volume.
        mov     byte [fs_write_failed],r15b
        fs_leave
        ret

fs_ext_super:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14d,r9d
        cmp     rdx,EXT_SUPER_SECTOR+1
        jbe     .invalid
        add     rcx,EXT_SUPER_SECTOR
        lea     rdx,[fs_ext_super_buf]
        mov     rax,r8
        mov     r8d,2
        call    rax
        test    eax,eax
        jnz     .invalid
        lea     rbx,[fs_ext_super_buf]
        cmp     word [rbx+0x38],0xef53
        jne     .invalid
        cmp     dword [rbx+0x4c],1
        ja      .invalid
        mov     ecx,[rbx+0x18]
        cmp     ecx,2
        ja      .invalid
        cmp     ecx,[rbx+0x1c]
        jne     .invalid
        mov     ebp,1024
        shl     ebp,cl
        xor     edx,edx
        cmp     ecx,1
        setb    dl
        cmp     edx,[rbx+0x14]
        jne     .invalid
        mov     r15d,[rbx+0x60]
        ; FILETYPE, EXTENTS, 64BIT, FLEX_BG and CSUM_SEED.
        test    r15d,not (0x2 or 0x40 or EXT_INCOMPAT_RECOVER or EXT_INCOMPAT_64BIT or 0x200 or EXT_INCOMPAT_CSUM_SEED or EXT_INCOMPAT_LARGEDIR)
        jnz     .invalid
        test    r15d,EXT_INCOMPAT_RECOVER
        jz      .features
        test    dword [rbx+0x5c],EXT_COMPAT_HAS_JOURNAL
        jz      .invalid
.features:
        ; Reject BIGALLOC, VERITY and orphan-file cleanup. The other
        ; accepted flags affect allocation or optional metadata checks.
        test    dword [rbx+0x64],not (0x1 or 0x2 or 0x4 or 0x8 or EXT_RO_GDT_CSUM or 0x20 or 0x40 or 0x100 or EXT_RO_METADATA_CSUM or EXT_RO_READONLY)
        jnz     .invalid
        test    dword [rbx+0x64],EXT_RO_METADATA_CSUM
        jz      .block_count
        cmp     byte [rbx+0x175],1       ; CRC32C
        jne     .invalid
        cmp     dword [rbx+0x48],0       ; Linux inode checksum fields
        jne     .invalid
        mov     eax,-1
        mov     rdx,rbx
        mov     ecx,0x3fc
        call    fs_ext_crc32c
        cmp     eax,[rbx+0x3fc]
        jne     .invalid
.block_count:
        mov     eax,[rbx+4]
        mov     esi,32
        test    r15d,EXT_INCOMPAT_64BIT
        jz      .counts
        mov     edx,[rbx+0x150]
        shl     rdx,32
        or      rax,rdx
        movzx   esi,word [rbx+0xfe]
        cmp     esi,64
        jb      .invalid
        cmp     esi,ebp
        ja      .invalid
        lea     edx,[rsi-1]
        test    esi,edx
        jnz     .invalid
.counts:
        mov     rdx,rax
        shr     rdx,48
        jnz     .invalid
        cmp     rax,4
        jb      .invalid
        mov     rdi,rax
        mov     ecx,[rbx+0x18]
        inc     ecx
        shr     r13,cl
        cmp     rax,r13
        ja      .invalid
        lea     edx,[rbp*8]
        mov     eax,[rbx+0x20]
        dec     eax
        cmp     eax,edx
        jae     .invalid
        mov     eax,[rbx+0x28]
        dec     eax
        cmp     eax,edx
        jae     .invalid
        cmp     dword [rbx],EXT_ROOT_INODE
        jb      .invalid
        mov     eax,128
        cmp     dword [rbx+0x4c],0
        je      .inode_size
        movzx   eax,word [rbx+0x58]
.inode_size:
        cmp     eax,128
        jb      .invalid
        cmp     eax,ebp
        ja      .invalid
        lea     edx,[rax-1]
        test    eax,edx
        jnz     .invalid
        test    r14d,r14d
        jz      .supported
        mov     [fs_ext_base],r12
        mov     [fs_ext_blocks],rdi
        shl     rdi,cl
        mov     [fs_total],rdi
        mov     [fs_ext_inode_size],eax
        mov     [fs_ext_block_size],ebp
        mov     edx,ebp
        shr     edx,FS_SECTOR_SHIFT
        mov     [fs_spc],rdx
        mov     [fs_ext_desc_size],esi
        mov     eax,[rbx+0x14]
        inc     eax
        mov     [fs_ext_desc_block],eax
        mov     eax,[rbx+0x28]
        mov     [fs_ext_inodes_group],eax
        mov     eax,[rbx]
        mov     [fs_ext_inodes],eax
        mov     [fs_ext_features],r15d
        mov     eax,[rbx+0x64]
        mov     [fs_ext_ro_features],eax
        lea     rdx,[rbx+0x68]          ; UUID seeds checksums unless overridden
        mov     ecx,16
        test    eax,EXT_RO_METADATA_CSUM
        jz      .legacy_seed
        mov     eax,[rbx+0x270]
        test    r15d,EXT_INCOMPAT_CSUM_SEED
        jnz     .publish_seed
        mov     eax,-1
        call    fs_ext_crc32c
        jmp     .publish_seed
.legacy_seed:
        test    eax,EXT_RO_GDT_CSUM
        jz      .publish
        mov     eax,0xffff
        call    fs_ext_crc16
.publish_seed:
        mov     [fs_ext_csum_seed],eax
.publish:
        cmp     word [rbx+0x3a],EXT_STATE_CLEAN
        jne     .ready
        test    dword [rbx+0x5c],EXT_COMPAT_HAS_JOURNAL
        jnz     .ready
        test    dword [fs_ext_ro_features],EXT_RO_READONLY
        jnz     .ready
        cmp     dword [rbx+0xe8],0      ; pending orphan list
        jne     .ready
        mov     dword [fs_ext_can_overwrite],1
.ready:
        mov     dword [fs_iso_blocks],0
        mov     qword [fs_sec_valid],0
.supported:
        mov     eax,1
        jmp     .out
.invalid:
        xor     eax,eax
.out:
        fs_leave
        ret

; Copy a byte range to RDX, rejecting ranges beyond the filesystem.
; RCX offset, R8 count; metadata and file data share the sector cache.
fs_ext_bytes_read:
        mov     r10,[fs_ext_base]
fs_volume_bytes_read:
        fs_enter
        mov     r14,r10
        mov     r12,rcx
        mov     rdi,rdx
        mov     r13,r8
        mov     rax,rcx
        add     rax,r8
        jc      .invalid
        dec     rax
        shr     rax,FS_SECTOR_SHIFT
        cmp     rax,[fs_total]
        jae     .invalid
.next:
        mov     rcx,r12
        shr     rcx,FS_SECTOR_SHIFT
        add     rcx,r14
        call    fs_sec_read
        test    eax,eax
        jnz     .out
        mov     ebx,r12d
        and     ebx,FS_SECTOR_SIZE-1
        lea     rsi,[fs_sec_cache+rbx]
        mov     ecx,FS_SECTOR_SIZE
        sub     ecx,ebx
        cmp     rcx,r13
        cmova   rcx,r13
        add     r12,rcx
        sub     r13,rcx
        rep     movsb
        test    r13,r13
        jnz     .next
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX inode number. Verify the group and inode before using either.
fs_ext_inode_read:
        fs_enter
        test    ecx,ecx
        jz      .invalid
        cmp     ecx,[fs_ext_inodes]
        ja      .invalid
        mov     r12d,ecx
        lea     eax,[rcx-1]
        xor     edx,edx
        div     dword [fs_ext_inodes_group]
        mov     r13d,eax
        mov     ebx,edx
        mov     ecx,[fs_ext_desc_size]
        imul    rcx,rax
        mov     eax,[fs_ext_desc_block]
        mov     edx,[fs_ext_block_size]
        imul    rax,rdx
        add     rcx,rax
        lea     rdx,[fs_ext_desc]
        mov     r8d,[fs_ext_desc_size]
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM or EXT_RO_GDT_CSUM
        jz      .inode_table
        mov     ecx,r13d
        call    fs_ext_group_csum
        test    eax,eax
        jnz     .out
.inode_table:
        mov     ecx,[fs_ext_desc+8]
        test    dword [fs_ext_features],EXT_INCOMPAT_64BIT
        jz      .table
        mov     eax,[fs_ext_desc+40]
        shl     rax,32
        or      rcx,rax
.table:
        test    rcx,rcx
        jz      .invalid
        cmp     rcx,[fs_ext_blocks]
        jae     .invalid
        mov     eax,[fs_ext_block_size]
        imul    rcx,rax
        mov     eax,[fs_ext_inode_size]
        imul    rbx,rax
        add     rcx,rbx
        mov     [fs_ext_inode_location],rcx
        lea     rdx,[fs_ext_inode]
        mov     r8d,128
        mov     r9d,160
        cmp     eax,128
        cmova   r8d,r9d
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        cmovnz  r8d,eax
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .out
        mov     ecx,r12d
        call    fs_ext_inode_csum
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX logical block. RDX physical block, zero for a hole. On a hole,
; R8 is the next candidate block and R9D marks an allocated, unwritten run.
fs_ext_map_block:
        xor     edx,edx
        jmp     fs_ext_map_block_mode

; RCX logical block. Return a validated leaf in R8 and its byte location
; in RDX (zero for the inode root). Retain the path for splitting or rekeying.
fs_ext_extent_leaf:
        mov     edx,1
fs_ext_map_block_mode:
        fs_enter
        sub     rsp,16
        mov     [rsp+32],edx
        mov     r12,rcx
        mov     r15,rcx
        test    dword [fs_ext_inode+32],EXT_INODE_EXTENTS
        jnz     .extents
        cmp     r12,12
        jae     .indirect
        mov     edx,[fs_ext_inode+40+r12*4]
        jmp     .check
.indirect:
        call    fs_ext_indirect_path
        test    eax,eax
        jnz     .out
        mov     r12,r10
        mov     r14,r8
        mov     ebx,r9d
        dec     ebx
        mov     edx,[rdx]
        mov     r13d,[fs_ext_block_size]
        shr     r13d,2
.lookup:
        test    rdx,rdx
        jz      .subtree_hole
        cmp     rdx,[fs_ext_blocks]
        jae     .invalid
        imul    rdx,r13
        lea     rcx,[rdx*4]
        mov     rax,r14
        xor     edx,edx
        div     r13
        mov     r14,rax
        mov     rax,r12
        xor     edx,edx
        div     r14
        mov     r12,rdx
        lea     rcx,[rcx+rax*4]
        lea     rdx,[fs_ext_pointer]
        mov     r8d,4
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        mov     edx,[fs_ext_pointer]
        dec     ebx
        jns     .lookup
        jmp     .check

.extents:
        xor     edi,edi                ; external node byte offset, if any
        mov     dword [rsp+36],0       ; first logical block of this subtree
        mov     rbp,0x100000000
        mov     eax,0xffffffff
        cmp     r12,rax
        ja      .invalid
        lea     rsi,[fs_ext_inode+40]
        mov     r13d,60
        movzx   ebx,word [rsi+6]
        cmp     ebx,5
        ja      .invalid
.node:
        mov     rcx,rsi
        mov     edx,r13d
        mov     r8d,ebx
        call    fs_ext_check_extent_node
        test    eax,eax
        jnz     .out
        cmp     dword [rsp+32],0
        je      .search_node
        mov     [fs_ext_extent_nodes+rbx*8],rdi
        cmp     cx,[rsi+4]
        sete    byte [fs_ext_extent_full+rbx]
        test    ebx,ebx
        jz      .edit_leaf
        mov     [rsp+40],rbp
.search_node:
        test    ecx,ecx
        jz      .extent_hole
        imul    eax,ecx,12
        add     rsi,rax
.search:
        mov     eax,[rsi]
        cmp     r12d,eax
        jae     .found
        cmp     rbp,rax
        cmova   rbp,rax
        sub     rsi,12
        dec     ecx
        jnz     .search
        cmp     dword [rsp+32],0
        je      .extent_hole
        ; A new leftmost key follows the first branch down. In edit
        ; mode the upper bound is the second key or the enclosing bound.
        mov     rbp,[rsp+40]
        cmp     word [rsi+2],1
        jbe     .first_child
        mov     eax,[rsi+24]
        cmp     rbp,rax
        cmova   rbp,rax
.first_child:
        add     rsi,12
.found:
        test    ebx,ebx
        jz      .leaf
        cmp     dword [rsp+32],0
        je      .child_pointer
        lea     rax,[fs_ext_inode+40]
        lea     rdx,[fs_ext_tree]
        test    rdi,rdi
        cmovnz  rax,rdx
        mov     rdx,rsi
        sub     rdx,rax
        mov     [fs_ext_extent_slots+rbx*2],dx
.child_pointer:
        movzx   edx,word [rsi+8]
        shl     rdx,32
        mov     eax,[rsi+4]
        or      rdx,rax
        test    rdx,rdx
        jz      .invalid
        cmp     rdx,[fs_ext_blocks]
        jae     .invalid
        mov     eax,[rsi]
        mov     [rsp+36],eax
        mov     r13d,[fs_ext_block_size]
        imul    rdx,r13
        mov     rdi,rdx
        mov     rcx,rdx
        lea     rdx,[fs_ext_tree]
        mov     r8d,r13d
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        lea     rsi,[fs_ext_tree]
        dec     ebx
        jmp     .node
.leaf:
        mov     eax,r12d
        sub     eax,[rsi]
        movzx   ecx,word [rsi+4]
        cmp     ecx,32768
        ja      .unwritten
        cmp     eax,ecx
        jae     .extent_hole
        movzx   edx,word [rsi+6]
        shl     rdx,32
        mov     ecx,[rsi+8]
        or      rdx,rcx
        jz      .invalid
        add     rdx,rax
.check:
        cmp     rdx,[fs_ext_blocks]
        jae     .invalid
        lea     r8,[r15+1]
        xor     r9d,r9d
        xor     eax,eax
        jmp     .out
.unwritten:
        sub     ecx,32768
        cmp     eax,ecx
        jae     .extent_hole
        mov     eax,[rsi]
        add     rax,rcx
        cmp     rbp,rax
        cmova   rbp,rax
        mov     r9d,1
        jmp     .extent_span
.extent_hole:
        cmp     dword [rsp+32],0
        jne     .edit_unsupported
        xor     r9d,r9d
.extent_span:
        lea     r8,[r15+1]
        cmp     rbp,r8
        cmova   r8,rbp
        jmp     .hole
.subtree_hole:
        lea     r8,[r15+r14]
        sub     r8,r12
        xor     r9d,r9d
.hole:
        xor     edx,edx
        xor     eax,eax
        jmp     .out
.edit_leaf:
        mov     eax,[rsp+36]
        mov     [fs_ext_extent_key],eax
        mov     rcx,rsi
        mov     rdx,rdi
        mov     r8d,[rsp+36]
        mov     r9,rbp
        call    fs_ext_validate_extent_leaf
        jmp     .out
.edit_unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,16
        fs_leave
        ret

; RCX extent leaf, RDX byte location, R8D lower and R9 upper logical
; bound. Check all records before changing a leaf. Return R8 leaf and RDX
; location on success, preserving index keys and excluding overlapping runs.
fs_ext_validate_extent_leaf:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     r13,r8
        mov     r14,r9
        movzx   r15d,word [rbx+2]
        test    rdx,rdx
        jz      .entries
        test    r15d,r15d
        jz      .invalid
        cmp     [rbx+12],r13d
        jne     .invalid
.entries:
        lea     rsi,[rbx+12]
        mov     ecx,r15d
        test    ecx,ecx
        jz      .valid
.next:
        mov     eax,[rsi]
        cmp     rax,r13
        jb      .invalid
        movzx   edx,word [rsi+4]
        test    edx,edx
        jz      .invalid
        cmp     edx,32768
        jbe     .length
        sub     edx,32768
.length:
        lea     r13,[rax+rdx]
        cmp     r13,r14
        ja      .invalid
        movzx   eax,word [rsi+6]
        shl     rax,32
        mov     r8d,[rsi+8]
        or      rax,r8
        jz      .invalid
        add     rax,rdx
        cmp     rax,[fs_ext_blocks]
        ja      .invalid
        add     rsi,12
        dec     ecx
        jnz     .next
.valid:
        mov     rdx,r12
        mov     r8,rbx
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX logical block >= 12. Return the inode root pointer in RDX,
; maximum span in R8, table depth in R9D and root-relative index in R10.
fs_ext_indirect_path:
        lea     r10,[rcx-12]
        lea     rdx,[fs_ext_inode+88]
        mov     r11d,[fs_ext_block_size]
        shr     r11d,2
        mov     r8,r11
        mov     r9d,1
.level:
        cmp     r10,r8
        jb      .found
        sub     r10,r8
        imul    r8,r11
        add     rdx,4
        inc     r9d
        cmp     r9d,3
        jbe     .level
        mov     eax,FS_EIO
        ret
.found:
        xor     eax,eax
        ret

; RCX inode, RDX destination, R8 bytes, R9 offset.
fs_ext_read_data:
        fs_enter
        mov     rdi,rdx
        mov     r12,r8
        mov     r13,r9
        test    r12,r12
        jz      .ok
        call    fs_ext_inode_read
        test    eax,eax
        jnz     .out
        mov     r14d,[fs_ext_block_size]
.next:
        mov     rax,r13
        xor     edx,edx
        div     r14
        mov     rbx,rdx
        mov     rcx,rax
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        mov     r15,r14
        sub     r15,rbx
        cmp     r15,r12
        cmova   r15,r12
        test    rdx,rdx
        jz      .zero
        imul    rdx,r14
        lea     rcx,[rdx+rbx]
        mov     rdx,rdi
        mov     r8,r15
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        add     rdi,r15
        jmp     .advance
.zero:
        xor     eax,eax
        mov     rcx,r15
        rep     stosb
.advance:
        add     r13,r15
        sub     r12,r15
        jnz     .next
.ok:
        xor     eax,eax
.out:
        fs_leave
        ret

; Translate a portable object into the common stat/open scratch record.
; Keep the full inode number and 64-bit file size for the native ABI.
fs_ext_object:
        fs_enter
        mov     ebx,ecx
        call    fs_ext_inode_read
        test    eax,eax
        jnz     .out
        movzx   edx,word [fs_ext_inode]
        and     edx,EXT_MODE_MASK
        mov     eax,FS_ENOTSUP
        cmp     edx,EXT_MODE_DIR
        je      .type
        cmp     edx,EXT_MODE_FILE
        je      .type
        cmp     edx,EXT_MODE_LINK
        jne     .out
.type:
        lea     rdi,[fs_ent_buf]
        xor     eax,eax
        mov     ecx,FS_ENTRY_SIZE/8
        rep     stosq
        mov     eax,[fs_ext_inode+4]
        mov     byte [fs_ent_buf+11],FS_ATTR_READ_ONLY
        cmp     edx,EXT_MODE_LINK
        je      .link
        cmp     edx,EXT_MODE_DIR
        jne     .size_high
        or      byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        mov     ecx,[fs_ext_block_size]
        dec     ecx
        test    eax,ecx
        jnz     .invalid_object
        test    dword [fs_ext_features],EXT_INCOMPAT_LARGEDIR
        jnz     .size_high
        jmp     .size
.link:
        or      byte [fs_ent_buf+11],FS_ATTR_SYMLINK
        jmp     .size
.size_high:
        mov     edx,[fs_ext_inode+108]
        shl     rdx,32
        or      rax,rdx
.size:
        mov     [fs_ext_size],rax
        mov     [fs_ent_buf+28],eax
        mov     [fs_ent_buf+26],bx
        shr     ebx,16
        mov     [fs_ent_buf+20],bx
        mov     qword [fs_entry_lba],0
        mov     qword [fs_entry_offset],0
        xor     eax,eax
        jmp     .out
.invalid_object:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX directory inode, RDX size, R8 byte cursor. Returns next cursor in
; R8, child inode in EDX (zero at EOF), and name/length in scratch.
fs_ext_next:
        fs_enter
        mov     r12d,ecx
        mov     r13,rdx
        mov     r14,r8
        mov     r15d,[fs_ext_block_size]
.next:
        cmp     r14,r13
        jae     .eof
        mov     rax,r14
        xor     edx,edx
        div     r15
        mov     rbx,rdx
        mov     rbp,rax
        cmp     r12d,[fs_ext_dir_inode]
        jne     .fetch
        cmp     rbp,[fs_ext_dir_index]
        je      .record
.fetch:
        mov     dword [fs_ext_dir_inode],0
        mov     ecx,r12d
        lea     rdx,[fs_ext_dir_data]
        mov     r8,r15
        mov     r9,rbp
        imul    r9,r15
        call    fs_ext_read_data
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .verified
        mov     rcx,rbp
        call    fs_ext_directory_csum
        test    eax,eax
        jnz     .out
.verified:
        mov     [fs_ext_dir_inode],r12d
        mov     [fs_ext_dir_index],rbp
.record:
        lea     rsi,[fs_ext_dir_data+rbx]
        mov     rax,r15
        sub     rax,rbx
        cmp     rax,8
        jb      .invalid
        movzx   ecx,word [rsi+4]
        cmp     ecx,8
        jb      .invalid
        test    ecx,3
        jnz     .invalid
        cmp     rcx,rax
        ja      .invalid
        mov     r9,r14                ; record start for namespace updates
        add     r14,rcx
        cmp     r14,r13
        ja      .invalid
        mov     edx,[rsi]
        test    edx,edx
        jz      .next                  ; unused, checksum tail or htree index
        movzx   eax,byte [rsi+6]
        test    eax,eax
        jz      .invalid
        sub     ecx,8
        cmp     eax,ecx
        ja      .invalid
        mov     [fs_ext_name_size],eax
        mov     ecx,eax
        add     rsi,8
        lea     rdi,[fs_ext_name]
.name:
        lodsb
        test    al,al
        jz      .invalid
        cmp     al,'/'
        je      .invalid
        stosb
        dec     ecx
        jnz     .name
        mov     byte [rdi],0
        jmp     .ok
.eof:
        xor     edx,edx
.ok:
        mov     r8,r14
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; Look up byte-exact, case-sensitive UTF-8 path components. The internal
; entry point accepts the containing directory of a relative link.
fs_ext_resolve:
        mov     edx,EXT_ROOT_INODE
fs_ext_resolve_at:
        xor     r8d,r8d
        jmp     fs_ext_resolve_path
fs_ext_resolve_nofollow:
        mov     edx,EXT_ROOT_INODE
        mov     r8d,1
fs_ext_resolve_path:
        fs_enter
        mov     r12,rcx
        mov     ebx,edx
        mov     dword [rsp+32],EXT_LINK_LIMIT
        mov     [rsp+36],r8d
        xor     eax,eax
.length:
        cmp     byte [r12+rax],0
        je      .start_at_directory
        inc     eax
        cmp     eax,FS_PATH_MAX
        jb      .length
        jmp     .invalid
.start_at_directory:
        cmp     byte [r12],'/'
        jne     .read_directory
        mov     ebx,EXT_ROOT_INODE
.read_directory:
        mov     ecx,ebx
        call    fs_ext_object
        test    eax,eax
        jnz     .out
.component:
        cmp     byte [r12],0
        je      .out
        cmp     byte [r12],'/'
        jne     .start
        inc     r12
        jmp     .component
.start:
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jz      .denied
        mov     r13,r12
        mov     r14,[fs_ext_size]
        xor     r15d,r15d
.end_component:
        mov     al,[r12]
        test    al,al
        jz      .lookup
        cmp     al,'/'
        je      .lookup
        inc     r12
        inc     r15d
        cmp     r15d,255
        jbe     .end_component
        jmp     .invalid
.lookup:
        xor     r8d,r8d
.next:
        mov     ecx,ebx
        mov     rdx,r14
        call    fs_ext_next
        test    eax,eax
        jnz     .out
        test    edx,edx
        jz      .missing
        cmp     r15d,[fs_ext_name_size]
        jne     .next
        mov     rsi,r13
        lea     rdi,[fs_ext_name]
        mov     ecx,r15d
        repe    cmpsb
        jne     .next
        mov     ebp,edx
        mov     ecx,edx
        call    fs_ext_object
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_SYMLINK
        jnz     .link
        mov     ebx,ebp
        cmp     byte [r12],'/'
        jne     .component
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jnz     .component
        jmp     .denied
.link:
        cmp     byte [r12],0
        jne     .follow
        cmp     dword [rsp+36],0
        jne     .out
.follow:
        sub     dword [rsp+32],1
        jc      .loop
        mov     ecx,ebp
        mov     rdx,r12
        call    fs_ext_expand_link
        test    eax,eax
        jnz     .out
        mov     r12,rdx
        jmp     .start_at_directory
.loop:
        mov     eax,FS_ELOOP
        jmp     .out
.missing:
        mov     eax,FS_ENOENT
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
.out:
        fs_leave
        ret

; RCX local path, RDX FS_PATH_MAX bytes of kernel scratch.
; Return the final link target and its length without following the link.
fs_read_link:
        fs_enter
        mov     r12,rdx
        cmp     dword [fs_ext_inodes],0
        je      .unsupported
        call    fs_ext_resolve_nofollow
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_SYMLINK
        jz      .not_link
        movzx   ecx,word [fs_ent_buf+20]
        shl     ecx,16
        mov     cx,[fs_ent_buf+26]
        mov     rdx,r12
        call    fs_ext_load_link
        jmp     .out
.not_link:
        mov     eax,FS_EINVAL
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; ECX link inode, RDX output buffer. The inode has been loaded and verified.
; Return EAX status and EDX length. The target stored on disk omits its NUL.
fs_ext_load_link:
        fs_enter
        mov     r12,rdx
        mov     ebx,[fs_ext_inode+4]
        test    ebx,ebx
        jz      .bad
        cmp     ebx,FS_PATH_MAX
        jae     .long
        cmp     ebx,EXT_LINK_INLINE
        ja      .from_blocks
        test    dword [fs_ext_inode+32],EXT_INODE_EXTENTS
        jnz     .from_blocks
        movzx   eax,word [fs_ext_inode+116] ; i_blocks_high
        test    eax,eax
        jnz     .from_blocks
        xor     eax,eax
        cmp     dword [fs_ext_inode+104],0  ; external xattr block
        jne     .xattr
        cmp     word [fs_ext_inode+118],0
        je      .allocated
.xattr:
        mov     eax,[fs_spc]
        test    dword [fs_ext_inode+32],0x40000
        jz      .allocated
        mov     eax,1                     ; HUGE_FILE stores filesystem blocks
.allocated:
        cmp     [fs_ext_inode+28],eax
        jne     .from_blocks
        lea     rsi,[fs_ext_inode+40]
        mov     rdi,r12
        mov     ecx,ebx
        rep     movsb
        jmp     .validate
.from_blocks:
        mov     rdx,r12
        mov     r8d,ebx
        xor     r9d,r9d
        call    fs_ext_read_data
        test    eax,eax
        jnz     .out
.validate:
        mov     rdi,r12
        mov     ecx,ebx
        xor     eax,eax
        repne   scasb
        je      .bad
        mov     edx,ebx
        jmp     .out
.long:
        mov     eax,FS_EOVERFLOW
        jmp     .out
.bad:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX link inode, RDX remaining pathname including its leading slash.
; Return the terminated target and suffix in RDX.
fs_ext_expand_link:
        fs_enter
        mov     r13,rdx
        lea     r12,[fs_ext_link_path]
        lea     rax,[r12+FS_PATH_MAX]
        cmp     r13,r12
        jb      .load
        cmp     r13,rax
        cmovb   r12,rax
.load:
        mov     rdx,r12
        call    fs_ext_load_link
        test    eax,eax
        jnz     .out
        lea     rdi,[r12+rdx]
        mov     rsi,r13
        mov     ecx,FS_PATH_MAX
        sub     ecx,edx
.suffix:
        lodsb
        stosb
        test    al,al
        jz      .done
        loop    .suffix
        mov     eax,FS_EOVERFLOW
        jmp     .out
.done:
        mov     rdx,r12
        xor     eax,eax
.out:
        fs_leave
        ret

; Return ZF for the two self/parent directory entries.
fs_ext_dot_entry:
        cmp     byte [fs_ext_name],'.'
        jne     .out
        cmp     byte [fs_ext_name+1],0
        je      .out
        cmp     word [fs_ext_name+1],'.'
.out:
        ret

; EDX = containing directory. Follow the named link while preserving
; the name and its byte length in directory scratch.
fs_ext_follow_entry:
        fs_enter
        mov     ebx,[fs_ext_name_size]
        lea     ecx,[rbx+1]
        lea     rsi,[fs_ext_name]
        lea     rdi,[fs_ext_saved_name]
        rep     movsb
        lea     rcx,[fs_ext_saved_name]
        call    fs_ext_resolve_at
        mov     [fs_ext_name_size],ebx
        lea     ecx,[rbx+1]
        lea     rsi,[fs_ext_saved_name]
        lea     rdi,[fs_ext_name]
        rep     movsb
        fs_leave
        ret

; RBX directory descriptor, RDX output, R8 capacity, R9 record size.
fs_ext_readdir:
        fs_enter
        sub     rsp,16
        mov     r13,rbx
        mov     rbp,rdx
        mov     r14,r8
        mov     r15,r9
        xor     r12d,r12d
        mov     r8,[r13+FS_FD_POS]
        mov     [rsp+40],r8
.next:
        mov     rax,r14
        sub     rax,r12
        cmp     rax,r15
        jb      .done
        mov     rcx,[r13+FS_FD_CLUSTER]
        mov     rdx,[r13+FS_FD_SIZE_OFF]
        mov     r8,[rsp+40]
        call    fs_ext_next
        test    eax,eax
        jnz     .out
        mov     [rsp+40],r8
        test    edx,edx
        jz      .done
        call    fs_ext_dot_entry
        je      .next
        mov     ecx,edx
        call    fs_ext_object
        cmp     eax,FS_ENOTSUP
        je      .next
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_SYMLINK
        jz      .record
        mov     edx,[r13+FS_FD_CLUSTER]
        call    fs_ext_follow_entry
        test    eax,eax
        jz      .link_record
        mov     qword [fs_ext_size],0
        mov     byte [fs_ent_buf+11],FS_ATTR_READ_ONLY or FS_ATTR_SYMLINK
        ; A failed link traversal may have left another inode in the buffer.
        mov     byte [fs_ent_buf+13],0
        mov     dword [fs_ent_buf+14],0
        mov     word [fs_ent_buf+18],0
        mov     dword [fs_ent_buf+22],0
        jmp     .render
.link_record:
        or      byte [fs_ent_buf+11],FS_ATTR_SYMLINK
.record:
        call    fs_ext_inode_times
.render:
        mov     ecx,r15d
        shr     ecx,3
        mov     rdi,rbp
        xor     eax,eax
        rep     stosq
        movzx   eax,byte [fs_ent_buf+11]
        mov     [rbp],eax
        mov     rax,[fs_ext_size]
        mov     [rbp+8],rax
        lea     rcx,[fs_ext_name]
        mov     edx,[fs_ext_name_size]
        call    fs_norm_comp
        test    eax,eax
        jnz     .long
        lea     rsi,[fs_name_buf]
        lea     rdi,[rbp+16]
        mov     ecx,11
        rep     movsb
.long:
        cmp     r15d,FS_DIRENT_SIZE
        je      .emit
        mov     eax,[fs_ent_buf+22]
        mov     [rbp+UTF8_DIRENT_MODIFIED],eax
        mov     ecx,[fs_ext_name_size]
        fs_dirent_times rbp, fs_ent_buf, r15d
        sub     eax,UTF8_DIRENT_NAME
        cmp     ecx,eax
        jae     .emit
        lea     rsi,[fs_ext_name]
        lea     rdi,[rbp+UTF8_DIRENT_NAME]
        rep     movsb
.emit:
        add     rbp,r15
        add     r12,r15
        jmp     .next
.done:
        mov     rax,[rsp+40]
        mov     [r13+FS_FD_POS],rax
        mov     edx,r12d
        xor     eax,eax
.out:
        add     rsp,16
        fs_leave
        ret

; Copy regular file data to a staged FAT32 chain. The caller publishes
; the chain only after every read and append has succeeded.
FS_RO_COPY_CHUNK = 16384

; RCX stage, RDX source locator, R8 length, R9D source volume.
; R10 is the initialized length for exFAT.
fs_ro_copy_data:
        fs_enter
        mov     rbp,rcx
        mov     rbx,rdx
        mov     [rsp+32],r10
        mov     r12,r8
        mov     r13d,r9d
        mov     r14d,[fs_active_volume]
        xor     r15d,r15d
.next:
        xor     eax,eax
        cmp     r15,r12
        jae     .out
        mov     eax,r13d
        call    fs_select_volume
        mov     rsi,r12
        sub     rsi,r15
        mov     eax,FS_RO_COPY_CHUNK
        cmp     rsi,rax
        cmova   rsi,rax
        mov     rcx,rbx
        lea     rdx,[fs_ro_copy_buffer]
        mov     r8,rsi
        mov     r9,r15
        cmp     dword [fs_xfs_version],0
        jne     .xfs_read
        cmp     dword [fs_ntfs_active],0
        jne     .ntfs_read
        cmp     dword [fs_exfat_active],0
        je      .ext_read
        mov     r10,[rsp+32]
        call    fs_exfat_read_file
        jmp     .result
.ntfs_read:
        call    fs_ntfs_read_file
        jmp     .result
.ext_read:
        call    fs_ext_read_data
        jmp     .result
.xfs_read:
        call    fs_xfs_read_file
.result:
        mov     edi,eax
        mov     eax,r14d
        call    fs_select_volume
        mov     eax,edi
        test    eax,eax
        jnz     .out
        mov     rcx,rbp
        lea     rdx,[fs_ro_copy_buffer]
        mov     r8,rsi
        call    fs_append_write
        test    eax,eax
        jnz     .out
        add     r15,rsi
        jmp     .next
.out:
        fs_leave
        ret

; Populate the timestamp fields of the common stat/readdir entry. Older
; EXT inodes have access and modification times but no birth time.
fs_ext_inode_times:
        fs_enter
        xor     ebx,ebx
        cmp     dword [fs_ext_inode_size],128
        jbe     .modified
        movzx   ebx,word [fs_ext_inode+128]
.modified:
        xor     edx,edx
        cmp     ebx,12
        jb      .mtime
        mov     edx,[fs_ext_inode+136]
.mtime:
        mov     eax,[fs_ext_inode+16]
        call    fs_ext_fat_time
        mov     [fs_ent_buf+22],eax
        xor     edx,edx
        cmp     ebx,16
        jb      .atime
        mov     edx,[fs_ext_inode+140]
.atime:
        mov     eax,[fs_ext_inode+8]
        call    fs_ext_fat_time
        shr     eax,16
        mov     [fs_ent_buf+18],ax
        cmp     ebx,20
        jb      .out
        xor     r12d,r12d
        cmp     ebx,24
        jb      .birth
        mov     r12d,[fs_ext_inode+148]
.birth:
        mov     eax,[fs_ext_inode+144]
        mov     edx,r12d
        call    fs_ext_fat_time
        mov     [fs_ent_buf+14],eax
        test    eax,eax
        jz      .out
        mov     eax,r12d
        shr     eax,2
        xor     edx,edx
        mov     ecx,10000000
        div     ecx
        cmp     eax,99
        ja      .out
        mov     ecx,[fs_ext_inode+144]
        and     ecx,1
        imul    ecx,100
        add     eax,ecx
        mov     [fs_ent_buf+13],al
.out:
        fs_leave
        ret

; EAX signed Unix seconds, EDX EXT extra time (two epoch bits).
; Return the UTC timestamp in the native packed date/time format.
fs_ext_fat_time:
        and     edx,3
        shl     rdx,32
        cdqe
        add     rax,rdx

; RAX signed Unix seconds. Return a UTC packed native date/time.
fs_unix_fat_time:
        fs_enter
        sub     rax,315532800          ; 1980-01-01
        jc      .unknown
        mov     ecx,4039286400         ; duration of 1980 through 2107
        cmp     rax,rcx
        jae     .unknown
        xor     edx,edx
        mov     ecx,86400
        div     rcx
        mov     r12d,eax
        mov     r13d,edx
        mov     edi,1980
.year:
        mov     eax,365
        test    edi,3
        jnz     .days
        cmp     edi,2100
        je      .days
        inc     eax
.days:
        cmp     r12d,eax
        jb      .months
        sub     r12d,eax
        inc     edi
        jmp     .year
.months:
        mov     esi,1
.month:
        call    gregorian_month_days
        cmp     r12d,eax
        jb      .date
        sub     r12d,eax
        inc     esi
        jmp     .month
.date:
        sub     edi,1980
        shl     edi,9
        shl     esi,5
        or      edi,esi
        inc     r12d
        or      edi,r12d
        shl     edi,16
        mov     eax,r13d
        xor     edx,edx
        mov     ecx,60
        div     ecx
        shr     edx,1
        or      edi,edx
        xor     edx,edx
        div     ecx
        shl     eax,11
        shl     edx,5
        or      eax,edx
        or      eax,edi
        jmp     .out
.unknown:
        xor     eax,eax
.out:
        fs_leave
        ret
