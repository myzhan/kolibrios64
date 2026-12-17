NTFS_INDEX_SPAN_BYTES = 16
NTFS_INDEX_MAX_SPANS = NTFS_MAX_RECORD/FS_SECTOR_SIZE
NTFS_STAGE_DELETE_KEY = 1
NTFS_STAGE_UPDATE_INFO = 2
NTFS_STAGE_REPLACED = 2

; Each staged container uses a PMM page for its header, mappings, and
; the beginning of its snapshot. Further data pages are linked as needed.
NTFS_STAGE_NEXT = 0
NTFS_STAGE_OWNER = 8
NTFS_STAGE_BLOCK = 16
NTFS_STAGE_LENGTH = 24
NTFS_STAGE_COUNT = 32
NTFS_STAGE_MORE = 40
NTFS_STAGE_FLAGS = 48
NTFS_STAGE_SPANS = 56

; RCX checked FILE_NAME value, RDX target reference, R8 allocated size,
; R9 logical size. Stage the matching I30 key and update the FILE_NAME.
; Keys in the same FILE or INDX record share one staged copy.
fs_ntfs_stage_resize_index:
        xor     r10d,r10d
        jmp     fs_ntfs_stage_index_key

; RCX checked FILE_NAME, RDX file reference. Remove the associated key.
fs_ntfs_stage_delete_index:
        mov     r10d,NTFS_STAGE_DELETE_KEY
        jmp     fs_ntfs_stage_index_key

; RCX FILE_NAME, RDX file reference, R8 changed STANDARD_INFORMATION,
; R9D selected metadata fields. Update both copies of these fields.
fs_ntfs_stage_info_index:
        mov     r10d,NTFS_STAGE_UPDATE_INFO
fs_ntfs_stage_index_key:
        fs_enter
        sub     rsp,32
        mov     [rsp+40],r10d
        mov     r12,rcx
        mov     r13,r8
        mov     r14,r9
        mov     r8,rdx
        mov     rdx,rcx
        mov     rcx,[r12]
        call    fs_ntfs_find_index_key
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .unsupported
        lea     rax,[rdx-16]
        mov     [rsp+48],rax
        mov     rsi,r9                ; containing record buffer
        mov     rbx,rdx
        sub     rbx,rsi               ; key offset within its container
        mov     rbp,r11               ; FILE reference for the root case
        mov     r15,r8
        shr     r15,32               ; zero for root, otherwise block ordinal
        test    r10,r10
        cmovnz  rbp,[r12]             ; directory reference for allocated block
        mov     rcx,rbp
        mov     rdx,r15
        mov     r8,rsi
        mov     r9,r10
        call    fs_ntfs_get_index_snapshot
        test    eax,eax
        jnz     .out
        mov     [rsp+32],rdx
.update:
        cmp     dword [rsp+40],NTFS_STAGE_DELETE_KEY
        je      .delete
        cmp     dword [rsp+40],NTFS_STAGE_UPDATE_INFO
        je      .info
        mov     [r12+40],r13
        mov     [r12+48],r14
        lea     rax,[fs_ntfs_resize_index]
        mov     [rax+rbx+40],r13
        mov     [rax+rbx+48],r14
.save:
        mov     rcx,[rsp+32]
        mov     edx,1
        call    fs_ntfs_transfer_index_snapshot
        jmp     .out
.info:
        mov     rcx,r12
        mov     rdx,r13
        mov     r8d,r14d
        call    fs_ntfs_copy_name_info
        lea     rcx,[fs_ntfs_resize_index+rbx]
        mov     rdx,r13
        mov     r8d,r14d
        call    fs_ntfs_copy_name_info
        jmp     .save
.delete:
        mov     rcx,[rsp+48]
        test    byte [rcx+12],1
        jnz     .separator
        mov     rdx,r15
        call    fs_ntfs_delete_staged_key
        test    eax,eax
        jz      .save
        jmp     .out
.separator:
        mov     rdx,[rsp+32]
        call    fs_ntfs_delete_separator
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        add     rsp,32
        fs_leave
        ret

; RCX owner, RDX block ordinal. Return RAX = matching stage or zero.
fs_ntfs_find_planned_index:
        mov     rax,[fs_ntfs_resize_index_plan]
