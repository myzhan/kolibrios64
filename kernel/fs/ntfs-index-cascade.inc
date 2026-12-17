; Child VCNs cannot use bit 63. Staged branches use it to identify
; references to slots that will be assigned by the allocation plan.

; RCX original allocation, RDX leaf separator, R8 its bytes, R9 old
; leaf VCN, R10 optional rename growth plan. Stage the path bottom up.
; Return RDX/R8 final separator and size (zero when none), R9 slot count,
; and R10 child slot.
fs_ntfs_plan_branch_splits:
        fs_enter
        sub     rsp,64
        mov     [rsp+56],r10
        mov     r12,rcx
        mov     r13,r9
        mov     r14d,[fs_ntfs_insert_ancestors]
        mov     r15d,2                ; slots zero and one are the leaves
        xor     ebx,ebx               ; start of the replacement below us
        mov     rbp,r8
        mov     rsi,rdx
        lea     rdi,[fs_ntfs_cow_pivot]
        mov     rcx,rbp
        rep     movsb
.next:
        dec     r14d
        imul    eax,r14d,NTFS_INDEX_PATH_ENTRY
        lea     rax,[fs_ntfs_insert_path+rax]
        mov     rdx,[rax+8]
        mov     [rsp+40],rdx          ; child entry being replaced
        mov     rdx,[rax]
        mov     [rsp+64],rdx          ; stream offset for snapshot identity
        mov     rcx,r12
        call    fs_ntfs_read_split_branch
        test    eax,eax
        jnz     .out
        mov     r10,[rsp+56]
        test    r10,r10
        jz      .check_branch
        mov     ecx,[fs_ntfs_index_bytes]
        bsf     ecx,ecx
        mov     rdx,[rsp+64]
        shr     rdx,cl
        inc     rdx
        mov     rcx,[r10+NTFS_RENAME_GROWTH_PARENT]
        mov     rax,[r10+NTFS_RENAME_GROWTH_SOURCE_PLAN]
        call    fs_ntfs_find_planned_index.from_list
        test    rax,rax
        jz      .check_branch
        mov     rcx,rax
        xor     edx,edx
        lea     r8,[fs_ntfs_split_branch]
        call    fs_ntfs_transfer_index_buffer
        test    eax,eax
        jnz     .out
.check_branch:
        call    fs_ntfs_check_cow_branch
        test    eax,eax
        jnz     .out
        mov     rdx,[rsp+40]
        call    fs_ntfs_split_branch_child
        test    eax,eax
        jnz     .out
        cmp     [rdx],r13
        jne     .invalid
        mov     r13,[fs_ntfs_split_branch+16]
        mov     [rsp+80],r15          ; first destination of this branch
        bts     rbx,63
        test    rbp,rbp
        jnz     .merge
        mov     [rdx],rbx
        jmp     .store_single

.merge:
        lea     rax,[fs_ntfs_split_branch]
        mov     rsi,[rsp+40]
        add     rsi,rax
        mov     [rsp+40],rsi
        lea     rdi,[fs_ntfs_cow_entries]
        mov     ecx,[rax+24]
        lea     rsi,[rax+rcx+24]
        mov     rcx,[rsp+40]
        sub     rcx,rsi
        rep     movsb

        mov     r11,rdi
        lea     rsi,[fs_ntfs_cow_pivot]
        mov     rcx,rbp
        rep     movsb
        add     word [r11+8],8
        mov     word [r11+12],1
        mov     [rdi],rbx
        add     rdi,8
        lea     rax,[rbx+1]           ; placeholder for the right child
        mov     rsi,[rsp+40]
        lea     rdx,[fs_ntfs_split_branch+24]
        mov     ecx,[rdx+4]
        add     rcx,rdx
        sub     rcx,rsi
        ; The old entry must be copied before replacing its child.
        mov     r11,rdi
        rep     movsb
        movzx   ecx,word [r11+8]
        mov     [r11+rcx-8],rax
        lea     rax,[fs_ntfs_cow_entries]
        sub     rdi,rax
        mov     [rsp+48],rdi          ; merged bytes, including terminal

        mov     rcx,rdi
        lea     rdx,[fs_ntfs_split_branch]
        call    fs_ntfs_begin_split_branch
        cmp     eax,FS_ENOTSUP
        je      .split
        test    eax,eax
        jnz     .out
        mov     rdi,rdx
        lea     rsi,[fs_ntfs_cow_entries]
        mov     rcx,[rsp+48]
        rep     movsb
