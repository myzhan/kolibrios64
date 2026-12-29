; Ten sparse temporary media. Each root and leaf is one 4 KiB PMM
; page with 512 CPU pointers: 512 * 512 data pages per disk. No DMA
; uses these pages. All levels use the same supervisor alias convention.
; An absent leaf or data page reads as zero.
blk_tmpdisk_read:
        xor     r9d, r9d
        jmp     blk_tmpdisk_transfer
blk_tmpdisk_write:
        mov     r9d, 1
blk_tmpdisk_transfer:
        blk_enter
        test    rdx, rdx
        jz      .fault
        test    r8, r8
        jz      .invalid
        mov     rax, rcx
        add     rax, r8
        jc      .range
        cmp     rax, [blk_capacity]
        ja      .range
        mov     eax, [blk_active_medium]
        sub     eax, BLK_MAX_MEDIA
        cmp     eax, TMPDISK_COUNT
        jae     .invalid
        mov     r15, [tmpdisk_roots+rax*8]
        test    r15, r15
        jz      .invalid
        mov     rbp, r9
        mov     r14, rdx
        mov     r12, rcx
        shl     r12, 9
        mov     r13, r8
        shl     r13, 9
.next:
        mov     rbx, r12
        shr     rbx, BLK_PAGE_SHIFT
        mov     eax, ebx
        shr     eax, 9
        lea     rdi, [r15+rax*8]
        call    .page
        test    eax, eax
        jnz     .out
        test    rdx, rdx
        jz      .span
        and     ebx, 511
        lea     rdi, [rdx+rbx*8]
        call    .page
        test    eax, eax
        jnz     .out
.span:
        mov     ecx, r12d
        and     ecx, BLK_PAGE_SIZE-1
        mov     ebx, BLK_PAGE_SIZE
        sub     ebx, ecx
        cmp     rbx, r13
        cmova   rbx, r13
        mov     rdi, r14
        lea     rsi, [rdx+rcx]
        mov     ecx, ebx
        shr     ecx, 3
        cld
        test    rdx, rdx
        jz      .zero
        test    ebp, ebp
        jz      .copy
        xchg    rsi, rdi
.copy:
        rep     movsq
        jmp     .advance
.zero:
        xor     eax, eax
        rep     stosq
.advance:
        add     r12, rbx
        add     r14, rbx
        sub     r13, rbx
        jnz     .next
        xor     eax, eax
        jmp     .out
.invalid:
        mov     eax, BLK_EINVAL
        jmp     .out
.fault:
        mov     eax, BLK_EFAULT
        jmp     .out
.range:
        mov     eax, BLK_EOVERFLOW
.out:
        blk_leave
        ret

; RDI names one root or leaf entry. RBP is nonzero for writes.
.page:
        mov     rdx, [rdi]
        test    rdx, rdx
        jnz     .page_ready
        test    ebp, ebp
        jz      .page_ready
        sub     rsp, 40
        call    pmm_alloc_alias
        add     rsp, 40
        test    eax, eax
        jnz     .page_error
        mov     [rdi], rdx
.page_ready:
        xor     eax, eax
.page_error:
        ret

; ECX is the temporary device ID. Its medium has already been unpublished.
blk_tmpdisk_release:
        blk_enter
        xor     r12d, r12d
        xchg    r12, [tmpdisk_roots+rcx*8]
        test    r12, r12
        jz      .out
        xor     ebx, ebx
.leaf:
        mov     r13, [r12+rbx*8]
        test    r13, r13
        jz      .advance
        xor     edi, edi
.data:
        mov     rcx, [r13+rdi*8]
        test    rcx, rcx
        jz      .next_data
        call    pmm_free_alias
.next_data:
        inc     edi
        cmp     edi, 512
        jb      .data
        mov     rcx, r13
        call    pmm_free_alias
.advance:
        inc     ebx
        cmp     ebx, 512
        jb      .leaf
        mov     rcx, r12
        call    pmm_free_alias
.out:
        blk_leave
        ret
