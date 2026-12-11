NTFS_UNIX_EPOCH = 11644473600
NTFS_FAT_EPOCH_DAYS = 138426
NTFS_TICKS_PER_SECOND = 10000000
NTFS_TICKS_PER_CENTISECOND = 100000

; RCX path, EDX packed FAT timestamp. Existing entries are touched in
; place. A missing pathname goes through the ordinary creation path.
fs_ntfs_touch:
        fs_enter
        mov     r12,rcx
        mov     ecx,edx
        xor     edx,edx
        call    fs_ntfs_unpack_filetime
        test    eax,eax
        jnz     .out
        mov     rbx,rdx
        mov     rcx,r12
        call    fs_ntfs_touch_existing
        cmp     eax,FS_ENOENT
        jne     .out
        mov     rcx,r12
        xor     edx,edx
        mov     r8,rbx
        call    fs_ntfs_create_node
.out:
        fs_leave
        ret

; Timestamp-only write-at. Unlike touch, it requires an existing file.
fs_ntfs_touch_current:
        fs_enter
        mov     rbx,rcx
        call    fs_ntfs_current_filetime
        test    rax,rax
        jz      .clock
        mov     rdx,rax
        mov     rcx,rbx
        call    fs_ntfs_touch_existing
        jmp     .out
.clock:
        mov     eax,FS_ENOTREADY
.out:
        fs_leave
        ret

; RCX path, RDX FILETIME for both write/access timestamps.
fs_ntfs_touch_existing:
        mov     r8d,FILE_INFO_SET_ACCESSED or FILE_INFO_SET_MODIFIED
        mov     r9d,1
        jmp     fs_ntfs_edit_info

; RCX path, RDX native metadata, R8D field mask. The generic ABI has
; validated the metadata structure and editable attribute bits.
fs_ntfs_set_info:
        xor     r9d,r9d
fs_ntfs_edit_info:
        fs_enter
        mov     r12,rdx
        mov     r13d,r8d
        mov     ebx,r9d
        cmp     qword [fs_ntfs_writable],0
        je      .denied
        cmp     byte [fs_write_failed],0
        jne     .invalid
        call    fs_stream_resolve
        test    eax,eax
        jnz     .out
        cmp     byte [fs_ntfs_mft_mirror_used],0
        jne     .denied
        test    ebx,ebx
        jz      .reference
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY or FS_ATTR_READ_ONLY
        jnz     .denied
