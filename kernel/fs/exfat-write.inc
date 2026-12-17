; Metadata changes use the validated primary boot region. Write the
; dirty flag before changing directory sectors or releasing clusters.
fs_exfat_allow_write:
        cmp     qword [fs_exfat_writable],0
        je      .denied
        cmp     byte [fs_write_failed],0
        jne     .failed
        sub     rsp,40
        call    blk_can_flush
        add     rsp,40
        test    eax,eax
        jz      .denied
        xor     eax,eax
        ret
.denied:
        mov     eax,FS_EPERM
        ret
.failed:
        mov     eax,FS_EIO
        ret

; EDX = 1 while starting a change, zero when completing it.
; R8D = nonzero to invalidate the optional free-space percentage.
fs_exfat_store_dirty:
        fs_enter
        mov     ebx,edx
        mov     ebp,r8d
        mov     rcx,[fs_exfat_base]
        call    fs_sec_read
        test    eax,eax
        jnz     .failed
        ; VolumeFlags and PercentInUse are excluded from BootChecksum.
        call    fs_exfat_stage_sector
        and     byte [fs_write_sector+106],not EXFAT_VOLUME_DIRTY
        test    ebx,ebx
        jz      .percent
        or      byte [fs_write_sector+106],EXFAT_VOLUME_DIRTY
.percent:
        test    ebp,ebp
        jz      .store
        mov     byte [fs_write_sector+112],0xff
.store:
        mov     rcx,[fs_exfat_base]
        call    fs_ext_write_sector
        test    eax,eax
        jnz     .out
        call    fs_exfat_flush_changes
        jmp     .out
.failed:
        mov     byte [fs_write_failed],1
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

fs_exfat_flush_changes:
        sub     rsp,40
        call    blk_flush
        add     rsp,40
        test    eax,eax
        jz      .out
        mov     byte [fs_write_failed],1
        mov     eax,FS_EIO
.out:
        ret

fs_exfat_stage_sector:
        push    rdi
        push    rsi
        lea     rsi,[fs_sec_cache]
        lea     rdi,[fs_write_sector]
        mov     ecx,64
        rep     movsq
        pop     rsi
        pop     rdi
        ret

; RCX path. Resolve a real, modifiable entry and pin its directory slot
; against all live file descriptors. R8B supplies permission checks.
fs_exfat_edit_target:
        fs_enter
        mov     r12,rcx
        mov     r13d,r8d
        call    fs_exfat_allow_write
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        call    fs_stream_resolve
        test    eax,eax
        jnz     .out
        mov     rax,[fs_entry_lba]
        test    rax,rax
        jz      .denied
        xor     r9d,r9d
        xor     ecx,ecx
        mov     r10d,[fs_active_volume]
        movzx   r8d,byte [fs_ent_buf+11]
        and     r8d,r13d
        call    fs_check_entry_access
        jmp     .out
.denied:
        mov     eax,FS_EPERM
.out:
        fs_leave
        ret

; The native metadata record is already validated by fs_set_file_info.
fs_exfat_set_info:
        fs_enter
        mov     r12,rdx
        mov     r13d,r8d
        xor     r8d,r8d                ; permit clearing the read-only bit
        call    fs_exfat_edit_target
        test    eax,eax
        jnz     .out
        lea     rbx,[fs_exfat_set]
        test    r13d,FILE_INFO_SET_ATTRIBUTES
        jz      .created
        mov     al,[r12+FILE_INFO_ATTRIBUTES]
        and     al,FILE_INFO_EDITABLE
        and     byte [rbx+4],not FILE_INFO_EDITABLE
        or      [rbx+4],al
.created:
        test    r13d,FILE_INFO_SET_CREATED
        jz      .accessed
        mov     eax,[r12+FILE_INFO_CREATED]
        mov     [rbx+8],eax
        mov     al,[r12+FILE_INFO_CREATE_FRACTION]
        mov     [rbx+20],al
        mov     byte [rbx+22],0        ; timezone unspecified by the native ABI
.accessed:
        test    r13d,FILE_INFO_SET_ACCESSED
        jz      .modified
        movzx   eax,word [r12+FILE_INFO_ACCESSED]
        shl     eax,16
        mov     [rbx+16],eax
        mov     byte [rbx+24],0
.modified:
        test    r13d,FILE_INFO_SET_MODIFIED
        jz      .store
        mov     eax,[r12+FILE_INFO_MODIFIED]
        mov     [rbx+12],eax
        mov     byte [rbx+21],0
        mov     byte [rbx+23],0
.store:
        call    fs_exfat_update_primary
.out:
        fs_leave
        ret

