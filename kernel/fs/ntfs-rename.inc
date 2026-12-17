NTFS_RENAME_PROMOTE_ROOT = 1
NTFS_RENAME_SPLIT_LEAF = 2
NTFS_RENAME_GROWTH_TYPE = 0
NTFS_RENAME_GROWTH_PARENT = 8
NTFS_RENAME_GROWTH_ALLOC = 16
NTFS_RENAME_GROWTH_LEFT = 24
NTFS_RENAME_GROWTH_LCN = 32
NTFS_RENAME_GROWTH_CLAIM = 40
NTFS_RENAME_GROWTH_RIGHT = 48
NTFS_RENAME_GROWTH_BRANCH = 56
NTFS_RENAME_GROWTH_SOURCE_PLAN = 64
NTFS_RENAME_GROWTH_SIZE = 72

; RCX new path, RDX source FILE reference, R8 source FILE_NAME attribute,
; R9 its paired name attribute or zero, R10 growth plan. The source keys are already removed
; from the staged snapshots. Keep the FILE record and all data attributes.
fs_ntfs_stage_rename:
        fs_enter
        mov     [rsp+32],r10
        mov     r12,rdx
        mov     r14,r8
        mov     r15,r9
        mov     rsi,rcx
        mov     r13,rcx
        xor     ebx,ebx
.path:
        mov     al,[rsi+rbx]
        test    al,al
        jz      .name
        inc     ebx
        cmp     ebx,FS_PATH_MAX
        jae     .invalid
        cmp     al,'/'
        jne     .path
        lea     r13,[rsi+rbx]
        jmp     .path
.name:
        mov     rcx,r13
        sub     rcx,rsi
        sub     ebx,ecx
        jz      .invalid
        lea     rdi,[fs_parent_path]
        rep     movsb
        mov     byte [rdi],0
        lea     rcx,[fs_parent_path]
        call    fs_stream_resolve
        test    eax,eax
        jnz     .out
        mov     al,[fs_ent_buf+11]
        and     al,FS_ATTR_DIRECTORY or FS_ATTR_READ_ONLY
        cmp     al,FS_ATTR_DIRECTORY
        jne     .denied
        mov     rbp,[fs_stream_object_id]
        shl     rbp,16
        shr     rbp,16
        movzx   eax,word [fs_ntfs_record+16]
        test    eax,eax
        jz      .invalid
        shl     rax,48
        or      rbp,rax
        test    word [fs_ntfs_resize_record+22],2
        jz      .validate_name
        movzx   eax,word [r14+20]
        cmp     rbp,[r14+rax]
        je      .validate_name
        xor     eax,eax
        test    r15,r15
        setnz   al
        inc     eax
        cmp     [fs_ntfs_resize_record+18],ax
        jne     .unsupported           ; every name of a directory shares one parent
        mov     rcx,rbp
        mov     rdx,r12
        call    fs_ntfs_check_rename_ancestry
        test    eax,eax
        jnz     .out
.validate_name:
        mov     rcx,r13
        mov     edx,ebx
        call    fs_lfn_write_component
        test    eax,eax
        js      .out
        mov     rcx,r13
        mov     edx,ebx
        call    fs_lfn_prepare
        test    eax,eax
        jnz     .out
        call    fs_ntfs_pending_name_length
        mov     ebx,eax
        movzx   eax,word [r14+20]
        lea     rdi,[r14+rax]
        cmp     [rdi],rbp
        jne     .rewrite
        movzx   eax,byte [rdi+64]
        cmp     eax,ebx
        jne     .rewrite
        add     rdi,66
        lea     rsi,[fs_lfn_units]
        mov     ecx,ebx
        repe    cmpsw
        jne     .rewrite
        mov     eax,FS_EALREADY       ; discard staged removals for the exact same name
        jmp     .out
.rewrite:
        test    r15,r15
        jz      .resize
        mov     eax,[r15+4]
        mov     rdx,r15
        lea     rcx,[fs_ntfs_resize_record]
        cmp     r15,r14
        ja      .remove_pair
        sub     r14,rax
.remove_pair:
        call    fs_ntfs_remove_file_attribute
        dec     word [fs_ntfs_resize_record+18]
