; Resolve an existing ordinary file on an EXT volume that permits writes.
fs_ext_prepare_write:
        fs_enter
        cmp     dword [fs_ext_can_overwrite],0
        je      .denied
        call    fs_ext_resolve
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jnz     .denied
        test    dword [fs_ext_inode+32],EXT_INODE_COMPRESSION or EXT_INODE_IMMUTABLE or EXT_INODE_APPEND or EXT_INODE_JOURNAL_DATA
        jnz     .denied
        jmp     .out
.denied:
        mov     eax,FS_EPERM
.out:
        fs_leave
        ret

; RCX path, RDX new length. Growing creates a sparse range and clears
; any previously allocated bytes in it before publishing the new size.
; Shrinking reclaims trailing blocks and empty mapping nodes.
fs_ext_resize_file:
        fs_enter
        mov     r12,rdx
        call    fs_ext_prepare_write
        test    eax,eax
        jnz     .out
        mov     r13,[fs_ext_size]
        cmp     r12,r13
        je      .out
        jb      .shrink
        mov     rcx,r12
        call    fs_ext_check_length
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        mov     rdx,r12
        call    fs_ext_zero_exposed
        test    eax,eax
        jnz     .out
        jmp     .publish
.shrink:
        mov     rcx,r13
        call    fs_ext_check_length
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_ro_features],0x100 ; quota accounting
        jnz     .sparse_only
        mov     rcx,r12
        call    fs_ext_trim_data
        jmp     .out
.sparse_only:
        mov     ebp,[fs_ext_block_size]
        lea     rax,[r12+rbp-1]
        xor     edx,edx
        div     rbp
        mov     rbx,rax
        lea     rax,[r13+rbp-1]
        xor     edx,edx
        div     rbp
        mov     rbp,rax
.holes:
        cmp     rbx,rbp
        jae     .publish
        mov     rcx,rbx
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .allocated
        test    r9d,r9d
        jnz     .allocated
        mov     rbx,r8
        jmp     .holes
.allocated:
        mov     eax,FS_ENOTSUP
        jmp     .out
.publish:
        mov     rcx,r12
        call    fs_ext_publish_length
.out:
        fs_leave
        ret

; RCX proposed byte length. Respect the filesystem feature flags and
; the capacity of both forms of block indexing.
fs_ext_check_length:
        test    dword [fs_ext_ro_features],2 ; large_file
        jnz     .index
        cmp     rcx,0x7fffffff
        ja      .large
.index:
        mov     edx,[fs_ext_block_size]
        mov     rax,0x100000000
        test    dword [fs_ext_inode+32],EXT_INODE_EXTENTS
        jnz     .compare
        mov     eax,edx
        shr     eax,2
        mov     r8,rax
        imul    rax,r8
        lea     r9,[rax+r8+12]
        imul    rax,r8
        add     rax,r9
.compare:
        imul    rax,rdx
        cmp     rcx,rax
        ja      .large
        xor     eax,eax
        ret
.large:
        mov     eax,FS_EOVERFLOW
        ret

; RCX path, RDX input, R8 count, R9 offset. If all target blocks are
; initialized, a write can cross EOF and publish a larger inode size.
fs_ext_write_at:
        fs_enter
        sub     rsp,16
        mov     r12,rdx
        mov     r13,r8
        mov     r14,r9
        xor     r15d,r15d
        call    fs_ext_prepare_write
        test    eax,eax
        jnz     .out
        test    r13,r13
        jz      .stamp
        mov     rax,r14
        add     rax,r13
        jc      .large
        mov     [rsp+32],rax
        mov     byte [rsp+40],0
        mov     rcx,rax
        call    fs_ext_check_length
        test    eax,eax
        jnz     .out

        ; Check the complete write before making changes, including EOF.
        mov     rax,[rsp+32]
        dec     rax
        mov     ebx,[fs_ext_block_size]
        xor     edx,edx
        div     rbx
        mov     rbp,rax
        mov     rax,r14
        xor     edx,edx
        div     rbx
        mov     rbx,rax
.validate:
        mov     rcx,rbx
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .next_block
        test    dword [fs_ext_inode+32],EXT_INODE_EXTENTS
        jz      .allocate
        mov     rcx,rbx
        call    fs_ext_extent_leaf
        test    eax,eax
        jnz     .out
.allocate:
        mov     byte [rsp+40],1
