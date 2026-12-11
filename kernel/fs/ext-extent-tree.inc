; RCX node, EDX byte size (60 for the inode root), R8D expected depth.
; Return ECX live record count after validating the header and checksum.
fs_ext_check_extent_node:
        fs_enter
        mov     rbx,rcx
        cmp     word [rbx],0xf30a
        jne     .invalid
        cmp     [rbx+6],r8w
        jne     .invalid
        movzx   r12d,word [rbx+2]
        movzx   eax,word [rbx+4]
        test    eax,eax
        jz      .invalid
        cmp     r12d,eax
        ja      .invalid
        imul    eax,12
        add     eax,12
        cmp     eax,edx
        ja      .invalid
        cmp     edx,60
        je      .valid
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .valid
        lea     ecx,[rax+4]
        cmp     ecx,edx
        ja      .invalid
        mov     ecx,eax
        mov     r13d,[rbx+rax]
        mov     rdx,rbx
        mov     eax,[fs_ext_inode_seed]
        call    fs_ext_crc32c
        cmp     eax,r13d
        jne     .invalid
.valid:
        mov     ecx,r12d
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; Tail of an external extent tree. Leave the node to edit in fs_ext_tree,
; or identify the inode root with R8=0. For data, RCX is the logical block.
; R9 bit 2 selects extent-tree editing, and bit 1 selects an empty node.
fs_ext_tail_extent_tree:
        fs_enter
        sub     rsp,64
        lea     rbx,[fs_ext_inode+40]
        movzx   r15d,word [rbx+6]
        cmp     r15d,5
        ja      .invalid
        xor     ebp,ebp
        xor     r14d,r14d
        xor     r12d,r12d
.node:
        mov     rcx,rbx
        mov     edx,60
        test    rbp,rbp
        cmovnz  edx,[fs_ext_block_size]
        mov     r8d,r15d
        call    fs_ext_check_extent_node
        test    eax,eax
        jnz     .out
        test    ecx,ecx
        jz      .empty
        lea     rsi,[rbx+12]
        test    r15d,r15d
        jz      .leaf

        ; The rightmost child contains the highest logical blocks.
        mov     edi,ecx
        test    rbp,rbp
        jz      .keys
        cmp     dword [rsi],r14d
        jne     .invalid
.keys:
        mov     eax,[rsi]
        dec     edi
        jz      .child
        cmp     eax,[rsi+12]
        jae     .invalid
        add     rsi,12
        jmp     .keys
.child:
        mov     r14d,eax
        mov     [rsp+32],rbp           ; parent location, for pruning
        movzx   edx,word [rsi+8]
        shl     rdx,32
        mov     eax,[rsi+4]
        or      rdx,rax
        jz      .invalid
        cmp     rdx,[fs_ext_blocks]
        jae     .invalid
        mov     [rsp+40+r12*8],rdx
        inc     r12d
        mov     ebp,[fs_ext_block_size]
        imul    rbp,rdx
        mov     rcx,rbp
        lea     rbx,[fs_ext_tree]
        mov     rdx,rbx
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        dec     r15d
        jmp     .node

.leaf:
        imul    eax,ecx,12
        lea     rsi,[rbx+rax]
        mov     rcx,rbx
        mov     rdx,rbp
        mov     r8d,r14d
        mov     r9,0x100000000
        call    fs_ext_validate_extent_leaf
        test    eax,eax
        jnz     .out
        mov     r8,rsi
        call    fs_ext_extent_tail_record
        test    eax,eax
        jnz     .out
        lea     rsi,[rsp+40]
.ancestor:
        cmp     rdx,[rsi]
        je      .invalid
        add     rsi,8
        dec     r12d
        jnz     .ancestor
        mov     r8,rbp
        mov     r9d,4
        jmp     .out