.resize:
        movzx   r15d,word [r14+20]
        lea     r8,[rbx*2+r15+73]
        and     r8,-8
        call    fs_ntfs_resize_staged.resize_attribute
        test    eax,eax
        jnz     .out
        lea     eax,[rbx*2+66]
        mov     [r14+16],eax
        lea     r9,[r14+r15]
        mov     [r9],rbp
        mov     [r9+64],bl
        mov     byte [r9+65],1         ; Win32 name, without a stale DOS alias
        lea     rdi,[r9+66]
        lea     rsi,[fs_lfn_units]
        mov     ecx,ebx
        rep     movsw
        mov     ecx,[r14+4]
        add     rcx,r14
        sub     rcx,rdi
        xor     eax,eax
        rep     stosb
        mov     rcx,rbp
        mov     rdx,r12
        mov     r8d,ebx
        mov     r10,[rsp+32]
        call    fs_ntfs_stage_rename_insert
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
.out:
        fs_leave
        ret

; RCX destination directory reference, RDX directory being moved.
; Validate each parent reference and its matching I30 key before ascending.
fs_ntfs_check_rename_ancestry:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        shl     r13,16                  ; compare record numbers across aliases
        mov     ebx,FS_PATH_MAX/2
.directory:
        mov     rbp,r12
        shr     rbp,48
        jz      .invalid
        mov     rbp,r12
        shl     rbp,16
        cmp     rbp,r13
        je      .cycle
        mov     rcx,r12
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        test    word [fs_ntfs_record+22],2
        jz      .invalid
        cmp     rbp,NTFS_ROOT shl 16
        je      .out
        mov     rcx,r12
        call    fs_ntfs_directory_parent_name
        test    eax,eax
        jnz     .out
        mov     r14,[rdx]
        cmp     r14,r12
        je      .invalid
        mov     rax,r14
        shr     rax,48
        jz      .invalid
        mov     rcx,r14
        mov     r8,r12
        call    fs_ntfs_find_index_key
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     r12,r14
        dec     ebx
        jnz     .directory
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.cycle:
        mov     eax,FS_EINVAL
.out:
        fs_leave
        ret

; RCX directory reference; its base FILE is in fs_ntfs_record. Return a
; FILE_NAME value with the checked parent shared by all directory names.
fs_ntfs_directory_parent_name:
        fs_enter
        lea     rbp,[fs_ntfs_record]
        mov     rdx,rbp
        call    fs_ntfs_load_attribute_list
        test    eax,eax
        jnz     .out
        xor     r13d,r13d
        xor     r15d,r15d              ; seen FILE_NAME namespaces
        mov     eax,[fs_ntfs_list_bytes]
        test    eax,eax
        jnz     .listed_names
        mov     eax,[rbp+24]
        lea     r12,[rbp+rax]
        movzx   eax,word [rbp+20]
        lea     rbx,[rbp+rax]
.attribute:
        lea     rax,[rbx+4]
        cmp     rax,r12
        ja      .invalid
        cmp     dword [rbx],-1
        je      .end
        lea     rax,[rbx+24]
        cmp     rax,r12
        ja      .invalid
        mov     eax,[rbx+4]
        cmp     eax,24
        jb      .invalid
        test    eax,7
        jnz     .invalid
        lea     r14,[rbx+rax]
        cmp     r14,r12
        ja      .invalid
        cmp     dword [rbx],NTFS_FILE_NAME
        jne     .next
        mov     rcx,rbx
        call    .name
        test    eax,eax
        jnz     .out
.next:
        mov     rbx,r14
        jmp     .attribute
.listed_names:
        lea     rbx,[fs_ntfs_attr_list]
        lea     r12,[rbx+rax]
.entry:
        mov     rcx,rbx
        mov     rdx,r12
        call    fs_ntfs_list_entry
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .end
        mov     r14,rdx
        cmp     dword [rbx],NTFS_FILE_NAME
        jne     .advance
        cmp     byte [rbx+6],0
        jne     .invalid
        cmp     qword [rbx+8],0
        jne     .invalid
        mov     rcx,rbx
        lea     rdx,[fs_ntfs_data_extent]
        xor     r8d,r8d
        call    fs_ntfs_list_open_attribute
        test    eax,eax
        jnz     .out
        mov     rcx,rdx
        call    .name
        test    eax,eax
        jnz     .out
