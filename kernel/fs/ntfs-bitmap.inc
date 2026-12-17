; Volume allocation is recorded by the unnamed data stream of MFT record 6.
NTFS_VOLUME_BITMAP = 6
NTFS_BITMAP_WINDOW = 4096
NTFS_BITMAP_RELEASE = 1
NTFS_BITMAP_CHECK = 2

; RCX = byte offset, RDX = output, R8 = length. Read only fully initialized,
; mapped bitmap bytes. Attribute-list scratch belongs to this operation.
fs_ntfs_bitmap_read:
        xor     r9d,r9d
fs_ntfs_bitmap_transfer:
        fs_enter
        sub     rsp,16
        mov     [rsp+32],r9d
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        mov     ecx,NTFS_VOLUME_BITMAP
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        mov     ecx,NTFS_VOLUME_BITMAP
        mov     r8d,1
        call    fs_ntfs_file_data
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rbx,rdx
        cmp     word [rbx+12],0
        jne     .invalid
        mov     rcx,rbx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        lea     rax,[r12+r14]
        cmp     rax,r12
        jb      .invalid
        cmp     rax,rdx
        ja      .invalid
        mov     rcx,[fs_clusters]
        add     rcx,7
        shr     rcx,3
        cmp     rdx,rcx
        jb      .invalid
        test    r8,r8
        jnz     .resident
        cmp     [rbx+56],rdx
        jne     .invalid
        xor     ebp,ebp
        cmp     dword [fs_ntfs_list_bytes],0
        mov     eax,NTFS_DATA
        cmovne  ebp,eax
.run:
        test    r14,r14
        jz      .done
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     rdx,r12
        shr     rdx,cl
        mov     rcx,rbx
        mov     r10d,ebp
        call    fs_ntfs_attr_map
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .invalid
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        shl     rdx,cl
        shl     r8,cl
        mov     eax,1
        shl     eax,cl
        dec     eax
        and     eax,r12d
        lea     rcx,[rdx+rax]
        sub     r8,rax
        cmp     r8,r14
        cmova   r8,r14
        mov     r15,r8
        mov     rdx,r13
        lea     rax,[fs_ntfs_bytes_read]
        lea     r9,[fs_ntfs_bytes_write]
        cmp     dword [rsp+32],0
        cmovne  rax,r9
        call    rax
        test    eax,eax
        jnz     .out
        add     r12,r15
        add     r13,r15
        sub     r14,r15
        jmp     .run
.resident:
        cmp     dword [rsp+32],0
        jne     .unsupported
        lea     rsi,[r8+r12]
        mov     rdi,r13
        mov     rcx,r14
        rep     movsb
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        add     rsp,16
        fs_leave
        ret

; RCX = start of search, RDX = maximum run length. Return the first free
; run in RDX and its length in R8, bounded by the requested maximum.
fs_ntfs_bitmap_find:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        xor     r14d,r14d
.window:
        cmp     r12,[fs_clusters]
        jae     .complete
        mov     rcx,r12
        and     rcx,-8
        mov     r15,[fs_clusters]
        sub     r15,rcx
        mov     eax,NTFS_BITMAP_WINDOW*8
        cmp     r15,rax
        cmova   r15,rax
        add     r15,rcx
        mov     r8,r15
        sub     r8,rcx
        add     r8,7
        shr     r8,3
        shr     rcx,3
        lea     rdx,[fs_ntfs_bitmap_window]
        call    fs_ntfs_bitmap_read
        test    eax,eax
        jnz     .out
        mov     rbx,r12
        and     ebx,7
        lea     rsi,[fs_ntfs_bitmap_window]
.bit:
        mov     rax,rbx
        shr     rax,3
        movzx   eax,byte [rsi+rax]
        mov     ecx,ebx
        and     ecx,7
        bt      eax,ecx
        jc      .occupied
        inc     r14
        cmp     r14,r13
        je      .last
.advance:
        inc     r12
        inc     rbx
        cmp     r12,r15
        jb      .bit
        jmp     .window
.occupied:
        test    r14,r14
        jz      .advance
        jmp     .complete
.last:
        inc     r12
.complete:
        test    r14,r14
        jz      .no_space
        mov     rdx,r12
        sub     rdx,r14
        mov     r8,r14
        xor     eax,eax
        jmp     .out
.no_space:
        mov     eax,FS_ENOMEM
.out:
        fs_leave
        ret

; RCX = required clusters, RDX = preceding LCN. Plan free physical runs
; without modifying the bitmap. RDX returns encoded bytes including the
; terminator in fs_ntfs_resize_pairs.
fs_ntfs_plan_free_runs:
        mov     r8d,1                ; never allocate the boot cluster
        lea     r9,[fs_ntfs_resize_pairs]
