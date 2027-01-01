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
        mov     rcx, [rbp + task_console_active]
        call    app_task_lookup
        test    rax, rax
        jnz     .busy
        cmp     qword [rbp + task_console_output + console_used], 0
        jne     .busy
        mov     ebx, APP_START_CONSOLE
        jmp     .spawn_load
.spawn_foreground:
        mov     rcx, rbp
        call    app_console_endpoint
        test    rax, rax
        jz      .invalid
        mov     r13, rax
        mov     ebx, APP_START_FOREGROUND
        jmp     .spawn_load
.spawn:
        xor     ebx, ebx
.spawn_load:
        ; 80.7 changes the path encoding only. Validate both full-width
        ; selectors before copying the argument or allocating a child,
        ; then follow the same checked/supervised paths as 70.7.
        mov     r15, [r12 + CPU_FRAME_RDI]
        xor     r14d, r14d
        cmp     r15, PROCESS_SPAWN_ENCODED
        jne     .spawn_argument
        mov     r14, [r12 + CPU_FRAME_R10]
        cmp     r14, FILE_PATH_UTF8
        ja      .invalid
        mov     r15d, PROCESS_SPAWN_IDENTIFIED
        cmp     qword [r12 + CPU_FRAME_R8], SPAWN_DEBUG
        ja      .invalid
        jb      .spawn_argument
        mov     r15d, PROCESS_SPAWN_SUSPENDED
.spawn_argument:
        mov     byte [app_proc_buffer], 0
        mov     rcx, [r12 + CPU_FRAME_RDX]
        test    rcx, rcx
        jz      .spawn_path
        call    app_read_argument
        test    eax,eax
        jnz     .signed
.spawn_path:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r14
        call    fsys_expand_input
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
        cmp     r15, PROCESS_SPAWN_SUSPENDED
        je      .checked_pid
        cmp     r15, PROCESS_SPAWN_IDENTIFIED
        je      .checked_pid
        cmp     r15, APP_PROCESS_SPAWN_CHECKED
        je      .checked_pid
        test    ebx, ebx
        jz      .out
        mov     [rbp + task_console_child], rax
        cmp     ebx, APP_START_FOREGROUND
        je      .delegate
        mov     [rbp + task_console_active], rax
        mov     qword [rbp + task_console_input + console_used], 0
        mov     qword [rbp + task_console_state], CONSOLE_BUSY
        jmp     .out
.delegate:
        ; Both processes share the frontend queues. Preserve unread output
        ; while transferring input ownership to the foreground child.
        mov     [r13 + task_console_active], rax
        jmp     .out
.checked_pid:
        mov     r13, rax
        ; Capture the main thread before the first yield. The child may
        ; already have exited by the time we inspect its loader status.
        mov     rcx,rax
        call    app_task_lookup
        test    rax,rax
        jz      .missing
        mov     r14,qword [rax+task_threads+thread_tid]
        cmp     r15,PROCESS_SPAWN_SUSPENDED
        jne     .start_live
        mov     byte [rax+task_debug_state],APP_DEBUG_STOPPED
        jmp     .start_live
.start_lookup:
        mov     rcx, r13
        call    app_task_lookup
        test    rax, rax
        jz      .start_record
.start_live:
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
        cmp     r15,APP_PROCESS_SPAWN_CHECKED
        je      .return_pid
        mov     [r12+CPU_FRAME_RDX],r14
.return_pid:
        mov     rax, r13
        jmp     .out
.self:
        mov     rax, [rbp + task_pid]
        mov     ecx, [app_thread_id]
        mov     [r12 + CPU_FRAME_RDX], rcx
        jmp     .out
.exec_path:
        cld
        lea     rdi, [rbp + task_path]
        mov     ecx, FS_PATH_MAX
        xor     eax, eax
        repne   scasb
        jne     .invalid
        mov     r13d, FS_PATH_MAX
        sub     r13d, ecx              ; includes the NUL
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     rax, rcx
        or      rax, rdx
        jz      .path_length
        cmp     rdx, r13
        jb      .path_overflow
        mov     rdx, r13
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [rbp + task_path]
        mov     r8, r13
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .signed
.path_length:
        lea     eax, [r13 - 1]
        jmp     .out
.path_overflow:
        mov     rax, FS_EOVERFLOW
        jmp     .out
