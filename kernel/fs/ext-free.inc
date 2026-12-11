; RCX requested byte length. Reclaim complete blocks at and beyond the
; new EOF. If the request stops midway, already discarded blocks are
; outside the visible file length.
fs_ext_trim_data:
        fs_enter
        sub     rsp,16
        mov     byte [rsp+40],0       ; owns external-tree dirty state
        mov     r12,rcx
        mov     ebx,[fs_ext_block_size]
        lea     rax,[rcx+rbx-1]
        xor     edx,edx
        div     rbx
        mov     r13,rax
.next:
        call    fs_ext_tail_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .publish
        mov     [rsp+32],r9d
        test    r9d,2
        jnz     .release
        cmp     rcx,r13
        jb      .publish
.release:
        mov     r14,rcx
        mov     r15,r8
        call    fs_ext_prepare_release
        test    eax,eax
        jnz     .out
        mov     r8d,-1
        call    fs_ext_account_inode_block
        test    eax,eax
        jnz     .out

        xor     edx,edx
        call    fs_ext_store_super
        test    eax,eax
        jnz     .out
        test    dword [rsp+32],4
        jnz     .external_extent
        test    dword [rsp+32],1
        jnz     .clear_indirect
        test    dword [fs_ext_inode+32],EXT_INODE_EXTENTS
        jnz     .extent
        mov     dword [r15],0
        jmp     .unlink
.clear_indirect:
        mov     rcx,r15
        lea     rdx,[rsp+36]
        mov     dword [rdx],0
        mov     r8d,4
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .failed
        jmp     .unlink
.external_extent:
        cmp     byte [fs_ext_namespace_dirty],0
        jne     .tree_node
        mov     byte [fs_ext_namespace_dirty],1
        mov     byte [rsp+40],1
.tree_node:
        lea     rdx,[fs_ext_tree]
        test    r15,r15
        jnz     .node_tail
        lea     rdx,[fs_ext_inode+40]
.node_tail:
        movzx   ecx,word [rdx+2]
        imul    ecx,12
        lea     rcx,[rdx+rcx]
        test    dword [rsp+32],2
        jnz     .unlink_index
        cmp     word [rcx+4],1
        je      .unlink_index
        cmp     word [rcx+4],32769
        je      .unlink_index
        dec     word [rcx+4]
        jmp     .store_node
.unlink_index:
        dec     word [rdx+2]
        jnz     .clear_record
        test    r15,r15
        jnz     .clear_record
        mov     word [rdx+6],0        ; an empty root is an inline leaf
.clear_record:
        mov     qword [rcx],0
        mov     dword [rcx+8],0
.store_node:
        test    r15,r15
        jz      .unlink
        mov     rcx,r15
        call    fs_ext_store_extent_leaf
        test    eax,eax
        jnz     .failed
        jmp     .unlink
.extent:
        movzx   eax,word [r15+4]
        cmp     eax,1                  ; last initialized block
        je      .remove_extent
        cmp     eax,32769              ; last unwritten block
        je      .remove_extent
        dec     word [r15+4]
        jmp     .unlink
.remove_extent:
        dec     word [fs_ext_inode+42]
        mov     qword [r15],0
        mov     dword [r15+8],0
.unlink:
        ; The inode must stop referencing this block before it becomes free.
        mov     rcx,r14
        imul    rcx,rbx
        cmp     rcx,[fs_ext_size]
        cmova   rcx,[fs_ext_size]
        test    dword [rsp+32],2
        cmovnz  rcx,[fs_ext_size]      ; freeing only the indirect table
        call    fs_ext_publish_length
        test    eax,eax
        jnz     .failed
        mov     eax,[fs_ext_alloc_bit]
        lea     rdx,[fs_ext_alloc_bitmap_data]
        btr     dword [rdx],eax
        inc     word [fs_ext_desc+12]
        call    fs_ext_store_group_bitmap
        test    eax,eax
        jnz     .failed
        add     dword [fs_ext_super_buf+0xc],1
        jnc     .finish_block
        inc     dword [fs_ext_super_buf+0x158]