.next_block:
        inc     rbx
        cmp     rbx,rbp
        jbe     .validate

        mov     rcx,[fs_ext_size]
        mov     rdx,r14
        call    fs_ext_zero_exposed
        test    eax,eax
        jnz     .out
        mov     rcx,r14
        mov     rdx,r12
        mov     r8,r13
        cmp     byte [rsp+40],0
        jne     .with_allocation
        call    fs_ext_write_mapped
        mov     r15,rdx
        test    eax,eax
        jnz     .visible
        mov     rcx,[rsp+32]
        cmp     rcx,[fs_ext_size]
        jbe     .stamp
        call    fs_ext_publish_length
        test    eax,eax
        jz      .out
        jmp     .visible
.with_allocation:
        ; This path publishes each block and its length as it commits.
        call    fs_ext_write_new_range
        mov     r15,rdx
        test    eax,eax
        jnz     .out
        jmp     .stamp
.visible:
        ; Until a larger inode is published, bytes past the old EOF
        ; cannot be observed. Report only the committed visible prefix.
        mov     rdx,[fs_ext_size]
        sub     rdx,r14
        jbe     .none
        cmp     r15,rdx
        cmova   r15,rdx
        jmp     .out
.none:
        xor     r15d,r15d
        jmp     .out
.stamp:
        call    fs_ext_stamp_inode
        jmp     .out
.large:
        mov     eax,FS_EOVERFLOW
        jmp     .out
.out:
        mov     rdx,r15
        add     rsp,16
        fs_leave
        ret

; RCX start byte, RDX end byte. Clear initialized blocks in an exposed
; range and skip entire holes or unwritten extents without allocating.
fs_ext_zero_exposed:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14d,[fs_ext_block_size]
.next:
        cmp     r12,r13
        jae     .ok
        mov     rax,r12
        xor     edx,edx
        div     r14
        mov     rbx,rdx
        mov     rcx,rax
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .skip
        mov     r15,r14
        sub     r15,rbx
        mov     rax,r13
        sub     rax,r12
        cmp     r15,rax
        cmova   r15,rax
        mov     rcx,r12
        xor     edx,edx
        mov     r8,r15
        call    fs_ext_write_mapped
        test    eax,eax
        jnz     .out
        add     r12,r15
        jmp     .next
.skip:
        imul    r8,r14
        mov     r12,r8
        jmp     .next
.ok:
        xor     eax,eax
.out:
        fs_leave
        ret

; RCX byte offset, RDX source or zero, R8 count. The range is fully mapped.
; Return the bytes physically written in RDX, even on device error.
fs_ext_write_mapped:
        fs_enter
        sub     rsp,16
        mov     r12,rdx
        mov     r13,r8
        mov     r14,rcx
        xor     r15d,r15d
.block:
        mov     rax,r14
        mov     ecx,[fs_ext_block_size]
        xor     edx,edx
        div     rcx
        mov     rbp,rdx                ; byte offset within the block
        mov     rcx,rax
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .io
        imul    rdx,[fs_spc]
        add     rdx,[fs_ext_base]
        mov     rbx,rbp
        shr     rbx,FS_SECTOR_SHIFT
        add     rdx,rbx
        neg     rbx
        add     rbx,[fs_spc]           ; remaining sectors in this block
        mov     r8,rdx
        and     ebp,FS_SECTOR_SIZE-1
.sector:
        mov     [rsp+32],r8
        mov     eax,FS_SECTOR_SIZE
        sub     eax,ebp
        cmp     rax,r13
        cmova   eax,r13d
        mov     [rsp+40],eax
        cmp     eax,FS_SECTOR_SIZE
        je      .copy
        mov     rcx,r8
        lea     rdx,[fs_write_sector]
        mov     r8d,1
        call    blk_read
        test    eax,eax
        jnz     .io
.copy:
        lea     rdi,[fs_write_sector+rbp]
        mov     ecx,[rsp+40]
        test    r12,r12
        jz      .zero
        mov     rsi,r12
        rep     movsb
        mov     r12,rsi
        jmp     .write
.zero:
        xor     eax,eax
        rep     stosb
.write:
        mov     rcx,[rsp+32]
        call    fs_ext_write_sector
        test    eax,eax
        jnz     .out
        mov     eax,[rsp+40]
        add     r15,rax
        add     r14,rax
        sub     r13,rax
        jz      .done
        xor     ebp,ebp
        mov     r8,[rsp+32]
        inc     r8
        dec     rbx
        jnz     .sector
        jmp     .block
.done:
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        mov     rdx,r15
        add     rsp,16
        fs_leave
        ret

; RCX physical LBA. Invalidate cached sectors before publishing the write.
fs_ext_write_sector:
        sub     rsp,40
        mov     qword [fs_sec_valid],0
        mov     dword [fs_ext_dir_inode],0
        lea     rdx,[fs_write_sector]
        mov     r8d,1
        call    blk_write
        test    eax,eax
        jz      .out
        mov     byte [fs_write_failed],1
        mov     eax,FS_EIO