.store_single:
        xor     ebp,ebp               ; no separator carried further
        mov     rcx,r15
        call    fs_ntfs_store_cow_branch
        test    eax,eax
        jnz     .out
        inc     r15
        jmp     .parent

.split:
        ; Pick a median among real keys. Its child moves to the left
        ; branch's terminal entry, while the key moves up to the parent.
        lea     rsi,[fs_ntfs_cow_entries]
        mov     rax,[rsp+48]
        sub     rax,24
        shr     rax,1
        lea     rcx,[rsi+rax]
.median:
        movzx   edx,word [rsi+8]
        lea     rax,[rsi+rdx]
        cmp     rax,rcx
        ja      .selected
        mov     rsi,rax
        jmp     .median
.selected:
        mov     [rsp+56],rsi
        mov     [rsp+64],rdx
        lea     rdx,[fs_ntfs_cow_entries]
        sub     rax,rdx
        mov     [rsp+72],rax          ; start of the right keys
        sub     rsi,rdx
        lea     rcx,[rsi+24]
        lea     rdx,[fs_ntfs_split_branch]
        call    fs_ntfs_begin_split_branch
        test    eax,eax
        jnz     .out
        mov     rdi,rdx
        lea     rsi,[fs_ntfs_cow_entries]
        mov     rcx,[rsp+56]
        sub     rcx,rsi
        rep     movsb
        mov     word [rdi+8],24
        mov     word [rdi+12],3
        mov     rax,[rsp+56]
        add     rax,[rsp+64]
        mov     rax,[rax-8]
        mov     [rdi+16],rax
        mov     rcx,r15
        call    fs_ntfs_store_cow_branch
        test    eax,eax
        jnz     .out
        inc     r15

        mov     rcx,[rsp+48]
        sub     rcx,[rsp+72]
        lea     rdx,[fs_ntfs_split_branch]
        call    fs_ntfs_begin_split_branch
        test    eax,eax
        jnz     .out
        mov     rdi,rdx
        lea     rsi,[fs_ntfs_cow_entries]
        add     rsi,[rsp+72]
        mov     rcx,[rsp+48]
        sub     rcx,[rsp+72]
        rep     movsb
        mov     rcx,r15
        call    fs_ntfs_store_cow_branch
        test    eax,eax
        jnz     .out
        inc     r15
        mov     rsi,[rsp+56]
        mov     rbp,[rsp+64]
        sub     rbp,8
        lea     rdi,[fs_ntfs_cow_pivot]
        mov     rcx,rbp
        rep     movsb
        mov     [fs_ntfs_cow_pivot+8],bp
        mov     word [fs_ntfs_cow_pivot+12],0
.parent:
        mov     rbx,[rsp+80]
        test    r14d,r14d
        jnz     .next
        lea     rdx,[fs_ntfs_cow_pivot]
        mov     r8,rbp
        mov     r9,r15
        mov     r10,rbx
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,64
        fs_leave
        ret

; Check all entries of an original branch before reserving bit 63 for
; staged references. The terminal key is included in the occupied size.
fs_ntfs_check_cow_branch:
        lea     r8,[fs_ntfs_split_branch+24]
        mov     eax,[r8]
        mov     edx,[r8+4]
        cmp     eax,edx
        ja      .invalid
        lea     r9,[r8+rax]
        lea     r10,[r8+rdx]