; Touch an existing entry. exFAT cannot create files through this path.
fs_exfat_touch:
        fs_enter
        mov     ebx,edx
        mov     r8d,FS_ATTR_READ_ONLY
        call    fs_exfat_edit_target
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jnz     .denied
        mov     [fs_exfat_set+12],ebx
        mov     [fs_exfat_set+16],ebx
        mov     byte [fs_exfat_set+21],0
        mov     word [fs_exfat_set+23],0
        call    fs_exfat_update_primary
        jmp     .out
.denied:
        mov     eax,FS_EPERM
.out:
        fs_leave
        ret

fs_exfat_update_primary:
        fs_enter
        call    fs_exfat_set_checksum
        mov     [fs_exfat_set+2],ax
        mov     edx,1
        xor     r8d,r8d
        call    fs_exfat_store_dirty
        test    eax,eax
        jnz     .out
        xor     ecx,ecx
        call    fs_exfat_write_entry
        test    eax,eax
        jnz     .out
        call    fs_exfat_flush_changes
        test    eax,eax
        jnz     .out
        xor     edx,edx
        xor     r8d,r8d
        call    fs_exfat_store_dirty
.out:
        fs_leave
        ret

; ECX = index within the last validated directory entry set.
fs_exfat_write_entry:
        fs_enter
        mov     r12,[fs_exfat_set_lbas+rcx*8]
        shl     ecx,5
        lea     rbx,[fs_exfat_set+rcx]
        add     rcx,[fs_exfat_set_pos]
        and     ecx,511
        mov     ebp,ecx
        mov     rcx,r12
        call    fs_sec_read
        test    eax,eax
        jnz     .failed
        call    fs_exfat_stage_sector
        mov     rsi,rbx
        lea     rdi,[fs_write_sector+rbp]
        mov     ecx,4
        rep     movsq
        mov     rcx,r12
        call    fs_ext_write_sector
        jmp     .out
.failed:
        mov     byte [fs_write_failed],1
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; EDX = nonzero when the caller requires a directory.
fs_exfat_delete:
        fs_enter
        mov     ebx,edx
        mov     r8d,FS_ATTR_READ_ONLY
        call    fs_exfat_edit_target
        test    eax,eax
        jnz     .out
        ; Generic benign secondaries may own allocations of their own.
        ; Delete only the standard stream and name records.
        mov     eax,[fs_stream_name_length]
        add     eax,14
        xor     edx,edx
        mov     ecx,15
        div     ecx
        inc     eax
        cmp     al,[fs_exfat_set+1]
        jne     .unsupported
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jnz     .directory
        test    ebx,ebx
        jnz     .denied
        jmp     .check_clusters
.directory:
        call    fs_exfat_check_empty
        test    eax,eax
        jnz     .out
.check_clusters:
        call    fs_exfat_find_bitmap
        test    eax,eax
        jnz     .out
        xor     r8d,r8d
        call    fs_exfat_delete_chain
        test    eax,eax
        jnz     .out
        mov     edx,1
        xor     r8d,r8d
        call    fs_exfat_store_dirty
        test    eax,eax
        jnz     .out

        mov     eax,[fs_active_volume]
        call    fs_exfat_space_reset
        ; Withdraw the primary entry before releasing any allocations.
        xor     ebx,ebx
        movzx   ebp,byte [fs_exfat_set+1]
.retire:
        mov     eax,ebx
        shl     eax,5
        and     byte [fs_exfat_set+rax],0x7f
        mov     ecx,ebx
        call    fs_exfat_write_entry
        test    eax,eax
        jnz     .out
        inc     ebx
        cmp     ebx,ebp
        jbe     .retire
        call    fs_exfat_flush_changes
        test    eax,eax
        jnz     .out
        mov     r8d,1
        call    fs_exfat_delete_chain
        test    eax,eax
        jnz     .out
        call    fs_exfat_flush_changes
        test    eax,eax
        jnz     .out
        xor     edx,edx
        mov     r8d,1                  ; allocation percentage is now unknown
        call    fs_exfat_store_dirty
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.denied:
        mov     eax,FS_EPERM
.out:
        fs_leave
        ret

fs_exfat_check_empty:
        fs_enter
        mov     r12,[fs_stream_object_id]
        mov     r13,[fs_stream_object_bytes]
        xor     ebx,ebx
.next:
        cmp     rbx,r13
        jae     .done
        mov     rcx,r12
        lea     rdx,[fs_exfat_sector]
        mov     r8d,32
        mov     r9,rbx
        call    fs_exfat_read_bytes
        cmp     eax,FS_ENOENT
        je      .invalid
        test    eax,eax
        jnz     .out
        mov     al,[fs_exfat_sector]
        test    al,al
        jz      .done
        test    al,0x80
        jnz     .busy
        add     rbx,32
        jmp     .next
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.busy:
        mov     eax,FS_EBUSY
.out:
        fs_leave
        ret

