; The BSP schedules the regular desktop and delegates user slices to APs.
; Each process owns its page tables. BSP kernel work quiesces its AP users.

APP_TASK_EMPTY = 0
APP_TASK_LIVE = 1
APP_TASK_FAILED = 2
APP_PROCESS_LIMIT = SYSTEM_MAX_PROCESSES
; The original desktop apps retain dedicated slots. Further catalog
; entries use the same pool as apps launched by Files, Run or Shell.
APP_MENU_RESERVED = 7
APP_THREAD_LINK_WAIT = 1
APP_THREAD_EVENT_WAIT = 2
APP_THREAD_FUTEX_WAIT = 3
APP_THREAD_PIPE_WAIT = 4
APP_THREAD_LIMIT = 4
APP_ARGUMENT_MAX = MM_PAGE_SIZE
APP_SHORT_ARGUMENT_MAX = 128
APP_MESSAGE_MAX = 128
APP_USER_ARGUMENT = APP_USER_STACK_TOP - APP_THREAD_LIMIT * APP_USER_STACK_SIZE - MM_PAGE_SIZE
APP_EXEC_MAGIC = 'K64APP01'
APP_EXEC_HEADER_SIZE = 24
APP_EXEC_LONG_ARGUMENTS = 1
APP_TASK_KEY_WORDS = 6
APP_TASK_FX_SIZE = 512
APP_TASK_FX_MXCSR = 24

; Measure each slice on the logical CPU that runs it.
macro app_read_tsc
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
end macro

virtual at 0
        thread_live      db ?
        thread_frame_ready db ?
        thread_blocked   db ?
        thread_futex_shared db ?
        thread_event_mask dw ?
        align 4
        thread_futex_result dd ?
        align 8
        thread_rsp       dq ?
        thread_smp_cpu   dq ?
        thread_started_tsc dq ?
        thread_runtime_tsc dq ?
        thread_wake      dq ?
        thread_pcm_volume_seen dq ?
        thread_ip        dq ?
        thread_user_rsp  dq ?
        thread_argument  dq ?
        thread_futex_word dq ?
        thread_pipe_handle dq ?
        thread_event_child dq ?
        thread_fs_base   dq ?
        thread_gs_base   dq ?
        thread_fs_sel    dw ?
        thread_gs_sel    dw ?
        align 16
        thread_fx:
                         rb APP_TASK_FX_SIZE
        thread_stack     rb APP_SYSCALL_STACK
        THREAD_SIZE = $
end virtual

virtual at 0
        task_pid         dq ?
        task_parent      dq ?
        task_console_owner dq ?
        task_console_child dq ?
        task_console_input rb CONSOLE_QUEUE_SIZE
        task_console_output rb CONSOLE_QUEUE_SIZE
        task_status      db ?
        task_legacy      db ?
        task_focus_lost  db ?
        window_mode      db ?
        window_restore   db ?
        window_close     db ?
        window_pressed   db ?
        window_dirty     db ?
        window_layer     db ?
        window_close_events db ?
        window_close_pending db ?
        task_started     db ?
        window_withdrawn db ?
        align 4
        window_pixels    dq ?
        window_pool      dd ?            ; 0 embedded, 1 medium, 2 full desktop
        window_left      dd ?
        window_top       dd ?
        window_width     dd ?
        window_height    dd ?
        window_grab_x    dd ?
        window_grab_y    dd ?
        window_scroll    dd ?            ; unread signed wheel steps
        window_scroll_xy dd ?
        window_hscroll   dd ?
        window_hscroll_xy dd ?
        window_click_xy  dd ?
        window_shape_cols dd ?
        window_shape_rows dd ?
        window_shape_scale db ?
        align 8
        window_shape_mask dq ?
        window_click_tick dq ?
        window_behind    dq ?
        task_title       dq ?
        window_caption   rb WINDOW_TITLE_MAX + 1
        task_pml4        dq ?
        task_low_pdpt    dq ?
        task_smp_count   dd ?
        task_smp_poll    dd ?
        align 8
        task_workspace_base dq ?
        task_code_pages  dd ?
        task_workspace_pages dd ?
        task_heap_pages  dd ?
        task_thread_next dd ?
        task_shared_pages dd ?
        task_shared_regions dd ?
        align 8
        task_libraries   rb MM_NATIVE_LIBRARY_SLOTS * APP_LIBRARY_SLOT_BYTES
        task_runtime_tsc dq ?
        task_last_tick   dq ?
        task_keys        rq APP_TASK_KEY_WORDS
        task_path        rb FS_PATH_MAX
        task_argument    rb APP_ARGUMENT_MAX
        task_argument_bytes dd ?
        align 8
        task_message     rb APP_MESSAGE_MAX
        task_message_size dq ?
        task_message_sender dq ?
        task_loader      rb APP_TASK_STATE_SIZE
        task_fds         rb FS_MAX_FDS * FS_FD_SIZE
        task_fs_stream   rb FS_STREAM_SIZE
        task_pages       rq APP_LOAD_PAGES
        align 16
        task_threads     rb THREAD_SIZE * APP_THREAD_LIMIT
        window_cursor_shape dq ?
        window_cursor_region dq ?
        window_cursor_pixels rd WINDOW_CURSOR_MAX * WINDOW_CURSOR_MAX
        task_surface     rd APP_SURFACE_PIXELS
        align 16
        task_loader_stack rb 16384
        task_loader_top:
        APP_TASK_SIZE = $
