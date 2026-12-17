; Validate the entire destination before copying a snapshot in bounded batches.
SOCKET_SNAPSHOT_BATCH = DRIVER_RECORD_LIMIT * DRIVER_RECORD_SIZE / SOCKET_RECORD_SIZE
assert SOCKET_SNAPSHOT_BATCH > 0
app_h_snapshot:
        app_enter
        sub     rsp,DRIVER_RECORD_LIMIT * DRIVER_RECORD_SIZE
        xor     ebp,ebp
        mov     r12,[rcx+CPU_FRAME_RSI]
        mov     r13,[rcx+CPU_FRAME_RDX]
        cmp     qword [rcx+CPU_FRAME_RDI],SYSTEM_ACPI_SNAPSHOT
        jne     .live
        mov     eax,[acpi_info_count]
        lea     rbx,[acpi_info_records]
        imul    r15d,eax,ACPI_INFO_SIZE
        jmp     .copy
.live:
        lea     rdi,[rsp+32]
        cmp     qword [rcx+CPU_FRAME_RDI],SYSTEM_SOCKET_SNAPSHOT
        je      .sockets
        call    driver_snapshot
        imul    r15d,eax,DRIVER_RECORD_SIZE
        jmp     .result
.sockets:
        inc     ebp
        call    socket_snapshot_count
        imul    r15d,eax,SOCKET_RECORD_SIZE
.result:
        lea     rbx,[rsp+32]
.copy:
        mov     r14d,eax
        mov     rax,r12
        or      rax,r13
        jz      .count
        test    r15d,r15d
        jz      .count
        cmp     r13,r15
        jb      .overflow
        mov     rcx,r12
        mov     edx,r15d
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        test    ebp,ebp
        jz      .single
        mov     rbp,[net_tcp_sockets]
        mov     rsi,[net_udp_sockets]
.batch:
        mov     rdi,rbx
        call    socket_snapshot
        imul    r15d,eax,SOCKET_RECORD_SIZE
        call    .copy_batch
        test    eax,eax
        jnz     .signed
        add     r12,r15
        mov     rax,rsi
        or      rax,rbp
        jnz     .batch
        jmp     .count
.single:
        call    .copy_batch
        test    eax,eax
        jnz     .signed
        jmp     .count
.copy_batch:
        mov     rcx,r12
        mov     rdx,rbx
        mov     r8d,r15d
        jmp     fsys_copy_to_user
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
