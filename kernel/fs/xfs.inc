; Read-only XFS v4/v5. All cached objects are scratch under the FS lock.
XFS_INODE_V2_BYTES = 100
XFS_INODE_V3_BYTES = 176
XFS_DIR_DATA_LIMIT = 1 shl 35
XFS_DIR_INDEX_LIMIT = 2 * XFS_DIR_DATA_LIMIT
XFS_DIR_STATE_LOCAL = 1
XFS_DIR_STATE_EXTENTS = 2
XFS_DIR_STATE_BTREE = 3
XFS_FILE_BLOCK_LIMIT = 1 shl 54
XFS_BMAP_V4_HEADER = 24
XFS_BMAP_V5_HEADER = 72
XFS_INODE_ATIME = 32
XFS_INODE_MTIME = 40
XFS_INODE_CTIME = 48
XFS_INODE_FLAGS2 = 120
XFS_INODE_CRTIME = 144
XFS_INODE_BIGTIME = 8
XFS_NANOSECONDS_PER_SECOND = 1000000000
XFS_BIGTIME_EPOCH_DELTA = 1 shl 31

; RCX partition start, RDX size in sectors, R8 transport callback.
fs_xfs_probe:
        sub     rsp,40
        cmp     rdx,8
        jb      .missing
        mov     rax,r8
        lea     rdx,[fs_xfs_superblock]
        mov     r8d,1
        call    rax
        test    eax,eax
        jnz     .missing
        cmp     dword [fs_xfs_superblock],'XFSB'
        sete    al
        movzx   eax,al
        jmp     .out
.missing:
        xor     eax,eax
.out:
        add     rsp,40
        ret

; RCX scratch buffer, EDX length and R8D offset of little-endian CRC32c.
fs_xfs_checksum:
        fs_enter
        mov     ebx,[rcx+r8]
        lea     r12,[rcx+r8]
        mov     dword [r12],0
        xchg    rdx,rcx
        mov     eax,-1
        call    fs_ext_crc32c
        mov     [r12],ebx
        not     eax
        cmp     eax,ebx
        setne   al
        movzx   eax,al
        neg     eax
        fs_leave
        ret

fs_xfs_mount:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        lea     r8,[blk_read]
        call    fs_xfs_probe
        test    eax,eax
        jz      .invalid
        lea     rbx,[fs_xfs_superblock]
        movzx   eax,word [rbx+100]
        xchg    al,ah
        test    eax,0x4200              ; shared disk and case-insensitive layout
        jnz     .invalid
        and     eax,15
        sub     eax,4
        cmp     eax,1
        ja      .invalid
        lea     r14d,[rax+4]
        cmp     byte [rbx+126],0         ; mkfs in progress
        jne     .invalid
        cmp     qword [rbx+16],0        ; realtime device
        jne     .invalid
        movzx   ecx,byte [rbx+120]
        lea     eax,[rcx-9]
        cmp     eax,7
        ja      .invalid
        mov     esi,1
        shl     esi,cl
        bswap   esi
        cmp     esi,[rbx+4]
        jne     .invalid
        mov     [fs_xfs_block_shift],ecx
        movzx   ecx,byte [rbx+121]
        lea     eax,[rcx-9]
        cmp     eax,3
        ja      .invalid
        cmp     ecx,[fs_xfs_block_shift]
        ja      .invalid
        mov     edi,1
        shl     edi,cl
        movzx   eax,word [rbx+102]
        xchg    al,ah
        cmp     eax,edi
        jne     .invalid
        cmp     r14d,5
        jne     .geometry
        mov     rcx,r12
        mov     rdx,rbx
        mov     r8d,edi
        shr     r8d,FS_SECTOR_SHIFT
        call    blk_read
        test    eax,eax
        jnz     .invalid
        mov     rcx,rbx
        mov     edx,edi
        mov     r8d,224
        call    fs_xfs_checksum
        test    eax,eax
        jnz     .invalid
        mov     eax,[rbx+216]
        bswap   eax
        test    eax,not 0x2f            ; ftype, sparse inodes, UUID, bigtime, NREXT64
        jnz     .invalid
        test    eax,1
        jz      .invalid
        cmp     dword [rbx+220],0       ; requires replay support for log features
        jne     .invalid
        lea     rdx,[rbx+32]
        lea     rcx,[rbx+248]
        test    eax,4
        cmovnz  rdx,rcx
        mov     rax,[rdx]
        mov     [fs_xfs_uuid],rax
        mov     rax,[rdx+8]
        mov     [fs_xfs_uuid+8],rax