.from_list:
        test    rax,rax
        jz      .out
        cmp     [rax+NTFS_STAGE_OWNER],rcx
        jne     .advance
        cmp     [rax+NTFS_STAGE_BLOCK],rdx
        je      .out
.advance:
        mov     rax,[rax+NTFS_STAGE_NEXT]
        jmp     .from_list
.out:
        ret

; RCX owner, RDX block ordinal (zero for FILE), R8 original buffer,
; R9 allocation attribute. Return RDX stage and load fs_ntfs_resize_index.
fs_ntfs_get_index_snapshot:
        fs_enter
        mov     rbp,rcx
        mov     r15,rdx
        mov     rsi,r8
        mov     r12,r9
        call    fs_ntfs_find_planned_index
        test    rax,rax
        jz      .new
        mov     rdi,rax
        mov     rcx,rdi
        xor     edx,edx
        call    fs_ntfs_transfer_index_snapshot
        mov     rdx,rdi
        jmp     .out
.new:
        xor     r13d,r13d             ; span count
        mov     r14d,[fs_ntfs_record_bytes]
        test    r15,r15
        jz      .allocate
        mov     rdx,r15
        dec     rdx
        mov     r14d,[fs_ntfs_index_bytes]
        imul    rdx,r14
        mov     r8,r14
        mov     rcx,r12
        call    fs_ntfs_plan_index_write
        test    eax,eax
        jnz     .out
        mov     r13,r8
.allocate:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .no_memory
        mov     rax,[fs_ntfs_resize_index_plan]
        mov     [rdx+NTFS_STAGE_NEXT],rax
        mov     [fs_ntfs_resize_index_plan],rdx
        mov     [rdx+NTFS_STAGE_OWNER],rbp
        mov     [rdx+NTFS_STAGE_BLOCK],r15
        mov     [rdx+NTFS_STAGE_LENGTH],r14
        mov     [rdx+NTFS_STAGE_COUNT],r13
        mov     qword [rdx+NTFS_STAGE_MORE],0
        mov     qword [rdx+NTFS_STAGE_FLAGS],0
        lea     rdi,[fs_ntfs_resize_index]
        mov     rcx,r14
        rep     movsb
        lea     rsi,[fs_ntfs_resize_spans]
        lea     rdi,[rdx+NTFS_STAGE_SPANS]
        imul    rcx,r13,NTFS_INDEX_SPAN_BYTES
        rep     movsb
        xor     eax,eax
        jmp     .out
.no_memory:
        mov     eax,FS_ENOMEM
.out:
        fs_leave
        ret

; RCX = I30 allocation extent, RDX = logical block offset, R8 = size.
; Resolve all physical spans before setting the volume dirty. The parent
; directory attribute list is still loaded by the exact-name lookup.
fs_ntfs_plan_index_write:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     r13,r8
        xor     r14d,r14d
        lea     rdi,[fs_ntfs_resize_spans]
        lea     rax,[r12+r13]
        cmp     rax,[rbx+56]
        ja      .invalid
.next:
        mov     rcx,rbx
        mov     rdx,r12
        mov     r8,r13
        xor     r10d,r10d
        mov     eax,NTFS_INDEX_ALLOCATION or NTFS_INDEX_NAME
        cmp     dword [fs_ntfs_list_bytes],0
        cmovne  r10d,eax
        call    fs_ntfs_map_bytes
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .invalid
        cmp     r14d,NTFS_INDEX_MAX_SPANS
        jae     .invalid
        lea     r11,[rdx+r8]
        lea     r10,[fs_ntfs_resize_spans]
.overlap:
        cmp     r10,rdi
        je      .append
        mov     rax,[r10]
        cmp     rax,r11
        jae     .advance
        add     rax,[r10+8]
        cmp     rax,rdx
        ja      .invalid
.advance:
        add     r10,NTFS_INDEX_SPAN_BYTES
        jmp     .overlap
.append:
        ; Distinct directory blocks must not share any physical bytes.
        mov     r10,[fs_ntfs_resize_index_plan]
.staged:
        test    r10,r10
        jz      .store
        mov     ecx,[r10+NTFS_STAGE_COUNT]
        test    ecx,ecx
        jz      .next_stage
        lea     rsi,[r10+NTFS_STAGE_SPANS]
