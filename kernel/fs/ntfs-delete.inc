NTFS_RETIRE_SPARSE = 0x8000
NTFS_UNLINK_CHECK_MOVE = 1
NTFS_UNLINK_RENAME = 2
NTFS_UNLINK_REPLACE = 4
NTFS_UNLINK_TARGET = 8
NTFS_REPLACE_TARGET = 0
NTFS_REPLACE_RUNS = 8
NTFS_REPLACE_SOURCE = 16
NTFS_REPLACE_NAME = 24
NTFS_REPLACE_SIZE = 32
NTFS_UNLINK_FRAME = 72 + NTFS_RENAME_GROWTH_SIZE + NTFS_REPLACE_SIZE
NTFS_UNLINK_REPLACEMENT = 104 + NTFS_RENAME_GROWTH_SIZE

; RCX local source path. Stage, validate and discard a file unlink before
; a cross-volume move. The destination writer copies the unnamed stream.
fs_ntfs_check_move_source:
        xor     edx,edx
        mov     r11d,NTFS_UNLINK_CHECK_MOVE
        jmp     fs_ntfs_delete.begin

; RCX old path, RDX new path on the active NTFS volume.
fs_ntfs_rename:
        mov     r10,rdx
        xor     edx,edx
        mov     r11d,NTFS_UNLINK_RENAME
        jmp     fs_ntfs_delete.begin

fs_ntfs_rename_replace:
        mov     r10,rdx
        xor     edx,edx
        mov     r11d,NTFS_UNLINK_RENAME or NTFS_UNLINK_REPLACE
        jmp     fs_ntfs_delete.begin

; RCX destination path, R10 replacement plan owned by the calling rename.
fs_ntfs_stage_replace_target:
        xor     edx,edx
        mov     r11d,NTFS_UNLINK_TARGET
        jmp     fs_ntfs_delete.begin

; RCX local path, EDX nonzero for directory-only removal. Detach a leaf
; key before releasing its FILE record or any of its allocation.
fs_ntfs_delete:
        xor     r11d,r11d
.begin:
        fs_enter
        sub     rsp,NTFS_UNLINK_FRAME
        mov     [rsp+32],edx
        mov     dword [rsp+36],0       ; validated FILE_NAME count
        mov     qword [rsp+40],0      ; DOS and Win32 counts in this parent
        mov     qword [rsp+48],0      ; DOS attribute in this parent
        mov     qword [rsp+56],0      ; Win32 attribute in this parent
        mov     qword [rsp+64],0      ; paired attribute to detach
        mov     qword [rsp+80],0      ; nonempty allocation plan
        mov     [rsp+88],r11b
        mov     [rsp+96],r10          ; destination of a same-volume rename
        mov     qword [rsp+104],0     ; rename growth plan (type first)
        mov     qword [rsp+NTFS_UNLINK_REPLACEMENT+NTFS_REPLACE_TARGET],0
        cmp     qword [fs_ntfs_writable],0
        je      .denied
        cmp     byte [fs_write_failed],0
        jne     .invalid
        mov     r12,rcx
        xor     ebx,ebx
.length:
        cmp     byte [r12+rbx],0
        je      .trim
        inc     ebx
        cmp     ebx,FS_PATH_MAX
        jb      .length
        jmp     .name_error
.trim:
        test    ebx,ebx
        jz      .denied
        cmp     byte [r12+rbx-1],'/'
        jne     .split
        mov     dword [rsp+32],1
        dec     ebx
        jmp     .trim
.split:
        mov     r13d,ebx
.component:
        test    r13d,r13d
        jz      .parent
        cmp     byte [r12+r13-1],'/'
        je      .parent
        dec     r13d
        jmp     .component
.parent:
        sub     ebx,r13d
        lea     r14,[r12+r13]
        cmp     byte [r14],'.'
        jne     .open_parent
        cmp     ebx,1
        je      .denied
        cmp     ebx,2
        jne     .open_parent
        cmp     byte [r14+1],'.'
        je      .denied