.geometry:
        movzx   ecx,byte [rbx+122]
        lea     eax,[rcx-8]
        cmp     eax,3
        ja      .invalid
        mov     esi,1
        shl     esi,cl
        movzx   eax,word [rbx+104]
        xchg    al,ah
        cmp     eax,esi
        jne     .invalid
        mov     [fs_xfs_inode_shift],ecx
        mov     eax,[fs_xfs_block_shift]
        sub     eax,ecx
        jb      .invalid
        cmp     al,[rbx+123]
        jne     .invalid
        mov     [fs_xfs_inop_shift],eax
        mov     ecx,eax
        mov     eax,1
        shl     eax,cl
        movzx   edx,word [rbx+106]
        xchg    dl,dh
        cmp     eax,edx
        jne     .invalid
        movzx   eax,byte [rbx+192]
        add     eax,[fs_xfs_block_shift]
        cmp     eax,16
        ja      .invalid
        mov     [fs_xfs_dir_shift],eax
        mov     eax,[rbx+200]
        or      eax,[rbx+204]
        bswap   eax
        shr     eax,9
        and     eax,1
        cmp     r14d,5
        jne     .filetype
        mov     eax,1
.filetype:
        mov     [fs_xfs_filetype],eax
        mov     eax,[rbx+84]
        bswap   eax
        cmp     eax,2
        jb      .invalid
        lea     edx,[rax-1]
        bsr     ecx,edx
        inc     ecx
        cmp     cl,[rbx+124]
        jne     .invalid
        mov     [fs_xfs_ag_shift],ecx
        mov     [fs_xfs_ag_blocks],eax
        mov     ecx,[rbx+88]
        bswap   ecx
        test    ecx,ecx
        jz      .invalid
        mov     r15,[rbx+8]
        bswap   r15
        imul    rax,rcx
        cmp     r15,rax
        ja      .invalid
        mov     ecx,[fs_xfs_ag_blocks]
        sub     rax,rcx
        cmp     r15,rax
        jbe     .invalid
        mov     ecx,[fs_xfs_block_shift]
        sub     ecx,FS_SECTOR_SHIFT
        shr     r13,cl
        cmp     r15,r13
        ja      .invalid
        shl     r15,cl
        mov     [fs_total],r15
        mov     [fs_xfs_base],r12
        mov     rcx,[rbx+56]
        bswap   rcx
        mov     [fs_root_cluster],rcx
        mov     [fs_xfs_version],r14d
        call    fs_xfs_load_inode
        test    eax,eax
        jnz     .invalid
        movzx   eax,word [fs_xfs_inode+2]
        and     eax,0xf0
        cmp     eax,0x40
        jne     .invalid
        mov     qword [fs_ready],1
        xor     eax,eax
        jmp     .out
.invalid:
        mov     dword [fs_xfs_version],0
        mov     qword [fs_ready],0
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RDX encoded filesystem block. Return the linear block in RDX and
; the number of blocks remaining in its allocation group in R8.
fs_xfs_linear_block:
        mov     ecx,[fs_xfs_ag_shift]
        mov     r8,rdx
        shr     r8,cl
        mov     r11,r8
        shr     r11,32
        jnz     .invalid               ; allocation group numbers are 32-bit
        mov     r9,1
        shl     r9,cl
        dec     r9
        and     rdx,r9
        mov     r9d,[fs_xfs_ag_blocks]
        cmp     rdx,r9
        jae     .invalid
        sub     r9,rdx
        mov     r11d,[fs_xfs_ag_blocks]
        imul    r8,r11
        add     rdx,r8
        mov     ecx,[fs_xfs_block_shift]
        sub     ecx,FS_SECTOR_SHIFT
        mov     r8,[fs_total]
        shr     r8,cl
        cmp     rdx,r8
        jae     .invalid
        sub     r8,rdx
        cmp     r8,r9
        cmova   r8,r9
        xor     eax,eax
        ret
