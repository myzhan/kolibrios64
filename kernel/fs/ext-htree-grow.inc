; ECX parent inode, R8 name, R9D length. Grow the index as needed and
; split a leaf before retrying the ordinary directory slot lookup.
fs_ext_split_dir_slot:
        fs_enter
        mov     r12d,ecx
        mov     r13,r8
        mov     r14d,r9d
        xor     r15d,r15d
.select:
        mov     ecx,r12d
        call    fs_ext_object
        test    eax,eax
        jnz     .out
        mov     ecx,r12d
        mov     rdx,[fs_ext_size]
        mov     r8,r13
        mov     r9d,r14d
        call    fs_ext_index_leaf_for_name
        test    eax,eax
        jnz     .out
        xor     ebx,ebx
        movzx   ebp,byte [fs_ext_htree_levels]
.full_parent:
        cmp     byte [fs_ext_htree_full+rbx],0
        je      .parent_ready
        cmp     ebx,ebp
        je      .grow_root
        inc     ebx
        jmp     .full_parent
.grow_root:
        xor     eax,eax
        test    dword [fs_ext_features],EXT_INCOMPAT_LARGEDIR
        setnz   al
        cmp     ebp,eax
        ja      .unsupported
        inc     ebx
.parent_ready:
        test    r15d,r15d
        jnz     .grow
        lea     ecx,[rbx+1]            ; new index blocks plus the leaf
        call    fs_ext_find_nth_free_block
        test    eax,eax
        jnz     .out
        mov     r15d,1
.grow:
        test    ebx,ebx
        jz      .leaf
        mov     ecx,r12d
        lea     edx,[rbx-1]
        call    fs_ext_split_htree_index
        test    eax,eax
        jnz     .out
        jmp     .select
.leaf:
        mov     ecx,r12d
        lea     edx,[r14+11]
        and     edx,not 3
        call    fs_ext_split_htree_leaf
        test    eax,eax
        jnz     .out
        mov     ecx,r12d
        mov     rdx,[fs_ext_size]
        mov     r8,r13
        mov     r9d,r14d
        call    fs_ext_find_dir_slot
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; ECX directory inode, EDX logical directory block. Read into dir_data.
; With metadata checksums, verify the expected index regardless of level.
fs_ext_read_htree_index:
        fs_enter
        mov     r12d,edx
        mov     r8d,[fs_ext_block_size]
        mov     r9,r8
        imul    r9,r12
        lea     rdx,[fs_ext_dir_data]
        call    fs_ext_read_data
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .out
        mov     ecx,r12d
        call    fs_ext_directory_csum
.out:
        fs_leave
        ret

; ECX logical directory block. Seal and store the staged index block.
fs_ext_store_htree_index:
        fs_enter
        mov     r12d,ecx
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .map
        call    fs_ext_reseal_index
        test    eax,eax
        jnz     .out
.map:
        mov     ecx,r12d
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     r8d,[fs_ext_block_size]
        mov     rcx,r8
        imul    rcx,rdx
        lea     rdx,[fs_ext_dir_data]
        call    fs_ext_store_bytes
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RDX prepared full directory block. The directory inode is in scratch.
; Append the block and return the new logical block number in EDX.
fs_ext_append_htree_block:
        fs_enter
        mov     r12,rdx
        mov     r13d,[fs_ext_block_size]
        mov     rax,[fs_ext_size]
        lea     r14,[rax+r13]
        test    dword [fs_ext_features],EXT_INCOMPAT_LARGEDIR
        jnz     .divide
        mov     edx,0xffffffff
        cmp     r14,rdx
        ja      .large
.divide:
        xor     edx,edx
        div     r13
        test    edx,edx
        jnz     .invalid
        cmp     rax,0x0fffffff
        ja      .large
        mov     r15,rax
        mov     rcx,rax
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .invalid
        test    r9d,r9d
        jnz     .invalid
        mov     rcx,r15
        mov     rdx,r12
        xor     r8d,r8d
        mov     r9,r13
        mov     r10,r14
        call    fs_ext_allocate_data
        mov     edx,r15d
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.large:
        mov     eax,FS_EOVERFLOW
.out:
        fs_leave
        ret

; After verifying the tree and capacity, leave a failed transaction dirty.
fs_ext_begin_htree_edit:
        fs_enter
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .out
        xor     edx,edx
        call    fs_ext_store_super
        test    eax,eax
        jnz     .out
        mov     byte [fs_ext_namespace_dirty],1
.out:
        fs_leave
        ret