.staged_span:
        mov     rax,[rsi]
        cmp     rax,r11
        jae     .next_span
        add     rax,[rsi+8]
        cmp     rax,rdx
        ja      .invalid
.next_span:
        add     rsi,NTFS_INDEX_SPAN_BYTES
        dec     ecx
        jnz     .staged_span
.next_stage:
        mov     r10,[r10+NTFS_STAGE_NEXT]
        jmp     .staged
.store:
        mov     [rdi],rdx
        mov     [rdi+8],r8
        add     rdi,NTFS_INDEX_SPAN_BYTES
        inc     r14d
        add     r12,r8
        sub     r13,r8
        jnz     .next
        mov     r8d,r14d
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX = staged container, EDX = 0 load or 1 store the scratch snapshot.
fs_ntfs_transfer_index_snapshot:
        lea     r8,[fs_ntfs_resize_index]
; R8 supplies an alternate scratch buffer for the snapshot.
fs_ntfs_transfer_index_buffer:
        fs_enter
        mov     ebp,edx
        mov     r12,[rcx+NTFS_STAGE_LENGTH]
        lea     r13,[rcx+NTFS_STAGE_MORE]
        mov     rax,[rcx+NTFS_STAGE_COUNT]
        imul    rax,NTFS_INDEX_SPAN_BYTES
        add     rax,NTFS_STAGE_SPANS
        lea     r14,[rcx+rax]
        mov     ebx,4096
        sub     rbx,rax
        mov     r15,r8
.part:
        cmp     rbx,r12
        cmova   rbx,r12
        mov     rsi,r14
        mov     rdi,r15
        test    ebp,ebp
        jz      .copy
        xchg    rsi,rdi
.copy:
        mov     rcx,rbx
        rep     movsb
        add     r15,rbx
        sub     r12,rbx
        jz      .done
        mov     rdx,[r13]
        test    rdx,rdx
        jnz     .continuation
        test    ebp,ebp
        jz      .invalid
        call    pmm_alloc_page
        test    eax,eax
        jnz     .no_memory
        mov     [r13],rdx
        mov     qword [rdx],0
.continuation:
        mov     r13,rdx
        lea     r14,[rdx+8]
        mov     ebx,4096-8
        jmp     .part
.done:
        xor     eax,eax
        jmp     .out
.no_memory:
        mov     eax,FS_ENOMEM
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

fs_ntfs_commit_resize_indexes:
        fs_enter
        mov     rbx,[fs_ntfs_resize_index_plan]
.record:
        test    rbx,rbx
        jz      .done
        test    byte [rbx+NTFS_STAGE_FLAGS],NTFS_STAGE_REPLACED
        jnz     .next
        mov     rcx,rbx
        xor     edx,edx
        call    fs_ntfs_transfer_index_snapshot
        test    eax,eax
        jnz     .out
        mov     r12,[rbx+NTFS_STAGE_COUNT]
        lea     rsi,[fs_ntfs_resize_index]
        test    r12,r12
        jnz     .allocated
        mov     rcx,[rbx+NTFS_STAGE_OWNER]
        mov     rdx,rsi
        call    fs_ntfs_commit_record
        test    eax,eax
        jnz     .out
        jmp     .advance
.allocated:
        mov     rcx,rsi
        lea     rdx,[rbx+NTFS_STAGE_SPANS]
        mov     r8,r12
        call    fs_ntfs_write_index_spans
        test    eax,eax
        jnz     .out
.advance:
        cmp     qword [rbx+NTFS_STAGE_FLAGS],0
        je      .next
        call    blk_flush             ; make the new separator durable before its donor is removed
        test    eax,eax
        jnz     .out
.next:
        mov     rbx,[rbx+NTFS_STAGE_NEXT]
        jmp     .record
.done:
        xor     eax,eax
.out:
        fs_leave
        ret

; RCX deprotected INDX buffer, RDX checked physical spans, R8 count.
fs_ntfs_write_index_spans:
        fs_enter
        mov     rsi,rcx
        mov     rdi,rdx
        mov     r12,r8
        mov     edx,[fs_ntfs_index_bytes]
        call    fs_ntfs_restore_write_fixups
.write:
        mov     rcx,[rdi]
        mov     rdx,rsi
        mov     r8,[rdi+8]
        call    fs_ntfs_bytes_write
        test    eax,eax
        jnz     .out
        add     rsi,[rdi+8]
        add     rdi,NTFS_INDEX_SPAN_BYTES
        dec     r12
        jnz     .write
        xor     eax,eax