end virtual

; Install runtime hooks before any process enters ring 3.
app_runtime_init:
        app_enter
        mov     rax, [cpu_tss_rsp0]
        mov     [app_task_host_rsp0], rax
        mov     rax, [mm_vmm_state + MM_VMM_STATE.root_phys]
        mov     rax, [rax]
        and     rax, [mm_vmm_state + MM_VMM_STATE.pa_mask]
        cmp     qword [rax + MM_USER_PDPT_INDEX * 8], 0
        jne     .out
        lea     r12, [app_runtime_handlers]
        xor     ebx, ebx
.install:
        mov     ecx, [r12]
        mov     rdx, [r12 + 8]
        call    cpu_syscall_set_handler
        test    eax, eax
        jnz     .rollback
        add     r12, 16
        inc     ebx
        cmp     ebx, APP_RUNTIME_HANDLER_COUNT
        jb      .install
        lea     rcx, [app_h_fault]
        call    cpu_user_fault_set_handler
        test    eax, eax
        jnz     .rollback
        ; x86-64 guarantees FXSR. Use the legacy x87/SSE context for
        ; the current QEMU CPU and start it even if firmware used TS.
        mov     rax, cr0
        and     rax, not ((1 shl 2) or (1 shl 3)) ; EM, TS
        mov     cr0, rax
        mov     rax, cr4
        or      rax, 1 shl 9                    ; OSFXSR
        mov     cr4, rax
        mov     byte [app_tasks_ready], 1
        jmp     .out
.rollback:
        test    ebx, ebx
        jz      .out
        dec     ebx
        sub     r12, 16
        mov     ecx, [r12]
        xor     edx, edx
        call    cpu_syscall_set_handler
        jmp     .rollback
.out:
        app_leave
        ret

; ecx = one-based catalog ID. A second launch raises the existing window.
app_task_start:
        app_enter
        lea     eax, [ecx - 1]
        cmp     eax, DESKTOP_APP_COUNT
        jae     .out
        imul    ebx, eax, APP_CATALOG_ENTRY_BYTES
        lea     rdx, [app_catalog]
        mov     rcx, [rdx + rbx]
        mov     r8, [rdx + rbx + 8]
        mov     rdx, [rdx + rbx + 16]
        cmp     eax, APP_MENU_RESERVED
        jae     .shared
        imul    eax, APP_TASK_SIZE
        lea     rbp, [app_task_slots + rax]
        cmp     byte [rbp + task_status], APP_TASK_LIVE
        je      .raise
        mov     r9, rbp
        jmp     .launch
.shared:
        lea     rbp, [app_task_slots + APP_MENU_RESERVED * APP_TASK_SIZE]
        mov     ebx, APP_PROCESS_LIMIT - APP_MENU_RESERVED
