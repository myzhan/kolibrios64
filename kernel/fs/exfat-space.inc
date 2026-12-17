; EAX = volume slot. Reset the scan before any operation that frees clusters.
fs_exfat_space_reset:
        mov     qword [fs_space_cursor+rax*8],0
        mov     qword [fs_space_free+rax*8],0
        ret

; Resume a bounded allocation bitmap scan. Save its last cluster as well
; as the bit cursor so that fragmented bitmaps can be traversed in order.
fs_exfat_volume_space:
        fs_enter
        mov     r12d,ecx
        mov     r13,[fs_space_cursor+r12*8]
        cmp     r13,[fs_clusters]
        jae     .complete
        mov     r15d,[fs_exfat_scan_cluster+r12*4]
        mov     ebp,[fs_exfat_scan_ahead+r12*4]
        test    r13,r13
        jnz     .start
        call    fs_exfat_find_bitmap
        test    eax,eax
        jnz     .error
        mov     r15d,[fs_exfat_bitmap]
        mov     ebp,r15d
.start:
        mov     r14d,FS_SPACE_SECTORS_PER_CALL
.sector:
        mov     rbx,r13
        shr     rbx,FS_SECTOR_SHIFT+3
        mov     rax,[fs_spc]
        dec     rax
        and     rbx,rax
        jnz     .read
        test    r13,r13
        jz      .read
        mov     ecx,r15d
        call    fs_exfat_fat_link
        test    eax,eax
        jnz     .error
        mov     r15d,edx
        ; Advance a second cursor twice as fast to detect cycles.
        test    ebp,ebp
        jz      .read
        mov     ecx,ebp
        call    fs_exfat_fat_link
        test    eax,eax
        jnz     .error
        cmp     edx,-1
        je      .end_ahead
        mov     ecx,edx
        call    fs_exfat_fat_link
        test    eax,eax
        jnz     .error
        cmp     edx,-1
        je      .end_ahead
        cmp     edx,r15d
        je      .error
        mov     ebp,edx
        jmp     .read
.end_ahead:
        xor     ebp,ebp
.read:
        lea     rcx,[r15-2]
        cmp     rcx,[fs_clusters]
        jae     .error
        imul    rcx,[fs_spc]
        add     rcx,[fs_data_lba]
        add     rcx,rbx
        call    fs_sec_read
        test    eax,eax
        jnz     .error
        mov     rbx,[fs_clusters]
        sub     rbx,r13
        mov     eax,FS_SECTOR_SIZE*8
        cmp     rbx,rax
        cmova   rbx,rax
        lea     rcx,[fs_sec_cache]
        mov     edx,ebx
        call    fs_count_bitmap_used
        add     r13,rbx
        sub     rbx,rax
        add     [fs_space_free+r12*8],rbx
        cmp     r13,[fs_clusters]
        jae     .finish
        dec     r14d
        jnz     .sector
        mov     [fs_space_cursor+r12*8],r13
        mov     [fs_exfat_scan_cluster+r12*4],r15d
        mov     [fs_exfat_scan_ahead+r12*4],ebp
        mov     rax,FS_EBUSY
        jmp     .unavailable
.finish:
        mov     [fs_space_cursor+r12*8],r13
.complete:
        mov     rcx,[fs_spc]
        shl     rcx,FS_SECTOR_SHIFT
        mov     rax,[fs_clusters]
        imul    rax,rcx
        mov     rdx,[fs_space_free+r12*8]
        imul    rdx,rcx
        jmp     .out
.error:
        mov     eax,r12d
        call    fs_exfat_space_reset
        mov     rax,FS_EIO
.unavailable:
        xor     edx,edx
.out:
        fs_leave
        ret
