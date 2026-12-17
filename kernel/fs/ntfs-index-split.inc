; Split a leaf into unused slots and replace its external ancestors.
; Publishing the FILE that owns the I30 metadata switches to the new path.
;
; RCX parent child entry, RDX full leaf header, R8 insertion address,
; R9 child reference, R10 child FILE_NAME. RDX returns the new allocation
; attribute, R8 preceding LCN, R9/R11 the leaf stream offsets, R10 the
; number of clusters to claim, and RCX the new branch offset or -1.
NTFS_SPLIT_RAISE_ROOT = -128
NTFS_SPLIT_PUBLISH_BRIDGE = 1
NTFS_SPLIT_PUBLISH_TAIL = 2
NTFS_SPLIT_PUBLISH_HEAD = 4
NTFS_SPLIT_PUBLISH_BITMAP = 8
NTFS_SPLIT_PUBLISH_LIST = 16
NTFS_SPLIT_EXTENT_ARENA_BYTES = 2 * NTFS_MAX_RECORD
NTFS_SPLIT_LIST_ENTRY_BYTES = 40

fs_ntfs_plan_leaf_split:
        xor     eax,eax
; RAX = rename growth plan with the detached source snapshots.
fs_ntfs_plan_rename_leaf_split:
        fs_enter
        sub     rsp,48
        mov     [rsp+32],rcx
        mov     [rsp+40],rdx
        mov     [rsp+48],r8
        mov     [rsp+56],r9
        mov     [fs_ntfs_split_indexed_ref],r9
        mov     [rsp+64],r10
        mov     [rsp+72],rax
        mov     qword [fs_ntfs_cow_branch_tail],0
        xor     r11d,r11d
        call    fs_ntfs_prepare_leaf_split
        cmp     eax,NTFS_SPLIT_RAISE_ROOT
        jne     .out
        call    fs_ntfs_discard_resize_indexes
        mov     qword [fs_ntfs_cow_branch_tail],0
        mov     rcx,[rsp+32]
        mov     rdx,[rsp+40]
        mov     r8,[rsp+48]
        mov     r9,[rsp+56]
        mov     r10,[rsp+64]
        mov     rax,[rsp+72]
        mov     r11d,1
        call    fs_ntfs_prepare_leaf_split
.out:
        add     rsp,48
        fs_leave
        ret

fs_ntfs_prepare_leaf_split:
        fs_enter
        sub     rsp,240
        mov     [rsp+256],rax       ; optional rename growth plan
        mov     qword [rsp+264],0   ; original resident bitmap during rename
        mov     qword [rsp+272],0   ; bytes appended to the allocation mapping
        mov     byte [fs_ntfs_split_pending],0
        mov     dword [fs_ntfs_split_list_mapping+4],0
        mov     qword [fs_ntfs_split_list_retired],0
        mov     dword [fs_ntfs_split_extent_count],0
        mov     qword [rsp+96],0     ; root needs only a child move if zero
        mov     qword [rsp+224],0    ; first child being installed in root
        mov     qword [rsp+248],-1   ; optional lifted root slot index
        mov     dword [rsp+192],2    ; how many new blocks must be staged
        mov     [rsp+196],r11d       ; force a taller root on a retry
        mov     qword [rsp+208],-1   ; optional new branch stream offset
        mov     [rsp+32],r10         ; new FILE_NAME
        mov     [rsp+40],rcx         ; direct parent child entry
        mov     r13,rdx
        mov     r14,r8
        mov     r15,r9
        mov     rax,[r13-8]
        mov     [rsp+80],rax         ; old leaf VCN
        lea     rbx,[fs_ntfs_split_parent]
        mov     rsi,[fs_ntfs_insert_root_buffer]
        mov     rdi,rbx
        mov     ecx,[fs_ntfs_record_bytes]
        rep     movsb

        call    fs_ntfs_prepare_split_mapping
        test    eax,eax
        jnz     .out
        mov     rcx,rbx
        mov     edx,NTFS_INDEX_ROOT
        mov     r8d,NTFS_INDEX_NAME
        movzx   r9d,word [fs_ntfs_insert_root_instance]
        call    fs_ntfs_attribute_instance
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     [rsp+88],rdx         ; staged root attribute
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jz      .invalid
        lea     rbp,[r8+16]
        test    dword [rbp+8],7
        jnz     .invalid
        mov     rdx,[rsp+40]
        sub     rdx,[fs_ntfs_insert_root_buffer]
        mov     eax,[fs_ntfs_record_bytes]
        cmp     rdx,rax
        jae     .unsupported
        lea     rdx,[rbx+rdx]
        mov     [rsp+40],rdx
        mov     eax,[rbp]
        lea     rcx,[rbp+rax]
        cmp     rdx,rcx
        jb      .invalid
        mov     eax,[rbp+4]
        lea     rcx,[rbp+rax]
        lea     rax,[rdx+24]
        cmp     rax,rcx
        ja      .invalid
        movzx   eax,word [rdx+8]
        cmp     eax,24
        jb      .invalid
        lea     rsi,[rdx+rax]
        cmp     rsi,rcx
        ja      .invalid
        mov     rax,[rsi-8]
        cmp     dword [fs_ntfs_insert_ancestors],0
        jne     .check_root_branch
        cmp     rax,[rsp+80]
        jne     .invalid
        jmp     .merge_keys
.check_root_branch:
        call    fs_ntfs_split_vcn_unit
        mov     rdx,[fs_ntfs_insert_path]
        shr     rdx,cl
        cmp     rax,rdx
        jne     .invalid
        lea     rax,[rsi-8]
        mov     [rsp+216],rax        ; resident root's redirected child

.merge_keys:
        ; Merge the added key with the existing leaf's sorted keys.
        lea     rdi,[fs_ntfs_split_entries]
        mov     eax,[r13]
        lea     rsi,[r13+rax]
        mov     rcx,r14
        sub     rcx,rsi
        rep     movsb
        mov     rsi,[rsp+32]
        movzx   ecx,byte [rsi+64]
        lea     ecx,[rcx*2+66]
        lea     edx,[rcx+23]
        and     edx,-8
        mov     [rdi],r15
        mov     [rdi+8],dx
        mov     [rdi+10],cx
        mov     dword [rdi+12],0
        lea     r10,[rdi+rdx]
        add     rdi,16
        rep     movsb
        mov     rcx,r10
        sub     rcx,rdi
        xor     eax,eax
        rep     stosb
        mov     eax,[r13+4]
        lea     rcx,[r13+rax-16]
        sub     rcx,r14
        mov     rsi,r14
        rep     movsb
        lea     rsi,[fs_ntfs_split_entries]
        mov     r12,rdi
        sub     r12,rsi               ; total merged key bytes
        mov     rax,r12
        shr     rax,1
        lea     rcx,[rsi+rax]
.pick_median:
        movzx   edx,word [rsi+8]
        lea     rax,[rsi+rdx]
        cmp     rax,rcx
        ja      .median
        mov     rsi,rax
        jmp     .pick_median
.median:
        mov     [rsp+48],rsi
        mov     [rsp+56],rdx
        mov     [rsp+232],rsi        ; original leaf median (kept for right leaf)
        mov     [rsp+240],rdx
        lea     rdx,[fs_ntfs_split_entries]
        sub     rsi,rdx
        mov     [rsp+64],rsi         ; bytes before the median
        sub     rdi,rax
        mov     [rsp+72],rdi         ; bytes after the median

        ; Make room for the promoted key and its child pointer.
        cmp     dword [fs_ntfs_insert_ancestors],0
        jne     .stage_external_parent
.prepare_root:
        cmp     dword [rsp+196],0
        jne     .raise_root
        mov     eax,[rbp+4]
        add     eax,[rsp+56]
        add     eax,8
        sub     eax,[rbp+8]
        jbe     .insert_separator
        mov     r8d,eax
        mov     rcx,rbx
        mov     rdx,[rsp+88]
        call    fs_ntfs_expand_file_attribute
        cmp     eax,FS_ENOTSUP
        je      .raise_root
        test    eax,eax
        jnz     .out
        add     [rbp+8],r8d
        mov     rdx,[rsp+88]
        add     [rdx+16],r8d
        jmp     .insert_separator