.advance:
        mov     rbx,r14
        jmp     .entry
.end:
        test    r13d,r13d
        jz      .invalid
        cmp     r13w,[rbp+18]
        jne     .invalid
        lea     rdx,[fs_ntfs_parent_name]
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

.name:
        sub     rsp,40
        cmp     word [rcx+8],0
        jne     .invalid_name
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .return_name
        cmp     rdx,66
        jb      .invalid_name
        movzx   eax,byte [r8+64]
        test    eax,eax
        jz      .invalid_name
        cmp     eax,FS_LFN_MAX_UNITS
        ja      .invalid_name
        lea     ecx,[rax*2+66]
        cmp     rcx,rdx
        ja      .invalid_name
        movzx   eax,byte [r8+65]
        cmp     eax,3
        ja      .invalid_name
        bts     r15d,eax
        jc      .invalid_name
        lea     rdi,[fs_ntfs_parent_name]
        test    r13d,r13d
        jnz     .compare_parent
        mov     rsi,r8
        rep movsb
        jmp     .count
.compare_parent:
        mov     rax,[rdi]
        cmp     rax,[r8]
        jne     .invalid_name
.count:
        inc     r13d
        xor     eax,eax
        jmp     .return_name
.invalid_name:
        mov     eax,FS_EIO
.return_name:
        add     rsp,40
        ret

; RCX parent, RDX file reference, R8D name units, R9 checked FILE_NAME,
; R10 growth plan.
; Find the destination leaf on disk, then insert in the staged version
; so an earlier source removal in that leaf is taken into account.
fs_ntfs_stage_rename_insert:
        fs_enter
        sub     rsp,32
        mov     [rsp+48],r10
        mov     [rsp+64],rcx
        mov     r12,rdx
        mov     r13,r9
        mov     r14d,r8d
        mov     rbp,rcx
        call    fs_ntfs_find_rename_insert
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rbx,rcx
        sub     rbx,r9                 ; index header offset in the original record
        mov     rdx,r8
        shr     rdx,32
        mov     [rsp+56],r11          ; base root's child entry for an external leaf
        mov     r8,r9
        mov     r9,r10
        test    rdx,rdx
        cmovz   rbp,r11
        mov     rcx,rbp
        call    fs_ntfs_get_index_snapshot
        test    eax,eax
        jnz     .out
        mov     [rsp+32],rdx
        lea     rbp,[fs_ntfs_resize_index]
        xor     r15d,r15d
        cmp     qword [rdx+NTFS_STAGE_BLOCK],0
        jne     .scan_setup
        mov     rcx,rbp
        mov     edx,NTFS_INDEX_ROOT
        mov     r8d,NTFS_INDEX_NAME
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     r15,rdx
.scan_setup:
        add     rbp,rbx
        mov     eax,[rbp]
        lea     rbx,[rbp+rax]
.keys:
        test    byte [rbx+12],2
        jnz     .insert
        lea     rcx,[rbx+16]
        mov     edx,r14d
        call    fs_ntfs_create_collate
        test    eax,eax
        jz      .exists
        js      .insert
        movzx   eax,word [rbx+8]
        add     rbx,rax
        jmp     .keys
.insert:
        lea     r8d,[r14*2+89]
        and     r8d,-8
        mov     [rsp+40],r8d           ; staged insert length
        movzx   r9d,word [rbx+8]
        mov     [rsp+44],r9d           ; length of the key shifted one slot right
        add     r9d,r8d
        mov     rcx,rbp
        mov     rdx,rbx
        mov     r8,r15
        call    fs_ntfs_resize_staged_key
        cmp     eax,FS_ENOTSUP
        je      .grow
        test    eax,eax
        jnz     .out
        mov     ecx,[rsp+44]
        mov     edx,[rsp+40]
        lea     rsi,[rbx+rcx-1]
        lea     rdi,[rsi+rdx]
        std
        rep     movsb
        cld
        mov     rdi,rbx
        mov     ecx,edx
        xor     eax,eax
        rep     stosb
        mov     [rbx],r12
        mov     [rbx+8],dx
        lea     ecx,[r14*2+66]
        mov     [rbx+10],cx
        lea     rdi,[rbx+16]
        mov     rsi,r13
        rep     movsb
        mov     rax,[rsp+48]
        cmp     qword [rax+NTFS_RENAME_GROWTH_TYPE],NTFS_RENAME_PROMOTE_ROOT
        je      .done                  ; the promoted leaf is published before the snapshots
        mov     rcx,[rsp+32]
        mov     edx,1
        call    fs_ntfs_transfer_index_snapshot
        test    eax,eax
        jnz     .out
        mov     rbx,[rsp+32]
        lea     rdx,[fs_ntfs_resize_index_plan]
        mov     rax,[rdx]
