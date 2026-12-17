; Count a bounded range of the mounted FAT on demand. Committed writes
; to previously scanned clusters update the count in fs_fat_store.
FS_SPACE_SECTORS_PER_CALL = 64

; RCX = volume slot. RAX capacity, RDX free bytes and R8 allocation
; unit bytes, or a signed error. Capture the unit before restoring the
; previous mount, including for temporary and file-backed volumes.
fs_volume_space:
        fs_enter
        mov     r15d,[fs_active_volume]
        cmp     rcx,FS_VOLUME_SLOTS
        jae     .invalid
        mov     r12d,ecx
        imul    eax,ecx,FS_VOLUME_GEOMETRY
        cmp     qword [fs_volume_geometry+rax],0
        je      .missing
        mov     eax,ecx
        call    fs_select_volume
        cmp     qword [fs_ready],0
        je      .missing
        cmp     byte [fs_write_failed],0
        jne     .io
        cmp     dword [fs_ext_inodes],0
        jne     .ext
        cmp     dword [fs_xfs_version],0
        jne     .unsupported
        cmp     dword [fs_exfat_active],0
        jne     .exfat
        cmp     dword [fs_iso_blocks],0
        jne     .unsupported
        cmp     dword [fs_ntfs_active],0
        jne     .ntfs
        mov     rbx,[fs_space_cursor+r12*8]
        mov     r13,[fs_clusters]
        add     r13,2
        mov     r14d,FS_SPACE_SECTORS_PER_CALL
.sector:
        cmp     rbx,r13
        jae     .complete
        mov     rcx,rbx
        shr     rcx,7
        add     rcx,[fs_current_fat_lba]
        call    fs_fat_sector
        test    eax,eax
        jnz     .io
        lea     rsi,[fs_fat_window]
        mov     ecx,ebx
        and     ecx,127
        xor     eax,eax
.cluster:
        xor     edx,edx
        test    dword [rsi+rcx*4],FS_FAT32_MASK
        setz    dl
        add     eax,edx
        inc     ebx
        cmp     rbx,r13
        jae     .record
        inc     ecx
        cmp     ecx,128
        jb      .cluster
.record:
        add     [fs_space_free+r12*8],rax
        mov     [fs_space_cursor+r12*8],rbx
        dec     r14d
        jnz     .sector
        cmp     rbx,r13
        jae     .complete
        mov     rax,FS_EBUSY
        jmp     .unavailable
.complete:
        mov     rcx,[fs_spc]
        shl     rcx,FS_SECTOR_SHIFT
        mov     rdx,[fs_space_free+r12*8]
        imul    rdx,rcx
        lea     rax,[r13-2]
        imul    rax,rcx
        jmp     .out
.ext:
        call    fs_ext_volume_space
        jmp     .out
.exfat:
        mov     ecx,r12d
        call    fs_exfat_volume_space
        jmp     .out
.ntfs:
        mov     ecx,r12d
        call    fs_ntfs_volume_space
        jmp     .out
.invalid:
        mov     rax,FS_EINVAL
        jmp     .unavailable
.missing:
        mov     rax,FS_ENOENT
        jmp     .unavailable
.unsupported:
        mov     rax,FS_ENOTSUP
        jmp     .unavailable
.io:
        mov     rax,FS_EIO
.unavailable:
        xor     edx,edx
.out:
        xor     r14d,r14d
        test    rax,rax
        js      .restore
        mov     r14,[fs_spc]
        shl     r14,FS_SECTOR_SHIFT
.restore:
        cmp     r15d,[fs_active_volume]
        je      .leave
        test    r15d,r15d
        js      .leave
        mov     rbx,rax
        mov     eax,r15d
        call    fs_select_volume
        mov     rax,rbx
.leave:
        mov     r8,r14
        fs_leave
        ret

; The shared superblock buffer may contain metadata from another volume.
; Re-read the mounted volume so committed allocations are reflected immediately.
fs_ext_volume_space:
        sub     rsp,40
        mov     rcx,[fs_ext_base]
        mov     rdx,[fs_total]
        lea     r8,[blk_read]
        xor     r9d,r9d
        call    fs_ext_super
        test    eax,eax
        jz      .error
        mov     edx,[fs_ext_super_buf+0xc]
        test    dword [fs_ext_features],EXT_INCOMPAT_64BIT
        jz      .size
        mov     eax,[fs_ext_super_buf+0x158]
        shl     rax,32
        or      rdx,rax
.size:
        mov     rax,[fs_ext_blocks]
        cmp     rdx,rax
        ja      .error
        mov     ecx,[fs_ext_block_size]
        imul    rax,rcx
        imul    rdx,rcx
        jmp     .out
.error:
        mov     rax,FS_EIO
        xor     edx,edx
.out:
        add     rsp,40
        ret

; Count set bits in a buffer padded to a full qword. Ignore unused tail bits.
; RCX buffer, EDX valid bits, EAX allocated count.
fs_count_bitmap_used:
        mov     r8,rcx
        mov     ecx,edx
        and     ecx,63
        shr     edx,6
        xor     eax,eax
        test    edx,edx
        jz      .tail
.word:
        popcnt  r9,[r8]
        add     eax,r9d
        add     r8,8
        dec     edx
        jnz     .word
.tail:
        test    ecx,ecx
        jz      .out
        mov     r9,[r8]
        neg     ecx
        shl     r9,cl
        popcnt  r9,r9
        add     eax,r9d
.out:
        ret