.stage_external_parent:
        call    fs_ntfs_split_allocation
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rcx,rdx
        mov     rdx,[rsp+48]
        mov     r8,[rsp+56]
        mov     r9,[rsp+80]
        mov     r10,[rsp+256]
        call    fs_ntfs_plan_branch_splits
        test    eax,eax
        jnz     .out
        mov     [rsp+192],r9d
        mov     [rsp+224],r10
        test    r8,r8
        jz      .allocation
        mov     [rsp+48],rdx
        mov     [rsp+56],r8
        jmp     .prepare_root
.insert_separator:
        mov     r14,[rsp+40]
        mov     edx,[rsp+56]
        add     edx,8
        mov     eax,[rbp+4]
        lea     rsi,[rbp+rax-1]
        lea     rdi,[rsi+rdx]
        lea     rcx,[rsi+1]
        sub     rcx,r14
        std
        rep     movsb
        cld
        add     [rbp+4],edx
        mov     rsi,[rsp+48]
        mov     rdi,r14
        mov     rcx,[rsp+56]
        rep     movsb
        mov     [r14+8],dx
        mov     word [r14+12],1
        mov     [rsp+96],rdi         ; separator's new left child pointer
        add     r14,rdx
        movzx   eax,word [r14+8]
        lea     rax,[r14+rax-8]
        mov     [rsp+104],rax        ; updated old key's right child pointer
        jmp     .allocation
.raise_root:
        mov     ecx,[rbp+4]
        sub     ecx,[rbp]
        add     ecx,[rsp+56]
        add     ecx,8
        lea     rdx,[fs_ntfs_split_branch]
        call    fs_ntfs_begin_split_branch
        test    eax,eax
        jnz     .out
        mov     rdi,rdx
        mov     r14,[rsp+40]
        mov     eax,[rbp]
        lea     rsi,[rbp+rax]
        mov     rcx,r14
        sub     rcx,rsi
        rep     movsb
        mov     r15,rdi
        mov     rsi,[rsp+48]
        mov     rcx,[rsp+56]
        rep     movsb
        mov     [rsp+96],rdi
        add     rdi,8
        add     word [r15+8],8
        mov     word [r15+12],1
        movzx   eax,word [r14+8]
        lea     rax,[rdi+rax-8]
        mov     [rsp+104],rax
        mov     eax,[rbp+4]
        lea     rcx,[rbp+rax]
        sub     rcx,r14
        mov     rsi,r14
        rep     movsb

        mov     rcx,rbx
        mov     rdx,[rsp+88]
        mov     r8,rbp
        call    fs_ntfs_reset_split_root
        test    eax,eax
        jnz     .out
        mov     [rsp+216],rdx        ; new root's only child pointer
        mov     eax,[rsp+192]
        mov     [rsp+248],rax
        inc     dword [rsp+192]

.allocation:
        call    fs_ntfs_split_allocation
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     r13,rdx
        cmp     byte [r13+8],1
        jne     .unsupported
        cmp     word [r13+12],0
        jne     .unsupported
        cmp     qword [r13+16],0
        jne     .unsupported
        mov     r12,[r13+48]
        cmp     r12,[r13+56]
        jne     .unsupported
        mov     edx,[fs_ntfs_index_bytes]
        bsf     ecx,edx
        mov     rax,r12
        dec     edx
        test    rax,rdx
        jnz     .invalid
        shr     rax,cl
        mov     edx,0xfffffffe
        sub     edx,[rsp+192]
        cmp     rax,rdx
        ja      .unsupported
        mov     [rsp+120],rax        ; current number of stream slots
        mov     edx,[fs_ntfs_cluster_shift]
        add     edx,9
        mov     esi,9
        cmp     edx,ecx
        cmova   edx,esi
        sub     ecx,edx
        mov     rdx,[rsp+80]
        shr     rdx,cl
        cmp     rdx,rax
        jae     .invalid
        mov     [rsp+80],rdx          ; ordinal of the original slot
        mov     [rsp+176],ecx        ; shift from slot ordinal to VCN

        mov     rcx,[rsp+256]
        test    rcx,rcx
        jz      .get_bitmap
        mov     rdx,[rsp+120]
        call    fs_ntfs_split_original_bitmap
        test    eax,eax
        jnz     .out
        mov     [rsp+264],rdx
.get_bitmap:
        mov     rcx,[fs_ntfs_insert_bitmap_owner]
        cmp     rcx,[fs_ntfs_insert_root_owner]
        je      .bitmap_container
        lea     rdx,[fs_ntfs_split_bitmap_before]
        call    fs_ntfs_read_split_owner
        test    eax,eax
        jnz     .out
        or      byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BITMAP
.bitmap_container:
        call    fs_ntfs_split_bitmap_container
        mov     edx,NTFS_BITMAP
        mov     r8d,NTFS_INDEX_NAME
        movzx   r9d,word [fs_ntfs_insert_bitmap_instance]
        call    fs_ntfs_attribute_instance
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jz      .unsupported
        mov     rax,[rsp+120]
        add     rax,7
        shr     rax,3
        cmp     rax,rdx
        ja      .invalid
        mov     rax,[rsp+80]
        mov     ecx,eax
        and     ecx,7
        shr     rax,3
        movzx   edx,byte [r8+rax]
        bt      edx,ecx
        jnc     .invalid             ; keep the source occupied until commit
        lea     r15,[fs_ntfs_split_slots]
        xor     eax,eax               ; current candidate slot
        xor     r14d,r14d             ; number of selected destinations
.find_slot:
        cmp     rax,[rsp+120]
        jae     .append_slots
        mov     rdx,rax
        shr     rdx,3
        mov     ecx,eax
        and     ecx,7
        movzx   r9d,byte [r8+rdx]
        mov     r10,[rsp+264]
        test    r10,r10
        jz      .test_slot
        or      r9b,[r10+rdx]        ; pruned slots are still live on disk
.test_slot:
        bt      r9d,ecx
        jc      .advance_slot
        mov     [r15+r14*8],rax
        inc     r14d
        cmp     r14d,[rsp+192]
        je      .all_reused
.advance_slot:
        inc     rax
        jmp     .find_slot
.append_slots:
        mov     [r15+r14*8],rax
        inc     rax
        inc     r14d
        cmp     r14d,[rsp+192]
        jb      .append_slots
        jmp     .slots_ready
.all_reused:
        mov     rax,[rsp+120]
.slots_ready:
        mov     [rsp+200],rax         ; number of slots after the split
        mov     eax,[rsp+192]
        mov     [fs_ntfs_cow_slot_count],eax
        mov     r14d,[fs_ntfs_index_bytes]
        mov     rdx,[r15]
        imul    rdx,r14
        mov     [rsp+112],rdx        ; left leaf stream offset
        mov     rdx,[r15+8]
        imul    rdx,r14
        mov     [rsp+184],rdx        ; right leaf stream offset
        mov     ecx,[rsp+176]
        mov     rax,[rsp+224]
        mov     rdx,[r15+rax*8]
        shl     rdx,cl
        mov     r8,[rsp+96]
        test    r8,r8
        jz      .redirect_root
        mov     [r8],rdx
        mov     rdx,[r15+rax*8+8]
        shl     rdx,cl
        mov     r8,[rsp+104]
        mov     [r8],rdx
        mov     rax,[rsp+248]
        cmp     rax,-1
        je      .validate_destinations
        mov     rdx,[r15+rax*8]
        mov     rax,rdx
        imul    rax,r14
        mov     [rsp+208],rax        ; stream offset of the lifted root
        shl     rdx,cl
        mov     [fs_ntfs_split_branch+16],rdx
.redirect_root:
        mov     rax,[rsp+216]
        mov     [rax],rdx
.validate_destinations:
        xor     edi,edi