; Locate the single active allocation bitmap in the root directory.
fs_exfat_find_bitmap:
        fs_enter
        xor     ebx,ebx
.next:
        cmp     rbx,[fs_exfat_root_bytes]
        jae     .invalid
        mov     rcx,[fs_root_cluster]
        lea     rdx,[fs_exfat_sector]
        mov     r8d,32
        mov     r9,rbx
        call    fs_exfat_read_bytes
        test    eax,eax
        jnz     .invalid
        mov     al,[fs_exfat_sector]
        test    al,al
        jz      .invalid
        add     rbx,32
        cmp     al,EXFAT_BITMAP_ENTRY
        jne     .next
        cmp     byte [fs_exfat_sector+1],0
        jne     .invalid
        mov     rax,[fs_clusters]
        add     rax,7
        shr     rax,3
        cmp     rax,[fs_exfat_sector+24]
        ja      .invalid
        mov     eax,[fs_exfat_sector+20]
        cmp     eax,2
        jb      .invalid
        lea     rdx,[rax-2]
        cmp     rdx,[fs_clusters]
        jae     .invalid
        mov     [fs_exfat_bitmap],rax
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; R8D = 0 to validate the full stream, 1 to clear its allocations.
; Validate the exact chain length and all bitmap bits before detaching it.
fs_exfat_delete_chain:
        fs_enter
        mov     r12d,r8d
        mov     r13,[fs_stream_object_bytes]
        test    r13,r13
        jz      .success
        dec     r13
        mov     ecx,[fs_exfat_cluster_shift]
        add     ecx,9
        shr     r13,cl
        inc     r13
        mov     r14,[fs_stream_object_id]
        mov     ebx,r14d
.next:
        cmp     ebx,2
        jb      .invalid
        lea     rax,[rbx-2]
        cmp     rax,[fs_clusters]
        jae     .invalid
        cmp     rbx,[fs_root_cluster]
        je      .invalid
        cmp     rbx,[fs_exfat_bitmap]
        je      .invalid
        cmp     rbx,[fs_exfat_upcase_first]
        je      .invalid
        imul    rax,[fs_spc]
        add     rax,[fs_data_lba]
        movzx   edx,byte [fs_exfat_set+1]
.check_set:
        mov     rcx,[fs_exfat_set_lbas+rdx*8]
        sub     rcx,rax
        cmp     rcx,[fs_spc]
        jb      .invalid
        dec     edx
        jns     .check_set

        lea     r15,[rbx+1]
        bt      r14,32
        jc      .bitmap
        mov     ecx,ebx
        shr     ecx,7
        add     rcx,[fs_current_fat_lba]
        mov     [rsp+32],rcx
        call    fs_sec_read
        test    eax,eax
        jnz     .error
        mov     edx,ebx
        and     edx,127
        mov     r15d,[fs_sec_cache+rdx*4]
        cmp     r13,1
        jne     .has_next
        cmp     r15d,-1
        jne     .invalid
        jmp     .clear_fat
.has_next:
        cmp     r15d,-1
        je      .invalid
.clear_fat:
        test    r12d,r12d
        jz      .bitmap
        call    fs_exfat_stage_sector
        mov     dword [fs_write_sector+rdx*4],0
        mov     rcx,[rsp+32]
        call    fs_ext_write_sector
        test    eax,eax
        jnz     .out
.bitmap:
        mov     ecx,ebx
        mov     edx,r12d
        call    fs_exfat_bitmap_bit
        test    eax,eax
        jnz     .error
        mov     rbx,r15
        dec     r13
        jnz     .next
.success:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.error:
        test    r12d,r12d
        jz      .out
        mov     byte [fs_write_failed],1
.out:
        fs_leave
        ret

; ECX = cluster, EDX = clear flag. Locate its bit using the bitmap's FAT
; chain, requiring the bit to be set before accepting the allocation.
fs_exfat_bitmap_bit:
        fs_enter
        mov     r12d,edx
        mov     ebx,ecx
        sub     ebx,2
        mov     r9d,ebx
        shr     r9d,3
        mov     ebp,r9d
        and     ebp,511
        mov     rcx,[fs_exfat_bitmap]
        lea     rdx,[fs_exfat_sector]
        mov     r8d,1
        call    fs_exfat_read_bytes
        test    eax,eax
        jnz     .invalid
        and     ebx,7
        mov     eax,1
        mov     ecx,ebx
        shl     eax,cl
        test    [fs_exfat_sector],al
        jz      .invalid
        test    r12d,r12d
        jz      .done
        not     al
        call    fs_exfat_stage_sector
        and     [fs_write_sector+rbp],al
        mov     rcx,[fs_exfat_io_lba]
        call    fs_ext_write_sector
        jmp     .out
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