.empty:
        test    rbp,rbp
        jz      .invalid
        mov     r13,[rsp+32]
        lea     rbx,[fs_ext_inode+40]
        mov     edx,60
        test    r13,r13
        jz      .check_parent
        mov     rcx,r13
        lea     rbx,[fs_ext_tree]
        mov     rdx,rbx
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        mov     edx,[fs_ext_block_size]
.check_parent:
        mov     rcx,rbx
        lea     r8d,[r15+1]
        call    fs_ext_check_extent_node
        test    eax,eax
        jnz     .out
        test    ecx,ecx
        jz      .invalid
        imul    ecx,12
        lea     rsi,[rbx+rcx]
        movzx   edx,word [rsi+8]
        shl     rdx,32
        mov     eax,[rsi+4]
        or      rdx,rax
        cmp     rdx,[rsp+32+r12*8]
        jne     .invalid
        mov     r8,r13
        lea     ecx,[r14]
        mov     r9d,6
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,64
        fs_leave
        ret

; RCX extent depth in the saved path. Return RDX byte offset and R8 node.
fs_ext_load_extent_path_node:
        fs_enter
        mov     r13d,ecx
        mov     r12,[fs_ext_extent_nodes+rcx*8]
        lea     rbx,[fs_ext_inode+40]
        mov     edx,60
        test    r12,r12
        jz      .check
        mov     rcx,r12
        lea     rbx,[fs_ext_tree]
        mov     rdx,rbx
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        mov     edx,[fs_ext_block_size]
.check:
        mov     rcx,rbx
        mov     r8d,r13d
        call    fs_ext_check_extent_node
        test    eax,eax
        jnz     .out
        mov     rdx,r12
        mov     r8,rbx
.out:
        fs_leave
        ret

; ECX new leftmost logical block. A changed first index key changes its
; parent's lower bound as well. Stop at the first non-first index entry.
fs_ext_extent_rekey:
        fs_enter
        mov     r12d,ecx
        cmp     ecx,[fs_ext_extent_key]
        jae     .unchanged
        movzx   r13d,word [fs_ext_inode+46]
        mov     ebx,1
.parent:
        mov     ecx,ebx
        call    fs_ext_load_extent_path_node
        test    eax,eax
        jnz     .out
        movzx   r14d,word [fs_ext_extent_slots+rbx*2]
        cmp     r12d,[r8+r14]
        jae     .invalid
        mov     [r8+r14],r12d
        test    rdx,rdx
        jz      .unchanged
        mov     rcx,rdx
        call    fs_ext_store_extent_leaf
        test    eax,eax
        jnz     .out
        cmp     r14d,12
        jne     .out
        inc     ebx
        cmp     ebx,r13d
        jbe     .parent
.unchanged:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX logical block, EDX slots required. A new-data insertion needs one
; slot plus a data block. An unwritten conversion needs up to two slots.
; Start at the leaf and climb through full parents. Split the highest
; node that needs space, then find the path again through its new keys.
fs_ext_grow_extent_leaf:
        fs_enter
        mov     r12d,ecx
        mov     r13d,edx
        xor     r15d,r15d
.lookup:
        mov     ecx,r12d
        call    fs_ext_extent_leaf
        test    eax,eax
        jnz     .out
        movzx   eax,word [r8+4]
        movzx   ecx,word [r8+2]
        sub     eax,ecx
        cmp     eax,r13d
        jae     .ready
        movzx   ebp,word [fs_ext_inode+46]
        xor     ebx,ebx
.capacity:
        cmp     ebx,ebp
        je      .choose
        cmp     byte [fs_ext_extent_full+rbx+1],0
        je      .choose
        inc     ebx
        jmp     .capacity
.choose:
        cmp     ebx,5
        je      .unsupported
        test    r15d,r15d
        jnz     .split
        lea     ecx,[rbx+1]
        cmp     r13d,1
        jne     .preflight
        inc     ecx
.preflight:
        call    fs_ext_find_nth_free_block
        test    eax,eax
        jnz     .out
        mov     r15d,1
.split:
        mov     ecx,ebx
        call    fs_ext_split_extent_node
        test    eax,eax
        jnz     .out
        jmp     .lookup