.invalid:
        mov     eax,FS_EIO
        ret

; RCX inode number. Validate the inode before exposing its data fork.
fs_xfs_load_inode:
        fs_enter
        test    rcx,rcx
        jz      .invalid
        mov     r12,rcx
        mov     rdx,rcx
        mov     ecx,[fs_xfs_inop_shift]
        shr     rdx,cl
        call    fs_xfs_linear_block
        test    eax,eax
        jnz     .out
        mov     ecx,[fs_xfs_block_shift]
        shl     rdx,cl
        mov     ecx,[fs_xfs_inop_shift]
        mov     eax,1
        shl     eax,cl
        dec     eax
        and     eax,r12d
        mov     ecx,[fs_xfs_inode_shift]
        shl     eax,cl
        mov     r8d,1
        mov     ecx,[fs_xfs_inode_shift]
        shl     r8d,cl
        mov     r13d,r8d
        lea     rcx,[rdx+rax]
        lea     rbx,[fs_xfs_inode]
        mov     rdx,rbx
        mov     r10,[fs_xfs_base]
        call    fs_volume_bytes_read
        test    eax,eax
        jnz     .out
        cmp     word [rbx],'IN'
        jne     .invalid
        cmp     word [rbx+2],0
        je      .invalid
        mov     ebp,XFS_INODE_V2_BYTES
        cmp     dword [fs_xfs_version],5
        jne     .v4
        cmp     byte [rbx+4],3
        jne     .invalid
        mov     rax,[rbx+152]
        bswap   rax
        cmp     rax,r12
        jne     .invalid
        mov     rax,[rbx+160]
        cmp     rax,[fs_xfs_uuid]
        jne     .invalid
        mov     rax,[rbx+168]
        cmp     rax,[fs_xfs_uuid+8]
        jne     .invalid
        mov     rcx,rbx
        mov     edx,r13d
        mov     r8d,100
        call    fs_xfs_checksum
        test    eax,eax
        jnz     .invalid
        mov     ebp,XFS_INODE_V3_BYTES
        jmp     .fork
.v4:
        movzx   eax,byte [rbx+4]
        dec     eax
        cmp     eax,1
        ja      .invalid
.fork:
        mov     rax,[rbx+56]
        bswap   rax
        test    rax,rax
        js      .invalid
        mov     [fs_xfs_inode_bytes],rax
        sub     r13d,ebp
        lea     rdx,[rbx+rbp]
        mov     [fs_xfs_fork],rdx
        movzx   ecx,byte [rbx+82]
        test    ecx,ecx
        jz      .fork_size
        shl     ecx,3
        cmp     ecx,r13d
        ja      .invalid
        mov     r13d,ecx
.fork_size:
        mov     [fs_xfs_inode_number],r12
        mov     [fs_xfs_fork_bytes],r13d
        movzx   edx,byte [rbx+5]
        cmp     edx,XFS_DIR_STATE_EXTENTS
        jb      .done
        cmp     edx,XFS_DIR_STATE_BTREE
        ja      .done
        mov     eax,[rbx+76]
        bswap   eax
        cmp     ebp,XFS_INODE_V3_BYTES
        jne     .count
        test    byte [rbx+127],16        ; NREXT64 extent count
        jz      .count
        mov     rax,[rbx+24]
        bswap   rax
.count:
        cmp     edx,XFS_DIR_STATE_BTREE
        je      .tree_count
        shr     r13d,4
        cmp     rax,r13
        ja      .invalid
        jmp     .save_count
