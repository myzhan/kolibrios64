; Split a leaf into unused slots and replace its external ancestors.
; Publishing the base FILE makes the new path visible and retires the old.
;
; RCX parent child entry, RDX full leaf header, R8 insertion address,
; R9 child reference, R10 child FILE_NAME. RDX returns the new allocation
; attribute, R8 preceding LCN, R9/R11 the leaf stream offsets, R10 the
; number of clusters to claim, and RCX the new branch offset or -1.
NTFS_SPLIT_RAISE_ROOT = -128

fs_ntfs_plan_leaf_split:
        fs_enter
        sub     rsp,48
        mov     [rsp+32],rcx
        mov     [rsp+40],rdx
        mov     [rsp+48],r8
        mov     [rsp+56],r9
        mov     [rsp+64],r10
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
        mov     r11d,1
        call    fs_ntfs_prepare_leaf_split
.out:
        add     rsp,48
        fs_leave
        ret

fs_ntfs_prepare_leaf_split:
        fs_enter
        sub     rsp,224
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
        lea     rsi,[fs_ntfs_directory]
        mov     rdi,rbx
        mov     ecx,[fs_ntfs_record_bytes]
        rep     movsb

        mov     rcx,rbx
        mov     edx,NTFS_ATTRIBUTE_LIST
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .unsupported
        mov     rcx,rbx
        mov     edx,NTFS_INDEX_ROOT
        mov     r8d,NTFS_INDEX_NAME
        call    fs_ntfs_attribute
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
        lea     rax,[fs_ntfs_directory]
        mov     rdx,[rsp+40]
        sub     rdx,rax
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
        mov     rcx,rbx
        mov     edx,NTFS_INDEX_ALLOCATION
        mov     r8d,NTFS_INDEX_NAME
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rcx,rdx
        mov     rdx,[rsp+48]
        mov     r8,[rsp+56]
        mov     r9,[rsp+80]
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
        mov     rcx,rbx
        mov     edx,NTFS_INDEX_ALLOCATION
        mov     r8d,NTFS_INDEX_NAME
        call    fs_ntfs_attribute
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

        mov     rcx,rbx
        mov     edx,NTFS_BITMAP
        mov     r8d,NTFS_INDEX_NAME
        call    fs_ntfs_attribute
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
        movzx   edx,byte [r8+rdx]
        bt      edx,ecx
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
        lea     r8,[r14+rdx+7]
        and     r8,-8
        mov     eax,[r13+4]
        sub     r8,rax
        jbe     .pairs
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

        mov     rcx,rbx
        mov     edx,NTFS_BITMAP
        mov     r8d,NTFS_INDEX_NAME
        call    fs_ntfs_attribute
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
        mov     rax,[rsp+200]
        add     rax,7
        shr     rax,3
        cmp     rax,rdx
        jbe     .set_bits
        add     rax,7
        and     rax,-8
        mov     r12,rax
        movzx   ecx,word [r14+20]
        add     rax,rcx
        mov     ecx,[r14+4]
        mov     r8,rax
        sub     r8,rcx
        jbe     .zero_bitmap_tail
        mov     rcx,rbx
        mov     rdx,r14
        call    fs_ntfs_expand_file_attribute
        cmp     eax,FS_ENOTSUP
        je      .try_taller_root
        test    eax,eax
        jnz     .out
.zero_bitmap_tail:
        mov     edx,[r14+16]
        lea     rdi,[r15+rdx]
        mov     rcx,r12
        sub     rcx,rdx
        xor     eax,eax
        rep     stosb
        mov     [r14+16],r12d
.set_bits:
        mov     rax,[rsp+80]
        call    .clear_slot
        jnc     .invalid
        lea     rsi,[fs_ntfs_insert_path]
        mov     edi,[fs_ntfs_insert_ancestors]
.retire_branch:
        test    edi,edi
        jz      .publish_slots
        mov     rax,[rsi]
        mov     ecx,[fs_ntfs_index_bytes]
        bsf     ecx,ecx
        shr     rax,cl
        call    .clear_slot
        jnc     .invalid
        add     rsi,NTFS_INDEX_PATH_ENTRY
        dec     edi
        jmp     .retire_branch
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
        add     rsp,224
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
