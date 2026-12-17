NTFS_RESIZE_CLAIM = 1
NTFS_RESIZE_RELEASE = 2
NTFS_REPLACE_FROM_FILE = 2

; RCX = local path, RDX = new length. Stage the data runlist and both
; copies of the file-name size before changing the bitmap or any records.
fs_ntfs_resize_file:
        xor     r10d,r10d
        xor     r11d,r11d
        jmp     fs_ntfs_resize_staged

; RCX = local path, RDX = source, R8 = count, R9 = offset. The caller has
; determined this nonempty write grows the file. Return visible bytes in RDX.
fs_ntfs_extend_write:
        mov     r10,rdx
        mov     rdx,r9
        xor     r11d,r11d
        add     rdx,r8
        jnc     fs_ntfs_resize_staged
        xor     edx,edx
        mov     eax,FS_EOVERFLOW
        ret

; RCX = path, RDX = replacement payload, R8 = length. Never reuse old
; data clusters for the new value until the replacement is published.
fs_ntfs_replace_file:
        mov     r10,rdx
        mov     rdx,r8
        xor     r9d,r9d
        mov     r11d,1
        jmp     fs_ntfs_resize_staged

; RCX destination, EDX kernel source descriptor, R8 length.
fs_ntfs_replace_from_file:
        mov     r10,rdx
        mov     rdx,r8
        xor     r9d,r9d
        mov     r11d,NTFS_REPLACE_FROM_FILE
fs_ntfs_resize_staged:
        fs_enter
        sub     rsp,112
        mov     r12,rdx
        mov     dword [rsp+88],0      ; bitmap action when publishing
        mov     qword [rsp+96],-1     ; resident byte count when converting
        mov     [rsp+104],r10         ; payload pointer or source descriptor
        mov     [rsp+112],r9          ; extending write offset
        mov     [rsp+120],r8          ; extending write count
        mov     qword [rsp+136],0     ; visible accepted bytes
        mov     [rsp+144],r11d        ; replace the entire unnamed data stream
        mov     dword [rsp+148],0     ; a separate release plan for old clusters
        test    r12,r12
        js      .range
        cmp     qword [fs_ntfs_writable],0
        je      .denied
        cmp     byte [fs_write_failed],0
        jne     .invalid
        call    fs_stream_resolve
        test    eax,eax
        jnz     .out
        cmp     byte [fs_ntfs_mft_mirror_used],0
        jne     .denied
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY or FS_ATTR_READ_ONLY
        jnz     .denied
        mov     r13,[fs_stream_object_id]
        cmp     dword [rsp+144],NTFS_REPLACE_FROM_FILE
        jne     .target_ref
        mov     eax,[rsp+104]
        shl     eax,6
        lea     rsi,[fs_fd_table]
        add     rsi,rax
        mov     eax,[fs_active_volume]
        cmp     [rsi+FS_FD_VOLUME],rax
        jne     .target_ref
        mov     rax,r13
        xor     rax,[rsi+FS_FD_CLUSTER]
        shl     rax,16                 ; all names of the same FILE record alias
        jz      .same_file