.thread_create:
        mov     r13, [r12 + CPU_FRAME_RSI]
        mov     rax, [rbp+task_image_base]
        cmp     r13, rax
        jb      .invalid
        mov     edx,[rbp+task_rx_bytes]
        add     rax,rdx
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
        cmp     ebx, APP_INLINE_STACKS
        jb      .reset
        cmp     dword [rbp+task_stack_pages+(rbx-APP_INLINE_STACKS)*4],0
        jne     .busy
.reset:
        mov     rcx,r14
        call    app_cwd_inherit
        test    eax,eax
        jnz     .signed
        mov     rcx, r14
        call    app_thread_reset
        mov     [r14 + thread_ip], r13
        mov     rax, [r12 + CPU_FRAME_RDX]
        mov     [r14 + thread_argument], rax
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_THREAD_CREATE_IDENTIFIED
        jne     .default_stack
        mov     r15,[r12+CPU_FRAME_R10]
        cmp     r15,-1
        jne     .stack_base
        ; Original 51.1 supplies just the exclusive top. Find the last
        ; block head at or below top-1, then apply all normal checks.
        mov     rcx,[r12+CPU_FRAME_R8]
        dec     rcx
        mov     r15,MM_NATIVE_BLOCK_BASE
        sub     rcx,r15
        mov     rax,MM_NATIVE_BLOCK_BYTES
        cmp     rcx,rax
        jae     .invalid
        shr     rcx,MM_PAGE_SHIFT
.find_stack:
        call    app_block_lookup
        test    eax,eax
        jne     .stack_found
        dec     ecx
        jns     .find_stack
        jmp     .missing
.stack_found:
        shl     rcx,MM_PAGE_SHIFT
        add     r15,rcx
.stack_base:
        test    r15,r15
        jnz     .custom_stack
        cmp     qword [r12+CPU_FRAME_R8],0
        jne     .invalid
.default_stack:
        cmp     ebx, APP_INLINE_STACKS
        jb      .inline
        lea     edi,[rbx-APP_INLINE_STACKS]
        lea     rsi,[rbp+task_stack_pages+rdi*4]
        imul    edi,MM_NATIVE_STACK_STRIDE
        mov     rax,MM_NATIVE_STACK_BASE+MM_PAGE_SIZE
        add     rdi,rax
        mov     ecx,APP_STACK_PAGES
        call    app_region_grow
        test    rax,rax
        js      .signed
        add     rax,APP_USER_STACK_SIZE
        jmp     .clear_stack
.inline:
        mov     rax, APP_USER_STACK_TOP
        imul    ecx, ebx, APP_USER_STACK_SIZE
        sub     rax, rcx
.clear_stack:
        mov     [r14 + thread_user_rsp], rax
        lea     rdi, [rax - APP_USER_STACK_SIZE]
        mov     ecx, APP_USER_STACK_SIZE / 8
        xor     eax, eax
        rep     stosq
        jmp     .publish
.custom_stack:
        ; Require the exact head of a live private allocation. Its full
        ; mapped span is dedicated to this worker until thread_live clears.
        mov     rax,MM_NATIVE_BLOCK_BASE
        mov     rcx,r15
        sub     rcx,rax
        mov     rax,MM_NATIVE_BLOCK_BYTES
        cmp     rcx,rax
        jae     .invalid
        test    ecx,MM_PAGE_SIZE-1
        jnz     .invalid
        shr     rcx,MM_PAGE_SHIFT
        call    app_block_lookup
        mov     edx,eax
        test    edx,edx
        jz      .missing
        ; An explicit stack must be fully backed before publication.
        lea     r9d,[rcx+rdx]
        mov     r10d,edx
.stack_reservation:
        call    app_block_lookup
        jc      .invalid
        inc     ecx
        cmp     ecx,r9d
        jb      .stack_reservation
        mov     edx,r10d
        shl     rdx,MM_PAGE_SHIFT
        add     rdx,r15
        mov     rax,[r12+CPU_FRAME_R8]
        test    rax,rax
        cmovz   rax,rdx
        test    al,7
        jnz     .invalid
        cmp     rax,rdx
        ja      .invalid
        lea     rcx,[r15+MM_PAGE_SIZE]
        cmp     rax,rcx
        jb      .invalid
        lea     rcx,[rbp+task_threads]
        mov     r8d,APP_THREAD_LIMIT
.stack_owner:
        cmp     byte [rcx+thread_live],0
        je      .stack_next
        cmp     [rcx+thread_stack_block],r15
        je      .busy
        mov     r9,[rcx+thread_ipc_va]
        cmp     r9,rdx
        jae     .stack_next
        add     r9,[rcx+thread_ipc_size]
        cmp     r9,r15
        ja      .busy
