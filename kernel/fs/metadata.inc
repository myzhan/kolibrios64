include '../../user/common/file-info.inc'

; RCX is the local path, RDX receives a native file metadata record.
fs_get_file_info:
        fs_enter
        mov     rbx,rdx
        call    fs_resolve
        test    eax,eax
        jnz     .out
        cmp     dword [fs_ext_inodes],0
        je      .other_format
        call    fs_ext_inode_times
        jmp     .record
.other_format:
        cmp     dword [fs_xfs_version],0
        jne     .record
        cmp     dword [fs_exfat_active],0
        jne     .record
        cmp     dword [fs_ntfs_active],0
        jne     .record
        cmp     dword [fs_iso_blocks],0
        jne     .unsupported
        cmp     qword [fs_entry_lba],0
        je      .unsupported
.record:
        movzx   eax,byte [fs_ent_buf+11]
        mov     [rbx+FILE_INFO_ATTRIBUTES],eax
        mov     eax,[fs_ent_buf+14]
        mov     [rbx+FILE_INFO_CREATED],eax
        movzx   eax,word [fs_ent_buf+18]
        mov     [rbx+FILE_INFO_ACCESSED],eax
        mov     al,[fs_ent_buf+13]
        mov     [rbx+FILE_INFO_CREATE_FRACTION],al
        mov     byte [rbx+FILE_INFO_RESERVED],0
        mov     eax,[fs_ent_buf+22]
        mov     [rbx+FILE_INFO_MODIFIED],eax
        xor     eax,eax
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret

; RCX is the local path, RDX the record, R8D the selected fields.
fs_set_file_info:
        fs_enter
        mov     r12,rdx
        mov     r13d,r8d
        test    r13d,r13d
        jz      .invalid
        test    r13d,not FILE_INFO_SET_ALL
        jnz     .invalid
        cmp     byte [r12+FILE_INFO_RESERVED],0
        jne     .invalid
        test    r13d,FILE_INFO_SET_ATTRIBUTES
        jz      .validate_created
        test    dword [r12+FILE_INFO_ATTRIBUTES],not (FILE_INFO_EDITABLE or FILE_INFO_DIRECTORY)
        jnz     .invalid
.validate_created:
        test    r13d,FILE_INFO_SET_CREATED
        jz      .lookup
        cmp     byte [r12+FILE_INFO_CREATE_FRACTION],199
        ja      .invalid
.lookup:
        cmp     dword [fs_ntfs_active],0
        je      .other_format
        call    fs_ntfs_set_info
        jmp     .out
.other_format:
        cmp     dword [fs_ext_inodes],0
        je      .exfat
        call    fs_ext_set_info
        jmp     .out
.exfat:
        cmp     dword [fs_exfat_active],0
        je      .fat_lookup
        call    fs_exfat_set_info
        jmp     .out
.fat_lookup:
        call    fs_write_find
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_VOLUME_ID
        jnz     .invalid
        ; Metadata can clear read-only. Open descriptors and mounted images
        ; still pin the entry and any aliases to its data chain.
        call    fs_tree_root_cluster
        mov     rax,[fs_entry_lba]
        mov     rcx,[fs_entry_offset]
        mov     r10d,[fs_active_volume]
        xor     r8d,r8d
        call    fs_check_entry_access
        test    eax,eax
        jnz     .out
        lea     rdi,[fs_write_entry]
        lea     rsi,[fs_ent_buf]
        mov     ecx,FS_ENTRY_SIZE/8
        rep movsq
        test    r13d,FILE_INFO_SET_ATTRIBUTES
        jz      .created
        mov     al,[r12+FILE_INFO_ATTRIBUTES]
        and     al,FILE_INFO_EDITABLE
        and     byte [fs_write_entry+11],not FILE_INFO_EDITABLE
        or      [fs_write_entry+11],al
.created:
        test    r13d,FILE_INFO_SET_CREATED
        jz      .accessed
        mov     eax,[r12+FILE_INFO_CREATED]
        mov     [fs_write_entry+14],eax
        mov     al,[r12+FILE_INFO_CREATE_FRACTION]
        mov     [fs_write_entry+13],al
.accessed:
        test    r13d,FILE_INFO_SET_ACCESSED
        jz      .modified
        mov     ax,[r12+FILE_INFO_ACCESSED]
        mov     [fs_write_entry+18],ax
.modified:
        test    r13d,FILE_INFO_SET_MODIFIED
        jz      .commit
        mov     eax,[r12+FILE_INFO_MODIFIED]
        mov     [fs_write_entry+22],eax
.commit:
        call    fs_publish_short_entry
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
.out:
        fs_leave
        ret

; ECX native packed UTC date/time. Return Unix seconds in RDX.
; A zero date is the ABI's unspecified timestamp.
fs_unpack_utc_seconds:
        fs_enter
        mov     ebx,ecx
        xor     edx,edx
        test    ebx,ebx
        jz      .ok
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
        mov     r13d,3652              ; days from 1970 to 1980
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
        lea     rdx,[r13+rbx*2]
.ok:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
.out:
        fs_leave
        ret