.tree_count:
        test    rax,rax
        jz      .invalid
.save_count:
        mov     [fs_xfs_extent_count],rax
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX file block. Return the leaf records in RDX, count in ECX, lower key
; in R8, and exclusive upper key in R9. Count is zero before the first key.
fs_xfs_btree_leaf:
        fs_enter
        mov     r12,rcx
        mov     r14,XFS_FILE_BLOCK_LIMIT
        mov     ebp,[fs_xfs_fork_bytes]
        sub     ebp,4                  ; compact inode header
        jb      .invalid
        shr     ebp,4                  ; max keys/pointers based on fork size
        mov     rbx,[fs_xfs_fork]
        movzx   r15d,word [rbx]
        ror     r15w,8
        lea     eax,[r15-1]
        cmp     eax,15
        ja      .invalid
        movzx   edi,word [rbx+2]
        ror     di,8
        add     rbx,4
.node:
        test    edi,edi
        jz      .invalid
        cmp     edi,ebp
        ja      .invalid
        cmp     rdi,[fs_xfs_extent_count]
        ja      .invalid
        mov     r10,-1                 ; index of last key at or before R12
        mov     r11,r14                ; first key after R12, if present
        xor     esi,esi
.key:
        mov     rax,[rbx+rsi*8]
        bswap   rax
        cmp     rax,r14
        jae     .invalid
        test    esi,esi
        jz      .compare
        cmp     rax,r9
        jbe     .invalid
.compare:
        mov     r9,rax
        cmp     rax,r12
        cmovbe  r10,rsi
        jbe     .next_key
        cmp     rax,r11
        cmovb   r11,rax
.next_key:
        inc     esi
        cmp     esi,edi
        jb      .key
        mov     r14,r11
        test    r10,r10
        js      .hole                  ; only possible at the inode root
        mov     r13,[rbx+r10*8]
        bswap   r13
        lea     rax,[rbx+rbp*8]
        mov     rdx,[rax+r10*8]
        bswap   rdx
        call    fs_xfs_linear_block
        test    eax,eax
        jnz     .out
        mov     ecx,[fs_xfs_block_shift]
        shl     rdx,cl
        mov     rbp,rdx
        shr     rbp,FS_SECTOR_SHIFT     ; XFS metadata address excludes partition base
        mov     esi,1
        shl     esi,cl
        mov     rcx,rdx
        lea     rbx,[fs_xfs_btree]
        mov     rdx,rbx
        mov     r8d,esi
        mov     r10,[fs_xfs_base]
        call    fs_volume_bytes_read
        test    eax,eax
        jnz     .out
        mov     edi,XFS_BMAP_V4_HEADER
        cmp     dword [fs_xfs_version],5
        jne     .v4
        cmp     dword [rbx],'BMA3'
        jne     .invalid
        mov     rax,[rbx+24]
        bswap   rax
        cmp     rax,rbp
        jne     .invalid
        mov     rax,[rbx+40]
        cmp     rax,[fs_xfs_uuid]
        jne     .invalid
        mov     rax,[rbx+48]
        cmp     rax,[fs_xfs_uuid+8]
        jne     .invalid
        mov     rax,[rbx+56]
        bswap   rax
        cmp     rax,[fs_xfs_inode_number]
        jne     .invalid
        mov     rcx,rbx
        mov     edx,esi
        mov     r8d,64
        call    fs_xfs_checksum
        test    eax,eax
        jnz     .invalid
        mov     edi,XFS_BMAP_V5_HEADER
        jmp     .header
.v4:
        cmp     dword [rbx],'BMAP'
        jne     .invalid