.reference:
        mov     r14,[fs_stream_object_id]
        mov     rax,r14
        shl     rax,16
        cmp     rax,NTFS_FIRST_USER shl 16
        jb      .denied
        mov     rax,-1
        xor     ecx,ecx
        xor     r8d,r8d               ; file information can clear read-only
        mov     r9,r14
        mov     r10d,[fs_active_volume]
        call    fs_check_entry_access
        test    eax,eax
        jnz     .out
        mov     rcx,r14
        lea     rdx,[fs_ntfs_resize_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        mov     edx,NTFS_STANDARD_INFO
        lea     rcx,[fs_ntfs_resize_record]
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .unsupported
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        cmp     rdx,36
        jb      .invalid
        test    r8,r8
        jz      .invalid
        mov     r15,r8
        test    ebx,ebx
        jz      .attributes
        mov     [r15+8],r12
        mov     [r15+24],r12
        jmp     .stage
.attributes:
        test    r13d,FILE_INFO_SET_ATTRIBUTES
        jz      .created
        mov     al,[r12+FILE_INFO_ATTRIBUTES]
        and     al,FILE_INFO_EDITABLE
        and     byte [r15+32],not FILE_INFO_EDITABLE
        or      [r15+32],al
.created:
        test    r13d,FILE_INFO_SET_CREATED
        jz      .accessed
        mov     ecx,[r12+FILE_INFO_CREATED]
        movzx   edx,byte [r12+FILE_INFO_CREATE_FRACTION]
        call    fs_ntfs_unpack_filetime
        test    eax,eax
        jnz     .out
        mov     [r15],rdx
.accessed:
        test    r13d,FILE_INFO_SET_ACCESSED
        jz      .modified
        movzx   ecx,word [r12+FILE_INFO_ACCESSED]
        shl     ecx,16
        xor     edx,edx
        call    fs_ntfs_unpack_filetime
        test    eax,eax
        jnz     .out
        mov     [r15+24],rdx
.modified:
        test    r13d,FILE_INFO_SET_MODIFIED
        jz      .stage
        mov     ecx,[r12+FILE_INFO_MODIFIED]
        xor     edx,edx
        call    fs_ntfs_unpack_filetime
        test    eax,eax
        jnz     .out
        mov     [r15+8],rdx
.stage:
        call    fs_ntfs_current_filetime
        test    rax,rax
        jz      .names
        mov     [r15+16],rax
.names:
        mov     rcx,r14
        mov     edx,r13d
        mov     r8,r15
        lea     r9,[fs_ntfs_stage_info_index]
        call    fs_ntfs_walk_name_keys
        test    eax,eax
        jnz     .out
        mov     ecx,1
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .out
        mov     rcx,r14
        lea     rdx,[fs_ntfs_resize_record]
        call    fs_ntfs_commit_record
        test    eax,eax
        jnz     .failed
        call    blk_flush
        test    eax,eax
        jnz     .failed
        call    fs_ntfs_commit_resize_indexes
        test    eax,eax
        jnz     .failed
        call    blk_flush
        test    eax,eax
        jnz     .failed
        xor     ecx,ecx
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .failed
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.failed:
        mov     byte [fs_write_failed],1
.invalid:
        mov     eax,FS_EIO
.out:
        mov     [rsp+32],eax
        call    fs_ntfs_discard_resize_indexes
        mov     eax,[rsp+32]
        fs_leave
        ret

; RCX FILE_NAME value, RDX new STANDARD_INFORMATION, R8D field mask.
; The directory role and other NTFS-specific bits in each name stay intact.
fs_ntfs_copy_name_info:
        mov     rax,[rdx+16]
        mov     [rcx+24],rax
        test    r8d,FILE_INFO_SET_ATTRIBUTES
        jz      .created
        mov     al,[rdx+32]
        and     al,FILE_INFO_EDITABLE
        and     byte [rcx+56],not FILE_INFO_EDITABLE
        or      [rcx+56],al
.created:
        test    r8d,FILE_INFO_SET_CREATED
        jz      .modified
        mov     rax,[rdx]
        mov     [rcx+8],rax
.modified:
        test    r8d,FILE_INFO_SET_MODIFIED
        jz      .accessed
        mov     rax,[rdx+8]
        mov     [rcx+16],rax
.accessed:
        test    r8d,FILE_INFO_SET_ACCESSED
        jz      .out
        mov     rax,[rdx+24]
        mov     [rcx+32],rax
.out:
        ret

; ECX packed FAT date/time, EDX centiseconds within the two-second tick.
; RDX returns FILETIME, or zero for an unspecified date.
fs_ntfs_unpack_filetime:
        fs_enter
        mov     ebx,ecx
        mov     ebp,edx
        test    ebx,ebx
        jnz     .date
        test    ebp,ebp
        jnz     .invalid
        xor     edx,edx
        jmp     .ok
.date:
        mov     r12d,ebx
        shr     r12d,25
        add     r12d,1980
        mov     r15d,ebx
        shr     r15d,21
        and     r15d,15
        lea     eax,[r15-1]
        cmp     eax,11
        ja      .invalid
        mov     r14d,ebx
        shr     r14d,16
        and     r14d,31
        jz      .invalid
        mov     edi,r12d
        mov     esi,r15d
        call    gregorian_month_days
        cmp     r14d,eax
        ja      .invalid
        mov     r13d,NTFS_FAT_EPOCH_DAYS
        mov     edi,1980
        mov     esi,2
.year:
        cmp     edi,r12d
        je      .months
        call    gregorian_month_days
        lea     r13d,[r13+rax+337]
        inc     edi
        jmp     .year
.months:
        mov     esi,1
.month:
        cmp     esi,r15d
        je      .day
        call    gregorian_month_days
        add     r13d,eax
        inc     esi
        jmp     .month
.day:
        lea     r13d,[r13+r14-1]
        imul    r13,r13,86400
        movzx   eax,bx
        shr     eax,11
        cmp     eax,23
        ja      .invalid
        imul    eax,3600
        add     r13,rax
        mov     eax,ebx
        shr     eax,5
        and     eax,63
        cmp     eax,59
        ja      .invalid
        imul    eax,60
        add     r13,rax
        and     ebx,31
        cmp     ebx,29
        ja      .invalid
        lea     rax,[r13+rbx*2]
        imul    rax,NTFS_TICKS_PER_SECOND
        imul    edx,ebp,NTFS_TICKS_PER_CENTISECOND
        add     rdx,rax
.ok:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
.out:
        fs_leave
        ret

; RAX current UTC FILETIME, zero if there is no usable RTC sample.
fs_ntfs_current_filetime:
        sub     rsp,40
        call    fs_ext_rtc_seconds
        add     rsp,40
        test    rax,rax
        js      .unknown
        mov     rdx,NTFS_UNIX_EPOCH
        add     rax,rdx
        imul    rax,NTFS_TICKS_PER_SECOND
        ret
.unknown:
        xor     eax,eax
        ret