.validate_next:
        cmp     edi,[rsp+192]
        jae     .extend_mapping
        mov     rdx,[r15+rdi*8]
        imul    rdx,r14
        inc     edi
        mov     r8,[r13+40]
        sub     r8,rdx
        jbe     .validate_next
        cmp     r8,r14
        cmova   r8,r14
        mov     rcx,r13
        call    fs_ntfs_validate_recycled_index
        test    eax,eax
        jz      .validate_next
        jmp     .out

.extend_mapping:
        mov     r14,[r13+40]
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     rax,r14
        shr     rax,cl
        dec     rax
        cmp     [r13+24],rax
        jne     .unsupported         ; additional mapping extents need staged publication
        cmp     r14,r12
        jb      .invalid
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     r8d,1
        shl     r8d,cl
        lea     rax,[r8-1]
        test    r14,rax
        jnz     .invalid
        mov     r12,[rsp+200]
        mov     edx,[fs_ntfs_index_bytes]
        imul    r12,rdx              ; new logical length
        add     rax,r12
        neg     r8
        and     rax,r8
        cmp     rax,r14
        cmovb   rax,r14
        mov     [rsp+128],rax        ; new cluster-rounded length
        sub     rax,r14
        shr     rax,cl
        mov     [rsp+136],rax        ; clusters to claim
        shr     r14,cl               ; existing cluster count
        movzx   eax,word [r13+32]
        cmp     eax,72
        jb      .invalid
        cmp     eax,[r13+4]
        jae     .invalid
        add     rax,r13
        mov     rcx,rax
        xor     r8d,r8d
        xor     edi,edi
.decode:
        mov     edx,[r13+4]
        add     rdx,r13
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .decoded
        cmp     rdx,-1
        je      .unsupported
        add     rdi,r9
        jc      .invalid
        cmp     rdi,r14
        ja      .invalid
        jmp     .decode
.decoded:
        cmp     rdi,r14
        jne     .invalid
        dec     rdi
        cmp     rdi,[r13+24]
        jne     .invalid
        mov     [rsp+144],r8         ; last old run's LCN
        mov     r14,rcx
        sub     r14,r13
        dec     r14                  ; offset of the old terminator
        cmp     qword [rsp+136],0
        je      .allocation_size
        xor     ecx,ecx
        xor     edx,edx
        xor     r8d,r8d
        mov     r9d,1
        call    fs_ntfs_bitmap_transfer
        test    eax,eax
        jnz     .out
        mov     rcx,[rsp+136]
        mov     rdx,[rsp+144]
        call    fs_ntfs_plan_free_runs
        test    eax,eax
        jnz     .out
        mov     r15,rdx
        mov     [rsp+272],rdx
        mov     [fs_ntfs_split_next_free_lcn],r8
        lea     r8,[r14+rdx+7]
        and     r8,-8
        mov     eax,[r13+4]
        sub     r8,rax
        jbe     .pairs
        cmp     r13,fs_ntfs_split_mapping
        jne     .grow_attr
        add     rax,r8
        cmp     rax,NTFS_MAX_RECORD
        ja      .unsupported
        mov     [r13+4],eax
        jmp     .pairs
.grow_attr:
        mov     rcx,rbx
        mov     rdx,r13
        call    fs_ntfs_expand_file_attribute
        cmp     eax,FS_ENOTSUP
        je      .try_taller_root
        test    eax,eax
        jnz     .out
.pairs:
        lea     rdi,[r13+r14]
        lea     rsi,[fs_ntfs_resize_pairs]
        mov     rcx,r15
        rep     movsb
.allocation_size:
        mov     [r13+48],r12
        mov     [r13+56],r12
        mov     rax,[rsp+128]
        mov     [r13+40],rax
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        shr     rax,cl
        dec     rax
        mov     [r13+24],rax

        call    fs_ntfs_split_bitmap_container
        mov     rdx,[rsp+200]
        call    fs_ntfs_extend_split_bitmap
        cmp     eax,FS_ENOTSUP
        je      .try_taller_root
        test    eax,eax
        jnz     .out
        mov     r15,r8
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BITMAP
        jnz     .publish_slots      ; retain the old path in the first bitmap
        mov     rax,[rsp+80]
        call    .retire_slots
        test    eax,eax
        jnz     .invalid
.publish_slots:
        lea     rsi,[fs_ntfs_split_slots]
        mov     edi,[rsp+192]
.set_next:
        mov     rax,[rsi]
        call    .set_slot
        jc      .invalid
        add     rsi,8
        dec     edi
        jnz     .set_next

.build_leaves:
        cmp     r13,fs_ntfs_split_mapping
        jne     .prepare_leaves
        mov     r8,[rsp+200]
        cmp     r8,[rsp+120]
        je      .prepare_leaves
        mov     rdx,[rsp+272]
        lea     rax,[fs_ntfs_resize_pairs+rdx]
        mov     [fs_ntfs_split_list_pairs],rax
        call    fs_ntfs_stage_listed_split
        test    eax,eax
        jnz     .out
.prepare_leaves:
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BITMAP
        jz      .leaf_buffers
        mov     rdx,[rsp+200]
        call    fs_ntfs_stage_final_split_bitmap
        test    eax,eax
        jnz     .out
        mov     r15,r8
        mov     rax,[rsp+80]
        call    .retire_slots
        test    eax,eax
        jnz     .invalid
.leaf_buffers:
        mov     ecx,[rsp+176]
        mov     rdx,[fs_ntfs_split_slots]
        shl     rdx,cl
        lea     rcx,[fs_ntfs_resize_payload]
        lea     r8,[fs_ntfs_split_entries]
        mov     r9,[rsp+64]
        call    fs_ntfs_build_split_leaf
        test    eax,eax
        jnz     .out
        mov     ecx,[rsp+176]
        mov     rdx,[fs_ntfs_split_slots+8]
        shl     rdx,cl
        lea     rcx,[fs_ntfs_resize_index]
        mov     r8,[rsp+232]
        add     r8,[rsp+240]
        mov     r9,[rsp+72]
        call    fs_ntfs_build_split_leaf
        test    eax,eax
        jnz     .out
        mov     rdx,r13
        mov     r8,[rsp+144]
        mov     r9,[rsp+112]
        mov     r10,[rsp+136]
        mov     r11,[rsp+184]
        mov     rcx,[rsp+208]
        jmp     .out
.retire_slots:
        call    .clear_slot
        jnc     .retire_invalid
        lea     rsi,[fs_ntfs_insert_path]
        mov     edi,[fs_ntfs_insert_ancestors]
.retire_branch:
        test    edi,edi
        jz      .retire_done
        mov     rax,[rsi]
        mov     ecx,[fs_ntfs_index_bytes]
        bsf     ecx,ecx
        shr     rax,cl
        call    .clear_slot
        jnc     .retire_invalid
        add     rsi,NTFS_INDEX_PATH_ENTRY
        dec     edi
        jmp     .retire_branch
.retire_done:
        xor     eax,eax
        ret
.retire_invalid:
        mov     eax,FS_EIO
        ret
.clear_slot:
        mov     ecx,eax
        and     ecx,7
        shr     rax,3
        movzx   edx,byte [r15+rax]
        btr     edx,ecx
        mov     [r15+rax],dl
        ret
.set_slot:
        mov     ecx,eax
        and     ecx,7
        shr     rax,3
        movzx   edx,byte [r15+rax]
        bts     edx,ecx
        mov     [r15+rax],dl
        ret
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.try_taller_root:
        cmp     qword [rsp+248],-1
        jne     .unsupported
        cmp     qword [rsp+96],0
        je      .unsupported
        mov     eax,NTFS_SPLIT_RAISE_ROOT
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,240
        fs_leave
        ret

; RCX old allocation extent, RDX recycled slot offset, R8 length.
; Reject a sparse or overlapping run before writing an existing slot.
fs_ntfs_validate_recycled_index:
        fs_enter
        mov     r12,rcx
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     r13,rdx
        shr     r13,cl
        lea     r14,[rdx+r8-1]
        shr     r14,cl
        inc     r14
        movzx   eax,word [r12+32]
        cmp     eax,72
        jb      .invalid
        mov     edx,[r12+4]
        cmp     eax,edx
        jae     .invalid
        lea     rbx,[r12+rax]
        lea     r15,[r12+rdx]
        xor     ebp,ebp               ; previous LCN
        xor     esi,esi               ; first VCN of each run