.find:
        cmp     byte [rbp + task_status], APP_TASK_LIVE
        jne     .next
        cmp     [rbp + task_title], r8
        je      .raise
.next:
        add     rbp, APP_TASK_SIZE
        dec     ebx
        jnz     .find
        xor     r9d, r9d
.launch:
        xor     r10d, r10d
        call    app_task_start_path
        jmp     .out
.raise:
        call    app_window_raise
.out:
        app_leave
        ret

; Kernel path, optional argument/title, preferred slot, R10D console flag.
; Returns a PID or a signed error. Executable validation runs in the
; child, with its own address space and descriptors.
app_task_start_path:
        app_enter
        mov     r12, rcx
        mov     r13, rdx
        mov     r14, r8
        mov     [rsp + 32], r10d
        cmp     byte [app_tasks_ready], 1
        jne     .notready
        mov     dword [rsp + 36],1
        test    r13,r13
        jz      .find_slot
        cld
        mov     rdi,r13
        mov     ecx,APP_ARGUMENT_MAX
        xor     eax,eax
        repne scasb
        jne     .invalid_argument
        mov     eax,APP_ARGUMENT_MAX
        sub     eax,ecx
        mov     [rsp + 36],eax
.find_slot:
        mov     rbp, r9
        test    rbp, rbp
        jnz     .preferred
        lea     rbp, [app_task_slots + APP_MENU_RESERVED * APP_TASK_SIZE]
        mov     ebx, APP_PROCESS_LIMIT - APP_MENU_RESERVED
.find:
        cmp     byte [rbp + task_status], APP_TASK_EMPTY
        je      .initialize
        add     rbp, APP_TASK_SIZE
        dec     ebx
        jnz     .find
        jmp     .full
.preferred:
        cmp     byte [rbp + task_status], APP_TASK_EMPTY
        jne     .full
.initialize:
        mov     rdi, rbp
        mov     ecx, task_loader_stack / 8
        xor     eax, eax
        cld
        rep     stosq
        call    pmm_alloc_page
        test    eax, eax
        jnz     .full
        mov     [rbp + task_pml4], rdx
        call    pmm_alloc_page
        test    eax, eax
        jnz     .free_root
        mov     [rbp + task_low_pdpt], rdx
        lea     rdi, [rbp + task_path]
        mov     rsi, r12
        mov     r15, rdi
.path:
        lodsb
        stosb
        test    al, al
        jz      .argument
        cmp     al, '/'
        jne     .path
        mov     r15, rdi
        jmp     .path
.argument:
        mov     ecx,[rsp + 36]
        mov     [rbp + task_argument_bytes],ecx
        test    r13,r13
        jz      .title
        mov     rsi,r13
        lea     rdi,[rbp + task_argument]
        rep movsb
.title:
        test    r14, r14
        cmovz   r14, r15
        mov     [rbp + task_title], r14
        ; Only the original CHIP-8 binary on the system volume has
        ; a legacy headerless entry, including an explicit 0: prefix.
        mov     rcx, r12
        call    fs_path_volume
        test    eax, eax
        jnz     .parent
        test    edx, edx
        jnz     .parent
        mov     rsi, rcx
        lea     rdi, [app_program_path]
        mov     ecx, app_program_path_end - app_program_path
        repe cmpsb
        sete    [rbp + task_legacy]
.parent:
        mov     rax, [app_task_running]
        test    rax, rax
        jz      .main
        mov     rax, [rax + task_pid]
        mov     [rbp + task_parent], rax
        cmp     dword [rsp + 32], 0
        je      .main
        mov     [rbp + task_console_owner], rax
.main:
        lea     rcx, [rbp + task_threads]
        call    app_thread_reset
        mov     byte [rcx + thread_live], 1
        mov     rax, APP_USER_STACK_TOP
        mov     [rcx + thread_user_rsp], rax
        mov     dword [rbp + window_left], APP_BLIT_DST_X
        mov     dword [rbp + window_top], APP_WINDOW_TITLE_Y
        lea     rax, [rbp + task_surface]
        mov     [rbp + window_pixels], rax
        mov     dword [rbp + window_width], APP_FB_WIDTH
        mov     dword [rbp + window_height], APP_FB_HEIGHT
        cmp     qword [app_window_front], 0
        je      .publish
        mov     dword [rbp + window_left], 320
        mov     dword [rbp + window_top], 320