; EAX final status. Do not clean the superblock after a failed edit.
fs_ext_finish_htree_edit:
        fs_enter
        test    eax,eax
        jnz     .failed
        mov     edx,EXT_STATE_CLEAN
        call    fs_ext_store_super
        test    eax,eax
        jz      .out
.failed:
        mov     byte [fs_write_failed],1
.out:
        mov     byte [fs_ext_namespace_dirty],0
        fs_leave
        ret

; RCX staged new internal block. Set the fake dirent and its index limit.
fs_ext_init_htree_index:
        fs_enter
        mov     rbx,rcx
        mov     rdi,rcx
        mov     ebp,[fs_ext_block_size]
        mov     ecx,ebp
        shr     ecx,3
        xor     eax,eax
        rep     stosq
        mov     [rbx+4],bp
        lea     eax,[rbp-8]
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .limit
        sub     eax,8
.limit:
        shr     eax,3
        mov     [rbx+8],ax
        fs_leave
        ret

; ECX directory inode, EDX bottom-up level of the parent index,
; R8D new separator hash, R9D new logical block number.
fs_ext_insert_htree_index:
        fs_enter
        mov     r12d,edx
        mov     r13d,r8d
        mov     r14d,r9d
        mov     ebp,[fs_ext_htree_path+rdx*4]
        mov     edx,ebp
        call    fs_ext_read_htree_index
        test    eax,eax
        jnz     .out
        mov     ecx,8
        mov     eax,32
        test    ebp,ebp
        cmovz   ecx,eax
        lea     rbx,[fs_ext_dir_data+rcx]
        movzx   eax,word [rbx+2]
        cmp     ax,[rbx]
        jae     .invalid
        movzx   edx,word [fs_ext_htree_slots+r12*2]
        lea     r15,[fs_ext_dir_data+rdx+8]
        lea     rsi,[rbx+rax*8]
        cmp     r15,rsi
        ja      .invalid
        ; Move complete entries to the right before writing the separator.
        lea     rdi,[rsi+8]
.shift:
        cmp     rsi,r15
        je      .insert
        sub     rsi,8
        sub     rdi,8
        mov     rax,[rsi]
        mov     [rdi],rax
        jmp     .shift
.insert:
        mov     [r15],r13d
        mov     [r15+4],r14d
        inc     word [rbx+2]
        mov     ecx,ebp
        call    fs_ext_store_htree_index
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX directory inode, EDX bottom-up index level. Promote a full root
; or split a full interior node, in its own directory transaction.
fs_ext_split_htree_index:
        fs_enter
        sub     rsp,32
        mov     r12d,ecx
        mov     r13d,edx
        mov     ebp,[fs_ext_htree_path+rdx*4]
        mov     edx,ebp
        call    fs_ext_read_htree_index
        test    eax,eax
        jnz     .out
        lea     rbx,[fs_ext_dir_data+8]
        lea     rax,[fs_ext_dir_data+32]
        test    ebp,ebp
        cmovz   rbx,rax
        movzx   eax,word [rbx+2]
        cmp     eax,2
        jb      .invalid
        xor     ecx,ecx
        test    ebp,ebp
        jz      .count
        mov     ecx,eax
        shr     ecx,1
.count:
        mov     r14d,ecx
        sub     eax,ecx
        mov     r15d,eax
        lea     rdx,[rbx+rcx*8]
        mov     [rsp+32],rdx
        mov     eax,[rdx]
        mov     [rsp+40],eax
        lea     rcx,[fs_ext_htree_right]
        call    fs_ext_init_htree_index
        lea     rdi,[fs_ext_htree_right+8]
        ; Copy the implicit first key too, then restore limit/count.
        movzx   eax,word [rdi]
        mov     rsi,[rsp+32]
        mov     ecx,r15d
        rep     movsq
        mov     [fs_ext_htree_right+8],ax
        mov     [fs_ext_htree_right+10],r15w
        call    fs_ext_begin_htree_edit
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .append
        lea     rcx,[fs_ext_htree_right]
        mov     edx,8
        call    fs_ext_seal_htree_buffer
.append:
        lea     rdx,[fs_ext_htree_right]
        call    fs_ext_append_htree_block
        test    eax,eax
        jnz     .finish
        mov     [rsp+44],edx
        test    ebp,ebp
        jz      .root
        mov     [rbx+2],r14w
        mov     rdi,[rsp+32]
        mov     ecx,r15d
        xor     eax,eax
        rep     stosq
        mov     ecx,ebp
        call    fs_ext_store_htree_index
        test    eax,eax
        jnz     .finish
        mov     ecx,r12d
        lea     edx,[r13+1]
        mov     r8d,[rsp+40]
        mov     r9d,[rsp+44]
        call    fs_ext_insert_htree_index
        jmp     .finish