; R8 = first eligible cluster, R9 = cursor inside the shared pairs buffer.
; Return RDX = encoded bytes and R8 = first cluster after the reservation.
fs_ntfs_plan_free_runs_at:
        fs_enter
        mov     [rsp+32],r9
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        mov     rdi,r9
.find:
        mov     rcx,r14
        mov     rdx,r12
        call    fs_ntfs_bitmap_find
        test    eax,eax
        jnz     .out
        sub     r12,r8
        lea     r14,[rdx+r8]
        mov     rcx,rdi
        mov     rax,rdx
        sub     rax,r13
        mov     r13,rdx
        mov     rdx,r8
        mov     r8,rax
        call    fs_ntfs_encode_pair
        test    eax,eax
        jnz     .out
        mov     rdi,rcx
        test    r12,r12
        jnz     .find
        mov     byte [rdi],0
        lea     rdx,[rdi+1]
        sub     rdx,[rsp+32]
        mov     r8,r14
        xor     eax,eax
.out:
        fs_leave
        ret

; RCX = first cluster, RDX = run length, R8D = release and check flags.
; Writing requires an active dirty-volume operation. Checking validates
; the expected bit values without writing or resetting accounting.
fs_ntfs_bitmap_update:
        fs_enter
        sub     rsp,16
        mov     [rsp+32],r8d
        mov     r12,rcx
        mov     r13,rdx
        test    r12,r12                ; never modify the boot cluster
        jz      .invalid
        add     r13,r12
        jc      .invalid
        cmp     r13,[fs_clusters]
        ja      .invalid
.window:
        cmp     r12,r13
        jae     .done
        mov     r14,r12
        and     r14,-8
        lea     r15,[r14+NTFS_BITMAP_WINDOW*8]
        cmp     r15,r13
        cmova   r15,r13
        mov     rbp,r15
        sub     rbp,r14
        add     rbp,7
        shr     rbp,3
        shr     r14,3
        mov     rcx,r14
        lea     rdx,[fs_ntfs_bitmap_window]
        mov     r8,rbp
        call    fs_ntfs_bitmap_read
        test    eax,eax
        jnz     .out
        mov     rbx,r12
        and     ebx,7
        lea     rdi,[fs_ntfs_bitmap_window]
.bit:
        mov     rax,rbx
        shr     rax,3
        mov     ecx,ebx
        and     ecx,7
        mov     edx,1
        shl     edx,cl
        test    byte [rsp+32],NTFS_BITMAP_RELEASE
        jnz     .release
        test    [rdi+rax],dl
        jnz     .invalid
        or      [rdi+rax],dl
        jmp     .advance
.release:
        test    [rdi+rax],dl
        jz      .invalid
        xor     [rdi+rax],dl
.advance:
        inc     rbx
        inc     r12
        cmp     r12,r15
        jb      .bit
        test    byte [rsp+32],NTFS_BITMAP_CHECK
        jnz     .window
        mov     rcx,r14
        mov     rdx,rdi
        mov     r8,rbp
        mov     r9d,1
        call    fs_ntfs_bitmap_transfer
        test    eax,eax
        jz      .window
        jmp     .out
.done:
        test    byte [rsp+32],NTFS_BITMAP_CHECK
        jnz     .checked
        mov     eax,[fs_active_volume]
        mov     qword [fs_space_cursor+rax*8],0
        mov     qword [fs_space_free+rax*8],0
.checked:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,16
        fs_leave
        ret

; ECX = selected NTFS volume slot. Count one bounded window per call and
; keep the cursor in clusters, so tail padding is never counted as free.
fs_ntfs_volume_space:
        fs_enter
        mov     r12d,ecx
        mov     r13,[fs_space_cursor+r12*8]
        mov     r14,[fs_clusters]
        cmp     r13,r14
        jae     .complete
        mov     r15,r14
        sub     r15,r13
        mov     eax,NTFS_BITMAP_WINDOW*8
        cmp     r15,rax
        cmova   r15,rax
        mov     rcx,r13
        shr     rcx,3
        lea     rdx,[fs_ntfs_bitmap_window]
        lea     r8,[r15+7]
        shr     r8,3
        call    fs_ntfs_bitmap_read
        test    eax,eax
        jnz     .error
        lea     rcx,[fs_ntfs_bitmap_window]
        mov     edx,r15d
        call    fs_count_bitmap_used
        mov     rbx,r15
        sub     rbx,rax
        add     [fs_space_free+r12*8],rbx
        add     r13,r15
        mov     [fs_space_cursor+r12*8],r13
        cmp     r13,r14
        jae     .complete
        mov     eax,FS_EBUSY
        jmp     .error
.complete:
        mov     rcx,[fs_spc]
        shl     rcx,FS_SECTOR_SHIFT
        mov     rax,r14
        imul    rax,rcx
        jo      .overflow
        mov     rdx,[fs_space_free+r12*8]
        imul    rdx,rcx
        jmp     .out
.overflow:
        mov     eax,FS_EOVERFLOW
.error:
        cdqe
        xor     edx,edx
.out:
        fs_leave
        ret
