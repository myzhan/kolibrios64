; Build one snapshot before validating and copying the complete user range.
app_h_drivers:
        app_enter
        sub     rsp,DRIVER_RECORD_LIMIT * DRIVER_RECORD_SIZE
        mov     r12,[rcx+CPU_FRAME_RSI]
        mov     r13,[rcx+CPU_FRAME_RDX]
        lea     rdi,[rsp+32]
        call    driver_snapshot
        mov     r14d,eax
        mov     rax,r12
        or      rax,r13
        jz      .count
        imul    r15d,r14d,DRIVER_RECORD_SIZE
        cmp     r13,r15
        jb      .overflow
        mov     rcx,r12
        mov     edx,r15d
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rcx,r12
        lea     rdx,[rsp+32]
        mov     r8d,r15d
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .signed
.count:
        mov     eax,r14d
        jmp     .out
.overflow:
        mov     eax,FS_EOVERFLOW
.signed:
        cdqe
.out:
        add     rsp,DRIVER_RECORD_LIMIT * DRIVER_RECORD_SIZE
        app_leave
        ret