.open_parent:
        lea     rdi,[fs_parent_path]
        mov     rsi,r12
        mov     ecx,r13d
        cld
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
        mov     r13,[fs_stream_object_id]
        shl     r13,16
        shr     r13,16
        movzx   ecx,word [fs_ntfs_record+16]
        test    ecx,ecx
        jz      .invalid
        shl     rcx,48
        or      r13,rcx
        mov     rcx,r14
        mov     edx,ebx
        call    fs_lfn_prepare
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        xor     r8d,r8d
        mov     r9d,1                 ; includes DOS aliases
        call    fs_ntfs_next
        test    eax,eax
        jnz     .out
        test    edx,edx
        jz      .missing
        mov     r12,[fs_stream_object_id]
        test    byte [rsp+88],NTFS_UNLINK_TARGET
        jz      .entry_type
        mov     rcx,[rsp+96]
        cmp     r12,[rcx+NTFS_REPLACE_SOURCE]
        je      .same_reference
        mov     al,[fs_ent_buf+11]
        shr     al,3                  ; align the directory bit with FILE flags
        xor     al,[fs_ntfs_resize_record+22]
        test    al,2
        jnz     .denied
.entry_type:
        mov     rax,r12
        shl     rax,16
        cmp     rax,NTFS_MFT_USER_START shl 16
        jb      .denied
        mov     al,[fs_ent_buf+11]
        test    al,FS_ATTR_READ_ONLY
        jnz     .denied
        test    al,FS_ATTR_DIRECTORY
        jz      .file
        cmp     byte [rsp+88],NTFS_UNLINK_CHECK_MOVE
        je      .denied
        jmp     .access
.file:
        cmp     dword [rsp+32],0
        jne     .denied
.access:
        mov     rax,-1
        xor     ecx,ecx
        xor     r8d,r8d
        mov     r9,r12
        mov     r10d,[fs_active_volume]
        call    fs_check_entry_access
        test    eax,eax
        jnz     .out
        lea     r15,[fs_ntfs_resize_record]
        lea     rax,[fs_ntfs_replaced_record]
        test    byte [rsp+88],NTFS_UNLINK_TARGET
        cmovnz  r15,rax
        mov     rcx,r12
        mov     rdx,r15
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        mov     rcx,r15
        mov     edx,NTFS_ATTRIBUTE_LIST
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .unsupported

        movzx   eax,word [r15+20]
        lea     rbx,[r15+rax]
        mov     eax,[r15+24]
        lea     rbp,[r15+rax]
        xor     r14d,r14d
.names:
        lea     rax,[rbx+4]
        cmp     rax,rbp
        ja      .invalid
        cmp     dword [rbx],-1
        je      .paired
        lea     rax,[rbx+24]
        cmp     rax,rbp
        ja      .invalid
        mov     eax,[rbx+4]
        cmp     eax,24
        jb      .invalid
        test    eax,7
        jnz     .invalid
        lea     rdi,[rbx+rax]
        cmp     rdi,rbp
        ja      .invalid
        cmp     byte [rsp+88],NTFS_UNLINK_CHECK_MOVE
        jne     .file_name
        cmp     dword [rbx],0xc0      ; reparse metadata cannot follow this copy
        je      .unsupported
        cmp     dword [rbx],NTFS_DATA
        jne     .file_name
        cmp     byte [rbx+9],0       ; do not lose named streams on the last unlink
        jne     .unsupported
.file_name:
        cmp     dword [rbx],NTFS_FILE_NAME
        jne     .next
        cmp     word [rbx+8],0
        jne     .invalid
        mov     rcx,rbx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        cmp     rdx,66
        jb      .invalid
        movzx   ecx,byte [r8+64]
        test    ecx,ecx
        jz      .invalid
        lea     eax,[rcx*2+66]
        cmp     rax,rdx
        ja      .invalid
        cmp     byte [r8+65],3
        ja      .invalid
        inc     dword [rsp+36]
        cmp     [r8],r13
        jne     .next
        cmp     byte [r8+65],1
        jne     .dos
        inc     dword [rsp+44]
        mov     [rsp+56],rbx
        jmp     .compare
.dos:
        cmp     byte [r8+65],2
        jne     .compare
        inc     dword [rsp+40]
        mov     [rsp+48],rbx