.next:
        cmp     rsi,r14
        jae     .done
        mov     rdi,rbx
        mov     rcx,rbx
        mov     rdx,r15
        mov     r8,rbp
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .invalid
        cmp     rdx,-1
        je      .invalid
        mov     rbx,rcx
        mov     rbp,r8
        add     rsi,r9
        jc      .invalid
        cmp     rsi,r13
        jbe     .next
        mov     rcx,r12
        mov     r8,rdx
        mov     rdx,rdi
        call    fs_ntfs_check_release_extent
        test    eax,eax
        jz      .next
        jmp     .out
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; ECX is the shift from an index-stream byte offset to its VCN.
fs_ntfs_split_vcn_unit:
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     r8d,1
        shl     r8d,cl
        mov     r9d,9
        cmp     r8d,[fs_ntfs_index_bytes]
        cmova   ecx,r9d
        ret

; For a listed allocation, combine its checked runlists into a temporary
; mapping used to plan and write the split. Stage real extents separately.
fs_ntfs_prepare_split_mapping:
        fs_enter
        mov     dword [fs_ntfs_split_mapping],0
        mov     rcx,[fs_ntfs_insert_dir_owner]
        lea     rdx,[fs_ntfs_directory]
        call    fs_ntfs_load_attribute_list
        test    eax,eax
        jnz     .out
        cmp     dword [fs_ntfs_list_bytes],0
        je      .out
        call    fs_ntfs_flatten_split_mapping
.out:
        fs_leave
        ret

; RBX cloned FILE that owns the root. Return the allocation to use for
; the split in RDX, either the real local attribute or a temporary map.
fs_ntfs_split_allocation:
        lea     rdx,[fs_ntfs_split_mapping]
        xor     eax,eax
        cmp     dword [rdx],NTFS_INDEX_ALLOCATION
        je      .done
        mov     rcx,rbx
        mov     edx,NTFS_INDEX_ALLOCATION
        mov     r8d,NTFS_INDEX_NAME
        movzx   r9d,word [fs_ntfs_insert_alloc_instance]
        jmp     fs_ntfs_attribute_instance
.done:
        ret

fs_ntfs_flatten_split_mapping:
        fs_enter
        sub     rsp,32
        lea     rbx,[fs_ntfs_split_mapping]
        lea     r15,[fs_ntfs_resize_pairs]
        xor     r12d,r12d            ; next VCN across all extents
        xor     r14d,r14d            ; preceding LCN in the combined map
.extent:
        mov     rcx,r12
        lea     rdx,[fs_ntfs_index_alloc_record]
        mov     r8d,NTFS_INDEX_ALLOCATION
        mov     r9d,NTFS_INDEX_NAME
        call    fs_ntfs_list_find
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     [rsp+56],rdx         ; extent attribute
        mov     [rsp+64],rcx         ; next LowestVcn from the list
        cmp     byte [rdx+8],1
        jne     .invalid
        cmp     word [rdx+12],0
        jne     .invalid
        cmp     [rdx+16],r12
        jne     .invalid
        movzx   eax,word [rdx+32]
        cmp     eax,72
        jb      .invalid
        cmp     eax,[rdx+4]
        jae     .invalid
        lea     rbp,[rdx+rax]
        test    r12,r12
        jnz     .extent_bounds
        mov     r13,[rdx+40]
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     r8,r13
        shr     r13,cl
        test    r13,r13
        jz      .invalid
        mov     r9,r13
        shl     r9,cl
        cmp     r8,r9
        jne     .invalid
        mov     [rsp+32],rax
        mov     rsi,rdx
        mov     rdi,rbx
        mov     rcx,rax
        rep     movsb
.extent_bounds:
        mov     rax,[rdx+24]
        inc     rax
        cmp     rax,r12
        jbe     .invalid
        cmp     rax,r13
        ja      .invalid
        mov     [rsp+40],rax
        mov     eax,[rdx+4]
        add     rax,rdx
        mov     [rsp+48],rax
        xor     edi,edi              ; NTFS resets the LCN at each extent
.run:
        mov     rcx,rbp
        mov     rdx,[rsp+48]
        mov     r8,rdi
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .extent_done
        cmp     rdx,-1
        je      .invalid
        add     r12,r9
        jc      .invalid
        cmp     r12,[rsp+40]
        ja      .invalid
        mov     rbp,rcx
        mov     rdi,rdx
        mov     r8,rdx
        sub     r8,r14
        mov     r14,rdx
        mov     rdx,r9
        mov     rcx,r15
        call    fs_ntfs_encode_pair
        test    eax,eax
        jnz     .out
        mov     r15,rcx
        jmp     .run
.extent_done:
        cmp     r12,[rsp+40]
        jne     .invalid
        cmp     r12,r13
        jb      .extent
        cmp     qword [rsp+64],-1
        jne     .invalid
        mov     [fs_ntfs_split_next_vcn],r12
        mov     [fs_ntfs_split_previous_lcn],r14
        mov     rdx,[rsp+56]
        mov     ax,[rdx+14]
        mov     [fs_ntfs_split_tail_instance],ax
        mov     rax,[fs_ntfs_selected_ref]
        mov     [fs_ntfs_split_tail_owner],rax
        sub     rcx,rdx
        dec     rcx                  ; offset of the original terminator
        mov     [fs_ntfs_split_tail_terminator],ecx
        mov     byte [r15],0
        lea     rsi,[fs_ntfs_resize_pairs]
        mov     rcx,r15
        sub     rcx,rsi
        inc     rcx
        mov     rax,[rsp+32]
        lea     rdi,[rbx+rax]
        add     rax,rcx
        add     rax,7
        and     rax,-8
        cmp     rax,NTFS_MAX_RECORD
        ja      .unsupported
        mov     [rbx+4],eax
        dec     r13
        mov     [rbx+24],r13
        rep     movsb
        xor     eax,eax
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,32
        fs_leave
        ret

; RBX split root FILE. Select the bitmap used to choose and claim slots.
fs_ntfs_split_bitmap_container:
        mov     rcx,rbx
        lea     rax,[fs_ntfs_split_bitmap_before]
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BITMAP
        cmovnz  rcx,rax
        ret

; RDX total slots. Start the final bitmap from the newest staged copy of
; its owner, which may also contain a rewritten allocation extent.
fs_ntfs_stage_final_split_bitmap:
        fs_enter
        mov     r12,rdx
        lea     rsi,[fs_ntfs_split_bitmap_before]
        mov     rax,[fs_ntfs_insert_bitmap_owner]
        cmp     rax,[fs_ntfs_insert_alloc_owner]
        jne     .tail
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_HEAD
        jz      .copy
        lea     rsi,[fs_ntfs_index_alloc_record]
        jmp     .copy
.tail:
        cmp     rax,[fs_ntfs_split_tail_owner]
        jne     .copy
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_TAIL
        jz      .copy
        lea     rsi,[fs_ntfs_index_bitmap_record]
.copy:
        lea     rdi,[fs_ntfs_split_bitmap_after]
        mov     ecx,[fs_ntfs_record_bytes]
        rep     movsb
        lea     rcx,[fs_ntfs_split_bitmap_after]
        mov     rdx,r12
        call    fs_ntfs_extend_split_bitmap
        fs_leave
        ret

; RCX resident bitmap's FILE, RDX required slots. Return the bitmap
; bytes in R8 and whether its value was enlarged in R9D.
fs_ntfs_extend_split_bitmap:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     edx,NTFS_BITMAP
        mov     r8d,NTFS_INDEX_NAME
        movzx   r9d,word [fs_ntfs_insert_bitmap_instance]
        call    fs_ntfs_attribute_instance
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     r14,rdx
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jz      .unsupported
        mov     r15,r8
        xor     r9d,r9d
        add     r12,7
        shr     r12,3
        cmp     r12,rdx
        jbe     .out
        add     r12,7
        and     r12,-8
        movzx   eax,word [r14+20]
        lea     r8,[r12+rax]
        mov     eax,[r14+4]
        sub     r8,rax
        jbe     .zero_tail
        mov     rcx,rbx
        mov     rdx,r14
        call    fs_ntfs_expand_file_attribute
        test    eax,eax
        jnz     .out
