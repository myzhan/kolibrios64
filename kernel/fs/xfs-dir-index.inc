; RCX logical byte offset, RDX buffer, R8 directory block size.
; Return RDX physical address in 512-byte units, or -1 and the hole run in R8.
fs_xfs_dir_block:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        mov     ecx,[fs_xfs_block_shift]
        mov     rax,r12
        shr     rax,cl
        mov     rcx,rax
        call    fs_xfs_map
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .out
        mov     ecx,[fs_xfs_block_shift]
        shl     rdx,cl
        mov     r15,rdx
        shl     r8,cl
        cmp     r8,r14
        jb      .fragmented
        mov     rcx,rdx
        mov     rdx,r13
        mov     r8,r14
        mov     r10,[fs_xfs_base]
        call    fs_volume_bytes_read
        jmp     .address
.fragmented:
        mov     rdx,r13
        mov     r8,r14
        mov     r9,r12
        call    fs_xfs_read_mapped
.address:
        mov     rdx,r15
        shr     rdx,FS_SECTOR_SHIFT
.out:
        fs_leave
        ret

; RCX buffer, EDX bytes, R8D checksum offset and R9 disk address.
; The identity fields have the same offsets relative to CRC in both headers.
fs_xfs_dir_crc:
        lea     r10,[rcx+r8]
        mov     rax,[r10+4]
        bswap   rax
        cmp     rax,r9
        jne     .invalid
        mov     rax,[r10+20]
        cmp     rax,[fs_xfs_uuid]
        jne     .invalid
        mov     rax,[r10+28]
        cmp     rax,[fs_xfs_uuid+8]
        jne     .invalid
        mov     rax,[r10+36]
        bswap   rax
        cmp     rax,[fs_xfs_inode_number]
        jne     .invalid
        sub     rsp,40
        call    fs_xfs_checksum
        add     rsp,40
        test    eax,eax
        jz      .out
.invalid:
        mov     eax,FS_EIO
.out:
        ret

; Read a block into fs_xfs_dir. As well as RDX, return ECX data start, R8
; data end, and R9D embedded leaf count (-1 for a data-only block).
fs_xfs_dir_data:
        fs_enter
        mov     r12,r8
        lea     rbx,[fs_xfs_dir]
        mov     rdx,rbx
        call    fs_xfs_dir_block
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .out
        mov     r13,rdx
        mov     ebp,16
        cmp     dword [fs_xfs_version],5
        jne     .v4
        mov     rcx,rbx
        mov     edx,r12d
        mov     r8d,4
        mov     r9,r13
        call    fs_xfs_dir_crc
        test    eax,eax
        jnz     .out
        mov     ebp,64
        cmp     dword [rbx],'XDB3'
        je      .embedded
        cmp     dword [rbx],'XDD3'
        jmp     .data_only
.v4:
        cmp     dword [rbx],'XD2B'
        je      .embedded
        cmp     dword [rbx],'XD2D'
.data_only:
        jne     .invalid
        mov     r9d,-1
        jmp     .success
.embedded:
        mov     r9d,[rbx+r12-8]
        mov     eax,[rbx+r12-4]
        bswap   r9d
        bswap   eax
        cmp     eax,r9d
        ja      .invalid
        lea     rax,[r9*8+8]
        sub     r12,rax
        jc      .invalid
        cmp     r12,rbp
        jb      .invalid
.success:
        xor     eax,eax
        mov     ecx,ebp
        mov     rdx,r13
        mov     r8,r12
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX entries, EDX count, R8D hash. EAX is the first index >= hash.
fs_xfs_dir_lower_bound:
        xor     eax,eax
.step:
        cmp     eax,edx
        jae     .out
        lea     r9d,[rax+rdx]
        shr     r9d,1
        mov     r10d,[rcx+r9*8]
        bswap   r10d
        cmp     r10d,r8d
        jb      .advance
        mov     edx,r9d
        jmp     .step
.advance:
        lea     eax,[r9+1]
        jmp     .step
.out:
        ret