.compare:
        cmp     ecx,[fs_stream_name_length]
        jne     .next
        lea     rsi,[r8+66]
        lea     rdx,[fs_lfn_disk_units]
        mov     r11,rdi
        mov     rdi,rdx
        repe    cmpsw
        mov     rdi,r11
        jne     .next
        test    r14,r14
        jnz     .invalid
        mov     r14,rbx
        movzx   eax,byte [r8+65]
        mov     [rsp+72],eax
.next:
        mov     rbx,rdi
        jmp     .names

.paired:
        test    r14,r14
        jz      .invalid
        movzx   eax,word [r15+18]
        cmp     eax,[rsp+36]
        jne     .invalid
        mov     dword [rsp+76],1
        mov     eax,[rsp+72]
        cmp     eax,2
        je      .need_pair
        cmp     eax,1
        jne     .check_last
        cmp     dword [rsp+40],0
        je      .check_last
.need_pair:
        ; A DOS name can be paired only with the sole Win32 name in
        ; its parent. Multiple possible pairs require a richer policy.
        cmp     dword [rsp+44],1
        jne     .unsupported
        cmp     dword [rsp+40],1
        jne     .unsupported
        mov     rax,[rsp+48]
        cmp     rax,r14
        cmove   rax,[rsp+56]
        mov     [rsp+64],rax
        inc     dword [rsp+76]
.check_last:
        test    byte [rsp+88],NTFS_UNLINK_RENAME
        jnz     .rename_target
        mov     eax,[rsp+76]
        cmp     eax,[rsp+36]
        jne     .remaining
        mov     rcx,r12
        call    fs_ntfs_check_mft_allocated
        test    eax,eax
        jnz     .out
        call    .prepare_retire
        test    eax,eax
        jnz     .out
        mov     [rsp+80],rdx
        jmp     .stage
.remaining:
        test    word [r15+22],2
        jnz     .unsupported

        jmp     .stage
.rename_target:
        test    byte [rsp+88],NTFS_UNLINK_REPLACE
        jz      .stage
        lea     r10,[rsp+NTFS_UNLINK_REPLACEMENT]
        mov     [r10+NTFS_REPLACE_SOURCE],r12
        mov     [r10+NTFS_REPLACE_NAME],r14
        mov     rcx,[rsp+96]
        call    fs_ntfs_stage_replace_target
        cmp     eax,FS_EALREADY
        je      .checked
        test    eax,eax
        jnz     .out

.stage:
        mov     rcx,r14
        call    .stage_attr
        test    eax,eax
        jnz     .out
        mov     rcx,[rsp+64]
        test    rcx,rcx
        jz      .change_file
        call    .stage_attr
        test    eax,eax
        jnz     .out
.change_file:
        test    byte [rsp+88],NTFS_UNLINK_RENAME
        jnz     .rename
        mov     eax,[rsp+76]
        sub     [r15+18],ax
        jz      .inactive
        mov     rbx,[rsp+64]
        test    rbx,rbx
        jz      .single
        cmp     r14,rbx
        jae     .pair_order
        xchg    r14,rbx
.pair_order:
        mov     rdx,r14
        mov     rcx,r15
        call    fs_ntfs_remove_file_attribute
        mov     r14,rbx
.single:
        mov     rdx,r14
        mov     rcx,r15
        call    fs_ntfs_remove_file_attribute
        jmp     .publish
.inactive:
        and     word [r15+22],not 1
        jmp     .publish
.rename:
        mov     rcx,[rsp+96]
        mov     rdx,r12
        mov     r8,r14
        mov     r9,[rsp+64]
        lea     r10,[rsp+104]
        call    fs_ntfs_stage_rename
        cmp     eax,FS_EALREADY
        je      .checked
        test    eax,eax
        jnz     .out
.publish:
        test    byte [rsp+88],NTFS_UNLINK_TARGET
        jnz     .target_staged
        cmp     byte [rsp+88],NTFS_UNLINK_CHECK_MOVE
        je      .checked
        mov     ecx,1
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .out
        test    byte [rsp+88],NTFS_UNLINK_RENAME
        jz      .indexes
        lea     rcx,[rsp+104]
        call    fs_ntfs_publish_rename_growth
        test    eax,eax
        jnz     .failed