.ready:
        xor     eax,eax
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; ECX depth of the node selected for growth. An inode root is promoted
; into one external node. Split an external node into two and link the
; new right half through its parent.
fs_ext_split_extent_node:
        fs_enter
        sub     rsp,32
        mov     r12d,ecx
        call    fs_ext_load_extent_path_node
        test    eax,eax
        jnz     .out
        mov     r13,rdx
        mov     r14,r8
        movzx   eax,word [r14+2]
        cmp     eax,2
        jb      .invalid
        xor     ecx,ecx
        test    r13,r13
        jz      .move_count
        mov     ecx,eax
        shr     ecx,1
.move_count:
        mov     [rsp+36],ecx           ; records retained in the original
        sub     eax,ecx
        mov     [rsp+40],eax
        imul    ecx,12
        lea     r15,[r14+rcx+12]
        mov     eax,[r15]
        mov     [rsp+44],eax           ; lower key of the new node
        call    fs_ext_find_free_block
        test    eax,eax
        jnz     .out
        mov     rbp,rdx
        mov     r8d,1
        call    fs_ext_account_inode_block
        test    eax,eax
        jnz     .out

        call    fs_ext_clear_alloc_data
        lea     rbx,[fs_ext_alloc_data]
        mov     rax,[r14]
        mov     [rbx],rax
        mov     eax,[r14+8]
        mov     [rbx+8],eax
        mov     eax,[rsp+40]
        mov     [rbx+2],ax
        mov     ecx,[fs_ext_block_size]
        sub     ecx,12
        mov     eax,ecx
        xor     edx,edx
        mov     ecx,12
        div     ecx
        mov     [rbx+4],ax
        lea     rdi,[rbx+12]
        mov     rsi,r15
        imul    ecx,[rsp+40],3
        rep     movsd
        mov     rcx,rbx
        call    fs_ext_seal_extent_node
        mov     rcx,rbp
        call    fs_ext_commit_block
        test    eax,eax
        jnz     .out
        test    r13,r13
        jz      .promote

        mov     eax,[rsp+36]
        mov     [r14+2],ax
        mov     rdi,r15
        xor     eax,eax
        imul    ecx,[rsp+40],3
        rep     stosd
        mov     rcx,r13
        call    fs_ext_store_extent_leaf
        test    eax,eax
        jnz     .failed

        lea     ecx,[r12+1]
        call    fs_ext_load_extent_path_node
        test    eax,eax
        jnz     .failed
        mov     r13,rdx
        mov     rbx,r8
        movzx   eax,word [rbx+2]
        cmp     ax,[rbx+4]
        jae     .bad_parent
        imul    eax,12
        lea     rsi,[rbx+rax+12]
        movzx   eax,word [fs_ext_extent_slots+r12*2+2]
        lea     r14,[rbx+rax+12]
        cmp     r14,rsi
        ja      .bad_parent
        lea     rdi,[rsi+12]
.shift:
        cmp     rsi,r14
        je      .link
        sub     rsi,12
        sub     rdi,12
        mov     rax,[rsi]
        mov     [rdi],rax
        mov     eax,[rsi+8]
        mov     [rdi+8],eax
        jmp     .shift
.promote:
        lea     rbx,[fs_ext_inode+40]
        lea     rdi,[rbx+12]
        xor     eax,eax
        mov     ecx,12
        rep     stosd
        mov     word [rbx+2],0
        inc     word [rbx+6]
        lea     r14,[rbx+12]
.link:
        mov     eax,[rsp+44]
        mov     [r14],eax
        mov     [r14+4],ebp
        mov     rax,rbp
        shr     rax,32
        mov     [r14+8],ax
        mov     word [r14+10],0
        inc     word [rbx+2]
        test    r13,r13
        jz      .publish
        mov     rcx,r13
        call    fs_ext_store_extent_leaf
        test    eax,eax
        jnz     .failed
.publish:
        call    fs_ext_stamp_inode
        test    eax,eax
        jnz     .failed
        call    fs_ext_finish_allocation
        test    eax,eax
        jz      .out
.failed:
        mov     byte [fs_write_failed],1
        jmp     .out
.bad_parent:
        mov     eax,FS_EIO
        jmp     .failed
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,32
        fs_leave
        ret