.zero_tail:
        mov     edx,[r14+16]
        lea     rdi,[r15+rdx]
        mov     rcx,r12
        sub     rcx,rdx
        xor     eax,eax
        rep     stosb
        mov     [r14+16],r12d
        mov     r8,r15
        mov     r9d,1
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; RBX staged root FILE, R13 new flat mapping, RDX new runlist bytes and
; R8 required slots. Update the real tail extent and head sizes in scratch.
; A bridge record retains the old root and occupancy while the mapping
; becomes readable. Publish the final root with its new slot bits last.
fs_ntfs_stage_listed_split:
        fs_enter
        mov     r12,rdx
        mov     r14,r8
        mov     r15,[fs_ntfs_insert_alloc_owner]
        mov     rbp,[fs_ntfs_split_tail_owner]
        cmp     r15,[fs_ntfs_insert_root_owner]
        je      .tail
        mov     rcx,r15
        lea     rdx,[fs_ntfs_index_alloc_record]
        call    fs_ntfs_read_split_dependency
        test    eax,eax
        jnz     .out
        or      byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_HEAD

        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BITMAP
        jz      .read_bridge
        cmp     rbp,[fs_ntfs_insert_root_owner]
        jne     .tail
        test    r12,r12
        jz      .tail
.read_bridge:
        mov     rcx,[fs_ntfs_insert_root_owner]
        lea     rdx,[fs_ntfs_split_bridge]
        call    fs_ntfs_read_split_owner
        test    eax,eax
        jnz     .out
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BITMAP
        jnz     .tail
        lea     rcx,[fs_ntfs_split_bridge]
        mov     rdx,r14
        call    fs_ntfs_extend_split_bitmap
        test    eax,eax
        jnz     .out
        test    r9d,r9d
        jz      .tail
        or      byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BRIDGE
.tail:
        test    r12,r12
        jz      .sizes
        cmp     rbp,[fs_ntfs_insert_root_owner]
        je      .tail_at_root
        cmp     rbp,r15
        je      .tail_at_head
        mov     rcx,rbp
        lea     rdx,[fs_ntfs_index_bitmap_record]
        call    fs_ntfs_read_split_dependency
        test    eax,eax
        jnz     .out
        or      byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_TAIL
        lea     rcx,[fs_ntfs_index_bitmap_record]
        jmp     .append
.tail_at_head:
        lea     rcx,[fs_ntfs_index_alloc_record]
        jmp     .append
.tail_at_root:
        cmp     rbp,r15
        je      .final_root_tail
        mov     rcx,rbx
        mov     rdx,r12
        mov     r8d,1
        call    fs_ntfs_append_split_tail
        cmp     eax,FS_ENOTSUP
        je      .new_extent
        test    eax,eax
        jnz     .out
        lea     rcx,[fs_ntfs_split_bridge]
        mov     rdx,r12
        xor     r8d,r8d
        call    fs_ntfs_append_split_tail
        cmp     eax,FS_ENOTSUP
        je      .new_extent
        test    eax,eax
        jnz     .out
        or      byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BRIDGE
.final_root_tail:
        mov     rcx,rbx
.append:
        mov     rdx,r12
        xor     r8d,r8d
        call    fs_ntfs_append_split_tail
        cmp     eax,FS_ENOTSUP
        je      .new_extent
        test    eax,eax
        jnz     .out
        jmp     .sizes
.new_extent:
        and     byte [fs_ntfs_split_pending],not NTFS_SPLIT_PUBLISH_TAIL
        mov     rcx,r12
        call    fs_ntfs_stage_split_extents
        test    eax,eax
        jnz     .out
.sizes:
        lea     rcx,[fs_ntfs_index_alloc_record]
        cmp     r15,[fs_ntfs_insert_root_owner]
        cmove   rcx,rbx
        mov     edx,NTFS_INDEX_ALLOCATION
        mov     r8d,NTFS_INDEX_NAME
        movzx   r9d,word [fs_ntfs_insert_alloc_instance]
        call    fs_ntfs_attribute_instance
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rax,[r13+40]
        mov     [rdx+40],rax
        mov     rax,[r13+48]
        mov     [rdx+48],rax
        mov     [rdx+56],rax
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX staged tail FILE, RDX appended bytes including the terminator.
; R8D nonzero checks capacity without changing the FILE.
fs_ntfs_append_split_tail:
        fs_enter
        mov     r14,rcx
        mov     r12,rdx
        mov     rbx,r8
        mov     edx,NTFS_INDEX_ALLOCATION
        mov     r8d,NTFS_INDEX_NAME
        movzx   r9d,word [fs_ntfs_split_tail_instance]
        call    fs_ntfs_attribute_instance
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     r15,rdx
        mov     ebp,[fs_ntfs_split_tail_terminator]
        mov     eax,[r15+4]
        cmp     ebp,eax
        jae     .invalid
        cmp     byte [r15+rbp],0
        jne     .invalid
        lea     r8,[rbp+r12+7]
        and     r8,-8
        sub     r8,rax
        jbe     .fits
        test    ebx,ebx
        jnz     .check_room
        mov     rcx,r14
        call    fs_ntfs_expand_file_attribute
        test    eax,eax
        jnz     .out
.fits:
        test    ebx,ebx
        jnz     .done
        lea     rdi,[r15+rbp]
        lea     rsi,[fs_ntfs_resize_pairs]
        mov     rcx,r12
        rep     movsb
        mov     rax,[r13+24]
        mov     [r15+24],rax
.done:
        xor     eax,eax
        jmp     .out
.check_room:
        mov     eax,[r14+24]
        add     rax,r8
        cmp     eax,[fs_ntfs_record_bytes]
        jbe     .done
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX appended mapping bytes. Pack complete pairs into fresh FILEs,
; then add their references to the attribute list in VCN order.
fs_ntfs_stage_split_extents:
        fs_enter
        sub     rsp,32
        lea     rbp,[fs_ntfs_resize_pairs]
        lea     rax,[rbp+rcx]
        mov     [rsp+32],rax         ; input end
        mov     rax,[fs_ntfs_split_previous_lcn]
        mov     [rsp+40],rax         ; previous LCN in the original plan
        mov     qword [rsp+48],0     ; MFT scan floor
        mov     r12,[fs_ntfs_split_next_vcn]
        lea     r15,[fs_ntfs_split_new_extents]
.new_record:
        mov     eax,[fs_ntfs_record_bytes]
        lea     rdx,[r15+rax]
        cmp     rdx,fs_ntfs_split_new_extents+NTFS_SPLIT_EXTENT_ARENA_BYTES
        ja      .unsupported
        lea     rdx,[rdx-8]          ; space for the FILE attribute terminator
        mov     [rsp+56],rdx
        mov     rcx,[fs_ntfs_split_indexed_ref]
        mov     rdx,[rsp+48]
        call    fs_ntfs_find_free_mft_after
        test    eax,eax
        jnz     .out
        mov     ecx,[fs_ntfs_split_extent_count]
        mov     [fs_ntfs_split_extent_refs+rcx*8],rdx
        inc     dword [fs_ntfs_split_extent_count]
        mov     rax,rdx
        shl     rax,16
        shr     rax,16
        inc     rax
        mov     [rsp+48],rax

        mov     rcx,r15
        call    fs_ntfs_init_record_header
        mov     r14,rdx
        mov     rax,[fs_ntfs_insert_dir_owner]
        mov     [r15+32],rax
        mov     word [r15+40],1
        mov     dword [r14],NTFS_INDEX_ALLOCATION
        mov     word [r14+8],0x0401   ; nonresident, four UTF-16 name units
        mov     word [r14+10],64
        mov     [r14+16],r12
        mov     word [r14+32],72
        mov     rax,0x0030003300490024
        mov     [r14+64],rax
        lea     rdi,[r14+72]

        call    .decode
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .invalid
        mov     r11,rcx
        movzx   ecx,byte [rbp]
        and     ecx,15
        lea     rax,[rdi+rcx+17]
        and     rax,-8
        cmp     rax,[rsp+56]
        ja      .unsupported
        mov     eax,ecx
        or      al,0x80             ; first physical LCN relative to zero
        stosb
        lea     rsi,[rbp+1]
        rep     movsb
        mov     rax,rdx
        stosq
        jmp     .advance