.out:
        fs_leave
        ret

fs_ntfs_discard_resize_indexes:
        fs_enter
        xor     ebx,ebx
        xchg    rbx,[fs_ntfs_resize_index_plan]
.record:
        test    rbx,rbx
        jz      .out
        mov     rsi,[rbx+NTFS_STAGE_MORE]
.data:
        test    rsi,rsi
        jz      .release_record
        mov     rcx,rsi
        mov     rsi,[rsi]
        call    pmm_free_page
        jmp     .data
.release_record:
        mov     rcx,rbx
        mov     rbx,[rbx+NTFS_STAGE_NEXT]
        call    pmm_free_page
        jmp     .record
.out:
        fs_leave
        ret

; RCX original entry, RDX block ordinal (zero for a FILE). Return the
; matching staged entry in RDX, its node in RCX and root attribute in R8.
fs_ntfs_find_staged_entry:
        fs_enter
        mov     r12,rcx
        lea     rbx,[fs_ntfs_resize_index]
        xor     ebp,ebp
        lea     r13,[rbx+24]
        test    rdx,rdx
        jnz     .bounds
        mov     rcx,rbx
        mov     edx,NTFS_INDEX_ROOT
        mov     r8d,NTFS_INDEX_NAME
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rbp,rdx
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jz      .invalid
        lea     r13,[r8+16]
.bounds:
        mov     eax,[r13]
        mov     edx,[r13+4]
        lea     r14,[r13+rax]
        lea     r15,[r13+rdx]
        movzx   ebx,word [r12+8]
.find:
        lea     rax,[r14+16]
        cmp     rax,r15
        ja      .invalid
        movzx   eax,word [r14+8]
        cmp     eax,16
        jb      .invalid
        lea     rdx,[r14+rax]
        cmp     rdx,r15
        ja      .invalid
        test    byte [r14+12],2
        jnz     .missing
        cmp     eax,ebx
        jne     .advance
        mov     rsi,r12
        mov     rdi,r14
        mov     ecx,ebx
        repe    cmpsb
        je      .found
.advance:
        mov     r14,rdx
        jmp     .find
.found:
        mov     rcx,r13
        mov     rdx,r14
        mov     r8,rbp
        xor     eax,eax
        jmp     .out
.missing:
        mov     eax,FS_ENOENT
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX original leaf entry and RDX block ordinal.
fs_ntfs_delete_staged_key:
        sub     rsp,40
        call    fs_ntfs_find_staged_entry
        test    eax,eax
        jnz     .out
        test    byte [rcx+12],1
        jnz     .invalid
        xor     r9d,r9d
        call    fs_ntfs_resize_staged_key
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,40
        ret

; RCX index header, RDX key, R8 root attribute (or zero), R9D new key size.
; Resize space for that one key. Its replacement is provided by the caller.
fs_ntfs_resize_staged_key:
        fs_enter
        mov     r12,rdx
        movzx   ebx,word [rdx+8]
        lea     rsi,[rdx+rbx]
        sub     r9d,ebx
        movsxd  rbx,r9d
        test    rbx,rbx
        jz      .done
        mov     edi,[rcx+4]
        add     rdi,rcx
        test    r8,r8
        jz      .allocated
        lea     rax,[fs_ntfs_resize_index]
        mov     edi,[rax+24]
        lea     edx,[rdi+rbx]
        cmp     edx,[fs_ntfs_record_bytes]
        ja      .unsupported
        mov     [rax+24],edx
        add     rdi,rax
        add     [rcx+8],ebx
        add     [r8+4],ebx
        add     [r8+16],ebx
        jmp     .resize
.allocated:
        mov     eax,[rcx+4]
        add     eax,ebx
        cmp     eax,[rcx+8]
        ja      .unsupported
.resize:
        add     [rcx+4],ebx
        mov     rcx,rdi
        sub     rcx,rsi
        test    rbx,rbx
        js      .shrink
        lea     rsi,[rdi-1]
        lea     rdi,[rsi+rbx]
        std
        rep     movsb
        cld
        jmp     .done