.indexes:
        call    fs_ntfs_commit_resize_indexes
        test    eax,eax
        jnz     .failed
        call    blk_flush
        test    eax,eax
        jnz     .failed
        mov     rcx,r12
        mov     rdx,r15
        xor     r8d,r8d
        lea     rax,[fs_ntfs_resize_pairs]
        cmp     qword [rsp+80],0
        cmovne  r8,rax
        call    fs_ntfs_commit_unlink_record
        test    eax,eax
        jnz     .failed
        lea     rbx,[rsp+NTFS_UNLINK_REPLACEMENT]
        mov     rcx,[rbx+NTFS_REPLACE_TARGET]
        test    rcx,rcx
        jz      .finish
        lea     rdx,[fs_ntfs_replaced_record]
        mov     r8,[rbx+NTFS_REPLACE_RUNS]
        call    fs_ntfs_commit_unlink_record
        test    eax,eax
        jnz     .failed
.finish:
        xor     ecx,ecx
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .failed
        jmp     .out
.target_staged:
        mov     rbx,[rsp+96]
        mov     [rbx+NTFS_REPLACE_TARGET],r12
        mov     qword [rbx+NTFS_REPLACE_RUNS],0
        cmp     qword [rsp+80],0
        je      .checked
        lea     rdi,[fs_ntfs_replaced_pairs]
        mov     [rbx+NTFS_REPLACE_RUNS],rdi
        lea     rsi,[fs_ntfs_resize_pairs]
        mov     ecx,NTFS_MAX_RECORD/8
        rep     movsq
        jmp     .checked
.same_reference:
        mov     rcx,[rcx+NTFS_REPLACE_NAME]
        call    .same_name
        jz      .checked              ; allow a case change on the selected name
        mov     eax,FS_EALREADY       ; another link or DOS name of the same FILE
        jmp     .out
.checked:
        xor     eax,eax
        jmp     .out
.missing:
        test    byte [rsp+88],NTFS_UNLINK_TARGET
        jnz     .checked
        mov     eax,FS_ENOENT
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.name_error:
        mov     eax,FS_EINVAL
        jmp     .out
.failed:
        mov     byte [fs_write_failed],1
.invalid:
        mov     eax,FS_EIO
.out:
        test    byte [rsp+88],NTFS_UNLINK_TARGET
        jnz     .return
        mov     [rsp+32],eax
        lea     rcx,[rsp+104]
        call    fs_ntfs_finish_rename_growth
        call    fs_ntfs_discard_resize_indexes
        mov     eax,[rsp+32]
.return:
        add     rsp,NTFS_UNLINK_FRAME
        fs_leave
        ret

; Compare the selected on-disk name with a source attribute. The caller
; still has the original source record, even after reading the target.
.same_name:
        test    rcx,rcx
        jz      .different
        movzx   eax,word [rcx+20]
        add     rcx,rax
        cmp     [rcx],r13
        jne     .different
        movzx   eax,byte [rcx+64]
        cmp     eax,[fs_stream_name_length]
        jne     .different
        lea     rsi,[rcx+66]
        lea     rdi,[fs_lfn_disk_units]
        mov     ecx,eax
        repe    cmpsw
        ret
.different:
        or      eax,1
        ret

.stage_attr:
        movzx   eax,word [rcx+20]
        add     rcx,rax
        mov     rdx,r12
        jmp     fs_ntfs_stage_delete_index

; Verify emptiness and build a single physical release plan for a
; last link. The name sweep has already bounded the FILE attributes.
.prepare_retire:
        fs_enter
        xor     ebp,ebp
        test    word [r15+22],2
        jz      .retire_start
        mov     rcx,r12
        call    fs_ntfs_check_empty_index
        test    eax,eax
        jnz     .retire_return
        mov     ebp,1
.retire_start:
        mov     dword [rsp+32],0      ; unnamed nonresident DATA count
        lea     rdi,[fs_ntfs_resize_pairs]
        mov     byte [rdi],0
        xor     r13d,r13d
        movzx   eax,word [r15+20]
        lea     rbx,[r15+rax]
.collect_next:
        cmp     dword [rbx],-1
        je      .retire_ok
        cmp     byte [rbx+8],0
        je      .collect_advance
        test    ebp,ebp
        jz      .collect_file
        cmp     dword [rbx],NTFS_INDEX_ALLOCATION
        je      .collect_directory
        cmp     dword [rbx],NTFS_BITMAP
        jne     .retire_unsupported