.stack_next:
        add     rcx,THREAD_SIZE
        dec     r8d
        jnz     .stack_owner
        mov     [r14+thread_stack_block],r15
        mov     [r14+thread_stack_end],rdx
        mov     [r14+thread_user_rsp],rax
.publish:
        mov     byte [r14 + thread_live], 1
        mov     eax, ebx
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_THREAD_CREATE_IDENTIFIED
        jne     .out
        mov     [r12+CPU_FRAME_RDX],rax
        mov     rax,[r14+thread_tid]
        jmp     .out
.thread_terminate:
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    app_thread_lookup
        test    rax,rax
        jz      .missing
        test    r8d,r8d
        jnz     .worker
        ; The initial thread owns the native process lifetime.
        cmp     rdx,rbp
        je      .deny_main
        mov     byte [rdx+window_close],1
        jmp     .ok
.deny_main:
        mov     eax,APP_EPERM
        jmp     .signed
.worker:
        cmp     rax,[app_thread_running]
        je      .thread_exit
        mov     r13,rax
        mov     rbp,rdx
        mov     r14,[r13+thread_smp_cpu]
        test    r14,r14
        jz      .detach
        ; A remote target may still be executing in a different root.
        ; Collect its final frame without dispatching a pending syscall.
        call    app_smp_quiesce
        test    eax,eax
        jnz     .busy
        call    app_smp_collect
.detach:
        mov     rcx,r13
        call    app_thread_regions_release
        test    eax,eax
        jnz     .signed
        cmp     byte [r13+thread_blocked],APP_THREAD_FUTEX_WAIT
        jne     .retire
        mov     rcx,r13
        mov     eax,APP_EFAULT
        call    app_futex_complete
.retire:
        ; A runnable waiter can still own the next turn in a pipe queue.
        mov     rcx,r13
        call    app_pipe_cancel_thread
        ; Other waits are slot-local. Clear them before publishing the
        ; free slot, including the IPC alias used by foreign senders.
        mov     rcx,r13
        call    app_thread_window_release
        app_ipc_detach r13
        mov     byte [r13+thread_blocked],0
        mov     byte [r13+thread_live],0
        ; Foreign kills cannot unmap pages from the caller's address space.
        mov     dword [rbp+task_stack_sweep],1
        cmp     rbp,[app_task_running]
        jne     .ok
        call    app_release_dead_stacks
        jmp     .ok
.thread_exit:
        cmp     dword [app_thread_id], 0
        je      .invalid
        mov     rcx,[app_thread_running]
        call    app_thread_regions_release
        test    eax,eax
        jnz     .signed
        mov     rcx,[app_thread_running]
        call    app_thread_window_release
        mov     rax, [app_thread_running]
        app_ipc_detach rax
        mov     byte [rax + thread_live], 0
        call    app_release_dead_stacks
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
.child_control:
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    app_task_lookup
        test    rax,rax
        jz      .missing
        mov     rcx,[rbp+task_pid]
        cmp     [rax+task_parent],rcx
        jne     .missing
        cmp     byte [rax+task_debug_state],0
        je      .missing
        cmp     byte [rax+task_started],0
        je      .missing
        cmp     byte [rax+window_close],0
        jne     .missing
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_CHILD_STEP
        je      app_child_step
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_CHILD_STATUS
        jne     .child_read
        movzx   eax,byte [rax+task_debug_state]
        jmp     .out
.child_read:
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_CHILD_READ
        je      app_child_read
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_CHILD_CHECK_TARGET
        je      app_child_context
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_CHILD_RUN_UNTIL
        je      app_child_context
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_CHILD_RUN_TO
        je      app_child_context
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_CHILD_SET_REGISTER
        je      app_child_context
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_CHILD_CONTEXT
        je      app_child_context
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,CHILD_TERMINATE
        je      .kill_child
        xor     ecx,ecx
        cmp     rdx,CHILD_DETACH
        je      .child_state
        mov     ecx,APP_DEBUG_STOPPED
        cmp     rdx,CHILD_SUSPEND
        je      .child_state
        mov     ecx,APP_DEBUG_RUNNING
        cmp     rdx,CHILD_RESUME
        jne     .invalid
.child_state:
        cmp     byte [rax+task_debug_state],APP_DEBUG_STEP
        jne     .set_state
        call    app_step_cancel