.header:
        dec     r15d
        movzx   eax,word [rbx+4]
        ror     ax,8
        cmp     eax,r15d
        jne     .invalid
        mov     ebp,esi
        sub     ebp,edi
        shr     ebp,4
        movzx   eax,word [rbx+6]
        ror     ax,8
        add     rbx,rdi
        mov     edi,eax
        test    edi,edi
        jz      .invalid
        cmp     edi,ebp
        ja      .invalid
        cmp     rdi,[fs_xfs_extent_count]
        ja      .invalid
        mov     rax,[rbx]
        bswap   rax
        test    r15d,r15d
        jnz     .separator
        shl     rax,1
        shr     rax,10                 ; decode first leaf record's logical block
        cmp     rax,r13
        jne     .invalid
        mov     rdx,rbx
        mov     ecx,edi
        mov     r8,r13
        jmp     .success
.separator:
        cmp     rax,r13
        jne     .invalid
        jmp     .node
.hole:
        xor     ecx,ecx
        xor     edx,edx
        xor     r8d,r8d
.success:
        mov     r9,r14
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX logical file block. Return a linear block (or -1 for a hole), and
; R8 blocks before the mapping can change. Extents are packed big endian.
fs_xfs_map:
        fs_enter
        mov     r12,rcx
        mov     r9,XFS_FILE_BLOCK_LIMIT
        cmp     rcx,r9
        jae     .invalid
        mov     r13,[fs_xfs_fork]
        mov     r14d,[fs_xfs_extent_count]
        xor     r15d,r15d
        cmp     byte [fs_xfs_inode+5],XFS_DIR_STATE_BTREE
        jne     .records
        call    fs_xfs_btree_leaf
        test    eax,eax
        jnz     .out
        mov     r13,rdx
        mov     r14d,ecx
        mov     r15,r8
.records:
        mov     [rsp+32],r9
.next:
        test    r14d,r14d
        jz      .tail
        mov     rbx,[r13]
        bswap   rbx
        mov     rax,rbx
        shl     rax,1
        shr     rax,10
        cmp     rax,r15
        jb      .invalid
        mov     rbp,rax
        mov     rdx,[r13+8]
        bswap   rdx
        mov     edi,edx
        and     edi,0x1fffff
        jz      .invalid
        shr     rdx,21
        mov     rsi,rbx
        and     esi,0x1ff
        shl     rsi,43
        or      rdx,rsi
        call    fs_xfs_linear_block
        test    eax,eax
        jnz     .out
        cmp     rdi,r8
        ja      .invalid
        lea     r15,[rbp+rdi]
        cmp     r15,[rsp+32]
        ja      .invalid
        mov     r8,rbp
        sub     r8,r12
        ja      .hole
        cmp     r12,r15
        jb      .inside
        add     r13,16
        dec     r14d
        jmp     .next
.inside:
        mov     r8,r15
        sub     r8,r12
        test    rbx,rbx
        js      .hole                 ; allocated but not initialized
        sub     r12,rbp
        add     rdx,r12
        jmp     .success
.tail:
        mov     r8,[rsp+32]
        sub     r8,r12
.hole:
        mov     rdx,-1
.success:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RDX output, R8 byte count, R9 offset. The checked inode is loaded.
fs_xfs_read_mapped:
        fs_enter
        mov     rdi,rdx
        mov     r12,r8
        mov     r13,r9
        mov     r14d,[fs_xfs_block_shift]
.next:
        test    r12,r12
        jz      .done
        mov     ecx,r14d
        mov     r15,1
        shl     r15,cl
        dec     r15
        and     r15,r13
        mov     rax,r13
        shr     rax,cl
        mov     rcx,rax
        call    fs_xfs_map
        test    eax,eax
        jnz     .out
        mov     ecx,r14d
        mov     rsi,r8
        ; Cap the run before converting to bytes, including an open-ended hole.
        mov     rax,r12
        add     rax,r15
        shr     rax,cl
        inc     rax
        cmp     rsi,rax
        cmova   rsi,rax
        shl     rsi,cl
        sub     rsi,r15
        cmp     rsi,r12
        cmova   rsi,r12
        cmp     rdx,-1
        je      .zero
        shl     rdx,cl
        lea     rcx,[rdx+r15]
        mov     rdx,rdi
        mov     r8,rsi
        mov     r10,[fs_xfs_base]
        call    fs_volume_bytes_read
        test    eax,eax
        jnz     .out
        add     rdi,rsi
        jmp     .advance
