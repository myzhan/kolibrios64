; System services run on the syscall stack with interrupts disabled.
app_h_debuglog:
        app_enter
        cld
        mov     r12, rcx
        mov     r15, [r12 + CPU_FRAME_RSI]
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_DEBUG_WRITE
        je      .write
        mov     r13, [debug_log_sequence]
        xor     eax, eax
        cmp     r13, [r12 + CPU_FRAME_R10]
        je      .read_done
        mov     r14d, DEBUG_LOG_RECORDS
        cmp     r13, r14
        cmovb   r14, r13
        test    r14d, r14d
        jz      .read_done
        mov     rdx, r14
        add     rdx, rdx
        cmp     [r12 + CPU_FRAME_RDX], rdx
        jb      .overflow
        mov     rcx, r15
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .error
        mov     rbx, r13
        sub     rbx, r14
        and     ebx, DEBUG_LOG_RECORDS - 1
        lea     rdi, [debug_log_snapshot]
        lea     rsi, [debug_log_ring + rbx * 2]
        mov     ecx, DEBUG_LOG_RECORDS
        sub     ecx, ebx
        cmp     ecx, r14d
        cmova   ecx, r14d
        mov     ebx, r14d
        sub     ebx, ecx
        rep movsw
        lea     rsi, [debug_log_ring]
        mov     ecx, ebx
        rep movsw
        mov     rcx, r15
        lea     rdx, [debug_log_snapshot]
        lea     r8, [r14 * 2]
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .error
        mov     eax, r14d
.read_done:
        mov     [r12 + CPU_FRAME_RDX], r13
        jmp     .out
.write:
        mov     r14, [r12 + CPU_FRAME_RDX]
        cmp     r14, DEBUG_WRITE_MAX
        ja      .overflow
        xor     eax, eax
        test    r14, r14
        jz      .out
        mov     rcx, r15
        mov     rdx, r14
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .error
        mov     rcx, r15
        lea     rdx, [debug_log_snapshot]
        mov     r8, r14
        call    app_copy_from_user
        test    eax, eax
        jnz     .error
        lea     rsi, [debug_log_snapshot]
        mov     rcx, r14
.next_byte:
        lodsb
        debug_log_char al, DEBUG_APPLICATION
        dec     ecx
        jnz     .next_byte
        mov     eax, r14d
        jmp     .out
.overflow:
        mov     eax, FS_EOVERFLOW
.error:
        cdqe
.out:
        app_leave
        ret