.set_state:
        mov     [rax+task_debug_state],cl
        jmp     .ok
.kill_child:
        mov     byte [rax+window_close],1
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
.thread_self:
        mov     ecx,[app_thread_id]
        mov     [r12+CPU_FRAME_RDX],rcx
        mov     rax, [app_thread_running]
        mov     rax, [rax + thread_tid]
        jmp     .out
.thread_lookup:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    app_task_lookup
        test    rax,rax
        jz      .missing
        mov     rdx, [r12 + CPU_FRAME_RDX]
        cmp     rdx,-1
        jne     .lookup_index
        ; One BSP snapshot, even when workers create more workers.
        lea     rcx,[rax+task_threads+THREAD_SIZE]
        mov     edx,APP_THREAD_LIMIT-1
        xor     eax,eax
.count_workers:
        cmp     byte [rcx+thread_live],1
        sbb     eax,-1
        add     rcx,THREAD_SIZE
        dec     edx
        jnz     .count_workers
        jmp     .out
.lookup_index:
        cmp     rdx, APP_THREAD_LIMIT
        jae     .invalid
        imul    edx, THREAD_SIZE
        cmp     byte [rax + rdx + task_threads + thread_live], 0
        je      .missing
        mov     rax, qword [rax + rdx + task_threads + thread_tid]
        jmp     .out
.thread_priority:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rax, [app_thread_running]
        cmp     rcx, -1
        je      .priority_found
        call    app_thread_lookup
        test    rax, rax
        jz      .missing
.priority_found:
        movzx   ecx, byte [rax + thread_priority]
        cmp     qword [r12 + CPU_FRAME_RDI], PROCESS_THREAD_SET_PRIORITY
        jne     .priority_return
        mov     rdx, [r12 + CPU_FRAME_RDX]
        cmp     rdx, 255
        ja      .invalid
        ; All scheduler decisions and syscalls are serialized on the BSP.
        mov     [rax + thread_priority], dl
        mov     [rax + thread_priority_left], dl
.priority_return:
        mov     eax, ecx
        jmp     .out
.thread_owner:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    app_thread_lookup
        test    rax,rax
        jz      .missing
        mov     [r12 + CPU_FRAME_RDX], r8
        mov     rax, [rdx + task_pid]
        jmp     .out
.thread_send:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    app_thread_lookup
        test    rax,rax
        jz      .missing
        lea     r13, [rax + thread_message]
        mov     r15, [app_thread_running]
        mov     r15, [r15 + thread_tid]
        jmp     .deliver
.send:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    app_task_lookup
        test    rax, rax
        jz      .missing
        lea     r13, [rax + task_message]
        mov     r15, [rbp + task_pid]
.deliver:
        cmp     qword [r13 + APP_MESSAGE_MAX], 0
        jne     .busy
        mov     r14, [r12 + CPU_FRAME_R10]
        test    r14, r14
        jz      .invalid
        cmp     r14, APP_MESSAGE_MAX
        ja      .invalid
        mov     rcx, [r12 + CPU_FRAME_RDX]
        mov     rdx, r13
        mov     r8, r14
        call    app_copy_from_user
        test    eax, eax
        jnz     .signed
        mov     [r13 + APP_MESSAGE_MAX + 8], r15
        mov     [r13 + APP_MESSAGE_MAX], r14
        jmp     .ok
.thread_receive:
        mov     r13, [app_thread_running]
        add     r13, thread_message
        jmp     .read_mailbox
.receive:
        lea     r13, [rbp + task_message]
.read_mailbox:
        mov     r14, [r13 + APP_MESSAGE_MAX]
        call    .copy_message
        test    rax, rax
        jle     .out
        mov     rdx, [r13 + APP_MESSAGE_MAX + 8]
        mov     [r12 + CPU_FRAME_RDX], rdx
        mov     qword [r13 + APP_MESSAGE_MAX], 0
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
        jmp     .check_output
.copy_fixed:
        sub     rsp,40
.check_output:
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

assert task_message_size-task_message = APP_MESSAGE_MAX
assert thread_message_size-thread_message = APP_MESSAGE_MAX
assert task_message_sender-task_message = APP_MESSAGE_MAX+8
assert thread_message_sender-thread_message = APP_MESSAGE_MAX+8

; RCX = TID. RAX = live thread or zero, RDX = owner, R8 = slot.
app_thread_lookup:
        lea     rdx,[app_task_slots]
        mov     r9d,APP_PROCESS_LIMIT