.target_ref:
        mov     rax,r13
        shl     rax,16
        cmp     rax,NTFS_FIRST_USER shl 16
        jb      .denied
        mov     rax,-1
        xor     ecx,ecx
        xor     r8d,r8d
        mov     r9,r13
        mov     r10d,[fs_active_volume]
        call    fs_check_entry_access
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        lea     rdx,[fs_ntfs_resize_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        lea     rcx,[fs_ntfs_resize_record]
        mov     edx,NTFS_ATTRIBUTE_LIST
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .unsupported
        lea     rcx,[fs_ntfs_resize_record]
        mov     edx,NTFS_DATA
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .unsupported
        mov     r14,rdx
        cmp     word [r14+12],0
        jne     .unsupported
        mov     rcx,r14
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        cmp     dword [rsp+144],0
        jne     .old_size
        cmp     r12,rdx
        je      .done
.old_size:
        mov     [rsp+128],rdx         ; old initialized length for resident data
        test    r8,r8
        jnz     .resident
        mov     rax,[r14+56]
        mov     [rsp+128],rax

        mov     r11,rdx                ; original logical length
        mov     rax,[r14+40]
        cmp     rdx,rax
        ja      .invalid
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     r15,1
        shl     r15,cl
        lea     rdx,[r15-1]
        test    rax,rdx
        jnz     .invalid
        shr     rax,cl
        mov     [rsp+48],rax          ; existing cluster count
        lea     rax,[r12+rdx]
        shr     rax,cl
        cmp     rax,[fs_clusters]
        ja      .no_space
        mov     rbp,rax
        sub     rbp,[rsp+48]
        cmp     r12,r11
        jb      .resize_runs
        xor     eax,eax
        test    rbp,rbp
        cmovs   rbp,rax                ; growing preserves preallocated clusters
.resize_runs:
        movzx   eax,word [r14+32]
        cmp     eax,64
        jb      .invalid
        lea     rcx,[r14+rax]
        mov     eax,[r14+4]
        lea     rdx,[r14+rax]
        mov     [rsp+40],rdx          ; end of old attribute
        xor     r8d,r8d
        xor     ebx,ebx
.old_run:
        mov     rdx,[rsp+40]
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .old_end
        cmp     rdx,-1
        je      .unsupported
        add     rbx,r9
        jc      .invalid
        cmp     rbx,[rsp+48]
        ja      .invalid
        jmp     .old_run
.old_end:
        cmp     rbx,[rsp+48]
        jne     .invalid
        lea     rax,[rbx-1]
        cmp     rax,[r14+24]
        jne     .invalid
        cmp     dword [rsp+144],0
        jne     .replace_old_runs
        mov     [rsp+64],r8           ; initial LCN delta base for bitmap commit
        test    rbp,rbp
        jz      .nonresident_sizes
        lea     rax,[rcx-1]
        mov     [rsp+72],rax          ; old runlist terminator
        mov     [rsp+80],r8           ; previous LCN during planning
.prepare_bitmap:
        ; Fail unsupported file-name and index layouts before any bitmap
        ; scan. Staged name edits survive the subsequent attribute move.
        lea     r8,[rbx+rbp]
        imul    r8,r15
        jo      .range
        mov     rcx,r13
        mov     rdx,r12
        call    fs_ntfs_resize_names
        test    eax,eax
        jnz     .out
        ; Verify that the bitmap is writable before staging any changes.
        xor     ecx,ecx
        xor     edx,edx
        xor     r8d,r8d
        mov     r9d,1
        call    fs_ntfs_bitmap_transfer
        test    eax,eax
        jnz     .out
        test    rbp,rbp
        js      .shrink_allocated
        mov     rcx,rbp
        mov     rdx,[rsp+80]
        call    fs_ntfs_plan_free_runs
        test    eax,eax
        jnz     .out
        add     rbx,rbp
        mov     [rsp+40],rdx
        mov     r8,[rsp+72]
        sub     r8,r14
        lea     r8,[r8+rdx+7]
        and     r8,-8
        cmp     qword [rsp+96],-1
        jne     .resize_runlist
        mov     eax,[r14+4]
        cmp     r8,rax
        cmovb   r8,rax
.resize_runlist:
        call    .resize_attribute
        test    eax,eax
        jnz     .out
        cmp     qword [rsp+96],-1
        je      .publish_pairs
        ; The old resident value has been staged away from MFT scratch.
        mov     byte [r14+8],1
        mov     qword [r14+16],0      ; lowest VCN
        mov     qword [r14+32],64     ; mapping pairs offset, no compression
        mov     rax,[rsp+96]
        mov     [r14+56],rax          ; only the original payload is initialized
.publish_pairs:
        lea     rsi,[fs_ntfs_resize_pairs]
        mov     rcx,[rsp+40]
        mov     rdi,[rsp+72]
        rep     movsb
        lea     rax,[rbx-1]
        mov     [r14+24],rax
        imul    rbx,r15
        jo      .range
        mov     [r14+40],rbx
        mov     dword [rsp+88],NTFS_RESIZE_CLAIM
.nonresident_sizes:
        mov     [r14+48],r12
        cmp     [r14+56],r12
        jbe     .names
        mov     [r14+56],r12
        jmp     .names

.shrink_allocated:
        add     rbp,rbx
        mov     rcx,r14
        mov     rdx,rbp
        call    fs_ntfs_prepare_truncate
        test    eax,eax
        jnz     .out
        mov     r8,rdx
        test    rbp,rbp
        jz      .empty_resident
        call    .resize_attribute
        test    eax,eax
        jnz     .out
        lea     rax,[rbp-1]
        mov     [r14+24],rax
        imul    rbp,r15
        mov     [r14+40],rbp
        mov     qword [rsp+64],0
        mov     dword [rsp+88],NTFS_RESIZE_RELEASE
        jmp     .nonresident_sizes
.empty_resident:
        mov     r8d,24
        call    .resize_attribute
        test    eax,eax
        jnz     .out
        mov     byte [r14+8],0
        mov     dword [r14+16],0
        mov     dword [r14+20],24
        mov     qword [rsp+64],0
        mov     dword [rsp+88],NTFS_RESIZE_RELEASE
        jmp     .names

.replace_old_runs:
        test    rbx,rbx
        jz      .replace_resident
        ; Validate and retain the old allocation separately from the new plan.
        mov     rcx,r14
        xor     edx,edx
        call    fs_ntfs_prepare_truncate
        test    eax,eax
        jnz     .out
        lea     rsi,[fs_ntfs_resize_pairs]
        lea     rdi,[fs_ntfs_resize_payload]
        mov     ecx,NTFS_MAX_RECORD/8
        rep     movsq
        mov     dword [rsp+148],1
.replace_resident:
        mov     r8d,24
        call    .resize_attribute
        test    eax,eax
        jnz     .out
        mov     byte [r14+8],0
        mov     dword [r14+16],0
        mov     dword [r14+20],24
        mov     qword [rsp+128],0
.resident:
        cmp     r12,NTFS_MAX_RECORD
        ja      .convert_resident
        movzx   ebp,word [r14+20]
        lea     r8,[r12+rbp+7]
        and     r8,-8
        call    .resize_attribute
        cmp     eax,FS_ENOTSUP
        je      .convert_resident
        test    eax,eax
        jnz     .out
        mov     ecx,[r14+16]
        cmp     r12,rcx
        jbe     .resident_sizes
        lea     rdi,[r14+rbp]
        add     rdi,rcx
        neg     rcx
        add     rcx,r12
        xor     eax,eax
        rep     stosb
.resident_sizes:
        mov     [r14+16],r12d
        cmp     dword [rsp+144],NTFS_REPLACE_FROM_FILE
        je      .read_resident_copy
        mov     rsi,[rsp+104]
        test    rsi,rsi
        jz      .names
        lea     rdi,[r14+rbp]
        add     rdi,[rsp+112]
        mov     rcx,[rsp+120]
        rep     movsb
        jmp     .names
.read_resident_copy:
        test    r12,r12
        jz      .names
        mov     ecx,[rsp+104]
        lea     rdx,[r14+rbp]
        mov     r8,r12
        call    fs_ntfs_read_copy_chunk
        test    eax,eax
        jnz     .out
        jmp     .names

.convert_resident:
        ; Compute the complete allocation before moving the old value or
        ; publishing any change to the volume.
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     r15,1
        shl     r15,cl
        lea     rbp,[r12+r15-1]
        shr     rbp,cl
        cmp     rbp,[fs_clusters]
        ja      .no_space
        mov     ecx,[r14+16]
        cmp     dword [rsp+144],0
        jne     .stage_empty_value
        mov     [rsp+96],rcx
        movzx   esi,word [r14+20]
        add     rsi,r14
        lea     rdi,[fs_ntfs_resize_payload]
        rep     movsb
        jmp     .stage_new_runs
.stage_empty_value:
        mov     qword [rsp+96],0
.stage_new_runs:
        xor     ebx,ebx
        mov     [rsp+64],rbx
        mov     [rsp+80],rbx
        lea     rax,[r14+64]
        mov     [rsp+72],rax
        jmp     .prepare_bitmap
.names:
        cmp     qword [fs_ntfs_resize_index_plan],0
        jne     .mark_dirty
        cmp     byte [r14+8],0
        je      .resident_names
        mov     r8,[r14+40]
        jmp     .stage_names
.resident_names:
        lea     r8,[r12+7]
        and     r8,-8
.stage_names:
        mov     rcx,r13
        mov     rdx,r12
        call    fs_ntfs_resize_names
        test    eax,eax
        jnz     .out
.mark_dirty:
        mov     ecx,1
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .out
        cmp     dword [rsp+88],NTFS_RESIZE_CLAIM
        jne     .stage_data
        mov     rcx,[rsp+64]
        xor     edx,edx
        lea     r8,[fs_ntfs_resize_pairs]
        call    fs_ntfs_apply_bitmap_plan
        test    eax,eax
        jnz     .io_failure
        mov     r9,[rsp+96]
        test    r9,r9
        jle     .stage_data
        mov     rcx,r14
        xor     edx,edx
        lea     r8,[fs_ntfs_resize_payload]
        call    fs_ntfs_write_mapped
        test    eax,eax
        jnz     .io_failure
.stage_data:
        cmp     dword [rsp+144],NTFS_REPLACE_FROM_FILE
        je      .copy_file_data
        cmp     qword [rsp+104],0
        jne     .extend_data
        cmp     qword [rsp+96],0
        jg      .flush_data           ; resident-to-nonresident resize copied a value
        jmp     .publish
.extend_data:
        cmp     byte [r14+8],0
        je      .publish              ; the resident write was staged in the record
        mov     r9,[rsp+112]
        sub     r9,[rsp+128]
        jbe     .extend_payload
        mov     rcx,r14
        mov     rdx,[rsp+128]
        xor     r8d,r8d
        call    fs_ntfs_write_mapped
        test    eax,eax
        jnz     .io_failure
.extend_payload:
        mov     rcx,r14
        mov     rdx,[rsp+112]
        mov     r8,[rsp+104]
        mov     r9,[rsp+120]
        call    fs_ntfs_write_mapped
        ; On a failure before publication, only bytes previously reachable
        ; in the original initialized stream can have become visible.
        cmp     qword [rsp+96],-1
        jne     .extend_status
        mov     rcx,[rsp+128]
        sub     rcx,[rsp+112]
        jbe     .extend_status
        cmp     rdx,rcx
        cmova   rdx,rcx
        mov     [rsp+136],rdx
.extend_status:
        test    eax,eax
        jnz     .io_failure
        mov     [r14+56],r12
        jmp     .flush_data
.copy_file_data:
        cmp     byte [r14+8],0
        je      .publish
        mov     ecx,[rsp+104]
        mov     rdx,r14
        mov     r8,r12
        call    fs_ntfs_copy_mapped
        test    eax,eax
        jnz     .io_failure
        mov     [r14+56],r12
.flush_data:
        call    blk_flush
        test    eax,eax
        jnz     .io_failure
.publish:
        cmp     dword [rsp+144],NTFS_REPLACE_FROM_FILE
        jne     .commit_record
        ; Reading another volume invalidated the target's MFT run cache.
        call    fs_ntfs_mft_load
        test    eax,eax
        jnz     .io_failure
        cmp     byte [fs_ntfs_mft_mirror_used],0
        jne     .io_failure
.commit_record:
        mov     rcx,r13
        lea     rdx,[fs_ntfs_resize_record]
        call    fs_ntfs_commit_record
        test    eax,eax
        jnz     .io_failure
        cmp     dword [rsp+144],0
        jne     .flush_record
        cmp     qword [rsp+104],0
        je      .publish_directory
.flush_record:
        call    blk_flush
        test    eax,eax
        jnz     .io_failure
        mov     rax,[rsp+120]
        mov     [rsp+136],rax          ; data and the new file length are durable
.publish_directory:
        call    fs_ntfs_commit_resize_indexes
        test    eax,eax
        jnz     .io_failure
        call    blk_flush
        test    eax,eax
        jnz     .io_failure
        cmp     dword [rsp+148],0
        jne     .release_replaced
        cmp     dword [rsp+88],NTFS_RESIZE_RELEASE
        jne     .finish
        lea     r8,[fs_ntfs_resize_pairs]
        jmp     .release
.release_replaced:
        lea     r8,[fs_ntfs_resize_payload]
.release:
        xor     ecx,ecx
        mov     edx,NTFS_BITMAP_RELEASE
        call    fs_ntfs_apply_bitmap_plan
        test    eax,eax
        jnz     .io_failure
.finish:
        xor     ecx,ecx
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .io_failure
.done:
        xor     eax,eax
        jmp     .out
.no_space:
        mov     eax,FS_ENOMEM
        jmp     .out
.range:
        mov     eax,FS_EOVERFLOW
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.same_file:
        mov     eax,FS_EEXIST
        jmp     .out
.io_failure:
        mov     byte [fs_write_failed],1
.invalid:
        mov     eax,FS_EIO
.out:
        mov     [rsp+32],eax
        call    fs_ntfs_discard_resize_indexes
        mov     eax,[rsp+32]
        mov     rdx,[rsp+136]
        add     rsp,112
        fs_leave
        ret

; R8 = desired aligned attribute size. Move following attributes while
; retaining their offsets within the record tail.
.resize_attribute:
        lea     r10,[fs_ntfs_resize_record]
        mov     eax,[r14+4]
        cmp     r8,rax
        je      .resize_done
        mov     r9,r8
        sub     r9,rax
        mov     ecx,[r10+24]
        lea     r11,[rcx+r9]
        cmp     r11d,[fs_ntfs_record_bytes]
        ja      .resize_full
        lea     rsi,[r14+rax]
        lea     rdi,[r14+r8]
        mov     [r14+4],r8d
        mov     [r10+24],r11d
        add     rcx,r10
        sub     rcx,rsi
        test    r9,r9
        js      .move_forward
        lea     rsi,[rsi+rcx-1]
        lea     rdi,[rdi+rcx-1]
        std
        rep     movsb
        cld
        jmp     .resize_done
.move_forward:
        rep     movsb
        mov     rcx,r9
        neg     rcx
        xor     eax,eax
        rep     stosb
.resize_done:
        xor     eax,eax
        ret
.resize_full:
        mov     eax,FS_ENOTSUP
        ret

; ECX source descriptor, RDX staged data attribute, R8 byte count.
fs_ntfs_copy_mapped:
        fs_enter
        mov     r12d,ecx
        mov     r13,rdx
        mov     r14,r8
        xor     r15d,r15d
.chunk:
        mov     rbx,r14
        sub     rbx,r15
        jz      .done
        mov     eax,FS_RO_COPY_CHUNK
        cmp     rbx,rax
        cmova   rbx,rax
        mov     ecx,r12d
        lea     rdx,[fs_ro_copy_buffer]
        mov     r8,rbx
        call    fs_ntfs_read_copy_chunk
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        mov     rdx,r15
        lea     r8,[fs_ro_copy_buffer]
        mov     r9,rbx
        call    fs_ntfs_write_mapped
        test    eax,eax
        jnz     .out
        add     r15,rbx
        jmp     .chunk
.done:
        xor     eax,eax
.out:
        fs_leave
        ret

; Read exactly R8 bytes from ECX into RDX and restore the target volume,
; including on read failure. The staged MFT record and index plan are private
; to the writer and survive invalidation of the shared volume read caches.
fs_ntfs_read_copy_chunk:
        fs_enter
        mov     r12d,[fs_active_volume]
        mov     r13,r8
        call    fs_read
        mov     ebx,eax
        test    eax,eax
        jnz     .restore
        cmp     rdx,r13
        je      .restore
        mov     ebx,FS_EIO
.restore:
        mov     eax,r12d
        call    fs_select_volume
        mov     eax,ebx
        fs_leave
        ret

; RCX = initial LCN, EDX = bitmap update direction, R8 = encoded plan.
fs_ntfs_apply_bitmap_plan:
        fs_enter
        mov     [rsp+32],edx
        mov     rsi,r8
        lea     rdi,[r8+NTFS_MAX_RECORD]
        mov     rbx,rcx
.update_run:
        mov     rcx,rsi
        mov     rdx,rdi
        mov     r8,rbx
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .update_out
        test    r9,r9
        jz      .update_flush
        mov     rsi,rcx
        mov     rbx,r8
        mov     rcx,rdx
        mov     rdx,r9
        mov     r8d,[rsp+32]
        call    fs_ntfs_bitmap_update
        test    eax,eax
        jz      .update_run
        jmp     .update_out
.update_flush:
        call    blk_flush
.update_out:
        fs_leave
        ret

; RCX = staged data attribute, RDX = clusters to retain. Trim its runlist
; and stage exactly the unused suffix in fs_ntfs_resize_pairs. RDX returns
; the new aligned attribute size. No on-disk bits are changed here.
fs_ntfs_prepare_truncate:
        fs_enter
        sub     rsp,32
        mov     r12,rcx
        mov     r13,rdx
        movzx   eax,word [r12+32]
        lea     rsi,[r12+rax]
        mov     eax,[r12+4]
        lea     rax,[r12+rax]
        mov     [rsp+32],rax          ; end of the existing attribute
        mov     qword [rsp+40],0      ; previous LCN in existing mapping
        mov     qword [rsp+48],0      ; terminator location after truncation
        mov     qword [rsp+56],0      ; previous LCN in the release plan
        lea     rdi,[fs_ntfs_resize_pairs]
.next:
        mov     rbp,rsi
        mov     rcx,rsi
        mov     rdx,[rsp+32]
        mov     r8,[rsp+40]
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .end
        mov     rsi,rcx
        mov     [rsp+40],r8
        cmp     r13,r9
        jae     .keep
        lea     r14,[rdx+r13]
        mov     r15,r9
        sub     r15,r13
        mov     rcx,r12
        mov     rdx,rbp
        mov     r8,r14
        mov     r9,r15
        call    fs_ntfs_check_release_extent
        test    eax,eax
        jnz     .out
        cmp     qword [rsp+48],0
        jne     .stage_release
        mov     [rsp+48],rbp
        test    r13,r13
        jz      .stage_release
        ; Keep the beginning of a split run, retaining its encoded widths.
        mov     [rsp+48],rsi
        movzx   ecx,byte [rbp]
        and     ecx,15
        mov     rax,r13
        inc     rbp
.split_length:
        mov     [rbp],al
        inc     rbp
        shr     rax,8
        dec     ecx
        jnz     .split_length
.stage_release:
        xor     r13d,r13d
        mov     rcx,r14
        mov     rdx,r15
        mov     r8d,NTFS_BITMAP_RELEASE or NTFS_BITMAP_CHECK
        call    fs_ntfs_bitmap_update
        test    eax,eax
        jnz     .out
        mov     rcx,rdi
        mov     rdx,r15
        mov     r8,r14
        sub     r8,[rsp+56]
        call    fs_ntfs_encode_pair
        test    eax,eax
        jnz     .out
        mov     rdi,rcx
        mov     [rsp+56],r14
        jmp     .next
.keep:
        sub     r13,r9
        jmp     .next
.end:
        mov     byte [rdi],0
        mov     rdi,[rsp+48]
        test    rdi,rdi
        jz      .invalid
        mov     rdx,rdi
        sub     rdx,r12
        add     rdx,8
        and     rdx,-8
        lea     rcx,[r12+rdx]
        sub     rcx,rdi
        xor     eax,eax
        rep     stosb
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,32
        fs_leave
        ret

; Ensure a suffix does not share physical clusters with another run of
; this stream. RDX identifies the mapping pair that owns the suffix.
fs_ntfs_check_release_extent:
        fs_enter
        mov     r12,rdx
        mov     r13,r8
        lea     r14,[r8+r9]
        mov     eax,[rcx+4]
        lea     r15,[rcx+rax]
        movzx   eax,word [rcx+32]
        lea     rsi,[rcx+rax]
        xor     ebx,ebx
.next:
        mov     rcx,rsi
        mov     rdx,r15
        mov     r8,rbx
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .out
        cmp     rsi,r12
        je      .advance
        cmp     rdx,r14
        jae     .advance
        add     rdx,r9
        cmp     rdx,r13
        ja      .invalid
.advance:
        mov     rsi,rcx
        mov     rbx,r8
        jmp     .next
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX = output, RDX = nonzero run length, R8 = signed LCN delta.
; The stream is terminated by the caller. Return RCX advanced past the pair.
fs_ntfs_encode_pair:
        mov     r9,rcx
        bsr     r10,rdx
        shr     r10d,3
        inc     r10d
        mov     r11,r8
        sar     r11,63
        xor     r11,r8
        mov     eax,1
        test    r11,r11
        jz      .offset_size
        bsr     rax,r11
        inc     eax
        shr     eax,3
        inc     eax
.offset_size:
        lea     r11,[r9+r10+1]
        add     r11,rax
        lea     rcx,[fs_ntfs_resize_pairs+NTFS_MAX_RECORD]
        cmp     r11,rcx
        jae     .full
        mov     ecx,eax
        shl     eax,4
        or      eax,r10d
        mov     [r9],al
        inc     r9
.length:
        mov     [r9],dl
        inc     r9
        shr     rdx,8
        dec     r10d
        jnz     .length
.offset:
        mov     [r9],r8b
        inc     r9
        shr     r8,8
        dec     ecx
        jnz     .offset
        mov     rcx,r9
        xor     eax,eax
        ret
.full:
        mov     eax,FS_ENOTSUP
        ret

; RCX = file reference, RDX = new logical size, R8 = allocated size.
; Stage every FILE_NAME and matching index key before the first write.
fs_ntfs_resize_names:
        lea     r9,[fs_ntfs_stage_resize_index]

; RCX FILE reference, RDX and R8 are the operation's payload, R9 stages
; each validated FILE_NAME and its associated directory key.
fs_ntfs_walk_name_keys:
        fs_enter
        mov     [rsp+32],r9
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        lea     rbx,[fs_ntfs_resize_record]
        movzx   eax,word [rbx+20]
        mov     edx,[rbx+24]
        lea     rsi,[rbx+rax]
        lea     r15,[rbx+rdx]
        xor     ebp,ebp
.next:
        lea     rax,[rsi+4]
        cmp     rax,r15
        ja      .invalid
        cmp     dword [rsi],-1
        je      .end
        lea     rax,[rsi+24]
        cmp     rax,r15
        ja      .invalid
        mov     edi,[rsi+4]
        cmp     edi,24
        jb      .invalid
        test    edi,7
        jnz     .invalid
        lea     rdi,[rsi+rdi]
        cmp     rdi,r15
        ja      .invalid
        cmp     dword [rsi],NTFS_FILE_NAME
        jne     .advance
        cmp     word [rsi+8],0         ; resident and unnamed
        jne     .invalid
        mov     rcx,rsi
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jz      .invalid
        cmp     rdx,66
        jb      .invalid
        cmp     byte [r8+65],3
        ja      .invalid
        movzx   eax,byte [r8+64]
        test    eax,eax
        jz      .invalid
        lea     eax,[rax*2+66]
        cmp     rax,rdx
        ja      .invalid
        mov     rcx,r8
        mov     rdx,r12
        mov     r8,r14
        mov     r9,r13
        call    qword [rsp+32]
        test    eax,eax
        jnz     .out
        inc     ebp
.advance:
        mov     rsi,rdi
        jmp     .next
.end:
        test    ebp,ebp
        jz      .unsupported
        movzx   eax,word [rbx+18]
        cmp     ebp,eax
        jne     .invalid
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
