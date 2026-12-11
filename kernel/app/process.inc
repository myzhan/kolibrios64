; Syscall 10: RDI is the operation, RSI/RDX/R10 are arguments.
APP_EXIT_COUNT = 32
APP_EXIT_SIZE = 32
APP_EXIT_PARENT = 8
APP_EXIT_RESULT = 16
APP_EXIT_STARTED = 24
APP_PROCESS_SPAWN_CHECKED = 26

app_h_process:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     rax, [r12 + CPU_FRAME_RDI]
        cmp     rax, APP_PROCESS_OP_COUNT
        jae     .invalid
        jmp     qword [app_process_ops + rax*8]
.spawn_console:
        cmp     qword [rbp + task_console_owner], 0
        jne     .invalid
        mov     rcx, [rbp + task_console_child]
        call    app_task_lookup
        test    rax, rax
        jnz     .busy
        cmp     qword [rbp + task_console_output + console_used], 0
        jne     .busy
        mov     ebx, 1
        jmp     .spawn_load
.spawn:
        xor     ebx, ebx
.spawn_load:
        mov     byte [app_proc_buffer], 0
        mov     rcx, [r12 + CPU_FRAME_RDX]
        test    rcx, rcx
        jz      .spawn_path
        call    app_read_argument
        test    eax,eax
        jnz     .signed
.spawn_path:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    fsys_copy_path
        test    eax, eax
        jnz     .signed
        lea     rcx, [fsys_path_buf]
        lea     rdx, [app_proc_buffer]
        xor     r8d, r8d
        xor     r9d, r9d
        mov     r10d, ebx
        call    app_task_start_path
        test    rax, rax
        js      .out
        cmp     qword [r12 + CPU_FRAME_RDI], APP_PROCESS_SPAWN_CHECKED
        je      .checked_pid
        test    ebx, ebx
        jz      .out
        mov     [rbp + task_console_child], rax
        mov     qword [rbp + task_console_input + console_used], 0
        jmp     .out
.checked_pid:
        mov     r13, rax
.start_lookup:
        mov     rcx, r13
        call    app_task_lookup
        test    rax, rax
        jz      .start_record
        cmp     byte [rax + task_started], 0
        jne     .start_ok
        mov     rax, [app_thread_running]
        mov     byte [rax + thread_blocked], APP_THREAD_LINK_WAIT
        call    app_task_yield
        jmp     .start_lookup
.start_record:
        mov     rcx, r13
        call    app_task_find_exit
        test    rax, rax
        jz      .missing
        cmp     byte [rax + APP_EXIT_STARTED], 0
        jne     .start_ok
        mov     qword [rax], 0          ; the caller receives the loader failure here
        mov     rax, [rax + APP_EXIT_RESULT]
        test    rax, rax
        js      .out
        jmp     .invalid              ; cancelled before the loader entered user mode
.start_ok:
        mov     rax, r13
        jmp     .out
.self:
        mov     rax, [rbp + task_pid]
        mov     ecx, [app_thread_id]
        mov     [r12 + CPU_FRAME_RDX], rcx
        jmp     .out
.thread_create:
        mov     r13, [r12 + CPU_FRAME_RSI]
        mov     rax, APP_USER_CODE_BASE
        cmp     r13, rax
        jb      .invalid
        add     rax, [app_image_size]
        cmp     r13, rax
        jae     .invalid
        lea     r14, [rbp + task_threads + THREAD_SIZE]
        mov     ebx, 1
.thread_find:
        cmp     byte [r14 + thread_live], 0
        je      .thread_init
        add     r14, THREAD_SIZE
        inc     ebx
        cmp     ebx, APP_THREAD_LIMIT
        jb      .thread_find
        mov     rax, APP_ENOMEM
        jmp     .out
.thread_init:
        mov     rcx, r14
        call    app_thread_reset
        mov     [r14 + thread_ip], r13
        mov     rax, [r12 + CPU_FRAME_RDX]
        mov     [r14 + thread_argument], rax
        mov     rax, APP_USER_STACK_TOP
        imul    ecx, ebx, APP_USER_STACK_SIZE
        sub     rax, rcx
        mov     [r14 + thread_user_rsp], rax
        lea     rdi, [rax - APP_USER_STACK_SIZE]
        mov     ecx, APP_USER_STACK_SIZE / 8
        xor     eax, eax
        rep     stosq
        mov     byte [r14 + thread_live], 1
        mov     eax, ebx
        jmp     .out