.out:
        add     rsp,40
        ret

; RCX new size. Publish size, timestamps and checksum in one inode sector.
fs_ext_publish_length:
        fs_enter
        mov     r12,rcx
        mov     [fs_ext_inode+4],ecx
        shr     rcx,32
        mov     [fs_ext_inode+108],ecx
        call    fs_ext_stamp_inode
        test    eax,eax
        jnz     .out
        mov     [fs_ext_size],r12
        movzx   r13d,word [fs_ent_buf+20]
        shl     r13d,16
        mov     r13w,[fs_ent_buf+26]
        mov     r14d,[fs_active_volume]
        lea     rdx,[fs_fd_table]
        call    .update_table
        lea     rbx,[app_task_slots]
        mov     r15d,APP_PROCESS_LIMIT
.tasks:
        cmp     rbx,[app_task_running]
        je      .next_task
        cmp     byte [rbx+task_status],APP_TASK_LIVE
        jne     .next_task
        lea     rdx,[rbx+task_fds]
        call    .update_table
.next_task:
        add     rbx,APP_TASK_SIZE
        dec     r15d
        jnz     .tasks
        xor     eax,eax
.out:
        fs_leave
        ret
.update_table:
        mov     ecx,FS_MAX_FDS
.fd:
        cmp     qword [rdx+FS_FD_IN_USE],0
        je      .next_fd
        cmp     qword [rdx+FS_FD_IS_DIR],FS_FD_DEVICE_DIRECTORY
        je      .next_fd
        cmp     [rdx+FS_FD_VOLUME],r14
        jne     .next_fd
        cmp     [rdx+FS_FD_CLUSTER],r13
        jne     .next_fd
        mov     [rdx+FS_FD_SIZE_OFF],r12
.next_fd:
        add     rdx,FS_FD_SIZE
        dec     ecx
        jnz     .fd
        ret

; RCX path, RDX metadata, R8D field mask. EXT exposes access and modification
; times through the native setter, matching the original filesystem API.
fs_ext_set_info:
        fs_enter
        mov     r12,rdx
        mov     r13d,r8d
        test    r13d,not (FILE_INFO_SET_ACCESSED or FILE_INFO_SET_MODIFIED)
        jnz     .unsupported
        cmp     dword [fs_ext_can_overwrite],0
        je      .denied
        call    fs_ext_resolve
        test    eax,eax
        jnz     .out
        test    dword [fs_ext_inode+32],EXT_INODE_IMMUTABLE
        jnz     .denied
        xor     r14d,r14d
        cmp     dword [fs_ext_inode_size],128
        jbe     .accessed
        movzx   r14d,word [fs_ext_inode+128]
.accessed:
        test    r13d,FILE_INFO_SET_ACCESSED
        jz      .modified
        movzx   ecx,word [r12+FILE_INFO_ACCESSED]
        shl     ecx,16
        call    fs_unpack_utc_seconds
        test    eax,eax
        jnz     .out
        mov     ecx,8
        mov     r8d,140
        call    fs_ext_store_timestamp
        test    eax,eax
        jnz     .out
.modified:
        test    r13d,FILE_INFO_SET_MODIFIED
        jz      .commit
        mov     ecx,[r12+FILE_INFO_MODIFIED]
        call    fs_unpack_utc_seconds
        test    eax,eax
        jnz     .out
        mov     ecx,16
        mov     r8d,136
        call    fs_ext_store_timestamp
        test    eax,eax
        jnz     .out
.commit:
        call    fs_ext_commit_inode_times
        test    eax,eax
        jnz     .out
        call    blk_can_flush
        test    eax,eax
        jz      .out
        call    blk_flush
        test    eax,eax
        jz      .out
        mov     byte [fs_write_failed],1
        mov     eax,FS_EIO
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.denied:
        mov     eax,FS_EPERM
.out:
        fs_leave
        ret

; RDX Unix seconds, ECX legacy offset, R8D extra offset, R14D extra_isize.
; The difference from the sign-extended low word supplies the epoch bits.
fs_ext_store_timestamp:
        movsxd  rax,edx
        mov     r9,rdx
        sub     r9,rax
        shr     r9,32
        lea     eax,[r8-124]           ; end of the extra field minus 128
        cmp     r14d,eax
        jb      .legacy
        lea     rax,[fs_ext_inode]
        mov     [rax+r8],r9d
        jmp     .store
.legacy:
        test    r9d,r9d
        jnz     .overflow
