; Called only by check-nvme.py with a private 4 KiB MBR image. Sectors
; 64..95 are scratch. Preserve the guard at either end of each partial LBA.
nvme_io_probe:
        blk_enter
        cmp     dword [nvme_media+nm_shift],3
        jne     .fail
        mov     rbx,[nvme_media+nm_host]
        cmp     qword [rbx+nh_bytes],8192
        jb      .fail
        lea     rdi,[nvme_test_buf]
        mov     ecx,32*512
        mov     al,0x73
        rep     stosb
        mov     ecx,65
        lea     rdx,[nvme_test_buf]
        mov     r8d,30
        call    blk_write
        test    eax,eax
        jnz     .fail
        call    blk_flush
        test    eax,eax
        jnz     .fail
        mov     r14w,[rbx+nh_io+nq_cid]
        mov     byte [blk_readonly],1
        mov     ecx,64
        lea     rdx,[nvme_test_buf]
        mov     r8d,1
        call    blk_write
        mov     byte [blk_readonly],0
        cmp     eax,BLK_EPERM
        jne     .fail
        mov     rcx,-1
        lea     rdx,[nvme_test_buf]
        mov     r8d,2
        call    blk_read
        cmp     eax,BLK_EINVAL
        jne     .fail
        mov     rcx,[blk_capacity]
        lea     rdx,[nvme_test_buf]
        mov     r8d,1
        call    blk_read
        cmp     eax,BLK_EINVAL
        jne     .fail
        cmp     r14w,[rbx+nh_io+nq_cid]
        jne     .fail

        ; Make the controller reject an actual out-of-range read. The error
        ; completion must be consumed without copying stale bytes to callers.
        mov     rcx,[blk_capacity]
        inc     qword [blk_capacity]
        lea     rdx,[nvme_test_buf]
        mov     r8d,1
        mov     byte [rdx],0xb1
        call    blk_read
        dec     qword [blk_capacity]
        cmp     eax,BLK_EIO
        jne     .fail
        cmp     byte [nvme_test_buf],0xb1
        jne     .fail
        cmp     r14w,[rbx+nh_io+nq_cid]
        je      .fail
        mov     ecx,64
        lea     rdx,[nvme_test_buf]
        mov     r8d,32
        call    blk_read
        test    eax,eax
        jnz     .fail
        lea     rdi,[nvme_test_buf]
        mov     al,0xaa
        mov     ecx,512
        repe    scasb
        jne     .fail
        mov     al,0x73
        mov     ecx,30*512
        repe    scasb
        jne     .fail
        mov     al,0xaa
        mov     ecx,512
        repe    scasb
        jne     .fail
        lea     rsi,[nvme_test_message]
        call    com1_puts
.fail:
        blk_leave
        ret
nvme_test_message db 'K64-NVME-IO-PROBE-OK',13,10,0