.finish_block:
        mov     edx,EXT_STATE_CLEAN
        xor     ecx,ecx
        cmp     byte [fs_ext_namespace_dirty],0
        cmovne  edx,ecx
        call    fs_ext_store_super
        test    eax,eax
        jnz     .failed
        jmp     .next
.publish:
        cmp     r12,[fs_ext_size]
        je      .clean
        mov     rcx,r12
        call    fs_ext_publish_length
        test    eax,eax
        jnz     .out
.clean:
        cmp     byte [rsp+40],0
        je      .out
        mov     edx,EXT_STATE_CLEAN
        call    fs_ext_store_super
        jmp     .out
.failed:
        mov     byte [fs_write_failed],1
.out:
        cmp     byte [rsp+40],0
        je      .return
        mov     byte [fs_ext_namespace_dirty],0
        test    eax,eax
        jz      .return
        mov     byte [fs_write_failed],1
.return:
        add     rsp,16
        fs_leave
        ret

; Last allocated block. Return RCX logical, RDX physical (zero if no block)
; and R8 mapping pointer. R9D bit 0 marks a pointer stored on disk.
; Bit 1 marks an empty metadata node so freeing it preserves EOF.
; Bit 2 selects external extent tree editing.
fs_ext_tail_block:
        test    dword [fs_ext_inode+32],EXT_INODE_EXTENTS
        jnz     .extent
        mov     edx,[fs_ext_inode+88]
        or      edx,[fs_ext_inode+92]
        or      edx,[fs_ext_inode+96]
        jnz     fs_ext_tail_indirect
        mov     ecx,11
.direct:
        lea     r8,[fs_ext_inode+40+rcx*4]
        mov     edx,[r8]
        test    edx,edx
        jnz     fs_ext_extent_tail_record.bounds
        dec     ecx
        jns     .direct
        jmp     fs_ext_extent_tail_record.empty
.extent:
        lea     r8,[fs_ext_inode+40]
        cmp     word [r8],0xf30a
        jne     fs_ext_extent_tail_record.invalid
        cmp     word [r8+6],0
        jne     fs_ext_tail_extent_tree
        movzx   eax,word [r8+2]
        cmp     eax,4
        ja      fs_ext_extent_tail_record.invalid
        cmp     ax,[r8+4]
        ja      fs_ext_extent_tail_record.invalid
        test    eax,eax
        jz      fs_ext_extent_tail_record.empty
        imul    eax,12
        add     r8,rax
fs_ext_extent_tail_record:
        movzx   eax,word [r8+4]
        cmp     eax,32768
        jbe     .length
        sub     eax,32768
.length:
        test    eax,eax
        jz      .invalid
        dec     eax
        mov     ecx,[r8]
        add     ecx,eax
        jc      .invalid
        movzx   edx,word [r8+6]
        shl     rdx,32
        mov     r9d,[r8+8]
        or      rdx,r9
        jz      .invalid
        add     rdx,rax
.bounds:
        xor     r9d,r9d
        cmp     rdx,[fs_ext_blocks]
        jae     .invalid
        xor     eax,eax
        ret
.empty:
        xor     edx,edx
        xor     eax,eax
        ret
.invalid:
        mov     eax,FS_EIO
        ret

fs_ext_tail_indirect:
        fs_enter
        sub     rsp,16
        mov     ebx,[fs_ext_block_size]
        shr     ebx,2
        mov     r14,rbx
        mov     ebp,12
        mov     r15d,1
        lea     r13,[fs_ext_inode+88]
        mov     edx,[r13]
        cmp     dword [r13+4],0
        je      .triple
        add     r13,4
        mov     edx,[r13]
        add     rbp,r14
        imul    r14,rbx
        inc     r15d
.triple:
        cmp     dword [fs_ext_inode+96],0
        je      .root
        lea     r13,[fs_ext_inode+96]
        mov     edx,[r13]
        mov     r14,rbx
        lea     rbp,[rbx+12]
        imul    r14,rbx
        add     rbp,r14
        imul    r14,rbx
        mov     r15d,3
