NTFS_INDEX_SPAN_BYTES = 16
NTFS_INDEX_MAX_SPANS = NTFS_MAX_RECORD/FS_SECTOR_SIZE
NTFS_STAGE_DELETE_KEY = 1
NTFS_STAGE_UPDATE_INFO = 2

; Each staged container uses a PMM page for its header, mappings, and
; the beginning of its snapshot. Further data pages are linked as needed.
NTFS_STAGE_NEXT = 0
NTFS_STAGE_OWNER = 8
NTFS_STAGE_BLOCK = 16
NTFS_STAGE_LENGTH = 24
NTFS_STAGE_COUNT = 32
NTFS_STAGE_MORE = 40
NTFS_STAGE_SPANS = 48

; RCX checked FILE_NAME value, RDX target reference, R8 allocated size,
; R9 logical size. Stage the matching I30 key and update the FILE_NAME.
; Keys in the same FILE or INDX record share one staged copy.
fs_ntfs_stage_resize_index:
        xor     r10d,r10d
        jmp     fs_ntfs_stage_index_key

; RCX checked FILE_NAME, RDX file reference. Remove a leaf key.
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
        mov     [rsp+56],r10d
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
        mov     [rsp+64],rax
        mov     rsi,r9                ; containing record buffer
        mov     rbx,rdx
        sub     rbx,rsi               ; key offset within its container
        mov     rbp,r11               ; FILE reference for the root case
        mov     r15,r8
        shr     r15,32               ; zero for root, otherwise block ordinal
        test    r10,r10
        jz      .find
        mov     rbp,[r12]             ; directory reference for allocated block
.find:
        mov     rdi,[fs_ntfs_resize_index_plan]
.existing:
        test    rdi,rdi
        jz      .new
        cmp     [rdi+NTFS_STAGE_OWNER],rbp
        jne     .advance
        cmp     [rdi+NTFS_STAGE_BLOCK],r15
        je      .merge
.advance:
        mov     rdi,[rdi+NTFS_STAGE_NEXT]
        jmp     .existing
.merge:
        mov     [rsp+32],rdi
        mov     rcx,rdi
        xor     edx,edx
        call    fs_ntfs_transfer_index_snapshot
        test    eax,eax
        jnz     .out
        jmp     .update
.new:
        mov     qword [rsp+40],0      ; span count
        mov     eax,[fs_ntfs_record_bytes]
        test    r15,r15
        jz      .allocate
        mov     rdx,r15
        dec     rdx
        mov     r8d,[fs_ntfs_index_bytes]
        imul    rdx,r8
        mov     rcx,r10
        call    fs_ntfs_plan_index_write
        test    eax,eax
        jnz     .out
        mov     [rsp+40],r8
        mov     eax,[fs_ntfs_index_bytes]
.allocate:
        mov     [rsp+48],rax          ; snapshot size
        call    pmm_alloc_page
        test    eax,eax
        jnz     .no_memory
        mov     [rsp+32],rdx
        mov     rax,[fs_ntfs_resize_index_plan]
        mov     [rdx+NTFS_STAGE_NEXT],rax
        mov     [fs_ntfs_resize_index_plan],rdx
        mov     [rdx+NTFS_STAGE_OWNER],rbp
        mov     [rdx+NTFS_STAGE_BLOCK],r15
        mov     rax,[rsp+48]
        mov     [rdx+NTFS_STAGE_LENGTH],rax
        mov     rax,[rsp+40]
        mov     [rdx+NTFS_STAGE_COUNT],rax
        mov     qword [rdx+NTFS_STAGE_MORE],0
        lea     rdi,[fs_ntfs_resize_index]
        mov     rcx,[rsp+48]
        rep     movsb
        lea     rsi,[fs_ntfs_resize_spans]
        lea     rdi,[rdx+NTFS_STAGE_SPANS]
        mov     rcx,[rsp+40]
        imul    rcx,NTFS_INDEX_SPAN_BYTES
        rep     movsb
.update:
        cmp     dword [rsp+56],NTFS_STAGE_DELETE_KEY
        je      .delete
        cmp     dword [rsp+56],NTFS_STAGE_UPDATE_INFO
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
        mov     rcx,[rsp+64]
        mov     rdx,r15
        call    fs_ntfs_delete_staged_key
        test    eax,eax
        jz      .save
        jmp     .out
.no_memory:
        mov     eax,FS_ENOMEM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        add     rsp,32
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

; RCX original leaf entry and RDX block ordinal (zero for a FILE).
; Locate the key again in the staged container because a previous deletion
; in the same leaf may have shifted it. Internal separator keys stay in place.
fs_ntfs_delete_staged_key:
        fs_enter
        mov     r12,rcx
        lea     rbx,[fs_ntfs_resize_index]
        xor     ebp,ebp
        lea     r13,[rbx+24]
        test    rdx,rdx
        jnz     .leaf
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
.leaf:
        test    byte [r13+12],1
        jnz     .unsupported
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
        jnz     .invalid
        cmp     eax,ebx
        jne     .advance
        mov     rsi,r12
        mov     rdi,r14
        mov     ecx,ebx
        repe    cmpsb
        je      .remove
.advance:
        mov     r14,rdx
        jmp     .find
.remove:
        sub     [r13+4],ebx
        test    rbp,rbp
        jz      .move
        sub     [r13+8],ebx
        sub     [rbp+4],ebx
        sub     [rbp+16],ebx
        lea     rax,[fs_ntfs_resize_index]
        mov     r15d,[rax+24]
        sub     [rax+24],ebx
        add     r15,rax
.move:
        mov     rdi,r14
        mov     rsi,rdx
        mov     rcx,r15
        sub     rcx,rsi
        rep     movsb
        mov     ecx,ebx
        xor     eax,eax
        rep     stosb
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