.root:
        inc     byte [fs_ext_dir_data+30]
        mov     word [rbx+2],1
        mov     eax,[rsp+44]
        mov     [rbx+4],eax
        lea     rdi,[rbx+8]
        lea     ecx,[r15-1]
        xor     eax,eax
        rep     stosq
        xor     ecx,ecx
        call    fs_ext_store_htree_index
.finish:
        call    fs_ext_finish_htree_edit
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,32
        fs_leave
        ret

; RCX staged root or index block, EDX first index entry offset.
fs_ext_seal_htree_buffer:
        fs_enter
        mov     rbx,rcx
        movzx   eax,word [rbx+rdx]
        lea     r12,[rdx+rax*8]
        add     r12,rbx
        movzx   eax,word [rbx+rdx+2]
        lea     ecx,[rdx+rax*8]
        mov     rdx,rbx
        mov     eax,[fs_ext_inode_seed]
        call    fs_ext_crc32c
        mov     qword [r12],0
        mov     rdx,r12
        mov     ecx,8
        call    fs_ext_crc32c
        mov     [r12+4],eax
        fs_leave
        ret

; ECX directory inode, EDX bytes needed for the incoming record. Split a
; full leaf and record the new hash boundary in its parent index.
fs_ext_split_htree_leaf:
        fs_enter
        mov     r12d,ecx
        mov     r13d,edx
        mov     ebp,[fs_ext_htree_leaf]
        mov     r8d,[fs_ext_block_size]
        mov     r9,r8
        imul    r9,rbp
        lea     rdx,[fs_ext_dir_data]
        call    fs_ext_read_data
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .map
        call    fs_ext_directory_leaf_csum
        test    eax,eax
        jnz     .out
.map:
        xor     ecx,ecx
        call    fs_ext_map_htree_dirents
        test    eax,eax
        jnz     .out
        mov     r14d,edx
        mov     ecx,r13d
        call    fs_ext_choose_htree_split
        test    eax,eax
        jnz     .out
        mov     [rsp+32],edx           ; left record count
        mov     r15d,r8d               ; separator, including collision bit
        lea     rcx,[fs_ext_htree_left]
        lea     rdx,[fs_ext_htree_map]
        mov     r8d,[rsp+32]
        call    fs_ext_pack_htree_dirents
        lea     rcx,[fs_ext_htree_right]
        mov     eax,[rsp+32]
        lea     rdx,[fs_ext_htree_map+rax*8]
        mov     r8d,r14d
        sub     r8d,eax
        call    fs_ext_pack_htree_dirents
        mov     ecx,ebp
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     ebx,[fs_ext_block_size]
        imul    rbx,rdx
        call    fs_ext_begin_htree_edit
        test    eax,eax
        jnz     .out
        lea     rdx,[fs_ext_htree_right]
        call    fs_ext_append_htree_block
        test    eax,eax
        jnz     .finish
        mov     r14d,edx
        mov     rcx,rbx
        lea     rdx,[fs_ext_htree_left]
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .finish
        mov     ecx,r12d
        xor     edx,edx
        mov     r8d,r15d
        mov     r9d,r14d
        call    fs_ext_insert_htree_index
.finish:
        call    fs_ext_finish_htree_edit
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX first byte to scan. Build and sort {hash, source offset, packed
; size} from the live entries. Return EDX count and R8D packed bytes.
fs_ext_map_htree_dirents:
        fs_enter
        lea     rbx,[fs_ext_dir_data]
        lea     r12,[fs_ext_htree_map]
        mov     r13d,[fs_ext_block_size]
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .first
        sub     r13d,12
.first:
        mov     ebp,ecx
        xor     r14d,r14d
        xor     r15d,r15d
.scan:
        cmp     ebp,r13d
        je      .sort
        lea     eax,[rbp+8]
        cmp     eax,r13d
        ja      .invalid
        lea     rsi,[rbx+rbp]
        movzx   eax,word [rsi+4]
        cmp     eax,8
        jb      .invalid
        test    eax,3
        jnz     .invalid
        lea     edi,[rbp+rax]
        cmp     edi,r13d
        ja      .invalid
        cmp     dword [rsi],0
        je      .advance
        movzx   edx,byte [rsi+6]
        test    edx,edx
        jz      .invalid
        lea     ecx,[rdx+11]
        and     ecx,not 3
        cmp     ecx,eax
        ja      .invalid
        mov     [r12+r14*8+4],bp
        mov     [r12+r14*8+6],cx
        add     r15d,ecx
        lea     rcx,[rsi+8]
        xor     eax,eax