.publish:
        inc     qword [app_next_pid]
        mov     rax, [app_next_pid]
        mov     [rbp + task_pid], rax
        mov     byte [rbp + task_status], APP_TASK_LIVE
        inc     qword [desktop_test_app_runs]
        cmp     qword [rbp + task_console_owner], 0
        jne     .pid
        call    app_window_raise
.pid:
        mov     rax, [rbp + task_pid]
        jmp     .out
.free_root:
        mov     rcx, [rbp + task_pml4]
        call    pmm_free_page
        test    eax, eax
        jnz     .quarantine_root
        mov     qword [rbp + task_pml4], 0
        jmp     .full
.quarantine_root:
        mov     byte [rbp + task_status], APP_TASK_FAILED
.full:
        mov     rax, APP_ENOMEM
        jmp     .out
.invalid_argument:
        mov     rax,APP_EINVAL
        jmp     .out
.notready:
        mov     rax, APP_ENOTREADY
.out:
        app_leave
        ret

; Dispatch at most one slice per live task per timer tick. Window close
; and first entry can dispatch immediately.
app_tasks_pump:
        app_enter
        lea     rbp, [app_task_slots]
        mov     ebx, APP_PROCESS_LIMIT
.next:
        cmp     byte [rbp + task_status], APP_TASK_LIVE
        jne     .advance
        cmp     dword [rbp+task_smp_count], 0
        je      .local
        call    app_smp_find_returned
        jnc     .remote
.local:
        mov     rax, [rbp + task_low_pdpt]
        cmp     qword [rax + MM_USER_PDPT_INDEX * 8], 0
        je      .dispatch
        cmp     byte [rbp + window_close], 0
        jne     .dispatch
        cmp     byte [rbp + window_pressed], 0
        jne     .dispatch
        mov     rax, [irq_tick_count]
        cmp     [rbp + task_last_tick], rax
        je      .advance
.dispatch:
        mov     r14d, APP_THREAD_LIMIT
.thread:
        mov     eax, [rbp + task_thread_next]
        lea     edx, [rax + 1]
        and     edx, APP_THREAD_LIMIT - 1
        mov     [rbp + task_thread_next], edx
        imul    eax, THREAD_SIZE
        lea     r13, [rbp + task_threads + rax]
        cmp     qword [r13+thread_smp_cpu], 0
        jne     .next_thread
        cmp     byte [rbp + window_close], 0
        jne     .run
        cmp     byte [r13 + thread_live], 0
        je      .next_thread
        cmp     byte [r13 + thread_blocked], APP_THREAD_EVENT_WAIT
        je      .event_wait
        cmp     byte [r13 + thread_blocked], APP_THREAD_FUTEX_WAIT
        je      .check_deadline
        cmp     byte [r13 + thread_blocked], 0
        jne     .next_thread
.check_deadline:
        mov     rax, [irq_tick_count]
        cmp     [r13 + thread_wake], rax
        jbe     .run
        jmp     .next_thread
.event_wait:
        call    app_event_status
        jnc     .run
.next_thread:
        dec     r14d
        jnz     .thread
        jmp     .advance
.run:
        mov     eax, [rbp + task_thread_next]
        dec     eax
        and     eax, APP_THREAD_LIMIT - 1
        mov     [app_thread_id], eax
        call    app_task_run
        jmp     .advance
.remote:
        mov     r13, [r14+APP_SMP_THREAD]
        cmp     byte [rbp+window_close], 0
        jne     .remote_service
        cmp     qword [r14+APP_SMP_FRAME+CPU_FRAME_VECTOR], APP_SMP_TIMER
        jne     .remote_service
        call    app_smp_collect
        mov     byte [r13+thread_frame_ready], 1
        jmp     .advance