.thread_exit:
        cmp     dword [app_thread_id], 0
        je      .invalid
        mov     rax, [app_thread_running]
        mov     byte [rax + thread_live], 0
        call    app_task_yield
        ud2
.sleep:
        mov     rax, [r12 + CPU_FRAME_RSI]
        cmp     rax, 0x7fffffff
        ja      .invalid
        add     rax, [irq_tick_count]
        mov     rcx, [app_thread_running]
        mov     [rcx + thread_wake], rax
        call    app_task_yield
        jmp     .ok
.wait_block:
        mov     ebx, 1
        jmp     .wait_lookup
.wait:
        xor     ebx, ebx
.wait_lookup:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    app_task_lookup
        test    rax, rax
        jz      .wait_record
        mov     rcx, [rbp + task_pid]
        cmp     [rax + task_parent], rcx
        jne     .missing
        test    ebx, ebx
        jz      .busy
        mov     rax, [app_thread_running]
        mov     byte [rax + thread_blocked], APP_THREAD_LINK_WAIT
        call    app_task_yield
        jmp     .wait_lookup
.wait_record:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    app_task_find_exit
        test    rax, rax
        jz      .missing
        mov     rdx, [rax + APP_EXIT_RESULT]
        mov     [r12 + CPU_FRAME_RDX], rdx
        mov     qword [rax], 0
        jmp     .ok
.send:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    app_task_lookup
        test    rax, rax
        jz      .missing
        mov     r13, rax
        cmp     qword [r13 + task_message_size], 0
        jne     .busy
        mov     r14, [r12 + CPU_FRAME_R10]
        test    r14, r14
        jz      .invalid
        cmp     r14, APP_MESSAGE_MAX
        ja      .invalid
        mov     rcx, [r12 + CPU_FRAME_RDX]
        lea     rdx, [r13 + task_message]
        mov     r8, r14
        call    app_copy_from_user
        test    eax, eax
        jnz     .signed
        mov     rax, [rbp + task_pid]
        mov     [r13 + task_message_sender], rax
        mov     [r13 + task_message_size], r14
        jmp     .ok
.receive:
        mov     r14, [rbp + task_message_size]
        lea     r13, [rbp + task_message]
        call    .copy_message
        test    rax, rax
        jle     .out
        mov     rdx, [rbp + task_message_sender]
        mov     [r12 + CPU_FRAME_RDX], rdx
        mov     qword [rbp + task_message_size], 0
        jmp     .out
.clipboard_set:
        mov     rdx, [r12 + CPU_FRAME_RDX]
        cmp     rdx, APP_MESSAGE_MAX
        ja      .invalid
        test    rdx, rdx
        jz      .clipboard_clear
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     r8d, CLIPBOARD_TEXT
        call    app_clipboard_push
        jmp     .out
.clipboard_clear:
        call    app_clipboard_clear
        jmp     .out
.clipboard_get:
        mov     ecx, [app_clip_count]
        xor     eax, eax
        test    ecx, ecx
        jz      .out
        dec     ecx
        mov     r8, [r12 + CPU_FRAME_RDX]
        test    r8, r8
        jz      .clipboard_overflow
        mov     rdx, [r12 + CPU_FRAME_RSI]
        call    app_clipboard_read
        jmp     .out
.clipboard_overflow:
        mov     eax, FS_EOVERFLOW
        jmp     .signed
.copy_message:
        sub     rsp, 40
        xor     eax, eax
        test    r14, r14
        jz      .copy_done
        mov     rax, FS_EOVERFLOW
        cmp     r14, [r12 + CPU_FRAME_RDX]
        ja      .copy_done
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r14
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .copy_error
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r13
        mov     r8, r14
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .copy_error
        mov     rax, r14
        jmp     .copy_done
.copy_error:
        cdqe
.copy_done:
        add     rsp, 40
        ret
.busy:
        mov     eax, FS_EBUSY
        jmp     .signed
.missing:
        mov     eax, APP_ENOENT
        jmp     .signed
.invalid:
        mov     eax, APP_EINVAL
.signed:
        cdqe
        jmp     .out
.ok:
        xor     eax, eax
.out:
        app_leave
        ret

; RCX = PID. RAX = live slot or zero.
app_task_lookup:
        test    rcx, rcx
        jz      .missing
        lea     rax, [app_task_slots]
        mov     edx, APP_PROCESS_LIMIT