.next_pair:
        call    .decode
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .end_record
        mov     r11,rcx
        sub     rcx,rbp
        lea     rax,[rdi+rcx+8]
        and     rax,-8               ; include the pairs terminator
        cmp     rax,[rsp+56]
        ja      .end_record
        mov     rsi,rbp
        rep     movsb
.advance:
        mov     rbp,r11
        mov     [rsp+40],r8
        add     r12,r9
        jmp     .next_pair
.end_record:
        mov     byte [rdi],0
        lea     rax,[rdi+8]
        and     rax,-8
        mov     dword [rax],-1
        lea     rdx,[rax+8]
        sub     rdx,r15
        mov     [r15+24],edx
        sub     rax,r14
        mov     [r14+4],eax
        lea     rax,[r12-1]
        mov     [r14+24],rax
        test    r9,r9
        jz      .all_records
        mov     eax,[fs_ntfs_record_bytes]
        add     r15,rax
        jmp     .new_record
.all_records:
        cmp     rcx,[rsp+32]
        jne     .invalid
        cmp     rax,[r13+24]
        jne     .invalid

        mov     rax,[fs_ntfs_insert_dir_owner]
        cmp     rax,[fs_ntfs_insert_root_owner]
        je      .list_root
        cmp     rax,[fs_ntfs_insert_alloc_owner]
        je      .list_head
        cmp     rax,[fs_ntfs_insert_bitmap_owner]
        je      .list_bitmap
        mov     rcx,rax
        lea     rdx,[fs_ntfs_split_list_record]
        call    fs_ntfs_read_split_owner
        test    eax,eax
        jnz     .out
        or      byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_LIST
        lea     rcx,[fs_ntfs_split_list_record]
        jmp     .list
.list_head:
        lea     rcx,[fs_ntfs_index_alloc_record]
        jmp     .list
.list_bitmap:
        lea     rcx,[fs_ntfs_split_bitmap_before]
        jmp     .list
.list_root:
        cmp     rax,[fs_ntfs_insert_alloc_owner]
        je      .list_final_root
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BRIDGE
        jnz     .list_bridge
        mov     rcx,rax
        lea     rdx,[fs_ntfs_split_bridge]
        call    fs_ntfs_read_split_owner
        test    eax,eax
        jnz     .out
        or      byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BRIDGE
.list_bridge:
        lea     rcx,[fs_ntfs_split_bridge]
        call    fs_ntfs_add_split_list_entry
        test    eax,eax
        jnz     .out
.list_final_root:
        mov     rcx,rbx
.list:
        call    fs_ntfs_add_split_list_entry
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
.decode:
        mov     rcx,rbp
        mov     rdx,[rsp+40]
        mov     r8,[rsp+48]
        sub     rsp,40
        call    fs_ntfs_decode_run
        add     rsp,40
        ret

; RCX staged base FILE. Insert the new extents after the old $I30 tail,
; keeping all other types, names and extent boundaries intact.
fs_ntfs_add_split_list_entry:
        fs_enter
        mov     rbx,rcx
        mov     edx,NTFS_ATTRIBUTE_LIST
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     r12,rdx
        cmp     word [rdx+12],0
        jne     .invalid
        cmp     dword [fs_ntfs_split_list_mapping+4],0
        jne     .install_mapping
        mov     rcx,r12
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        imul    eax,[fs_ntfs_split_extent_count],NTFS_SPLIT_LIST_ENTRY_BYTES
        mov     [rsp+32],eax
        add     rax,rdx
        cmp     rax,NTFS_MAX_ATTRIBUTE_LIST
        ja      .unsupported
        mov     ebp,edx
        test    r8,r8
        jnz     .read
        cmp     [r12+56],rdx         ; the original list must be initialized
        jne     .invalid
        mov     rcx,r12
        call    fs_ntfs_verify_retired_runs
        test    eax,eax
        jnz     .out
.read:
        mov     rcx,r12
        lea     rdx,[fs_ntfs_split_list_payload]
        mov     r8d,ebp
        xor     r9d,r9d
        call    fs_ntfs_attr_read
        test    eax,eax
        jnz     .out
        lea     r13,[fs_ntfs_split_list_payload]
        lea     r14,[r13+rbp]
.next:
        mov     rcx,r13
        mov     rdx,r14
        call    fs_ntfs_list_entry
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        cmp     dword [r13],NTFS_INDEX_ALLOCATION
        jne     .advance
        cmp     byte [r13+6],4
        jne     .advance
        movzx   eax,byte [r13+7]
        mov     rcx,0x0030003300490024  ; $I30
        cmp     [r13+rax],rcx
        jne     .advance
        mov     rax,[fs_ntfs_split_tail_owner]
        cmp     [r13+16],rax
        jne     .advance
        mov     ax,[fs_ntfs_split_tail_instance]
        cmp     [r13+24],ax
        je      .found
.advance:
        mov     r13,rdx
        jmp     .next
.found:
        mov     r15,rdx
        lea     rsi,[r14-1]
        mov     eax,[rsp+32]
        lea     rdi,[rsi+rax]
        mov     rcx,r14
        sub     rcx,r15
        std
        rep     movsb
        cld
        mov     rdi,r15
        mov     ecx,eax
        shr     ecx,3
        xor     eax,eax
        rep     stosq
        mov     rdi,r15
        lea     rsi,[fs_ntfs_split_new_extents]
        xor     r13d,r13d
.add_entry:
        mov     dword [rdi],NTFS_INDEX_ALLOCATION
        mov     word [rdi+4],NTFS_SPLIT_LIST_ENTRY_BYTES
        mov     byte [rdi+6],4
        mov     byte [rdi+7],26
        movzx   eax,word [rsi+20]
        mov     rax,[rsi+rax+16]
        mov     [rdi+8],rax
        mov     rax,[fs_ntfs_split_extent_refs+r13*8]
        mov     [rdi+16],rax
        mov     rax,0x0030003300490024
        mov     [rdi+26],rax
        add     rdi,NTFS_SPLIT_LIST_ENTRY_BYTES
        mov     eax,[fs_ntfs_record_bytes]
        add     rsi,rax
        inc     r13d
        cmp     r13d,[fs_ntfs_split_extent_count]
        jb      .add_entry
        add     ebp,[rsp+32]
        cmp     byte [r12+8],0
        jne     .stage_mapping
        movzx   eax,word [r12+20]
        lea     r8,[rax+rbp+7]
        and     r8,-8
        mov     eax,[r12+4]
        sub     r8,rax
        jbe     .resident
        mov     rcx,rbx
        mov     rdx,r12
        call    fs_ntfs_expand_file_attribute
        cmp     eax,FS_ENOTSUP
        je      .stage_mapping
        test    eax,eax
        jnz     .out
.resident:
        mov     [r12+16],ebp
        movzx   edi,word [r12+20]
        add     rdi,r12
        lea     rsi,[fs_ntfs_split_list_payload]
        mov     ecx,ebp
        rep     movsb
        xor     eax,eax
        jmp     .out