; Check an index candidate against the original bytes. RCX is the byte
; address, R8 the directory block size, R9 the embedded data end (or zero).
; Return RDX inode for an exact match, zero for a collision.
fs_xfs_dir_candidate:
        fs_enter
        mov     r12,rcx
        mov     r13,r9
        cmp     r12,[fs_xfs_inode_bytes]
        jae     .invalid
        lea     rbp,[r8-1]
        and     rbp,r12
        sub     rcx,rbp
        test    r13,r13
        jz      .external
        test    rcx,rcx
        jnz     .invalid
        mov     ecx,16
        cmp     dword [fs_xfs_version],5
        jne     .record
        mov     ecx,64
        jmp     .record
.external:
        call    fs_xfs_dir_data
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .invalid
        cmp     r9d,-1                  ; external hash indexes reference data blocks
        jne     .invalid
        mov     r13,r8
.record:
        cmp     ebp,ecx
        jb      .invalid
        sub     r13,rbp
        jc      .invalid
        cmp     r13,16
        jb      .invalid
        lea     rbx,[fs_xfs_dir+rbp]
        cmp     word [rbx],-1
        je      .invalid
        movzx   ecx,byte [rbx+8]
        test    ecx,ecx
        jz      .invalid
        mov     eax,[fs_xfs_filetype]
        lea     eax,[rax+rcx+18]
        and     eax,-8
        cmp     rax,r13
        ja      .invalid
        movzx   edx,word [rbx+rax-2]
        ror     dx,8
        cmp     edx,ebp
        jne     .invalid
        xor     edx,edx
        cmp     rcx,[fs_xfs_lookup_bytes]
        jne     .success
        lea     rsi,[rbx+9]
        mov     rdi,[fs_xfs_lookup_name]
        repe    cmpsb
        jne     .success
        mov     rdx,[rbx]
        bswap   rdx
        test    rdx,rdx
        jz      .invalid
.success:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; Find fs_xfs_lookup_name in a mapped directory. R8 is its block size;
; RDX is the child inode, or zero if there is no matching name.
fs_xfs_dir_lookup:
        fs_enter
        sub     rsp,32
        mov     r15,r8
        mov     qword [rsp+32],0        ; preceding leaf of a collision run
        mov     qword [rsp+40],0        ; first leaf of the run
        mov     qword [rsp+48],0        ; forward link for current leaf
        mov     qword [rsp+56],0        ; data end when index is embedded
        mov     rsi,[fs_xfs_lookup_name]
        mov     rcx,[fs_xfs_lookup_bytes]
        xor     r14d,r14d
.hash:
        test    ecx,ecx
        jz      .layout
        movzx   eax,byte [rsi]
        rol     r14d,7
        xor     r14d,eax
        inc     rsi
        dec     ecx
        jmp     .hash
.layout:
        cmp     qword [fs_xfs_inode_bytes],0
        je      .missing
        cmp     [fs_xfs_inode_bytes],r15
        jne     .external
        xor     ecx,ecx
        mov     r8,r15
        call    fs_xfs_dir_data
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .external
        cmp     r9d,-1
        je      .external
        lea     rbx,[fs_xfs_dir+r8]
        mov     [rsp+56],r8
        mov     edi,r9d
        jmp     .leaf
.external:
        mov     r12,XFS_DIR_DATA_LIMIT
        mov     r13d,-1                 ; root supplies the height
.index_block:
        mov     rax,XFS_DIR_DATA_LIMIT
        cmp     r12,rax
        jb      .invalid
        mov     rax,XFS_DIR_INDEX_LIMIT
        cmp     r12,rax
        jae     .invalid
        lea     rax,[r15-1]
        test    r12,rax
        jnz     .invalid
        mov     rcx,r12
        lea     rbx,[fs_xfs_dir_index]
        mov     rdx,rbx
        mov     r8,r15
        call    fs_xfs_dir_block
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .invalid
        mov     r9,rdx
        movzx   esi,word [rbx+8]
        ror     si,8
        mov     ebp,16                  ; v4 index entries start after 16 bytes
        mov     r11d,12                 ; count and level/stale fields
        mov     ecx,0xfebe
        mov     edx,0xd2f1
        mov     r8d,0xd2ff
        cmp     dword [fs_xfs_version],5
        jne     .index_header
        mov     rcx,rbx
        mov     edx,r15d
        mov     r8d,12
        call    fs_xfs_dir_crc
        test    eax,eax
        jnz     .out
        mov     ebp,64
        mov     r11d,56
        mov     ecx,0x3ebe
        mov     edx,0x3df1
        mov     r8d,0x3dff