.validate:
        cmp     byte [rcx+rax],0
        je      .invalid
        cmp     byte [rcx+rax],'/'
        je      .invalid
        inc     eax
        cmp     eax,edx
        jb      .validate
        movzx   r8d,byte [fs_ext_htree_version]
        call    fs_ext_dirhash
        test    eax,eax
        jnz     .out
        mov     [r12+r14*8],edx
        inc     r14d
.advance:
        mov     ebp,edi
        jmp     .scan
.sort:
        cmp     r14d,2
        jb      .invalid
        mov     ecx,1
.sort_next:
        lea     rdx,[r12+rcx*8]
        mov     rax,[rdx]
.shift:
        cmp     rdx,r12
        je      .place
        cmp     eax,[rdx-8]
        jae     .place
        mov     r8,[rdx-8]
        mov     [rdx],r8
        sub     rdx,8
        jmp     .shift
.place:
        mov     [rdx],rax
        inc     ecx
        cmp     ecx,r14d
        jb      .sort_next
        mov     edx,r14d
        mov     r8d,r15d
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX incoming record size, EDX count, R8D packed bytes. Return EDX
; records to keep on the left and R8D separator for the new right block.
fs_ext_choose_htree_split:
        fs_enter
        mov     r12d,ecx
        mov     r13d,edx
        mov     r14d,r8d
        lea     rbx,[fs_ext_htree_map]
        mov     r15d,[fs_ext_block_size]
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .first
        sub     r15d,12
.first:
        xor     ebp,ebp                ; left packed bytes
        xor     esi,esi                ; best split
        mov     edx,0xffffffff        ; best imbalance
        mov     ecx,1
.next:
        movzx   eax,word [rbx+rcx*8-2]
        add     ebp,eax
        mov     eax,[rbx+rcx*8]
        xor     r8d,r8d
        cmp     eax,[rbx+rcx*8-8]
        sete    r8b
        or      eax,r8d                ; continuation for equal hashes
        mov     r9d,r14d
        sub     r9d,ebp
        mov     r10d,ebp
        cmp     [fs_ext_htree_hash],eax
        jae     .right
        add     r10d,r12d
        jmp     .check
.right:
        add     r9d,r12d
.check:
        cmp     r10d,r15d
        ja      .advance
        cmp     r9d,r15d
        ja      .advance
        lea     r11d,[rbp+rbp]
        sub     r11d,r14d
        jns     .compare
        neg     r11d
.compare:
        cmp     r11d,edx
        jae     .advance
        mov     edx,r11d
        mov     esi,ecx
        mov     edi,eax
.advance:
        inc     ecx
        cmp     ecx,r13d
        jb      .next
        test    esi,esi
        jz      .full
        mov     edx,esi
        mov     r8d,edi
        xor     eax,eax
        jmp     .out
.full:
        mov     eax,FS_ENOMEM
.out:
        fs_leave
        ret

; RCX destination block, RDX first sorted record, R8D record count.
fs_ext_pack_htree_dirents:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     r14d,r8d
        mov     r13d,[fs_ext_block_size]
        mov     rdi,rbx
        mov     ecx,r13d
        shr     ecx,3
        xor     eax,eax
        rep     stosq
        mov     rdi,rbx
.next:
        mov     rbp,rdi
        movzx   eax,word [r12+4]
        lea     rsi,[fs_ext_dir_data+rax]
        movzx   ecx,word [r12+6]
        mov     edx,ecx
        shr     ecx,2
        rep     movsd
        mov     [rbp+4],dx
        add     r12,8
        dec     r14d
        jnz     .next
        mov     rax,rbx
        sub     rax,rbp
        add     eax,r13d
        call    fs_ext_make_dir_tail
        mov     [rbp+4],ax
        mov     rcx,rbx
        call    fs_ext_reseal_directory_buffer
        fs_leave
        ret