.task:
        cmp     byte [rdx+task_status],APP_TASK_LIVE
        jne     .next
        lea     rax,[rdx+task_threads]
        xor     r8d,r8d
.thread:
        cmp     byte [rax+thread_live],0
        je      .advance
        cmp     [rax+thread_tid],rcx
        je      .found
.advance:
        add     rax,THREAD_SIZE
        inc     r8d
        cmp     r8d,APP_THREAD_LIMIT
        jb      .thread
.next:
        add     rdx,APP_TASK_SIZE
        dec     r9d
        jnz     .task
        xor     eax,eax
.found:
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
        ; A dead supervisor must not leave suspended tasks behind.
        mov     rcx,[rbp+task_pid]
        lea     rax,[app_task_slots]
        mov     edx,APP_PROCESS_LIMIT
.children:
        cmp     byte [rax+task_status],APP_TASK_LIVE
        jne     .next_child
        cmp     byte [rax+task_debug_state],0
        je      .next_child
        cmp     [rax+task_parent],rcx
        jne     .next_child
        mov     byte [rax+window_close],1
.next_child:
        add     rax,APP_TASK_SIZE
        dec     edx
        jnz     .children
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
        dq app_h_process.spawn_foreground
assert ($ - app_process_ops) / 8 = PROCESS_EXEC_PATH
        dq app_h_process.exec_path
assert ($ - app_process_ops) / 8 = PROCESS_LIBRARY_EXPORT_NAME
        dq app_library_export_name
assert ($ - app_process_ops) / 8 = PROCESS_THREAD_SELF
        dq app_h_process.thread_self,app_h_process.thread_send,app_h_process.thread_receive
        dq app_h_process.thread_owner,app_h_process.thread_lookup
assert ($ - app_process_ops) / 8 = PROCESS_SPAWN_IDENTIFIED
        dq app_h_process.spawn
assert ($ - app_process_ops) / 8 = PROCESS_THREAD_GET_PRIORITY
        dq app_h_process.thread_priority
assert ($ - app_process_ops) / 8 = PROCESS_THREAD_SET_PRIORITY
        dq app_h_process.thread_priority
assert ($ - app_process_ops) / 8 = PROCESS_NAMED_REGION_OPEN
        dq app_named_region
assert ($ - app_process_ops) / 8 = PROCESS_NAMED_REGION_CLOSE
        dq app_named_region
assert ($ - app_process_ops) / 8 = PROCESS_IPC_REGISTER
        dq app_ipc_register
assert ($ - app_process_ops) / 8 = PROCESS_IPC_SEND
        dq app_ipc_send
assert ($ - app_process_ops) / 8 = PROCESS_RING_ALLOC
        dq app_ring_alloc
assert ($ - app_process_ops) / 8 = PROCESS_RING_FREE
        dq app_ring_free
assert ($ - app_process_ops) / 8 = PROCESS_HEAP_INIT
        dq app_block_capacity, app_block_alloc, app_block_free, app_block_resize
assert ($ - app_process_ops) / 8 = PROCESS_BLOCK_RESIZE + 1
assert ($ - app_process_ops) / 8 = PROCESS_LOAD_FILE
        dq app_block_load_file
assert ($ - app_process_ops) / 8 = PROCESS_THREAD_TERMINATE
        dq app_h_process.thread_terminate
assert ($ - app_process_ops) / 8 = PROCESS_HOTKEY_REGISTER
        dq app_process_hotkey
assert ($ - app_process_ops) / 8 = PROCESS_HOTKEY_UNREGISTER
        dq app_process_hotkey
assert ($ - app_process_ops) / 8 = PROCESS_THREAD_CREATE_IDENTIFIED
        dq app_h_process.thread_create
assert ($ - app_process_ops) / 8 = PROCESS_SIGNAL_SEND
        dq app_signal_send
assert ($ - app_process_ops) / 8 = PROCESS_SIGNAL_WAIT
        dq app_signal_wait
assert ($ - app_process_ops) / 8 = PROCESS_EXCEPTION_HANDLER
        dq app_exception_handler
assert ($ - app_process_ops) / 8 = PROCESS_EXCEPTION_STATE
        dq app_exception_state
assert ($ - app_process_ops) / 8 = PROCESS_BLOCK_DECOMMIT
        dq app_block_decommit
assert ($ - app_process_ops) / 8 = PROCESS_SPAWN_SUSPENDED
        dq app_h_process.spawn