.stage_mapping:
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     r13d,1
        shl     r13,cl
        lea     r14,[r13+rbp-1]
        neg     r13
        and     r14,r13             ; allocated bytes
        mov     r13,r14
        shr     r13,cl              ; cluster count
        mov     rcx,r13
        xor     edx,edx
        mov     r8,[fs_ntfs_split_next_free_lcn]
        mov     r9,[fs_ntfs_split_list_pairs]
        call    fs_ntfs_plan_free_runs_at
        test    eax,eax
        jnz     .out
        lea     r15,[rdx+71]
        and     r15,-8
        cmp     r15,NTFS_MAX_RECORD
        ja      .unsupported
        lea     rdi,[fs_ntfs_split_list_mapping]
        mov     ecx,r15d
        xor     eax,eax
        rep     stosb
        lea     rdi,[fs_ntfs_split_list_mapping]
        mov     dword [rdi],NTFS_ATTRIBUTE_LIST
        mov     [rdi+4],r15d
        mov     byte [rdi+8],1
        mov     ax,[r12+14]
        mov     [rdi+14],ax
        dec     r13
        mov     [rdi+24],r13
        mov     word [rdi+32],64
        mov     [rdi+40],r14
        mov     [rdi+48],rbp
        mov     [rdi+56],rbp
        add     rdi,64
        mov     rsi,[fs_ntfs_split_list_pairs]
        mov     rcx,rdx
        rep     movsb
        cmp     byte [r12+8],0
        je      .install_mapping
        mov     r9,rsi
        cmp     r9,fs_ntfs_resize_pairs+NTFS_MAX_RECORD
        jae     .unsupported
        mov     [fs_ntfs_split_list_retired],r9
        mov     rdx,r9
        mov     rcx,r12
        xor     r8d,r8d
        call    fs_ntfs_append_retired_runs_at
        test    eax,eax
        jnz     .out
.install_mapping:
        mov     r15d,[fs_ntfs_split_list_mapping+4]
        mov     eax,[r12+4]
        cmp     eax,r15d
        je      .copy_mapping
        ja      .shrink
        mov     r8,r15
        sub     r8,rax
        mov     rcx,rbx
        mov     rdx,r12
        call    fs_ntfs_expand_file_attribute
        test    eax,eax
        jnz     .out
        jmp     .copy_mapping
.shrink:
        lea     rsi,[r12+rax]
        lea     rdi,[r12+r15]
        mov     ecx,[rbx+24]
        add     rcx,rbx
        sub     rcx,rsi
        rep     movsb
        mov     ecx,eax
        sub     ecx,r15d
        sub     [rbx+24],ecx
        xor     eax,eax
        rep     stosb
.copy_mapping:
        lea     rsi,[fs_ntfs_split_list_mapping]
        mov     rdi,r12
        mov     ecx,r15d
        rep     movsb
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; RCX selected FILE reference, RDX destination. Use the checked base
; reference for extension records and zero for the base record itself.
fs_ntfs_read_split_owner:
        mov     r8,[fs_ntfs_insert_dir_owner]
        xor     eax,eax
        cmp     rcx,r8
        cmove   r8,rax
        jmp     fs_ntfs_get_record_checked

; RCX dependency owner, RDX its scratch record. Keep the union bitmap
; when the allocation update and bitmap belong to the same record.
fs_ntfs_read_split_dependency:
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BITMAP
        jz      fs_ntfs_read_split_owner
        cmp     rcx,[fs_ntfs_insert_bitmap_owner]
        jne     fs_ntfs_read_split_owner
        fs_enter
        mov     rdi,rdx
        lea     rsi,[fs_ntfs_split_bitmap_before]
        mov     ecx,[fs_ntfs_record_bytes]
        rep     movsb
        xor     eax,eax
        fs_leave
        ret

; The new leaves and branches are already durable. Synchronize the
; mapping records before switching the root and retiring the old slots.
fs_ntfs_publish_split_metadata:
        fs_enter
        xor     ebx,ebx
        lea     rsi,[fs_ntfs_split_new_extents]
.extent:
        cmp     ebx,[fs_ntfs_split_extent_count]
        jae     .list_data
        mov     rcx,[fs_ntfs_split_extent_refs+rbx*8]
        call    fs_ntfs_reserve_mft
        test    eax,eax
        jnz     .out
        call    blk_flush
        test    eax,eax
        jnz     .out
        mov     rcx,[fs_ntfs_split_extent_refs+rbx*8]
        mov     rdx,rsi
        call    .publish_dependency
        test    eax,eax
        jnz     .out
        mov     eax,[fs_ntfs_record_bytes]
        add     rsi,rax
        inc     ebx
        jmp     .extent
.list_data:
        cmp     dword [fs_ntfs_split_list_mapping+4],0
        je      .bitmap
        xor     ecx,ecx
        xor     edx,edx
        mov     r8,[fs_ntfs_split_list_pairs]
        call    fs_ntfs_apply_bitmap_plan
        test    eax,eax
        jnz     .out
        lea     rcx,[fs_ntfs_split_list_mapping]
        xor     edx,edx
        lea     r8,[fs_ntfs_split_list_payload]
        mov     r9,[rcx+48]
        call    fs_ntfs_write_mapped
        test    eax,eax
        jnz     .out
        call    blk_flush
        test    eax,eax
        jnz     .out
.bitmap:
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BITMAP
        jz      .bridge
        mov     rcx,[fs_ntfs_insert_bitmap_owner]
        lea     rdx,[fs_ntfs_split_bitmap_before]
        call    .publish_dependency
        test    eax,eax
        jnz     .out
.bridge:
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BRIDGE
        jz      .tail
        mov     rcx,[fs_ntfs_insert_root_owner]
        lea     rdx,[fs_ntfs_split_bridge]
        call    .publish_dependency
        test    eax,eax
        jnz     .out
.tail:
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_TAIL
        jz      .list
        mov     rcx,[fs_ntfs_split_tail_owner]
        lea     rdx,[fs_ntfs_index_bitmap_record]
        call    .publish_dependency
        test    eax,eax
        jnz     .out
.list:
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_LIST
        jz      .head
        mov     rcx,[fs_ntfs_insert_dir_owner]
        lea     rdx,[fs_ntfs_split_list_record]
        call    .publish_dependency
        test    eax,eax
        jnz     .out
.head:
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_HEAD
        jz      .root
        mov     rcx,[fs_ntfs_insert_alloc_owner]
        lea     rdx,[fs_ntfs_index_alloc_record]
        call    .publish_dependency
        test    eax,eax
        jnz     .out
.root:
        mov     rcx,[fs_ntfs_insert_root_owner]
        lea     rdx,[fs_ntfs_split_parent]
        call    fs_ntfs_commit_record
        test    eax,eax
        jnz     .out
        test    byte [fs_ntfs_split_pending],NTFS_SPLIT_PUBLISH_BITMAP
        jz      .retire_list
        call    blk_flush
        test    eax,eax
        jnz     .out
        mov     rcx,[fs_ntfs_insert_bitmap_owner]
        lea     rdx,[fs_ntfs_split_bitmap_after]
        call    fs_ntfs_commit_record
        test    eax,eax
        jnz     .out
.retire_list:
        cmp     qword [fs_ntfs_split_list_retired],0
        je      .out
        call    blk_flush
        test    eax,eax
        jnz     .out
        xor     ecx,ecx
        mov     edx,NTFS_BITMAP_RELEASE
        mov     r8,[fs_ntfs_split_list_retired]
        call    fs_ntfs_apply_bitmap_plan
.out:
        fs_leave
        ret
.publish_dependency:
        sub     rsp,40
        call    fs_ntfs_commit_record
        test    eax,eax
        jnz     .dependency_out
        call    blk_flush
.dependency_out:
        add     rsp,40
        ret