.zero:
        mov     rcx,rsi
        xor     eax,eax
        rep     stosb
.advance:
        add     r13,rsi
        sub     r12,rsi
        jmp     .next
.done:
        xor     eax,eax
.out:
        fs_leave
        ret

; RCX inode, RDX output, R8 bytes, R9 offset.
fs_xfs_read_file:
        fs_enter
        mov     r12,rdx
        mov     r13,r8
        mov     r14,r9
        call    fs_xfs_load_inode
        test    eax,eax
        jnz     .out
        mov     eax,FS_ENOTSUP
        mov     dl,[fs_xfs_inode+2]
        and     dl,0xf0
        cmp     dl,0x80
        jne     .out
        mov     dl,[fs_xfs_inode+5]
        sub     dl,XFS_DIR_STATE_EXTENTS
        cmp     dl,XFS_DIR_STATE_BTREE-XFS_DIR_STATE_EXTENTS
        ja      .out
        test    byte [fs_xfs_inode+91],1 ; realtime data
        jnz     .out
        mov     rax,r14
        add     rax,r13
        jc      .invalid
        cmp     rax,[fs_xfs_inode_bytes]
        ja      .invalid
        mov     rdx,r12
        mov     r8,r13
        mov     r9,r14
        call    fs_xfs_read_mapped
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

fs_xfs_root:
        mov     rcx,[fs_root_cluster]
fs_xfs_object:
        fs_enter
        mov     r12,rcx
        call    fs_xfs_load_inode
        test    eax,eax
        jnz     .out
        lea     rdi,[fs_ent_buf]
        mov     ecx,4
        xor     eax,eax
        rep     stosq
        mov     [fs_stream_object_id],r12
        mov     rax,[fs_xfs_inode_bytes]
        mov     [fs_stream_object_bytes],rax
        mov     qword [fs_stream_valid_bytes],0
        mov     al,[fs_xfs_inode+2]
        and     al,0xf0
        mov     ah,FS_ATTR_READ_ONLY
        cmp     al,0x40
        jne     .attribute
        or      ah,FS_ATTR_DIRECTORY
.attribute:
        mov     [fs_ent_buf+11],ah
        lea     rcx,[fs_xfs_inode+XFS_INODE_MTIME]
        call    fs_xfs_inode_time
        mov     [fs_ent_buf+22],eax
        lea     rcx,[fs_xfs_inode+XFS_INODE_ATIME]
        call    fs_xfs_inode_time
        shr     eax,16
        mov     [fs_ent_buf+18],ax
        lea     rcx,[fs_xfs_inode+XFS_INODE_CTIME]
        cmp     byte [fs_xfs_inode+4],3
        jne     .creation
        lea     rcx,[fs_xfs_inode+XFS_INODE_CRTIME]
.creation:
        call    fs_xfs_inode_time
        mov     [fs_ent_buf+14],eax
        mov     [fs_ent_buf+13],dl
        xor     eax,eax
.out:
        fs_leave
        ret

; RCX points into the verified inode. EAX returns the UTC packed date/time
; and EDX returns hundredths within its two-second tick.
fs_xfs_inode_time:
        fs_enter
        mov     eax,[rcx]
        bswap   eax
        cdqe
        mov     r12d,[rcx+4]
        bswap   r12d
        cmp     byte [fs_xfs_inode+4],3
        jne     .convert
        test    byte [fs_xfs_inode+XFS_INODE_FLAGS2+7],XFS_INODE_BIGTIME
        jz      .convert
        mov     rax,[rcx]
        bswap   rax
        xor     edx,edx
        mov     ecx,XFS_NANOSECONDS_PER_SECOND
        div     rcx
        mov     r12d,edx
        mov     ecx,XFS_BIGTIME_EPOCH_DELTA
        sub     rax,rcx