.shrink:
        lea     rdi,[rsi+rbx]
        rep     movsb
        neg     ebx
        mov     ecx,ebx
        xor     eax,eax
        rep     stosb
.done:
        xor     eax,eax
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; RCX original separator, RDX its stage. Promote the predecessor or
; successor from a leaf and keep the separator's existing child pointer.
fs_ntfs_delete_separator:
        fs_enter
        sub     rsp,64
        mov     r13,rdx
        lea     r12,[fs_ntfs_delete_key]
        mov     rsi,rcx
        movzx   ecx,word [rsi+8]
        cmp     ecx,608
        ja      .unsupported
        cmp     word [rsi+12],1
        jne     .invalid
        mov     rdi,r12
        rep     movsb
        mov     r14,[r12+16]          ; directory reference
        mov     rcx,r12
        mov     rdx,[r13+NTFS_STAGE_BLOCK]
        call    fs_ntfs_find_staged_entry
        test    eax,eax
        jnz     .out
        test    byte [rcx+12],1
        jz      .invalid
        movzx   eax,word [rdx+8]
        lea     rbx,[rdx+rax]
        mov     rax,[rbx-8]
        mov     [rsp+32],rax          ; left child VCN
        mov     eax,[rcx+4]
        lea     r9,[rcx+rax]
        lea     rax,[rbx+24]
        cmp     rax,r9
        ja      .invalid
        test    byte [rbx+12],1
        jz      .invalid
        movzx   eax,word [rbx+8]
        cmp     eax,24
        jb      .invalid
        lea     rcx,[rbx+rax]
        cmp     rcx,r9
        ja      .invalid
        mov     rax,[rcx-8]
        cmp     rax,[rsp+32]
        je      .invalid
        mov     [rsp+40],rax          ; right child VCN
        mov     rcx,r13
        mov     edx,1
        call    fs_ntfs_transfer_index_snapshot
        test    eax,eax
        jnz     .out

        mov     ebp,1                 ; right edge of the left subtree
.donor:
        mov     rdx,[rsp+32]
        test    ebp,ebp
        cmovz   rdx,[rsp+40]
        mov     rcx,r14
        mov     r8d,ebp
        call    fs_ntfs_find_index_edge
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .other_edge
        cmp     [rdx],r14
        jne     .invalid
        lea     r15,[fs_ntfs_cow_pivot]
        lea     rsi,[rdx-16]
        mov     rax,[rsi]
        cmp     rax,[r12]             ; an alias of the file being deleted
        je      .other_edge
        shr     rax,48
        jz      .invalid
        movzx   ecx,word [rsi+8]
        cmp     ecx,600
        ja      .other_edge
        mov     ebx,ecx
        mov     [rsp+56],r9           ; original donor buffer
        mov     [rsp+64],r10          ; allocation extent
        shr     r8,32
        mov     [rsp+72],r8           ; donor block ordinal
        mov     rdi,r15
        rep     movsb

        lea     rsi,[r12+16+66]
        lea     rdi,[fs_lfn_units]
        movzx   ecx,byte [r12+16+64]
        mov     edx,ecx
        rep     movsw
        lea     rcx,[r15+16]
        call    fs_ntfs_create_collate
        test    ebp,ebp
        jz      .right_order
        test    eax,eax
        jle     .invalid
        jmp     .fit
.right_order:
        test    eax,eax
        jge     .invalid
.fit:
        mov     rcx,r13
        xor     edx,edx
        call    fs_ntfs_transfer_index_snapshot
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     rdx,[r13+NTFS_STAGE_BLOCK]
        call    fs_ntfs_find_staged_entry
        test    eax,eax
        jnz     .out
        mov     [rsp+48],rdx
        lea     r9d,[rbx+8]
        call    fs_ntfs_resize_staged_key
        cmp     eax,FS_ENOTSUP
        je      .other_edge
        test    eax,eax
        jnz     .out
        mov     rdi,[rsp+48]
        mov     r11,rdi
        mov     rsi,r15
        mov     ecx,ebx
        rep     movsb
        add     word [r11+8],8
        mov     word [r11+12],1
        mov     rax,[rsp+32]
        mov     [rdi],rax
        mov     rcx,r13
        mov     edx,1
        call    fs_ntfs_transfer_index_snapshot
        test    eax,eax
        jnz     .out

        mov     rcx,r14
        mov     rdx,[rsp+72]
        mov     r8,[rsp+56]
        mov     r9,[rsp+64]
        call    fs_ntfs_get_index_snapshot
        test    eax,eax
        jnz     .out
        mov     rbx,rdx
        mov     rcx,r15
        mov     rdx,[rsp+72]
        call    fs_ntfs_delete_staged_key
        test    eax,eax
        jnz     .out
        mov     rcx,rbx
        mov     edx,1
        call    fs_ntfs_transfer_index_snapshot
        test    eax,eax
        jnz     .out