.entry:
        lea     rax,[r9+24]
        cmp     rax,r10
        ja      .invalid
        movzx   eax,word [r9+8]
        cmp     eax,24
        jb      .invalid
        test    eax,7
        jnz     .invalid
        lea     rdx,[r9+rax]
        cmp     rdx,r10
        ja      .invalid
        bt      qword [rdx-8],63     ; high-bit VCNs are reserved in staging
        jc      .invalid
        cmp     word [r9+12],1
        je      .advance
        cmp     word [r9+12],3
        jne     .invalid
        cmp     eax,24
        jne     .invalid
        cmp     rdx,r10
        jne     .invalid
        xor     eax,eax
        ret
.advance:
        mov     r9,rdx
        jmp     .entry
.invalid:
        mov     eax,FS_EIO
        ret

; RCX destination slot index. Preserve the deprotected INDX snapshot.
fs_ntfs_store_cow_branch:
        fs_enter
        mov     rbx,rcx
        call    pmm_alloc_page
        test    eax,eax
        jnz     .memory
        mov     qword [rdx+NTFS_STAGE_NEXT],0
        mov     [rdx+NTFS_STAGE_BLOCK],rbx
        mov     eax,[fs_ntfs_index_bytes]
        mov     [rdx+NTFS_STAGE_LENGTH],rax
        mov     qword [rdx+NTFS_STAGE_COUNT],0
        mov     qword [rdx+NTFS_STAGE_MORE],0
        mov     rax,[fs_ntfs_cow_branch_tail]
        test    rax,rax
        jz      .first
        mov     [rax+NTFS_STAGE_NEXT],rdx
        jmp     .link
.first:
        mov     [fs_ntfs_resize_index_plan],rdx
.link:
        mov     [fs_ntfs_cow_branch_tail],rdx
        mov     rcx,rdx
        mov     edx,1
        lea     r8,[fs_ntfs_split_branch]
        call    fs_ntfs_transfer_index_buffer
        jmp     .out
.memory:
        mov     eax,FS_ENOMEM
.out:
        fs_leave
        ret

; RCX staged allocation. Write new branches in bottom-up order.
fs_ntfs_write_cow_branches:
        fs_enter
        mov     r12,rcx
        mov     rbx,[fs_ntfs_resize_index_plan]
        lea     r13,[fs_ntfs_resize_payload]
        mov     r14d,[fs_ntfs_index_bytes]
.branch:
        test    rbx,rbx
        jz      .done
        mov     rcx,rbx
        xor     edx,edx
        mov     r8,r13
        call    fs_ntfs_transfer_index_buffer
        test    eax,eax
        jnz     .out
        call    fs_ntfs_split_vcn_unit
        mov     rbp,rcx
        mov     eax,[r13+24]
        lea     rsi,[r13+rax+24]
        mov     eax,[r13+28]
        lea     rdi,[r13+rax+24]
.child:
        movzx   eax,word [rsi+8]
        add     rsi,rax
        mov     rax,[rsi-8]
        btr     rax,63
        jnc     .advance
        mov     edx,[fs_ntfs_cow_slot_count]
        cmp     rax,rdx
        jae     .invalid
        mov     rax,[fs_ntfs_split_slots+rax*8]
        imul    rax,r14
        mov     ecx,ebp
        shr     rax,cl
        mov     [rsi-8],rax
.advance:
        cmp     rsi,rdi
        jb      .child
        mov     rax,[rbx+NTFS_STAGE_BLOCK]
        mov     r15,[fs_ntfs_split_slots+rax*8]
        imul    r15,r14
        mov     rax,r15
        mov     ecx,ebp
        shr     rax,cl
        mov     [r13+16],rax
        mov     rcx,r13
        mov     edx,r14d
        call    fs_ntfs_restore_write_fixups
        mov     rcx,r12
        mov     rdx,r15
        mov     r8,r13
        mov     r9,r14
        call    fs_ntfs_write_mapped
        test    eax,eax
        jnz     .out
        mov     rbx,[rbx+NTFS_STAGE_NEXT]
        jmp     .branch
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