.convert:
        xor     edx,edx
        cmp     r12d,XFS_NANOSECONDS_PER_SECOND
        jae     .invalid
        mov     ebx,eax
        call    fs_unix_fat_time
        xor     edx,edx
        test    eax,eax
        jz      .out
        mov     r8d,eax
        mov     eax,r12d
        mov     ecx,10000000
        div     ecx
        and     ebx,1
        imul    ebx,100
        lea     edx,[rax+rbx]
        mov     eax,r8d
        jmp     .out
.invalid:
        xor     eax,eax
.out:
        fs_leave
        ret

include 'xfs-dir-index.inc'

; Iterate entries or look up a component when R9D is nonzero.
; Return R8 next offset, EDX nonzero for a match.
fs_xfs_next:
        fs_enter
        sub     rsp,32
        mov     r13d,r9d
        mov     r15,r8
        call    fs_xfs_load_inode
        test    eax,eax
        jnz     .out
        mov     al,[fs_xfs_inode+2]
        and     al,0xf0
        cmp     al,0x40
        jne     .invalid
        mov     r14,[fs_xfs_inode_bytes]
        cmp     byte [fs_xfs_inode+5],XFS_DIR_STATE_LOCAL
        je      .short_directory
        mov     al,[fs_xfs_inode+5]
        sub     al,XFS_DIR_STATE_EXTENTS
        cmp     al,XFS_DIR_STATE_BTREE-XFS_DIR_STATE_EXTENTS
        ja      .unsupported
        mov     rcx,XFS_DIR_DATA_LIMIT
        cmp     r14,rcx
        cmova   r14,rcx
        mov     ecx,[fs_xfs_dir_shift]
        mov     ebx,1
        shl     ebx,cl
        mov     [rsp+48],rbx
        dec     rbx
        test    r14,rbx
        jnz     .invalid
        test    r13d,r13d
        jnz     .indexed_lookup
        jmp     .load_block
.indexed_lookup:
        mov     r8,[rsp+48]
        call    fs_xfs_dir_lookup
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .end
        mov     rdi,rdx
        jmp     .emit

.short_directory:
        mov     eax,[fs_xfs_fork_bytes]
        cmp     r14,rax
        ja      .invalid
        cmp     r14,6
        jb      .invalid
        mov     rbp,[fs_xfs_fork]
        movzx   eax,byte [rbp]
        mov     [rsp+48],rax           ; entries to inspect
        cmp     byte [rbp+1],0
        setne   al
        movzx   eax,al
        lea     rax,[rax*4+4]
        mov     [rsp+40],rax           ; width includes the parent inode
        lea     rbx,[rax+2]
.short_next:
        cmp     qword [rsp+48],0
        je      .short_end
        dec     qword [rsp+48]
        lea     rax,[rbx+3]
        cmp     rax,r14
        ja      .invalid
        movzx   edx,byte [rbp+rbx]
        test    edx,edx
        jz      .invalid
        lea     rcx,[rbp+rax]
        add     rax,rdx
        mov     esi,[fs_xfs_filetype]
        add     rax,rsi
        mov     rsi,rax
        add     rax,[rsp+40]
        cmp     rax,r14
        ja      .invalid
        cmp     rbx,r15
        jb      .short_advance
        mov     rbx,rax
        mov     edi,[rbp+rsi]
        bswap   edi
        cmp     qword [rsp+40],4
        je      .short_name
        mov     rdi,[rbp+rsi]
        bswap   rdi
.short_name:
        mov     r15,rbx
        call    .select_name
        test    eax,eax
        jz      .short_next
        jmp     .emit
.short_advance:
        mov     rbx,rax
        jmp     .short_next
.short_end:
        cmp     rbx,r14
        jne     .invalid
        jmp     .end

.load_block:
        cmp     r15,r14
        jae     .end
        mov     rbp,[rsp+48]
        dec     rbp
        not     rbp
        and     rbp,r15                ; logical byte offset of directory block
        mov     rcx,rbp
        mov     r8,[rsp+48]
        call    fs_xfs_dir_data
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .skip_hole
        mov     ebx,ecx
        mov     [rsp+40],r8
        mov     rax,r15
        sub     rax,rbp
        cmp     rax,rbx
        cmova   rbx,rax