; ECX a full single-block linear directory, R8 new name, R9D length.
; Build the indexed root and one or two leaves in one dirty transaction.
fs_ext_convert_htree:
        fs_enter
        sub     rsp,32
        mov     r12d,ecx
        mov     r13,r8
        mov     r14d,r9d
        mov     r15d,[fs_ext_block_size]
        movzx   ebx,byte [fs_ext_super_buf+0xfc]
        mov     [fs_ext_htree_version],bl
        mov     rcx,r13
        mov     edx,r14d
        mov     r8d,ebx
        call    fs_ext_dirhash
        test    eax,eax
        jnz     .out
        mov     [fs_ext_htree_hash],edx
        mov     ecx,r12d
        call    fs_ext_get_dotdot
        test    eax,eax
        jnz     .out
        mov     [rsp+32],edx           ; parent inode
        mov     al,[fs_ext_dir_data+7]
        mov     [rsp+36],al
        mov     al,[fs_ext_dir_data+r8+7]
        mov     [rsp+37],al
        movzx   ecx,word [fs_ext_dir_data+r8+4]
        test    ecx,3
        jnz     .invalid
        add     ecx,r8d
        call    fs_ext_map_htree_dirents
        test    eax,eax
        jnz     .out
        mov     [rsp+40],edx           ; total and left entry counts
        mov     [rsp+44],edx
        mov     dword [rsp+48],0       ; optional separator for the second leaf
        lea     ecx,[r14+11]
        and     ecx,not 3
        mov     eax,r15d
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .room
        sub     eax,12
.room:
        sub     eax,r8d
        cmp     eax,ecx
        jae     .preflight
        call    fs_ext_choose_htree_split
        test    eax,eax
        jnz     .out
        mov     [rsp+44],edx
        mov     [rsp+48],r8d
.preflight:
        mov     ecx,1
        cmp     dword [rsp+48],0
        je      .free_blocks
        inc     ecx
.free_blocks:
        call    fs_ext_find_nth_free_block
        test    eax,eax
        jnz     .out
        lea     rcx,[fs_ext_htree_left]
        lea     rdx,[fs_ext_htree_map]
        mov     r8d,[rsp+44]
        call    fs_ext_pack_htree_dirents
        cmp     dword [rsp+48],0
        je      .root
        lea     rcx,[fs_ext_htree_right]
        mov     eax,[rsp+44]
        lea     rdx,[fs_ext_htree_map+rax*8]
        mov     r8d,[rsp+40]
        sub     r8d,eax
        call    fs_ext_pack_htree_dirents

.root:
        lea     rdi,[fs_ext_dir_data]
        mov     ecx,r15d
        shr     ecx,3
        xor     eax,eax
        rep     stosq
        mov     [fs_ext_dir_data],r12d
        mov     word [fs_ext_dir_data+4],12
        mov     byte [fs_ext_dir_data+6],1
        mov     al,[rsp+36]
        mov     [fs_ext_dir_data+7],al
        mov     byte [fs_ext_dir_data+8],'.'
        mov     eax,[rsp+32]
        mov     [fs_ext_dir_data+12],eax
        lea     eax,[r15-12]
        mov     [fs_ext_dir_data+16],ax
        mov     byte [fs_ext_dir_data+18],2
        mov     al,[rsp+37]
        mov     [fs_ext_dir_data+19],al
        mov     word [fs_ext_dir_data+20],'..'
        mov     [fs_ext_dir_data+28],bl
        mov     byte [fs_ext_dir_data+29],8
        lea     eax,[r15-32]
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .index
        sub     eax,8
.index:
        shr     eax,3
        mov     [fs_ext_dir_data+32],ax
        mov     word [fs_ext_dir_data+34],1
        mov     dword [fs_ext_dir_data+36],1
        mov     eax,[rsp+48]
        test    eax,eax
        jz      .begin
        inc     word [fs_ext_dir_data+34]
        mov     [fs_ext_dir_data+40],eax
        mov     dword [fs_ext_dir_data+44],2
.begin:
        call    fs_ext_begin_htree_edit
        test    eax,eax
        jnz     .out
        lea     rdx,[fs_ext_htree_left]
        call    fs_ext_append_htree_block
        test    eax,eax
        jnz     .finish
        cmp     dword [rsp+48],0
        je      .store_root
        lea     rdx,[fs_ext_htree_right]
        call    fs_ext_append_htree_block
        test    eax,eax
        jnz     .finish
.store_root:
        or      dword [fs_ext_inode+32],EXT_INODE_INDEX
        xor     ecx,ecx
        call    fs_ext_store_htree_index
        test    eax,eax
        jnz     .finish
        call    fs_ext_stamp_inode
.finish:
        call    fs_ext_finish_htree_edit
        test    eax,eax
        jnz     .out
        mov     ecx,r12d
        mov     rdx,[fs_ext_size]
        mov     r8,r13
        mov     r9d,r14d
        call    fs_ext_find_dir_slot
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,32
        fs_leave
        ret