.collect_directory:
        cmp     byte [rbx+9],4
        jne     .retire_unsupported
        movzx   eax,word [rbx+10]
        cmp     eax,64
        jb      .retire_invalid
        lea     ecx,[rax+8]
        movzx   edx,word [rbx+32]
        cmp     ecx,edx
        ja      .retire_invalid
        cmp     ecx,[rbx+4]
        ja      .retire_invalid
        mov     rdx,0x0030003300490024 ; $I30
        cmp     [rbx+rax],rdx
        jne     .retire_unsupported
        mov     rcx,r15
        mov     edx,[rbx]
        mov     r8d,NTFS_INDEX_NAME
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .retire_return
        cmp     rdx,rbx              ; reject a duplicate base extent
        jne     .retire_invalid
        jmp     .collect_runs
.collect_file:
        cmp     dword [rbx],NTFS_DATA
        jne     .retire_unsupported
        cmp     byte [rbx+9],0
        jne     .collect_runs
        inc     dword [rsp+32]
        cmp     dword [rsp+32],1
        ja      .retire_invalid
.collect_runs:
        cmp     byte [rbx+8],1
        jne     .retire_invalid
        cmp     dword [rbx+4],72
        jb      .retire_invalid
        cmp     qword [rbx+16],0
        jne     .retire_unsupported
        mov     rcx,rbx
        call    fs_ntfs_verify_retired_runs
        test    eax,eax
        jnz     .retire_return
        mov     rcx,rbx
        mov     rdx,rdi
        mov     r8,r13
        call    fs_ntfs_append_retired_runs
        test    eax,eax
        jnz     .retire_return
        mov     rdi,rdx
        mov     r13,r8
.collect_advance:
        mov     eax,[rbx+4]
        add     rbx,rax
        jmp     .collect_next
.retire_ok:
        xor     edx,edx
        cmp     rdi,fs_ntfs_resize_pairs
        setne   dl
        xor     eax,eax
        jmp     .retire_return
.retire_unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .retire_return
.retire_invalid:
        mov     eax,FS_EIO
.retire_return:
        fs_leave
        ret

; RCX FILE reference, RDX staged FILE, R8 optional cluster release plan.
; An inactive record and its removed index entries precede bitmap release.
fs_ntfs_commit_unlink_record:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        call    fs_ntfs_commit_record
        test    eax,eax
        jnz     .out
        call    blk_flush
        test    eax,eax
        jnz     .out
        cmp     word [r13+18],0
        jne     .out
        test    r14,r14
        jz      .release_record
        xor     ecx,ecx
        mov     edx,NTFS_BITMAP_RELEASE
        mov     r8,r14
        call    fs_ntfs_apply_bitmap_plan
        test    eax,eax
        jnz     .out
.release_record:
        mov     rcx,r12
        call    fs_ntfs_release_mft
        test    eax,eax
        jnz     .out
        call    blk_flush
.out:
        fs_leave
        ret

; RCX validated nonresident attribute, RDX end of staged pairs, R8 last LCN.
; Return the updated cursor and previous LCN for the next stream.
fs_ntfs_append_retired_runs:
        lea     r9,[fs_ntfs_resize_pairs]
; R9 = beginning of the release plan inside the shared pairs buffer.
fs_ntfs_append_retired_runs_at:
        fs_enter
        sub     rsp,32
        mov     rdi,rdx
        mov     rbx,r8
        mov     eax,[rcx+4]
        lea     r12,[rcx+rax]
        movzx   eax,word [rcx+32]
        lea     rsi,[rcx+rax]
        mov     qword [rsp+32],0
        mov     [rsp+40],r9
.next:
        mov     rcx,rsi
        mov     rdx,r12
        mov     r8,[rsp+32]
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .done
        mov     rsi,rcx
        mov     [rsp+32],r8
        cmp     rdx,-1               ; holes own no physical clusters
        je      .next
        mov     r13,rdx
        mov     r14,r9
        lea     r15,[rdx+r9]
        mov     rbp,[rsp+40]
        xor     r8d,r8d