.next:
        cmp     byte [rax + task_status], APP_TASK_LIVE
        jne     .advance
        cmp     [rax + task_pid], rcx
        je      .out
.advance:
        add     rax, APP_TASK_SIZE
        dec     edx
        jnz     .next
.missing:
        xor     eax, eax
.out:
        ret

; RCX = PID, RBP = the calling parent. Return matching record or zero.
app_task_find_exit:
        test    rcx, rcx
        jz      .missing
        mov     rdx, [rbp + task_pid]
        lea     rax, [app_exit_records]
        mov     r8d, APP_EXIT_COUNT
.scan:
        cmp     [rax], rcx
        jne     .next
        cmp     [rax + APP_EXIT_PARENT], rdx
        je      .out
.next:
        add     rax, APP_EXIT_SIZE
        dec     r8d
        jnz     .scan
.missing:
        xor     eax, eax
.out:
        ret

; RBP = loaded process, about to enter user mode for the first time.
app_task_record_start:
        mov     byte [rbp + task_started], 1
        jmp     app_task_notify_parent

; RBP = exiting process, R12 = result.
app_task_record_exit:
        mov     rcx, [rbp + task_parent]
        test    rcx, rcx
        jz      .out
        mov     eax, [app_next_exit]
        and     eax, APP_EXIT_COUNT - 1
        imul    eax, APP_EXIT_SIZE
        lea     rdx, [app_exit_records]
        mov     [rdx + rax + APP_EXIT_PARENT], rcx
        mov     rcx, [rbp + task_pid]
        mov     [rdx + rax], rcx
        mov     [rdx + rax + APP_EXIT_RESULT], r12
        mov     cl, [rbp + task_started]
        mov     [rdx + rax + APP_EXIT_STARTED], cl
        inc     dword [app_next_exit]
.out:

app_task_notify_parent:
        sub     rsp, 40
        mov     rcx, [rbp + task_parent]
        call    app_task_lookup
        test    rax, rax
        jz      .done
        mov     rcx, rax
        call    app_task_wake_waiters
.done:
        add     rsp, 40
        ret

; RCX = live task. Blocking callers recheck their condition on resume.
app_task_wake_waiters:
        lea     rdx, [rcx + task_threads]
        mov     ecx, APP_THREAD_LIMIT
.next:
        cmp     byte [rdx + thread_blocked], APP_THREAD_LINK_WAIT
        jne     .advance
        mov     byte [rdx + thread_blocked], 0
.advance:
        add     rdx, THREAD_SIZE
        dec     ecx
        jnz     .next
        ret

align 8
app_process_ops:
        dq app_h_process.spawn, app_h_process.self
        dq app_h_process.thread_create, app_h_process.thread_exit
        dq app_h_process.sleep, app_h_process.wait
        dq app_h_process.send, app_h_process.receive
        dq app_h_process.clipboard_set, app_h_process.clipboard_get
        dq app_h_process.spawn_console, app_h_process.wait_block
        dq app_futex_wait, app_futex_wake
        dq app_shared_open, app_shared_close
        dq app_shared_futex_wait, app_shared_futex_wake
        dq app_pipe_create, app_pipe_read, app_pipe_write
        dq app_pipe_close, app_pipe_transfer
        dq app_library_open, app_library_resolve, app_library_close
        dq app_h_process.spawn         ; APP_PROCESS_SPAWN_CHECKED
        dq app_sized_region_open, app_sized_region_close
        dq app_library_resolve_name
APP_PROCESS_OP_COUNT = ($ - app_process_ops) / 8


; Copy a NUL-terminated argument a page at a time. Once a terminator is
; found, the following page need not be mapped. The loader copies only
; the bytes through the terminator to the child.
app_read_argument:
        app_enter
        cld
        mov     r12,rcx
        lea     r13,[app_proc_buffer]
        mov     r14d,APP_ARGUMENT_MAX
.next:
        mov     ebx,r12d
        and     ebx,MM_PAGE_SIZE-1
        neg     ebx
        add     ebx,MM_PAGE_SIZE
        cmp     ebx,r14d
        cmova   ebx,r14d
        mov     rcx,r12
        mov     rdx,r13
        mov     r8d,ebx
        call    app_copy_from_user
        test    eax,eax
        jnz     .out
        mov     rdi,r13
        mov     ecx,ebx
        repne scasb
        je      .out
        add     r12,rbx
        add     r13,rbx
        sub     r14d,ebx
        jnz     .next
        mov     eax,APP_EINVAL
.out:
        app_leave
        ret