.index_header:
        movzx   edi,word [rbx+r11]
        ror     di,8
        movzx   r10d,word [rbx+r11+2]
        ror     r10w,8
        add     rbx,rbp
        sub     ebp,r15d
        neg     ebp                    ; maximum bytes available to the array
        lea     eax,[rdi*8]
        cmp     eax,ebp
        ja      .invalid
        cmp     esi,ecx
        je      .node
        cmp     r10d,edi               ; stale count (leaf blocks)
        ja      .invalid
        cmp     esi,edx
        je      .leaf1
        cmp     esi,r8d
        jne     .invalid
        test    r13d,r13d
        jnz     .invalid
        ; The first selected leaf may have a predecessor outside the search.
        cmp     qword [rsp+32],0
        je      .leaf_links
        mov     edx,[fs_xfs_dir_index+4]
        call    .logical_address
        cmp     rax,[rsp+32]
        jne     .invalid
.leaf_links:
        mov     edx,[fs_xfs_dir_index]
        call    .logical_address
        mov     [rsp+48],rax
        jmp     .leaf
.leaf1:
        cmp     r13d,-1
        jne     .invalid
        mov     edx,[fs_xfs_dir_index+r15-4]
        bswap   edx
        lea     rdx,[rdx*2+4]
        add     rdx,rax
        cmp     rdx,rbp
        ja      .invalid
        jmp     .leaf
.node:
        lea     eax,[r10-1]
        cmp     eax,4                  ; maximum DA node level is 5
        ja      .invalid
        cmp     r13d,-1
        je      .node_level
        cmp     r13d,r10d
        jne     .invalid
.node_level:
        test    edi,edi
        jz      .invalid
        mov     r13d,eax
        call    .search
        cmp     eax,edi
        jae     .missing
        mov     edx,[rbx+rax*8+4]
        call    .logical_address
        mov     r12,rax
        jmp     .index_block
.leaf:
        test    edi,edi
        jz      .missing
        call    .search
        lea     rbp,[rbx+rax*8]
        lea     rdi,[rbx+rdi*8]
.entry:
        cmp     rbp,rdi
        jae     .next_leaf
        mov     eax,[rbp]
        bswap   eax
        cmp     eax,r14d
        jne     .missing
        mov     ecx,[rbp+4]
        bswap   ecx
        add     rbp,8
        test    ecx,ecx                ; stale entry
        jz      .entry
        shl     rcx,3                  ; address uses 8-byte units
        mov     r8,r15
        mov     r9,[rsp+56]
        call    fs_xfs_dir_candidate
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .entry
        jmp     .out
.next_leaf:
        mov     rax,[rsp+48]
        test    rax,rax
        jz      .missing
        mov     edx,[rdi-8]
        bswap   edx
        cmp     edx,r14d
        jne     .missing
        cmp     rax,r12
        je      .invalid
        cmp     rax,[rsp+40]
        je      .invalid
        cmp     qword [rsp+40],0
        jne     .advance
        mov     [rsp+40],r12
.advance:
        mov     [rsp+32],r12
        mov     r12,rax
        jmp     .index_block
.missing:
        xor     edx,edx
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,32
        fs_leave
        ret

.logical_address:
        mov     eax,edx
        bswap   eax
        mov     ecx,[fs_xfs_block_shift]
        shl     rax,cl
        ret
.search:
        mov     rcx,rbx
        mov     edx,edi
        mov     r8d,r14d
        jmp     fs_xfs_dir_lower_bound