.block_next:
        mov     rax,[rsp+40]
        cmp     rbx,rax
        ja      .invalid
        je      .advance_block
        test    ebx,7
        jnz     .invalid
        sub     rax,rbx
        cmp     rax,8
        jb      .invalid
        lea     rsi,[fs_xfs_dir+rbx]
        cmp     word [rsi],-1
        jne     .used
        movzx   ecx,word [rsi+2]
        xchg    cl,ch
        cmp     ecx,8
        jb      .invalid
        test    ecx,7
        jnz     .invalid
        cmp     rcx,rax
        ja      .invalid
        movzx   eax,word [rsi+rcx-2]
        xchg    al,ah
        cmp     eax,ebx
        jne     .invalid
        add     rbx,rcx
        jmp     .block_next
.used:
        cmp     rax,16
        jb      .invalid
        movzx   edx,byte [rsi+8]
        test    edx,edx
        jz      .invalid
        mov     ecx,[fs_xfs_filetype]
        lea     ecx,[rcx+rdx+18]       ; 9-byte header, name, ftype, tag, round up
        and     ecx,-8
        cmp     rcx,rax
        ja      .invalid
        movzx   eax,word [rsi+rcx-2]
        xchg    al,ah
        cmp     eax,ebx
        jne     .invalid
        add     rbx,rcx
        mov     rdi,[rsi]
        bswap   rdi
        lea     rcx,[rsi+9]
        lea     r15,[rbp+rbx]
        call    .select_name
        test    eax,eax
        jz      .block_next
        jmp     .emit
.advance_block:
        mov     r15,rbp
        add     r15,[rsp+48]
        jmp     .load_block
.skip_hole:
        mov     ecx,[fs_xfs_block_shift]
        mov     rax,r14
        sub     rax,rbp
        shr     rax,cl
        cmp     r8,rax
        cmova   r8,rax
        shl     r8,cl
        mov     rax,[rsp+48]
        neg     rax
        and     r8,rax
        jz      .invalid
        lea     r15,[rbp+r8]
        jmp     .load_block

; RCX name, EDX length, RDI child. Leave the selected child in RDI.
.select_name:
        xor     esi,esi
.name_byte:
        mov     al,[rcx+rsi]
        test    al,al
        jz      .skip
        cmp     al,'/'
        je      .skip
        inc     esi
        cmp     esi,edx
        jb      .name_byte
        mov     eax,1
        cmp     byte [rcx],'.'
        jne     .match
        cmp     edx,1
        je      .skip
        cmp     edx,2
        jne     .match
        cmp     byte [rcx+1],'.'
        je      .skip
.match:
        test    r13d,r13d
        jz      .yes
        cmp     rdx,[fs_xfs_lookup_bytes]
        jne     .skip
        push    rdi
        mov     rsi,rcx
        mov     ecx,edx
        mov     rdi,[fs_xfs_lookup_name]
        repe    cmpsb
        pop     rdi
        jne     .skip
.yes:
        ret
.skip:
        xor     eax,eax
        ret

.emit:
        mov     [rsp+32],rdi
        test    r13d,r13d
        jnz     .object
        call    fs_lfn_prepare
        test    eax,eax
        jnz     .out
        movzx   ecx,byte [fs_lfn_slots]
        mov     [fs_lfn_disk_slots],cl
        imul    ecx,FS_LFN_SLOT_UNITS
        lea     rsi,[fs_lfn_units]
        lea     rdi,[fs_lfn_disk_units]
        rep     movsw
.object:
        mov     rcx,[rsp+32]
        call    fs_xfs_object
        test    eax,eax
        jnz     .out
        mov     edx,1
        mov     r8,r15
        jmp     .out
.end:
        mov     r8,r15
        xor     edx,edx
        xor     eax,eax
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