.barriers:
        test    rax,rax
        jz      .find_destination
        ; A donor leaf must remain behind the stage publishing its separator.
        test    byte [rax+NTFS_STAGE_FLAGS],1
        jnz     .done
        mov     rax,[rax+NTFS_STAGE_NEXT]
        jmp     .barriers
.find_destination:
        mov     rax,[rdx]
        cmp     rax,rbx
        je      .publish_first
        lea     rdx,[rax+NTFS_STAGE_NEXT]
        jmp     .find_destination
.publish_first:
        mov     rax,[rbx+NTFS_STAGE_NEXT]
        mov     [rdx],rax
        mov     rax,[fs_ntfs_resize_index_plan]
        mov     [rbx+NTFS_STAGE_NEXT],rax
        mov     [fs_ntfs_resize_index_plan],rbx
        mov     qword [rbx+NTFS_STAGE_FLAGS],1
.done:
        xor     eax,eax
        jmp     .out
.grow:
        mov     r11,[rsp+48]
        cmp     qword [r11+NTFS_RENAME_GROWTH_TYPE],0
        jne     .out
        mov     rdx,[rsp+32]
        mov     rcx,[rsp+64]
        cmp     [rdx+NTFS_STAGE_OWNER],rcx
        jne     .out                  ; an extension FILE cannot own a new allocation
        test    r15,r15
        jz      .split
        mov     rcx,r15
        mov     rdx,rbp
        mov     r8,rbx
        mov     r9d,[rsp+40]
        call    fs_ntfs_plan_root_promotion
        test    eax,eax
        jnz     .out
        mov     rax,[rsp+48]
        mov     qword [rax+NTFS_RENAME_GROWTH_TYPE],NTFS_RENAME_PROMOTE_ROOT
        mov     [rax+NTFS_RENAME_GROWTH_ALLOC],rdx
        mov     rdx,[rsp+64]
        mov     [rax+NTFS_RENAME_GROWTH_PARENT],rdx
        mov     rdx,[rsp+32]
        mov     qword [rdx+NTFS_STAGE_FLAGS],NTFS_STAGE_REPLACED
        mov     rbp,r8
        mov     rbx,r9
        xor     r15d,r15d
        jmp     .insert
.split:
        mov     qword [rdx+NTFS_STAGE_FLAGS],NTFS_STAGE_REPLACED
        mov     qword [r11+NTFS_RENAME_GROWTH_TYPE],NTFS_RENAME_SPLIT_LEAF
        mov     [r11+NTFS_RENAME_GROWTH_PARENT],rcx
        xor     ecx,ecx
        xchg    rcx,[fs_ntfs_resize_index_plan]
        mov     [r11+NTFS_RENAME_GROWTH_SOURCE_PLAN],rcx
        ; The split planner and its retry own a separate list of new COW branches.
        mov     rcx,[rsp+56]
        mov     rdx,rbp
        mov     r8,rbx
        mov     r9,r12
        mov     r10,r13
        mov     rax,r11
        call    fs_ntfs_plan_rename_leaf_split
        test    eax,eax
        jnz     .out
        mov     rax,[rsp+48]
        mov     [rax+NTFS_RENAME_GROWTH_ALLOC],rdx
        mov     [rax+NTFS_RENAME_GROWTH_LEFT],r9
        mov     [rax+NTFS_RENAME_GROWTH_LCN],r8
        mov     [rax+NTFS_RENAME_GROWTH_CLAIM],r10
        mov     [rax+NTFS_RENAME_GROWTH_RIGHT],r11
        mov     [rax+NTFS_RENAME_GROWTH_BRANCH],rcx
        mov     rcx,rax
        call    fs_ntfs_mark_rename_split_path
        jmp     .done
