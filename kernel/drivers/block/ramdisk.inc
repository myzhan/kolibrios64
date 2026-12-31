; Writable boot image backed by pages already validated and pinned by MM.
; The firmware file remains untouched after ExitBootServices.
blk_ramdisk_init:
        mov     rax, [rcx + BLK_BOOTINFO_INITRAMFS_ADDR]
        mov     [blk_ramdisk_base], rax
        lea     r10, [blk_ramdisk_tail]
        xor     edx, edx
.chunks:
        mov     rax, [rcx + BLK_BOOTINFO_INITRAMFS_TAIL_ADDR + rdx*8]
        mov     [r10 + rdx*8], rax
        inc     edx
        cmp     edx, 7
        jb      .chunks
        mov     rax, [rcx + BLK_BOOTINFO_INITRAMFS_SIZE]
        mov     [blk_ramdisk_bytes], rax
        shr     rax, 9
        mov     [blk_capacity], rax
        lea     rax, [blk_ramdisk_read]
        mov     [blk_backend], rax
        lea     rax, [blk_ramdisk_write]
        mov     [blk_write_backend], rax
        mov     qword [blk_ready], 1
        xor     eax, eax
        ret

; RCX = byte offset, R8 = remaining bytes in an already checked range.
; Return RAX = physical address, R10 = contiguous byte count, clobber R11.
; The sector backend and byte-granularity RDSAVE export share this translation.
blk_ramdisk_span:
        mov     r10, r8
        mov     rax, [blk_ramdisk_tail]
        test    rax, rax
        jz      .head
        cmp     rcx, BLK_RAMDISK_SPLIT_BYTES
        jb      .head_limit
        ; Select the same tail layout as EFI and MM. R10 limits a
        ; transfer to the current extent even across nonadjacent pages.
if BLK_RAMDISK_CHUNK_BYTES <> (1 shl 22) | BLK_RAMDISK_LARGE_CHUNK <> (1 shl 23) | BLK_RAMDISK_EXTENDED_CHUNK <> (1 shl 24)
        err 'RAM disk tail chunk shifts must match BootInfo'
end if
        mov     eax, ecx
        sub     eax, BLK_RAMDISK_SPLIT_BYTES
        mov     r10d, eax
        cmp     qword [blk_ramdisk_bytes], BLK_RAMDISK_SMALL_LIMIT
        ja      .large
        shr     eax, 22
        and     r10d, BLK_RAMDISK_CHUNK_BYTES - 1
        mov     r11d, BLK_RAMDISK_CHUNK_BYTES
        jmp     .tail
.large:
        cmp     qword [blk_ramdisk_bytes], BLK_RAMDISK_LARGE_LIMIT
        ja      .extended
        shr     eax, 23
        and     r10d, BLK_RAMDISK_LARGE_CHUNK - 1
        mov     r11d, BLK_RAMDISK_LARGE_CHUNK
        jmp     .tail
.extended:
        shr     eax, 24
        and     r10d, BLK_RAMDISK_EXTENDED_CHUNK - 1
        mov     r11d, BLK_RAMDISK_EXTENDED_CHUNK
.tail:
        sub     r11d, r10d
        push    r11
        lea     r11, [blk_ramdisk_tail]
        mov     rax, [r11 + rax*8]
        add     rax, r10
        pop     r10
        cmp     r10, r8
        cmova   r10, r8
        ret
.head_limit:
        mov     r10d, BLK_RAMDISK_SPLIT_BYTES
        sub     r10, rcx
        cmp     r10, r8
        cmova   r10, r8
.head:
        mov     rax, [blk_ramdisk_base]
        add     rax, rcx
        ret

blk_ramdisk_read:
        xor     r9d, r9d
        jmp     blk_ramdisk_transfer

blk_ramdisk_write:
        mov     r9d, 1
blk_ramdisk_transfer:
        cmp     qword [blk_ready], 0
        je      .notready
        test    rdx, rdx
        jz      .fault
        test    r8, r8
        jz      .invalid
        mov     rax, rcx
        add     rax, r8
        jc      .range
        cmp     rax, [blk_capacity]
        ja      .range
        push    rsi
        push    rdi
        sub     rsp, 40
        shl     rcx, 9
        shl     r8, 9
        test    r9d, r9d
        jz      .span
        inc     qword [blk_ramdisk_generation]
.span:
        call    blk_ramdisk_span
        lea     r11, [rcx + r10]
        mov     rsi, rax
        mov     rdi, rdx
        test    r9d, r9d
        jz      .copy
        xchg    rsi, rdi
.copy:
        mov     rcx, r10
        shr     rcx, 3
        cld
        rep     movsq
        add     rdx, r10
        mov     rcx, r11
        sub     r8, r10
        jnz     .span
        add     rsp, 40
        pop     rdi
        pop     rsi
        xor     eax, eax
        ret
.notready:
        mov     eax, BLK_ENOTREADY
        ret
.fault:
        mov     eax, BLK_EFAULT
        ret
.invalid:
        mov     eax, BLK_EINVAL
        ret
.range:
        mov     eax, BLK_EOVERFLOW
        ret