assert ($ - app_process_ops) / 8 = PROCESS_CHILD_CONTROL
        dq app_h_process.child_control
assert ($ - app_process_ops) / 8 = PROCESS_FUTEX_CREATE
        dq app_futex_create, app_futex_destroy
assert ($ - app_process_ops) / 8 = PROCESS_FUTEX_WAIT_HANDLE
        dq app_futex_wait_handle, app_futex_wake_handle
assert ($ - app_process_ops) / 8 = PROCESS_THREAD_REGION_OPEN
        dq app_named_region, app_named_region
assert ($ - app_process_ops) / 8 = PROCESS_THREAD_SLOT
        dq app_thread_slot,app_thread_slot_info
assert ($ - app_process_ops) / 8 = PROCESS_CHILD_CONTEXT
        dq app_h_process.child_control
assert ($ - app_process_ops) / 8 = PROCESS_CHILD_READ
        dq app_h_process.child_control
assert ($ - app_process_ops) / 8 = PROCESS_LOAD_FILE_ENCODED
        dq app_block_load_file_encoded
assert ($ - app_process_ops) / 8 = PROCESS_SET_CWD
        dq app_set_cwd,app_get_cwd
assert ($ - app_process_ops) / 8 = PROCESS_LIBRARY_OPEN_ENCODED
        dq app_library_open_encoded
assert ($ - app_process_ops) / 8 = PROCESS_SPAWN_ENCODED
        dq app_h_process.spawn
assert ($ - app_process_ops) / 8 = PROCESS_GET_CWD_BOUNDED
        dq app_get_cwd
assert ($ - app_process_ops) / 8 = PROCESS_CHILD_STEP
        dq app_h_process.child_control
assert ($ - app_process_ops) / 8 = PROCESS_CHILD_STATUS
        dq app_h_process.child_control
assert ($ - app_process_ops) / 8 = PROCESS_CHILD_SET_REGISTER
        dq app_h_process.child_control
assert ($ - app_process_ops) / 8 = PROCESS_CHILD_RUN_TO
        dq app_h_process.child_control
assert ($ - app_process_ops) / 8 = PROCESS_SOCKET_PAIR
        dq app_socket_pair
assert ($ - app_process_ops) / 8 = PROCESS_SOCKET_PEEK
        dq app_socket_peek
assert ($ - app_process_ops) / 8 = PROCESS_CHILD_RUN_UNTIL
        dq app_h_process.child_control
assert ($ - app_process_ops) / 8 = PROCESS_CHILD_CHECK_TARGET
        dq app_h_process.child_control
assert ($ - app_process_ops) / 8 = PROCESS_IPC_REGISTER_PID
        dq app_ipc_register
assert ($ - app_process_ops) / 8 = PROCESS_IPC_JOIN
        dq app_ipc_join
assert ($ - app_process_ops) / 8 = PROCESS_PIPE_MODE
        dq app_pipe_mode
assert ($ - app_process_ops) / 8 = PROCESS_LIBRARY_OPEN_MEMORY
        dq app_library_open_memory
assert ($ - app_process_ops) / 8 = PROCESS_RANDOM_BYTES
        dq app_random_bytes
assert ($ - app_process_ops) / 8 = PROCESS_BLOCK_RESERVE
        dq app_block_reserve
assert ($ - app_process_ops) / 8 = PROCESS_REGION_PUBLISH
        dq app_region_publish
assert ($ - app_process_ops) / 8 = PROCESS_BLOCK_ALIGNED
        dq app_block_aligned
assert ($ - app_process_ops) / 8 = PROCESS_BLOCK_SIZE
        dq app_block_size
APP_PROCESS_OP_COUNT = ($ - app_process_ops) / 8

include 'random.inc'
include 'current-dir.inc'

include 'child-context.inc'
include 'child-step.inc'
include 'process-hotkeys.inc'
include 'ipc.inc'
include 'signals.inc'
include 'exceptions.inc'
include 'ring-memory.inc'
include 'memory-blocks.inc'


; Copy a NUL-terminated argument a page at a time. Once a terminator is
; found, the following page need not be mapped. The loader copies only
; the bytes through the terminator to the child.
app_read_argument:
        mov     edx, APP_ARGUMENT_MAX
; RCX = user string, EDX = bound including NUL, destination app_proc_buffer.
app_read_bounded_string:
        app_enter
        cld
        mov     r12,rcx
        lea     r13,[app_proc_buffer]
        mov     r14d,edx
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