.exists:
        mov     eax,FS_EEXIST
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,32
        fs_leave
        ret

; RCX rename growth plan. The COW tree contains the edits to its old path.
; Pending snapshots outside that path still need to be committed.
fs_ntfs_mark_rename_split_path:
        fs_enter
        mov     r12,[rcx+NTFS_RENAME_GROWTH_SOURCE_PLAN]
        mov     r13,[fs_ntfs_insert_root_owner]
        mov     r15,[rcx+NTFS_RENAME_GROWTH_PARENT]
        xor     edx,edx
        call    .mark
        mov     r13,r15
        lea     rsi,[fs_ntfs_insert_path]
        mov     ebx,[fs_ntfs_insert_ancestors]
        mov     r14d,[fs_ntfs_index_bytes]
        bsf     r14d,r14d
.next:
        test    ebx,ebx
        jz      .out
        mov     rdx,[rsi]
        mov     ecx,r14d
        shr     rdx,cl
        inc     rdx
        call    .mark
        add     rsi,NTFS_INDEX_PATH_ENTRY
        dec     ebx
        jmp     .next
.mark:
        mov     rcx,r13
        mov     rax,r12
        call    fs_ntfs_find_planned_index.from_list
        test    rax,rax
        jz      .return
        or      byte [rax+NTFS_STAGE_FLAGS],NTFS_STAGE_REPLACED
.return:
        ret
.out:
        fs_leave
        ret

; RCX planned promotion or split. Publish the new index before ordinary
; source snapshots. The destination snapshot it subsumes is skipped.
fs_ntfs_publish_rename_growth:
        fs_enter
        mov     r12,rcx
        cmp     qword [r12+NTFS_RENAME_GROWTH_TYPE],NTFS_RENAME_SPLIT_LEAF
        je      .split
        cmp     qword [r12+NTFS_RENAME_GROWTH_TYPE],NTFS_RENAME_PROMOTE_ROOT
        jne     .done
        mov     rcx,[r12+NTFS_RENAME_GROWTH_ALLOC]
        call    fs_ntfs_write_promoted_leaf
        test    eax,eax
        jnz     .out
        mov     rcx,[r12+NTFS_RENAME_GROWTH_PARENT]
        lea     rdx,[fs_ntfs_resize_index]
        call    fs_ntfs_commit_record
        jmp     .flush
.split:
        mov     rcx,[r12+NTFS_RENAME_GROWTH_ALLOC]
        mov     rdx,[r12+NTFS_RENAME_GROWTH_LEFT]
        mov     r8,[r12+NTFS_RENAME_GROWTH_LCN]
        mov     r9,[r12+NTFS_RENAME_GROWTH_CLAIM]
        mov     r10,[r12+NTFS_RENAME_GROWTH_RIGHT]
        mov     rax,[r12+NTFS_RENAME_GROWTH_BRANCH]
        mov     [rsp+32],rax
        call    fs_ntfs_write_split_leaves
        test    eax,eax
        jnz     .out
        call    fs_ntfs_publish_split_metadata
.flush:
        test    eax,eax
        jnz     .out
        call    blk_flush
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        call    fs_ntfs_finish_rename_growth
.done:
        xor     eax,eax
.out:
        fs_leave
        ret

; RCX rename plan. Restore source snapshots after the split's branch
; snapshots have served their purpose, including on a failed plan.
fs_ntfs_finish_rename_growth:
        cmp     qword [rcx+NTFS_RENAME_GROWTH_TYPE],NTFS_RENAME_SPLIT_LEAF
        jne     .out
        fs_enter
        mov     r12,rcx
        call    fs_ntfs_discard_resize_indexes
        mov     rax,[r12+NTFS_RENAME_GROWTH_SOURCE_PLAN]
        mov     [fs_ntfs_resize_index_plan],rax
        mov     qword [r12+NTFS_RENAME_GROWTH_TYPE],0
        fs_leave
.out:
        ret