.root:
        xor     edi,edi
        xor     esi,esi
.read:
        cmp     esi,0
        je      .verify
        cmp     edx,[rsp+32]
        je      .invalid
        cmp     esi,1
        je      .verify
        cmp     edx,[rsp+36]
        je      .invalid
.verify:
        call    fs_ext_prepare_release
        test    eax,eax
        jnz     .out
        mov     r12,rdx
        mov     [rsp+32+rsi*4],edx
        inc     esi
        mov     r8d,[fs_ext_block_size]
        mov     rcx,r8
        imul    rcx,r12
        lea     rdx,[fs_ext_tree]
        call    fs_ext_bytes_read
        test    eax,eax
        jnz     .out
        mov     ecx,ebx
.next:
        dec     ecx
        js      .table
        mov     edx,[fs_ext_tree+rcx*4]
        test    edx,edx
        jz      .next
        cmp     rdx,[fs_ext_blocks]
        jae     .invalid
        mov     r13d,[fs_ext_block_size]
        imul    r13,r12
        lea     r13,[r13+rcx*4]
        mov     [rsp+44],edx
        mov     r12,rcx
        mov     rax,r14
        xor     edx,edx
        div     rbx
        mov     r14,rax
        imul    r12,r14
        add     rbp,r12
        mov     edx,[rsp+44]
        mov     edi,1
        dec     r15d
        jnz     .read
        cmp     edx,[rsp+32]
        je      .invalid
        cmp     esi,1
        je      .leaf
        cmp     edx,[rsp+36]
        je      .invalid
        cmp     esi,2
        je      .leaf
        cmp     edx,[rsp+40]
        je      .invalid
.leaf:
        mov     rcx,rbp
        mov     r8,r13
        mov     r9d,edi
        xor     eax,eax
        jmp     .out
.table:
        mov     rcx,rbp
        mov     rdx,r12
        mov     r8,r13
        lea     r9d,[rdi+2]
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,16
        fs_leave
        ret

; RDX block about to be unlinked. Load verified allocation metadata and
; confirm that incrementing its free counters will remain representable.
fs_ext_prepare_release:
        fs_enter
        mov     r12,rdx
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .out
        lea     rbx,[fs_ext_super_buf]
        mov     eax,[rbx+0xc]
        cmp     dword [fs_ext_desc_size],32
        je      .super_count
        mov     edx,[rbx+0x158]
        shl     rdx,32
        or      rax,rdx
.super_count:
        inc     rax
        cmp     rax,[fs_ext_blocks]
        jae     .invalid
        cmp     dword [fs_ext_desc_size],32
        jne     .group
        shr     rax,32
        jnz     .invalid
.group:
        mov     r13d,[rbx+0x20]
        test    r13d,7
        jnz     .invalid
        mov     rax,r12
        mov     edx,[rbx+0x14]
        sub     rax,rdx
        jc      .invalid
        xor     edx,edx
        div     r13
        mov     [fs_ext_alloc_group],eax
        mov     [fs_ext_alloc_bit],edx
        shr     rax,32
        jnz     .invalid
        mov     ecx,[fs_ext_alloc_group]
        call    fs_ext_read_group_desc
        test    eax,eax
        jnz     .out
        test    word [fs_ext_desc+18],2 ; BLOCK_UNINIT
        jnz     .invalid
        cmp     dword [fs_ext_desc_size],32
        je      .group_count
        cmp     word [fs_ext_desc+44],0
        jne     .invalid
.group_count:
        movzx   eax,word [fs_ext_desc+12]
        cmp     rax,r13
        jae     .invalid
        call    fs_ext_read_group_bitmap
        test    eax,eax
        jnz     .out
        mov     ecx,[fs_ext_alloc_bit]
        lea     rdx,[fs_ext_alloc_bitmap_data]
        bt      dword [rdx],ecx
        jnc     .invalid
        mov     rdx,r12
        call    fs_ext_check_data_block
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