.publish_parent:
        ; Publish the new separator before removing its former leaf key.
        ; Publish a pruned parent before clearing the detached slots.
        lea     rdx,[fs_ntfs_resize_index_plan]
.parent_link:
        mov     rax,[rdx]
        cmp     rax,r13
        je      .reorder
        lea     rdx,[rax+NTFS_STAGE_NEXT]
        jmp     .parent_link
.reorder:
        mov     rax,[r13+NTFS_STAGE_NEXT]
        mov     [rdx],rax
        mov     rax,[fs_ntfs_resize_index_plan]
        mov     [r13+NTFS_STAGE_NEXT],rax
        mov     [fs_ntfs_resize_index_plan],r13
        mov     qword [r13+NTFS_STAGE_FLAGS],1
        xor     eax,eax
        jmp     .out
.other_edge:
        test    ebp,ebp
        jz      .prune
        xor     ebp,ebp
        jmp     .donor
.prune:
        mov     ebp,1
.empty_child:
        mov     rcx,r14
        mov     rdx,[rsp+32]
        test    ebp,ebp
        cmovz   rdx,[rsp+40]
        call    fs_ntfs_check_empty_subtree
        cmp     eax,FS_EBUSY
        je      .other_child
        test    eax,eax
        jnz     .out
        mov     rcx,r14
        call    fs_ntfs_stage_empty_slots
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        xor     edx,edx
        call    fs_ntfs_transfer_index_snapshot
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     rdx,[r13+NTFS_STAGE_BLOCK]
        call    fs_ntfs_find_staged_entry
        test    eax,eax
        jnz     .out
        test    ebp,ebp
        jnz     .remove_separator     ; next entry already points to the surviving right child
        movzx   eax,word [rdx+8]
        lea     r11,[rdx+rax]
        movzx   eax,word [r11+8]
        mov     r10,[rsp+32]
        mov     [r11+rax-8],r10       ; next entry takes the surviving left child
.remove_separator:
        xor     r9d,r9d
        call    fs_ntfs_resize_staged_key
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        mov     edx,1
        call    fs_ntfs_transfer_index_snapshot
        test    eax,eax
        jz      .publish_parent
        jmp     .out
.other_child:
        test    ebp,ebp
        jz      .unsupported
        xor     ebp,ebp
        jmp     .empty_child
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,64
        fs_leave
        ret

; RCX directory base reference, RDX length of fs_ntfs_empty_slots.
; Clear only the verified slots in its resident I30 bitmap.
fs_ntfs_stage_empty_slots:
        fs_enter
        cmp     dword [fs_ntfs_list_bytes],0
        jne     .unsupported
        mov     r12,rdx
        xor     edx,edx
        lea     r8,[fs_ntfs_directory]
        xor     r9d,r9d
        call    fs_ntfs_get_index_snapshot
        test    eax,eax
        jnz     .out
        mov     r13,rdx
        lea     rcx,[fs_ntfs_resize_index]
        mov     edx,NTFS_BITMAP
        mov     r8d,NTFS_INDEX_NAME
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        cmp     byte [rdx+8],0
        jne     .unsupported
        cmp     word [rdx+12],0
        jne     .invalid
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        xor     edi,edi
.clear:
        mov     ecx,[fs_ntfs_empty_slots+rdi*4]
        mov     eax,ecx
        shr     eax,3
        cmp     rax,rdx
        jae     .invalid
        and     ecx,7
        mov     r9d,1
        shl     r9d,cl
        test    [r8+rax],r9b
        jz      .invalid
        not     r9b
        and     [r8+rax],r9b
        inc     edi
        cmp     rdi,r12
        jb      .clear
        mov     rcx,r13
        mov     edx,1
        call    fs_ntfs_transfer_index_snapshot
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
