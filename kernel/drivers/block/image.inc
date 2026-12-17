; A raw image owns a pinned file on a physical FAT32 volume. Its immutable
; cluster map lets block transfers bypass the filesystem's shared scratch
; and avoid recursively opening the backing file.
;
; RCX root page, EDX logical cluster, R8D nonzero to allocate missing levels.
; RAX addresses the mapped sector field, or zero if allocation/lookup failed.
blk_image_map_slot:
        blk_enter
        mov     rbx, rcx
        mov     r12d, edx
        mov     r13d, r8d
        mov     r14d, 18
.next:
        test    rbx, rbx
        jz      .missing
        test    r14d, r14d
        jz      .slot
        mov     eax, r12d
        mov     ecx, r14d
        shr     eax, cl
        and     eax, 511
        lea     rdi, [rbx+rax*8]
        mov     rbx, [rdi]
        test    rbx, rbx
        jnz     .lower
        test    r13d, r13d
        jz      .missing
        call    pmm_alloc_page
        test    eax, eax
        jnz     .missing
        mov     [rdi], rdx
        mov     rbx, rdx
.lower:
        sub     r14d, 9
        jmp     .next
.slot:
        and     r12d, 511
        lea     rax, [rbx+r12*8]
        jmp     .out
.missing:
        xor     eax, eax
.out:
        blk_leave
        ret

; RCX root page, EDX depth. Leaf entries refer to host LBAs, not owned pages.
blk_image_free_map:
        blk_enter
        mov     rbx, rcx
        test    rbx, rbx
        jz      .out
        mov     r12d, edx
        test    r12d, r12d
        jz      .free
        xor     edi, edi
.child:
        mov     rcx, [rbx+rdi*8]
        lea     edx, [r12-1]
        call    blk_image_free_map
        inc     edi
        cmp     edi, 512
        jb      .child
.free:
        mov     rcx, rbx
        call    pmm_free_page
.out:
        blk_leave
        ret

blk_image_read:
        xor     r9d, r9d
        jmp     blk_image_transfer
blk_image_write:
        mov     r9d, 1
blk_image_transfer:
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
        mov     r12d, [blk_active_medium]
        lea     eax, [r12-IMAGE_MEDIUM_FIRST]
        cmp     eax, IMAGE_DISK_COUNT
        jae     .invalid
        imul    eax, IMAGE_DISK_BYTES
        lea     rbp, [image_disks]
        add     rbp, rax
        cmp     qword [rbp+image_map], 0
        je      .invalid
        mov     rsi, r9
        test    esi, esi
        jz      .save
        cmp     byte [rbp+image_ro], 0
        jne     .denied
        mov     rax, [rbp+image_host_vol]
        lea     r10, [fs_volume_failed]
        cmp     byte [r10+rax], 0
        jne     .io
.save:
        mov     r13, rcx
        mov     r14, rdx
        mov     r15, r8
        mov     ecx, dword [rbp+image_host_dev]
        call    blk_select_medium
.next:
        mov     rax, r13
        xor     edx, edx
        div     qword [rbp+image_spc]
        mov     [rsp+32], rdx
        mov     edi, eax
        mov     edx, edi
        mov     rcx, [rbp+image_map]
        xor     r8d, r8d
        call    blk_image_map_slot
        test    rax, rax
        jz      .map_error
        mov     rcx, [rax]
        test    rcx, rcx
        jz      .map_error
        add     rcx, [rsp+32]
        jc      .map_error
        mov     rbx, [rbp+image_spc]
        sub     rbx, [rsp+32]
        mov     [rsp+32], rcx
        ; virt_disk.asm submits the whole sector range to FS_Service.
        ; Submit one request per contiguous host extent, including runs
        ; spanning map leaves. Only the first cluster can start mid-way.
.extend:
        cmp     rbx, r15
        jae     .submit
        inc     edi
        add     rax, 8
        test    edi, 511                 ; entries within a leaf are consecutive
        jnz     .check_lba
        mov     edx, edi
        mov     rcx, [rbp+image_map]
        xor     r8d, r8d
        call    blk_image_map_slot
        test    rax, rax
        jz      .map_error
.check_lba:
        mov     rcx, [rsp+32]
        add     rcx, rbx
        jc      .map_error
        cmp     qword [rax], 0
        je      .map_error
        cmp     [rax], rcx
        jne     .submit
        add     rbx, [rbp+image_spc]
        jmp     .extend
.submit:
        mov     rcx, [rsp+32]
        cmp     rbx, r15
        cmova   rbx, r15
        mov     rdx, r14
        mov     r8, rbx
        test    esi, esi
        jnz     .write
        call    blk_read
        jmp     .transferred
.write:
        call    blk_write
.transferred:
        test    eax, eax
        jnz     .transfer_error
        add     r13, rbx
        shl     rbx, 9
        add     r14, rbx
        shr     rbx, 9
        sub     r15, rbx
        jnz     .next
        xor     eax, eax
        jmp     .restore
.transfer_error:
        test    esi, esi
        jz      .restore
        mov     rdx, [rbp+image_host_vol]
        lea     r10, [fs_volume_failed]
        mov     byte [r10+rdx], 1
        jmp     .restore
.map_error:
        mov     eax, BLK_EIO
.restore:
        mov     ecx, r12d
        call    blk_select_medium
        jmp     .out
.fault:
        mov     eax, BLK_EFAULT
        jmp     .out
.range:
        mov     eax, BLK_EOVERFLOW
        jmp     .out
.denied:
        mov     eax, BLK_EPERM
        jmp     .out
.io:
        mov     eax, BLK_EIO
        jmp     .out
.invalid:
        mov     eax, BLK_EINVAL
.out:
        blk_leave
        ret