.store:
        lea     rax,[fs_ext_inode]
        mov     [rax+rcx],edx
        xor     eax,eax
        ret
.overflow:
        mov     eax,FS_EOVERFLOW
        ret

; The inode and its checksum seed were verified before any data was written.
fs_ext_stamp_inode:
        xor     edx,edx
        jmp     fs_ext_stamp_times
fs_ext_stamp_ctime:
        mov     edx,1
fs_ext_stamp_times:
        fs_enter
        mov     r14d,edx
        mov     r12d,128
        mov     eax,160
        cmp     dword [fs_ext_inode_size],128
        cmova   r12d,eax
        call    fs_ext_rtc_seconds
        test    rax,rax
        js      .checksum
        movsxd  rdx,eax
        mov     rcx,rax
        sub     rcx,rdx
        shr     rcx,32
        cmp     r12d,128
        jbe     .legacy
        cmp     word [fs_ext_inode+128],16
        jae     .extended
.legacy:
        test    ecx,ecx
        jnz     .checksum
.extended:
        mov     [fs_ext_inode+12],eax
        test    r14d,r14d
        jnz     .ctime_extra
        mov     [fs_ext_inode+8],eax
        mov     [fs_ext_inode+16],eax
.ctime_extra:
        cmp     r12d,128
        jbe     .checksum
        cmp     word [fs_ext_inode+128],8
        jb      .checksum
        mov     [fs_ext_inode+132],ecx
        test    r14d,r14d
        jnz     .checksum
        cmp     word [fs_ext_inode+128],12
        jb      .checksum
        mov     [fs_ext_inode+136],ecx
        cmp     word [fs_ext_inode+128],16
        jb      .checksum
        mov     [fs_ext_inode+140],ecx
.checksum:
        fs_leave
        jmp     fs_ext_commit_inode_times

; Publish the inode header and re-seal its checksum in the same sector.
fs_ext_commit_inode_times:
        fs_enter
        mov     r12d,128
        mov     eax,160
        cmp     dword [fs_ext_inode_size],128
        cmova   r12d,eax
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .sector
        call    fs_ext_inode_checksum
        mov     [fs_ext_inode+124],ax
        cmp     r12d,128
        jbe     .sector
        cmp     word [fs_ext_inode+128],4
        jb      .sector
        shr     eax,16
        mov     [fs_ext_inode+130],ax
.sector:
        mov     rbx,[fs_ext_inode_location]
        mov     r13,rbx
        and     r13d,FS_SECTOR_SIZE-1
        shr     rbx,FS_SECTOR_SHIFT
        add     rbx,[fs_ext_base]
        mov     rcx,rbx
        lea     rdx,[fs_write_sector]
        mov     r8d,1
        call    blk_read
        test    eax,eax
        jnz     .io
        lea     rdi,[fs_write_sector+r13]
        lea     rsi,[fs_ext_inode]
        mov     ecx,r12d
        rep     movsb
        mov     rcx,rbx
        call    fs_ext_write_sector
        jmp     .out
.io:
        mov     eax,FS_EIO
        jmp     .out
.out:
        fs_leave
        ret

; Return seconds since the Unix epoch or -1 if the RTC sample is unavailable.
fs_ext_rtc_seconds:
        fs_enter
        call    app_rtc_date
        test    eax,eax
        js      .missing
        mov     ebx,eax
        call    app_rtc_time
        test    eax,eax
        js      .missing
        mov     r12d,eax
        call    app_rtc_date
        cmp     eax,ebx
        jne     .missing
        mov     edi,ebx
        shr     edi,16
        cmp     edi,1970
        jb      .missing
        lea     ecx,[rdi-1]
        imul    r13d,ecx,365
        mov     eax,ecx
        shr     eax,2
        add     r13d,eax
        mov     eax,ecx
        xor     edx,edx
        mov     ecx,100
        div     ecx
        sub     r13d,eax
        shr     eax,2
        add     r13d,eax
        sub     r13d,719162            ; days through 1969-12-31
        movzx   eax,bl
        dec     eax
        add     r13d,eax
        movzx   esi,bh
.month:
        dec     esi
        jz      .time
        call    gregorian_month_days
        add     r13d,eax
        jmp     .month
.time:
        imul    rax,r13,86400
        mov     edx,r12d
        shr     edx,16
        imul    edx,3600
        add     rax,rdx
        mov     edx,r12d
        shr     edx,8
        and     edx,0xff
        imul    edx,60
        add     rax,rdx
        movzx   edx,r12b
        add     rax,rdx
        jmp     .out
.missing:
        mov     rax,-1
.out:
        fs_leave
        ret
