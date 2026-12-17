; Cache the validated MFT data mapping in ordered pages of VCN/LCN/count
; triples. A partially built map may be used only to fetch the extension
; records that complete it.
NTFS_MFT_BUILDING = 2
NTFS_MFT_PAGE_COUNT = 8
NTFS_MFT_PAGE_RUNS = 16
NTFS_MFT_RUN_BYTES = 24
NTFS_MFT_RUNS_PER_PAGE = (4096-NTFS_MFT_PAGE_RUNS)/NTFS_MFT_RUN_BYTES

; Called from volume selection, which preserves the caller's registers.
fs_ntfs_mft_reset:
        mov     qword [fs_ntfs_live_dir],0
        mov     byte [fs_ntfs_mft_ready],0
        cmp     qword [fs_ntfs_mft_head],0
        je      .done
        push    rax
        push    rcx
        push    rdx
        push    rsi
        sub     rsp,40
        mov     rsi,[fs_ntfs_mft_head]
        mov     qword [fs_ntfs_mft_head],0
        mov     qword [fs_ntfs_mft_tail],0
        mov     qword [fs_ntfs_mft_vcns],0
        mov     qword [fs_ntfs_mft_init],0
.next:
        mov     rcx,rsi
        mov     rsi,[rsi]
        call    pmm_free_page
        test    rsi,rsi
        jnz     .next
        add     rsp,40
        pop     rsi
        pop     rdx
        pop     rcx
        pop     rax
.done:
        ret

fs_ntfs_mft_load:
        cmp     byte [fs_ntfs_mft_ready],0
        jne     .cached
        fs_enter
        mov     byte [fs_ntfs_mft_mirror_used],0
        mov     rcx,[fs_ntfs_mft_offset]
        call    .read
        test    eax,eax
        jz      .out
        call    fs_ntfs_mft_reset
        mov     byte [fs_ntfs_mft_mirror_used],1
        mov     rcx,[fs_ntfs_mirror_offset]
        call    .read
        test    eax,eax
        jz      .out
        call    fs_ntfs_mft_reset
.out:
        fs_leave
        ret
.cached:
        xor     eax,eax
        ret
.read:
        sub     rsp,40
        lea     rdx,[fs_ntfs_mft]
        mov     r8d,[fs_ntfs_record_bytes]
        call    fs_ntfs_bytes_read
        test    eax,eax
        jnz     .return
        lea     rcx,[fs_ntfs_mft]
        call    fs_ntfs_check_record
        test    eax,eax
        jnz     .return
        cmp     qword [fs_ntfs_mft+32],0
        jne     .invalid
        lea     rcx,[fs_ntfs_mft]
        mov     edx,NTFS_DATA
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .return
        test    rdx,rdx
        jz      .invalid
        mov     rcx,rdx
        call    fs_ntfs_mft_build
        jmp     .return
.invalid:
        mov     eax,FS_EIO
.return:
        add     rsp,40
        ret

; Parse the first data extent, then fetch each continuation in ascending
; VCN order. A reference outside the already mapped prefix is invalid.
fs_ntfs_mft_build:
        fs_enter
        mov     rbx,rcx
        cmp     byte [rbx+8],1
        jne     .invalid
        cmp     word [rbx+12],0
        jne     .invalid
        cmp     qword [rbx+16],0
        jne     .invalid
        mov     r12,[rbx+40]            ; allocation bytes
        mov     r13,[rbx+48]            ; logical MFT length
        mov     r14,[rbx+56]            ; initialized MFT prefix
        mov     eax,[fs_ntfs_record_bytes]
        cmp     r14,rax
        jb      .invalid
        cmp     r14,r13
        ja      .invalid
        cmp     r13,r12
        ja      .invalid
        mov     rcx,[fs_spc]
        shl     rcx,9
        lea     rax,[rcx-1]
        test    r12,rax
        jnz     .invalid
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        shr     r12,cl
        cmp     r12,[fs_clusters]
        ja      .invalid
        mov     [fs_ntfs_mft_init],r14
        mov     rcx,rbx
        mov     rdx,r12
        call    fs_ntfs_mft_append
        test    eax,eax
        jnz     .out
        cmp     [fs_ntfs_mft_vcns],r12
        je      .ready

        xor     ecx,ecx
        lea     rdx,[fs_ntfs_mft]
        call    fs_ntfs_load_attribute_list
        test    eax,eax
        jnz     .out
        cmp     dword [fs_ntfs_list_bytes],0
        je      .invalid
        mov     byte [fs_ntfs_mft_ready],NTFS_MFT_BUILDING
        xor     ecx,ecx
        lea     rdx,[fs_ntfs_mft_extent]
        mov     r8d,NTFS_DATA
        xor     r9d,r9d
        call    fs_ntfs_list_find
        test    eax,eax
        jnz     .out
        cmp     rdx,rbx                ; require the base attribute's identity
        jne     .invalid
.next:
        mov     rcx,[fs_ntfs_mft_vcns]
        lea     rdx,[fs_ntfs_mft_extent]
        mov     r8d,NTFS_DATA
        xor     r9d,r9d
        call    fs_ntfs_list_find
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rcx,rdx
        mov     rdx,r12
        call    fs_ntfs_mft_append
        test    eax,eax
        jnz     .out
        cmp     [fs_ntfs_mft_vcns],r12
        jb      .next