.remote_service:
        mov     eax, [r14+APP_SMP_THREAD_ID]
        mov     [app_thread_id], eax
        call    app_task_run
.advance:
        call    app_smp_fill_task
        add     rbp, APP_TASK_SIZE
        dec     ebx
        jnz     .next
        app_leave
        ret

; rbp = task. The loader's working state and FS slots are projected into
; their existing kernel tables only while this task runs with IF clear.
app_task_run:
        app_enter
        cmp     dword [rbp+task_smp_count], 0
        je      .project
        cmp     qword [r13+thread_smp_cpu], 0
        jne     .quiesce
        cmp     byte [rbp+window_close], 0
        jne     .quiesce
        ; A pristine or fully saved user frame can share the root with
        ; running APs. Kernel continuations still require quiescence.
        cmp     byte [r13+thread_frame_ready], 0
        jne     .project
        cmp     qword [r13+thread_rsp], 0
        jne     .quiesce
        cmp     qword [r13+thread_ip], 0
        jne     .project
.quiesce:
        call    app_smp_quiesce
        test    eax, eax
        jnz     .defer
.project:
        mov     [app_task_host_rsp], rsp
        mov     [app_task_running], rbp
        mov     [app_thread_running], r13
        app_read_tsc
        mov     [r13+thread_started_tsc],rax
        mov     rax, [irq_tick_count]
        mov     [rbp + task_last_tick], rax
        cld
        lea     rsi, [rbp + task_loader]
        lea     rdi, [app_stage]
        mov     ecx, APP_TASK_STATE_SIZE / 8
        rep     movsq
        lea     rsi, [rbp + task_fds]
        lea     rdi, [fs_fd_table]
        mov     ecx, FS_MAX_FDS * FS_FD_SIZE / 8
        rep     movsq
        call    app_task_install_domain
        lea     rcx, [r13 + THREAD_SIZE]
        call    cpu_set_rsp0
        fxsave64 [app_task_host_fx]
        mov     rcx, r13
        call    app_thread_restore_segments
        fxrstor64 [r13 + thread_fx]
        mov     r14, [r13+thread_smp_cpu]
        test    r14, r14
        jnz     .remote
        cmp     byte [rbp + window_close], 0
        jne     .kill
        cmp     byte [r13+thread_frame_ready], 0
        jne     .resume_frame
        mov     rax, [r13 + thread_rsp]
        test    rax, rax
        jnz     .resume_thread
        cmp     qword [r13 + thread_ip], 0
        jne     app_thread_enter
        lea     rsp, [rbp + task_loader_top - 32]
        call    app_launch
        mov     rbp, [app_task_running]
        test    eax, eax
        jnz     .finished
        inc     qword [desktop_test_app_exits]
.finished:
        mov     r12, rax
        test    r12, r12
        cmovz   r12, [app_exit_code]
        mov     rsp, [app_task_host_rsp]
        call    app_smp_drop_task
        call    app_task_record_exit
        call    app_console_close
        call    app_screen_release
        call    app_input_release
        call    input_numpad_release_owner
        call    net_ping_release
        call    net_udp_release
        call    net_tcp_release
        call    app_pipe_release
        mov     rcx, rbp
        call    serial_release_task
        cmp     byte [rbp + task_fs_stream + FS_STREAM_PATH], 0
        je      .stream_closed
        movzx   eax, byte [rbp + task_fs_stream + FS_STREAM_VOLUME]
        call    fs_select_volume
        lea     rcx, [rbp + task_fs_stream]
        call    fs_discard_write
.stream_closed:
        mov     byte [rbp + task_status], APP_TASK_EMPTY
        cmp     qword [app_pages_held], 0
        je      .closed
        ; An allocator invariant failed. Keep ownership of the damaged
        ; task's state so a later launch cannot reuse its slot.
        mov     byte [rbp + task_status], APP_TASK_FAILED
.closed:
        cmp     qword [rbp + task_console_owner], 0
        jne     .park
        call    app_window_remove
        jmp     .park
.kill:
        cmp     qword [app_launch_rsp], 0
        jne     .abort
        xor     eax, eax
        jmp     .finished
