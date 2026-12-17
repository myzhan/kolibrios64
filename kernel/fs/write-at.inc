; Original 70.2. Reuse an existing FAT32 chain even when no free clusters
; remain. A new file must exist even if none of its payload fits on disk.
; RCX = local path, RDX = validated buffer, R8 = length (32 bits).
fs_rewrite_file:
        fs_enter
        mov     rsi,rdx
        mov     r12,r8
        xor     r13d,r13d
        cmp     dword [fs_ext_inodes],0
        jne     .other
        cmp     dword [fs_ntfs_active],0
        jne     .other
        mov     r15,rcx
        xor     ebx,ebx                 ; offset zero
        mov     dword [rsp+32],0
        call    fs_prepare_existing_file
        cmp     eax,FS_ENOENT
        jne     .existing
        mov     rcx,r15
        xor     edx,edx
        xor     r8d,r8d
        mov     r9d,1                   ; create only
        call    fs_write_file
        test    eax,eax
        jnz     fs_write_at.out
        test    r12,r12
        jz      fs_write_at.out
        mov     rcx,r15
        call    fs_prepare_existing_file
.existing:
        test    eax,eax
        jnz     fs_write_at.out
        mov     r9d,r12d
        call    fs_resize_prepared
        jmp     fs_write_at.after_resize
.other:
        xor     r9d,r9d
        call    fs_write_file
        test    eax,eax
        cmovz   r13,r12
        jmp     fs_write_at.out

; RCX = path, RDX = readable buffer, R8 = count, R9 = offset.
; EAX is the status and RDX is the count written to disk.
fs_write_at:
        cmp     dword [fs_ext_inodes],0
        jne     fs_ext_write_at
        cmp     dword [fs_ntfs_active],0
        jne     fs_ntfs_write_at
        fs_enter
        mov     rsi,rdx
        mov     r12,r8
        mov     rbx,r9
        xor     r13d,r13d
        mov     dword [rsp+32],0       ; deferred error from growing the file
        call    fs_prepare_existing_file
        test    eax,eax
        jnz     .out
        test    r12,r12
        jz      .stamp
        lea     r9,[rbx+r12]
        cmp     r9,r8
        jbe     .locate
        call    fs_resize_prepared
.after_resize:
        test    eax,eax
        jnz     .growth_error
        test    r12,r12
        jz      .stamp
        jmp     .locate
.growth_error:
        cmp     eax,FS_ENOMEM
        jne     .out
        mov     [rsp+32],eax
        mov     eax,[fs_write_entry+28]
        sub     rax,rbx
        jbe     .status                ; the first byte could not be reached
        mov     r12,rax

.locate:
        movzx   r14d,word [fs_write_entry+20]
        shl     r14d,16
        mov     r14w,[fs_write_entry+26]
        and     r14d,FS_FAT32_MASK
        mov     r8,[fs_spc]
        shl     r8,FS_SECTOR_SHIFT
.skip_cluster:
        cmp     rbx,r8
        jb      .cluster
        mov     rcx,r14
        call    fs_fat_entry
        test    eax,eax
        jnz     .out
        mov     r14d,edx
        sub     rbx,r8
        jmp     .skip_cluster
.cluster:
        mov     rcx,r14
        call    fs_cluster_lba
        mov     r15,rax
        mov     rax,rbx
        shr     rax,FS_SECTOR_SHIFT
        add     r15,rax
        mov     rbp,[fs_spc]
        sub     rbp,rax
        and     ebx,FS_SECTOR_SIZE-1
.sector:
        mov     eax,FS_SECTOR_SIZE
        sub     eax,ebx
        cmp     rax,r12
        cmova   eax,r12d
        mov     [rsp+36],eax
        cmp     eax,FS_SECTOR_SIZE
        je      .copy
        mov     rcx,r15
        lea     rdx,[fs_write_sector]
        mov     r8d,1
        call    blk_read
        test    eax,eax
        jnz     .out
.copy:
        lea     rdi,[fs_write_sector+rbx]
        mov     ecx,[rsp+36]
        cld
        rep     movsb
        mov     qword [fs_sec_valid],0
        mov     rcx,r15
        lea     rdx,[fs_write_sector]
        mov     r8d,1
        call    blk_write
        test    eax,eax
        jnz     .out
        mov     eax,[rsp+36]
        add     r13,rax
        sub     r12,rax
        jz      .stamp
        xor     ebx,ebx
        inc     r15
        dec     rbp
        jnz     .sector
        mov     rcx,r14
        call    fs_fat_entry
        test    eax,eax
        jnz     .out
        mov     r14d,edx
        jmp     .cluster

.stamp:
        ; Read the date around the time sample so midnight cannot mix
        ; yesterday's date with today's time. An unavailable clock
        ; leaves valid existing FAT timestamps in place.
        call    app_rtc_date
        test    eax,eax
        js      .status
        mov     ebx,eax
        call    app_rtc_time
        test    eax,eax
        js      .status
        mov     ebp,eax
        call    app_rtc_date
        cmp     eax,ebx
        jne     .status
        movzx   ecx,al
        movzx   edx,ah
        shl     edx,5
        or      ecx,edx
        shr     eax,16
        sub     eax,1980
        cmp     eax,127
        ja      .status
        shl     eax,9
        or      eax,ecx
        mov     [fs_write_entry+18],ax
        mov     [fs_write_entry+24],ax
        mov     eax,ebp
        movzx   ecx,al
        shr     ecx,1
        movzx   edx,ah
        shl     edx,5
        or      ecx,edx
        shr     eax,16
        shl     eax,11
        or      eax,ecx
        mov     [fs_write_entry+22],ax
        call    fs_publish_short_entry
        test    eax,eax
        jnz     .out
.status:
        mov     eax,[rsp+32]
.out:
        mov     rdx,r13
        fs_leave
        ret