.ready:
        mov     byte [fs_ntfs_mft_ready],1
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX nonresident MFT attribute extent, RDX allocated virtual clusters.
fs_ntfs_mft_append:
        fs_enter
        cmp     byte [rcx+8],1
        jne     .invalid
        cmp     word [rcx+12],0
        jne     .invalid
        mov     r14,[fs_ntfs_mft_vcns]
        cmp     [rcx+16],r14
        jne     .invalid
        mov     r13,[rcx+24]
        cmp     r13,r14
        jb      .invalid
        cmp     r13,rdx
        jae     .invalid
        inc     r13
        mov     eax,[rcx+4]
        lea     rdi,[rcx+rax]
        movzx   eax,word [rcx+32]
        cmp     eax,64
        jb      .invalid
        lea     rsi,[rcx+rax]
        xor     ebx,ebx
.next:
        mov     rcx,rsi
        mov     rdx,rdi
        mov     r8,rbx
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .finish
        cmp     rdx,-1                 ; MFT data cannot have holes
        je      .invalid
        mov     rax,r13
        sub     rax,r14
        cmp     r9,rax
        ja      .invalid
        mov     rsi,rcx
        mov     rbx,r8
        mov     r12,rdx
        mov     r15,r9
        mov     rdx,[fs_ntfs_mft_tail]
        test    rdx,rdx
        jz      .new_page
        cmp     dword [rdx+NTFS_MFT_PAGE_COUNT],NTFS_MFT_RUNS_PER_PAGE
        jb      .store
.new_page:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .no_memory
        mov     rax,[fs_ntfs_mft_tail]
        test    rax,rax
        jz      .first_page
        mov     [rax],rdx
        jmp     .link
.first_page:
        mov     [fs_ntfs_mft_head],rdx
.link:
        mov     [fs_ntfs_mft_tail],rdx
.store:
        imul    eax,[rdx+NTFS_MFT_PAGE_COUNT],NTFS_MFT_RUN_BYTES
        mov     [rdx+rax+NTFS_MFT_PAGE_RUNS],r14
        mov     [rdx+rax+NTFS_MFT_PAGE_RUNS+8],r12
        mov     [rdx+rax+NTFS_MFT_PAGE_RUNS+16],r15
        inc     dword [rdx+NTFS_MFT_PAGE_COUNT]
        add     r14,r15
        jmp     .next
.finish:
        cmp     r14,r13
        jne     .invalid
        mov     [fs_ntfs_mft_vcns],r14
        xor     eax,eax
        jmp     .out
.no_memory:
        mov     eax,FS_ENOMEM
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX MFT byte offset, RDX destination, R8 byte count. A record can span
; two runs. During bootstrap the visible range is the validated prefix.
fs_ntfs_mft_read:
        xor     r9d,r9d
        jmp     fs_ntfs_mft_transfer

; RCX byte offset, RDX source, R8 byte count.
fs_ntfs_mft_write:
        mov     r9d,1
fs_ntfs_mft_transfer:
        fs_enter
        mov     [rsp+32],r9d
        mov     r12,rcx
        mov     r13,r8
        mov     rdi,rdx
        mov     rax,rcx
        add     rax,r8
        jc      .invalid
        cmp     rax,[fs_ntfs_mft_init]
        ja      .invalid
        mov     ebp,[fs_ntfs_cluster_shift]
        add     ebp,9
        mov     ecx,ebp
        mov     rdx,[fs_ntfs_mft_vcns]
        shl     rdx,cl
        cmp     rax,rdx
        ja      .invalid
        mov     rbx,[fs_ntfs_mft_head]
        xor     r14d,r14d
.run:
        test    r13,r13
        jz      .done
        test    rbx,rbx
        jz      .invalid
        cmp     r14d,[rbx+NTFS_MFT_PAGE_COUNT]
        jb      .address
        mov     rbx,[rbx]
        xor     r14d,r14d
        jmp     .run
.address:
        imul    eax,r14d,NTFS_MFT_RUN_BYTES
        lea     rsi,[rbx+rax+NTFS_MFT_PAGE_RUNS]
        mov     ecx,ebp
        mov     rax,[rsi]
        shl     rax,cl
        mov     rdx,r12
        sub     rdx,rax
        jc      .invalid
        mov     r15,[rsi+16]
        shl     r15,cl
        cmp     rdx,r15
        jae     .advance
        sub     r15,rdx
        cmp     r15,r13
        cmova   r15,r13
        mov     rax,[rsi+8]
        shl     rax,cl
        lea     rcx,[rax+rdx]
        mov     rdx,rdi
        mov     r8,r15
        cmp     dword [rsp+32],0
        jne     .write
        call    fs_ntfs_bytes_read
        jmp     .result
.write:
        call    fs_ntfs_bytes_write
.result:
        test    eax,eax
        jnz     .out
        add     r12,r15
        add     rdi,r15
        sub     r13,r15
.advance:
        inc     r14d
        jmp     .run
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