.abort:
        mov     rsp, [app_launch_rsp]
        jmp     qword [app_launch_rip]
.resume_thread:
        mov     rsp, rax
        jmp     app_task_yield.resume
.remote:
        call    app_smp_collect
        cmp     byte [rbp+window_close], 0
        jne     .kill
        mov     rsp, rax
        cmp     qword [rsp+CPU_FRAME_VECTOR], CPU_SYS_VECTOR
        je      cpu_syscall_resume_frame
        cmp     qword [rsp+CPU_FRAME_VECTOR], APP_SMP_TIMER
        je      .preempted
        mov     rcx, rsp
        and     rsp, -16
        sub     rsp, 32
        call    app_h_fault
.preempted:
        mov     byte [r13+thread_frame_ready], 1
        mov     qword [r13+thread_rsp], 0
        mov     rsp, [app_task_host_rsp]
        jmp     .park
.resume_frame:
        mov     byte [r13+thread_frame_ready], 0
        lea     rsp, [r13+THREAD_SIZE-CPU_FRAME_SIZE]
.resume_user:
        mov     rbp, rsp
        and     rsp, -16
        sub     rsp, 32
        mov     rcx, rbp
        call    app_smp_offer
        mov     rsp, rbp
        jmp     cpu_iret_user_frame
.park:
        mov     rbp, [app_task_running]
        mov     rcx, [app_thread_running]
        app_read_tsc
        sub     rax,[rcx+thread_started_tsc]
        add     [rcx+thread_runtime_tsc],rax
        lock add [rbp+task_runtime_tsc],rax
        add     [app_bsp_runtime_tsc],rax
        fxsave64 [rcx + thread_fx]
        call    app_thread_save_segments
        fxrstor64 [app_task_host_fx]
        mov     rax, [mm_vmm_state + MM_VMM_STATE.root_phys]
        mov     cr3, rax
        cmp     byte [rbp + task_status], APP_TASK_EMPTY
        jne     .restore_stack
        mov     rcx, [rbp + task_low_pdpt]
        cmp     qword [rcx + MM_USER_PDPT_INDEX * 8], 0
        jne     .root_release_failed
        call    pmm_free_page
        test    eax, eax
        jnz     .root_release_failed
        mov     qword [rbp + task_low_pdpt], 0
        mov     rcx, [rbp + task_pml4]
        call    pmm_free_page
        test    eax, eax
        jnz     .root_release_failed
        mov     qword [rbp + task_pml4], 0
        jmp     .restore_stack
.root_release_failed:
        mov     byte [rbp + task_status], APP_TASK_FAILED
.restore_stack:
        mov     rcx, [app_task_host_rsp0]
        call    cpu_set_rsp0
        cld
        lea     rsi, [app_stage]
        lea     rdi, [rbp + task_loader]
        mov     ecx, APP_TASK_STATE_SIZE / 8
        rep     movsq
        lea     rsi, [fs_fd_table]
        lea     rdi, [rbp + task_fds]
        mov     ecx, FS_MAX_FDS * FS_FD_SIZE / 8
        rep     movsq
        lea     rdi, [fs_fd_table]
        mov     ecx, FS_MAX_FDS * FS_FD_SIZE / 8
        xor     eax, eax
        rep     stosq
        mov     qword [app_task_running], 0
        mov     qword [app_thread_running], 0
        call    app_smp_publish
.defer:
        app_leave
        ret

; SYSCALL or the timer IRQ has saved state on this thread's own stack.
; Resume through that entry's normal return path on the next slice.
app_task_yield:
        app_enter
        mov     rax, [app_thread_running]
        mov     [rax + thread_rsp], rsp
        mov     rsp, [app_task_host_rsp]
        jmp     app_task_run.park
.resume:
        app_leave
        ret