.overlap:
        cmp     rbp,rdi
        je      .check_bitmap
        mov     rcx,rbp
        mov     rdx,rdi
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        mov     rbp,rcx
        cmp     rdx,r15
        jae     .overlap
        add     rdx,r9
        cmp     rdx,r13
        jbe     .overlap
        mov     eax,FS_EIO
        jmp     .out
.check_bitmap:
        cmp     rdi,[rsp+40]
        jne     .check_extent
        ; Validate that the volume bitmap can be written before unlinking.
        xor     ecx,ecx
        xor     edx,edx
        xor     r8d,r8d
        mov     r9d,1
        call    fs_ntfs_bitmap_transfer
        test    eax,eax
        jnz     .out
.check_extent:
        mov     rcx,r13
        mov     rdx,r14
        mov     r8d,NTFS_BITMAP_RELEASE or NTFS_BITMAP_CHECK
        call    fs_ntfs_bitmap_update
        test    eax,eax
        jnz     .out
        mov     rcx,rdi
        mov     rdx,r14
        mov     r8,r13
        sub     r8,rbx
        call    fs_ntfs_encode_pair
        test    eax,eax
        jnz     .out
        mov     rdi,rcx
        mov     rbx,r13
        jmp     .next
.done:
        mov     byte [rdi],0
        mov     rdx,rdi
        mov     r8,rbx
.out:
        add     rsp,32
        fs_leave
        ret

; RCX nonresident attribute. Check that the mapping accounts
; for both logical coverage and physical allocation before release.
fs_ntfs_verify_retired_runs:
        fs_enter
        mov     rbx,rcx
        mov     ebp,64
        movzx   eax,word [rbx+12]
        test    eax,eax
        jz      .run_offset
        cmp     eax,NTFS_RETIRE_SPARSE
        jne     .unsupported
        cmp     dword [rbx],NTFS_DATA
        jne     .unsupported
        mov     ebp,72
.run_offset:
        movzx   r12d,word [rbx+32]
        cmp     r12d,ebp
        jb      .invalid
        mov     eax,[rbx+4]
        cmp     r12d,eax
        jae     .invalid
        lea     rdi,[rbx+rax]
        movzx   ecx,byte [rbx+9]
        test    ecx,ecx
        jz      .decode
        movzx   edx,word [rbx+10]
        cmp     edx,ebp
        jb      .invalid
        lea     eax,[rdx+rcx*2]
        cmp     eax,r12d
        ja      .invalid
.decode:
        lea     rcx,[rbx+r12]
        xor     r8d,r8d
        xor     esi,esi
        xor     r13d,r13d
.next:
        mov     rdx,rdi
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .end
        add     rsi,r9
        jc      .invalid
        cmp     rdx,-1
        je      .hole
        add     r13,r9
        jc      .invalid
        cmp     r13,[fs_clusters]
        ja      .invalid
        jmp     .next
.hole:
        cmp     ebp,72
        jne     .invalid
        jmp     .next
.end:
        lea     rax,[rsi-1]
        cmp     rax,[rbx+24]
        jne     .invalid
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     rax,[rbx+40]
        mov     rdx,rax
        shr     rdx,cl
        cmp     rdx,rsi
        jne     .invalid
        shl     rdx,cl
        cmp     rax,rdx
        jne     .invalid
        cmp     rax,[rbx+48]
        jb      .invalid
        cmp     ebp,72
        jne     .initialized
        mov     rax,[rbx+64]
        mov     rdx,rax
        shr     rdx,cl
        cmp     rdx,r13
        jne     .invalid
        shl     rdx,cl
        cmp     rax,rdx
        jne     .invalid
.initialized:
        mov     rax,[rbx+56]
        cmp     rax,[rbx+48]
        ja      .invalid
        xor     eax,eax
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX FILE, RDX attribute whose complete extent was already checked.
fs_ntfs_remove_file_attribute:
        fs_enter
        mov     eax,[rcx+24]
        lea     r8,[rcx+rax]
        mov     eax,[rdx+4]
        sub     [rcx+24],eax
        lea     rsi,[rdx+rax]
        mov     rdi,rdx
        mov     rcx,r8
        sub     rcx,rsi
        rep     movsb
        mov     ecx,eax
        xor     eax,eax
        rep     stosb
        fs_leave
        ret
