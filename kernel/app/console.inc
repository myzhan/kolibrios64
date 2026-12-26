; One duplex channel per frontend. Foreground changes preserve its queues.
; Endpoints are bound by PID, so slot reuse cannot reconnect unrelated tasks.
virtual at 0
        console_used dq ?
        console_data rb CONSOLE_CAPACITY
        CONSOLE_QUEUE_SIZE = $
end virtual

app_h_console:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     rax, [r12 + CPU_FRAME_RDI]
        cmp     rax, CONSOLE_INFO
        ja      .invalid
        mov     ebx, eax
        cmp     ebx, CONSOLE_INFO
        je      .resolve
        cmp     qword [r12 + CPU_FRAME_R10], CONSOLE_NONBLOCK
        ja      .invalid
        cmp     qword [r12 + CPU_FRAME_RDX], 0
        je      .zero
.resolve:
        xor     r14d, r14d              ; owner and peer for this operation
        cmp     qword [rbp + task_console_owner], 0
        jz      .frontend
        mov     rcx, rbp
        call    app_console_endpoint
        test    rax, rax
        jz      .closed
        mov     r13, rax
        mov     r14, rax
        cmp     ebx, CONSOLE_INFO
        je      .attached
        lea     r15, [r13 + task_console_input]
        cmp     ebx, CONSOLE_READ
        je      .transfer
        lea     r15, [r13 + task_console_output]
        jmp     .transfer
.frontend:
        mov     r13, rbp
        mov     rcx, [r13 + task_console_active]
        test    rcx, rcx
        jz      .closed
        call    app_task_lookup
        mov     r14, rax
        cmp     ebx, CONSOLE_INFO
        je      .owner
        lea     r15, [r13 + task_console_output]
        cmp     ebx, CONSOLE_READ
        je      .transfer
        test    r14, r14
        jz      .closed
        lea     r15, [r13 + task_console_input]
.transfer:
        mov     rax, [r15 + console_used]
        cmp     ebx, CONSOLE_READ
        je      .capacity
        mov     edx, CONSOLE_CAPACITY
        sub     rdx, rax
        mov     rax, rdx
.capacity:
        test    rax, rax
        jz      .empty
        cmp     rax, [r12 + CPU_FRAME_RDX]
        cmova   rax, [r12 + CPU_FRAME_RDX]
        mov     [rsp + 32], rax
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, rax
        xor     r8d, r8d
        cmp     ebx, CONSOLE_READ
        sete    r8b
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [rsp + 32]
        cmp     ebx, CONSOLE_READ
        je      .read
        lea     rdi, [r15 + console_data]
        add     rdi, [r15 + console_used]
        mov     rsi, [r12 + CPU_FRAME_RSI]
        rep     movsb
        mov     rax, [rsp + 32]
        add     [r15 + console_used], rax
        jmp     .wake
.read:
        lea     rsi, [r15 + console_data]
        mov     rdi, [r12 + CPU_FRAME_RSI]
        rep     movsb
        mov     rax, [rsp + 32]
        sub     [r15 + console_used], rax
        lea     rdi, [r15 + console_data]
        mov     rcx, [r15 + console_used]
        rep     movsb
.wake:
        test    r14, r14
        jz      .transferred
        mov     rcx, r14
        call    app_task_wake_waiters
.transferred:
        mov     rax, [rsp + 32]
        jmp     .out
.empty:
        test    r14, r14                 ; the frontend may drain an exited child
        jz      .zero
        cmp     qword [r12 + CPU_FRAME_R10], CONSOLE_NONBLOCK
        je      .busy
        mov     rax, [app_thread_running]
        mov     byte [rax + thread_blocked], APP_THREAD_LINK_WAIT
        call    app_task_yield
        jmp     .resolve
.attached:
        mov     rdx, [r13 + task_pid]
        mov     [r12 + CPU_FRAME_RDX], rdx
        mov     eax, CONSOLE_ATTACHED
        jmp     .out
.owner:
        mov     eax, CONSOLE_OWNER
        test    r14, r14
        jnz     .out
        mov     eax, CONSOLE_EOF
        jmp     .out
.zero:
        xor     eax, eax
        jmp     .out
.invalid:
        mov     eax, APP_EINVAL
        jmp     .signed
.closed:
        mov     eax, APP_ENOTREADY
        jmp     .signed
.busy:
        mov     eax, FS_EBUSY
.signed:
        cdqe
.out:
        app_leave
        ret

; RCX = task. Return its frontend while it owns the foreground, or zero.
app_console_endpoint:
        sub     rsp, 40
        mov     r8, [rcx + task_pid]
        mov     [rsp + 32], r8
        mov     rcx, [rcx + task_console_owner]
        call    app_task_lookup
        test    rax, rax
        jz      .out
        mov     r8, [rsp + 32]
        cmp     [rax + task_console_active], r8
        je      .out
        xor     eax, eax
.out:
        add     rsp, 40
        ret

; Mark the attached subtree before restoring the surviving parent. Keep
; the frontend's last output drainable after its original child has exited.
; RBP = exiting process.
app_console_close:
        app_enter
        mov     rbx, rbp
.next:
        mov     rcx, [rbx + task_console_child]
        call    app_task_lookup
        test    rax, rax
        jz      .owner
        mov     byte [rax + window_close], 1
        mov     rbx, rax
        jmp     .next
.owner:
        mov     rcx, [rbp + task_console_owner]
        call    app_task_lookup
        test    rax, rax
        jz      .out
        mov     r13, rax
        mov     rcx, [rbx + task_pid]
        cmp     [r13 + task_console_active], rcx
        jne     .wake
        mov     rcx, [rbp + task_parent]
        call    app_task_lookup
        test    rax, rax
        jz      .wake
        mov     rcx, [r13 + task_pid]
        cmp     [rax + task_console_owner], rcx
        jne     .wake
        mov     rcx, [rbp + task_pid]
        cmp     [rax + task_console_child], rcx
        jne     .wake
        mov     qword [rax + task_console_child], 0
        mov     rcx, [rax + task_pid]
        mov     [r13 + task_console_active], rcx
        mov     rcx, rax
        call    app_task_wake_waiters
.wake:
        mov     rcx, r13
        call    app_task_wake_waiters
.out:
        app_leave
        ret