; The timer has acknowledged its interrupt and supplies the complete
; user frame. Parking this frame permits user-only resume alongside APs.
app_task_preempt_frame:
        mov     rax, [app_thread_running]
        mov     rsi, rcx
        lea     rdi, [rax+THREAD_SIZE-CPU_FRAME_SIZE]
        mov     ecx, CPU_FRAME_SIZE / 8
        cld
        rep movsq
        mov     byte [rax+thread_frame_ready], 1
        mov     qword [rax+thread_rsp], 0
        mov     rsp, [app_task_host_rsp]
        jmp     app_task_run.park

app_task_install_domain:
        cmp     dword [rbp+task_smp_count], 0
        jne     .activate
        mov     rcx, [rbp + task_pml4]
        mov     rdx, [rbp + task_low_pdpt]
        call    vmm_prepare_user_root
.activate:
        mov     rax, [rbp + task_pml4]
        mov     cr3, rax
        ret

app_thread_reset:
        push    rdi
        mov     r8, rcx
        lea     rdi, [rcx + thread_fx]
        mov     ecx, APP_TASK_FX_SIZE / 8
        xor     eax, eax
        cld
        rep     stosq
        mov     rcx, r8
        pop     rdi
        mov     qword [rcx + thread_rsp], 0
        mov     qword [rcx + thread_smp_cpu], 0
        mov     qword [rcx + thread_runtime_tsc], 0
        mov     qword [rcx + thread_wake], 0
        mov     rax, [pcm_volume_sequence]
        mov     [rcx + thread_pcm_volume_seen], rax
        mov     qword [rcx + thread_futex_word], 0
        mov     dword [rcx + thread_futex_result], 0
        mov     byte [rcx + thread_blocked], 0
        mov     byte [rcx + thread_frame_ready], 0
        mov     qword [rcx + thread_fs_base], 0
        mov     qword [rcx + thread_gs_base], 0
        mov     word [rcx + thread_fs_sel], 0
        mov     word [rcx + thread_gs_sel], 0
        mov     word [rcx + thread_fx], 0x037f
        mov     dword [rcx + thread_fx + APP_TASK_FX_MXCSR], 0x1f80
        ret

; Preserve user TLS independently of the CPU that executes the thread.
; The syscall entry has already restored the user GS base before dispatch.
app_thread_save_segments:
        mov     r10, rcx
        mov     word [r10+thread_fs_sel], fs
        mov     word [r10+thread_gs_sel], gs
        mov     ecx, 0xc0000100         ; IA32_FS_BASE
        rdmsr
        shl     rdx, 32
        or      rax, rdx
        mov     [r10+thread_fs_base], rax
        mov     ecx, 0xc0000101         ; IA32_GS_BASE
        rdmsr
        shl     rdx, 32
        or      rax, rdx
        mov     [r10+thread_gs_base], rax
        ret

app_thread_restore_segments:
        mov     r10, rcx
        mov     fs, word [r10+thread_fs_sel]
        mov     gs, word [r10+thread_gs_sel]
        mov     rax, [r10+thread_fs_base]
        mov     rdx, rax
        shr     rdx, 32
        mov     ecx, 0xc0000100
        wrmsr
        mov     rax, [r10+thread_gs_base]
        mov     rdx, rax
        shr     rdx, 32
        mov     ecx, 0xc0000101
        wrmsr
        ret

; RBP = process, R13 = thread. User arguments go in RDI, RSI and RDX.
app_thread_enter:
        mov     rcx, [r13 + thread_ip]
        mov     rdx, [r13 + thread_user_rsp]
        mov     rdi, [r13 + thread_argument]
        mov     rsi, [rbp + task_pid]
        mov     r8d, [app_thread_id]
        jmp     cpu_enter_user

align 8
app_runtime_handlers:
        dq APP_SYS_EXIT, app_h_exit
        dq APP_SYS_BLIT, app_h_blit
        dq APP_SYS_READ_KEY, app_h_read_key
        dq APP_SYS_POLL, app_h_poll
        dq 10, app_h_process
        dq 11, fsys_h_mutate
        dq 12, fsys_h_volumes
        dq SYS_SYSTEM, app_h_system
        dq SYS_CONSOLE, app_h_console
        dq SYS_WAIT_EVENT, app_h_wait_event
APP_RUNTIME_HANDLER_COUNT = ($ - app_runtime_handlers) / 16
