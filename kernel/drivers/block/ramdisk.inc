; Writable boot image backed by pages already validated and pinned by MM.
; The firmware file remains untouched after ExitBootServices.
blk_ramdisk_init:
        mov     rax, [rcx + BLK_BOOTINFO_INITRAMFS_ADDR]
        mov     [blk_ramdisk_base], rax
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
        shl     rcx, 9
        add     rcx, [blk_ramdisk_base]
        mov     rsi, rcx
        mov     rdi, rdx
        test    r9d, r9d
        jz      .copy
        inc     qword [blk_ramdisk_generation]
        xchg    rsi, rdi
.copy:
        mov     rcx, r8
        shl     rcx, 6
        cld
        rep     movsq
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