; RCX rename growth plan, RDX number of existing slots. Reuse of a
; slot requires it to be free in both the staged and live bitmap.
fs_ntfs_split_original_bitmap:
        fs_enter
        mov     r12,rdx
        mov     r8,[rcx+NTFS_RENAME_GROWTH_PARENT]
        mov     rcx,[fs_ntfs_insert_bitmap_owner]
        xor     eax,eax
        cmp     rcx,r8
        cmove   r8,rax
        lea     rbx,[fs_ntfs_index_bitmap_record]
        mov     rdx,rbx
        call    fs_ntfs_get_record_checked
        test    eax,eax
        jnz     .out
        mov     rcx,rbx
        mov     edx,NTFS_BITMAP
        mov     r8d,NTFS_INDEX_NAME
        movzx   r9d,word [fs_ntfs_insert_bitmap_instance]
        call    fs_ntfs_attribute_instance
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jz      .invalid
        add     r12,7
        shr     r12,3
        cmp     r12,rdx
        ja      .invalid
        mov     rdx,r8
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX I30 allocation, RDX original branch offset. Read and check a
; branch from the unchanged path before applying its new child pointer.
fs_ntfs_read_split_branch:
        fs_enter
        mov     r12,rdx
        lea     rbx,[fs_ntfs_split_branch]
        mov     r9,rdx
        mov     rdx,rbx
        mov     r8d,[fs_ntfs_index_bytes]
        call    fs_ntfs_attr_read
        test    eax,eax
        jnz     .out
        cmp     dword [rbx],'INDX'
        jne     .invalid
        movzx   eax,word [rbx+4]
        cmp     eax,40
        jb      .invalid
        movzx   edx,word [rbx+6]
        lea     eax,[rax+rdx*2-24]
        cmp     [rbx+24],eax
        jb      .invalid
        mov     rcx,rbx
        mov     edx,[fs_ntfs_index_bytes]
        call    fs_ntfs_fixup
        test    eax,eax
        jnz     .out
        call    fs_ntfs_split_vcn_unit
        shr     r12,cl
        cmp     [rbx+16],r12
        jne     .invalid
        cmp     byte [rbx+36],1
        jne     .invalid
        mov     eax,[fs_ntfs_index_bytes]
        sub     eax,24
        mov     edx,[rbx+32]
        cmp     edx,eax
        ja      .invalid
        cmp     [rbx+28],edx
        ja      .invalid
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RDX checked entry offset in the current external branch. Return its
; child VCN address after rechecking the extent of the entry.
fs_ntfs_split_branch_child:
        lea     r8,[fs_ntfs_split_branch+24]
        cmp     rdx,40
        jb      .invalid
        sub     rdx,24
        mov     eax,[r8]
        cmp     rdx,rax
        jb      .invalid
        mov     ecx,[r8+4]
        lea     rax,[rdx+24]
        cmp     rax,rcx
        ja      .invalid
        movzx   eax,word [r8+rdx+8]
        cmp     eax,24
        jb      .invalid
        test    eax,7
        jnz     .invalid
        add     rdx,rax
        cmp     rdx,rcx
        ja      .invalid
        lea     rdx,[r8+rdx-8]
        xor     eax,eax
        ret
.invalid:
        mov     eax,FS_EIO
        ret

; RCX staged FILE, RDX attribute, R8 positive aligned growth. Return
; R8 intact and move all following attributes without changing them.
fs_ntfs_expand_file_attribute:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     r13,r8
        mov     eax,[rbx+24]
        lea     rdx,[rax+r13]
        cmp     edx,[fs_ntfs_record_bytes]
        ja      .unsupported
        mov     [rbx+24],edx
        mov     edx,[r12+4]
        lea     r14,[r12+rdx]
        lea     rsi,[rbx+rax-1]
        lea     rdi,[rsi+r13]
        lea     rcx,[rsi+1]
        sub     rcx,r14
        std
        rep     movsb
        cld
        mov     rdi,r14
        mov     rcx,r13
        xor     eax,eax
        rep     stosb
        add     [r12+4],r13d
        mov     r8,r13
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; RCX staged FILE, RDX resident root attribute, R8 node header.
; Replace the resident branch by a single child pointer returned in RDX.
fs_ntfs_reset_split_root:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     r13,r8
        movzx   eax,word [r12+20]
        lea     r14d,[rax+63]
        and     r14d,-8
        mov     eax,[r12+4]
        cmp     eax,r14d
        jb      .invalid
        lea     rsi,[r12+rax]
        lea     rdi,[r12+r14]
        mov     ecx,[rbx+24]
        add     rcx,rbx
        sub     rcx,rsi
        rep     movsb
        mov     rcx,rsi
        sub     rcx,rdi
        sub     [rbx+24],ecx
        xor     eax,eax
        rep     stosb
        lea     rcx,[r12+r14]
        sub     rcx,r13
        mov     rdi,r13
        rep     stosb
        mov     [r12+4],r14d
        mov     dword [r12+16],56
        mov     dword [r13],16
        mov     dword [r13+4],40
        mov     dword [r13+8],40
        mov     byte [r13+12],1
        mov     word [r13+24],24
        mov     word [r13+28],3
        lea     rdx,[r13+32]
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX occupied entry bytes including the end key, RDX destination.
; RDX returns the first entry. R8D selects leaf or branch.
fs_ntfs_begin_split_branch:
        mov     r8d,1
fs_ntfs_begin_split_node:
        fs_enter
        mov     ebp,r8d
        mov     rbx,rdx
        mov     r12,rcx
        mov     r13d,[fs_ntfs_index_bytes]
        mov     r14d,r13d
        shr     r14d,9
        inc     r14d
        lea     r15d,[r14*2+47]
        and     r15d,-8
        lea     rax,[r12+r15]
        cmp     rax,r13
        ja      .unsupported
        mov     rdi,rbx
        mov     ecx,r13d
        xor     eax,eax
        rep     stosb
        mov     dword [rbx],'INDX'
        mov     word [rbx+4],40
        mov     [rbx+6],r14w
        lea     eax,[r15-24]
        mov     [rbx+24],eax
        add     eax,r12d
        mov     [rbx+28],eax
        sub     r13d,24
        mov     [rbx+32],r13d
        mov     [rbx+36],bpl
        lea     rdx,[rbx+r15]
        xor     eax,eax
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; RCX destination, RDX leaf VCN, R8 key bytes, R9 key length.
fs_ntfs_build_split_leaf:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     rsi,r8
        mov     r13,r9
        lea     rcx,[r9+16]
        mov     rdx,rbx
        xor     r8d,r8d
        call    fs_ntfs_begin_split_node
        test    eax,eax
        jnz     .out
        mov     [rbx+16],r12
        mov     rdi,rdx
        mov     rcx,r13
        rep     movsb
        mov     word [rdi+8],16
        mov     word [rdi+12],2
.out:
        fs_leave
        ret

; RCX staged allocation attribute, RDX/R10 child stream offsets,
; R8 preceding LCN, R9 nonzero when new clusters must be reserved.
; The stack argument is the new branch's offset or -1.
fs_ntfs_write_split_leaves:
        mov     rax,[rsp+40]
        fs_enter
        mov     [rsp+32],rax
        mov     rbx,rcx
        mov     r12,rdx
        mov     r15,r10
        test    r9,r9
        jz      .leaves
        mov     rcx,r8
        xor     edx,edx
        lea     r8,[fs_ntfs_resize_pairs]
        call    fs_ntfs_apply_bitmap_plan
        test    eax,eax
        jnz     .out
.leaves:
        lea     r13,[fs_ntfs_resize_payload]
        lea     r14,[fs_ntfs_resize_index]
        call    .write_leaf
        test    eax,eax
        jnz     .out
        mov     r12,r15
        mov     r13,r14
        call    .write_leaf
        test    eax,eax
        jnz     .out
        mov     rcx,rbx
        call    fs_ntfs_write_cow_branches
        test    eax,eax
        jnz     .out
        mov     r12,[rsp+32]
        cmp     r12,-1
        je      .flush
        lea     r13,[fs_ntfs_split_branch]
        call    .write_leaf
        test    eax,eax
        jnz     .out
.flush:
        call    blk_flush
.out:
        fs_leave
        ret
.write_leaf:
        sub     rsp,40
        mov     rcx,r13
        mov     edx,[fs_ntfs_index_bytes]
        call    fs_ntfs_restore_write_fixups
        mov     rcx,rbx
        mov     rdx,r12
        mov     r8,r13
        mov     r9d,[fs_ntfs_index_bytes]
        call    fs_ntfs_write_mapped
        add     rsp,40
        ret
