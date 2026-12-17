; Allocate initialized user records from the unnamed $MFT::$BITMAP.
NTFS_MFT_USER_START = 24

; RDX = bitmap attribute, R8 = count of initialized FILE slots.
fs_ntfs_mft_bitmap:
        fs_enter
        xor     ecx,ecx
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        lea     rcx,[fs_ntfs_record]
        mov     edx,NTFS_BITMAP
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .unsupported
        mov     rbx,rdx
        cmp     word [rbx+12],0
        jne     .unsupported
        mov     rcx,rbx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jnz     .length
        cmp     [rbx+56],rdx
        jne     .unsupported
.length:
        mov     r12,rdx
        mov     rax,[fs_ntfs_mft_init]
        xor     edx,edx
        mov     ecx,[fs_ntfs_record_bytes]
        div     rcx
        test    rdx,rdx
        jnz     .invalid
        mov     r8,rax
        add     rax,7
        shr     rax,3
        cmp     r12,rax
        jb      .invalid
        mov     rdx,rbx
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

; RDX = selected reference. Validate the bitmap and the free record
; before marking the volume dirty. Never allocate the reserved MFT slots.
fs_ntfs_find_free_mft:
        xor     ecx,ecx
        xor     edx,edx
; RCX may identify a free slot already staged for a new child.
; RDX may advance the first eligible slot, excluding earlier staged records.
fs_ntfs_find_free_mft_after:
        fs_enter
        sub     rsp,16
        cmp     rdx,NTFS_MFT_USER_START
        jae     .first
        mov     edx,NTFS_MFT_USER_START
.first:
        mov     [rsp+40],rdx
        shl     rcx,16
        shr     rcx,16
        mov     [rsp+32],rcx
        call    fs_ntfs_mft_bitmap
        test    eax,eax
        jnz     .out
        mov     r12,rdx
        mov     r13,r8
        xor     ebx,ebx
        mov     r14,[rsp+40]
        and     r14,-8
.window:
        cmp     r14,r13
        jae     .full
        mov     r9,r14
        shr     r9,3
        lea     r8,[r13+7]
        shr     r8,3
        sub     r8,r9
        mov     eax,NTFS_BITMAP_WINDOW
        cmp     r8,rax
        cmova   r8,rax
        lea     r15,[r14+r8*8]
        cmp     r15,r13
        cmova   r15,r13
        mov     rcx,r12
        lea     rdx,[fs_ntfs_bitmap_window]
        xor     r10d,r10d
        call    fs_ntfs_attr_read_listed
        test    eax,eax
        jnz     .out
        lea     rsi,[fs_ntfs_bitmap_window]
.byte:
        movzx   eax,byte [rsi]
        xor     eax,0xff
        jz      .next_byte
        mov     rcx,[rsp+40]
        sub     rcx,r14
        jbe     .exclude_child
        mov     edx,-1
        shl     edx,cl
        and     eax,edx
        jz      .next_byte
.exclude_child:
        mov     rdx,[rsp+32]
        sub     rdx,r14
        cmp     rdx,8
        jae     .found
        btr     eax,edx
        test    eax,eax
        jnz     .found
.next_byte:
        inc     rsi
        add     r14,8
        cmp     r14,r15
        jb      .byte
        jmp     .window
.found:
        bsf     eax,eax
        add     r14,rax
        cmp     r14,r15
        jae     .full
        mov     r8d,[fs_ntfs_record_bytes]
        mov     rcx,r14
        imul    rcx,r8
        lea     rdx,[fs_ntfs_data_first]
        call    fs_ntfs_mft_read
        test    eax,eax
        jnz     .out
        lea     rsi,[fs_ntfs_data_first]
        cmp     dword [rsi],'FILE'
        je      .old
        mov     rdi,rsi
        mov     ecx,[fs_ntfs_record_bytes]
        shr     ecx,3
        xor     eax,eax
        repe    scasq
        jne     .invalid
        jmp     .sequence
.old:
        mov     rcx,rsi
        mov     edx,[fs_ntfs_record_bytes]
        call    fs_ntfs_fixup
        test    eax,eax
        jnz     .out
        test    word [rsi+22],1
        jnz     .invalid
        mov     bx,[rsi+16]
.sequence:
        inc     bx
        jnz     .reference
        inc     bx
.reference:
        movzx   edx,bx
        shl     rdx,48
        or      rdx,r14
        xor     eax,eax
        jmp     .out
.full:
        mov     eax,FS_ENOMEM
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,16
        fs_leave
        ret

; RCX record reference. Set a free slot's allocation bit after both
; volume dirty markers are durable. The caller flushes before publishing.
fs_ntfs_reserve_mft:
        xor     edx,edx
        jmp     fs_ntfs_change_mft_bitmap

fs_ntfs_release_mft:
        mov     edx,1
        jmp     fs_ntfs_change_mft_bitmap

fs_ntfs_check_mft_allocated:
        mov     edx,2
fs_ntfs_change_mft_bitmap:
        fs_enter
        mov     r15d,edx
        mov     r12,rcx
        shl     r12,16
        shr     r12,16
        call    fs_ntfs_mft_bitmap
        test    eax,eax
        jnz     .out
        cmp     r12,r8
        jae     .invalid
        cmp     r12,NTFS_MFT_USER_START
        jb      .invalid
        mov     rbx,rdx
        mov     r13,r12
        shr     r13,3
        and     r12d,7
        mov     rcx,rbx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jz      .mapped
        movzx   eax,byte [r8+r13]
        call    .change_bit
        test    edx,edx
        jnz     .result
        mov     [r8+r13],al
        xor     ecx,ecx
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_commit_record
        test    eax,eax
        jnz     .out
        mov     rcx,[fs_ntfs_mirror_offset]
        lea     rdx,[fs_ntfs_record]
        mov     r8d,[fs_ntfs_record_bytes]
        call    fs_ntfs_bytes_write
        jmp     .out
.mapped:
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     edx,1
        shl     edx,cl
        dec     edx
        and     edx,r13d
        mov     r14d,edx
        mov     rdx,r13
        shr     rdx,cl
        mov     rcx,rbx
        call    fs_ntfs_map_run
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .invalid
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        shl     rdx,cl
        add     r14,rdx
        mov     rcx,r14
        lea     rdx,[fs_ntfs_bitmap_window]
        mov     r8d,1
        call    fs_ntfs_bytes_read
        test    eax,eax
        jnz     .out
        movzx   eax,byte [fs_ntfs_bitmap_window]
        call    .change_bit
        test    edx,edx
        jnz     .result
        mov     [fs_ntfs_bitmap_window],al
        mov     rcx,r14
        lea     rdx,[fs_ntfs_bitmap_window]
        mov     r8d,1
        call    fs_ntfs_bytes_write
        jmp     .out
.result:
        mov     eax,edx
        cmp     edx,1
        jne     .out
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; Preserve the byte in EAX. EDX is zero to store it, 1 for a successful
; preflight, or FS_EIO if the existing allocation is inconsistent.
.change_bit:
        mov     edx,FS_EIO
        test    r15d,r15d
        jnz     .allocated
        bts     eax,r12d
        jc      .bit_out
        xor     edx,edx
        ret
.allocated:
        btr     eax,r12d
        jnc     .bit_out
        mov     edx,r15d
        sub     edx,1
.bit_out:
        ret
