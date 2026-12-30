; The BSP schedules the regular desktop and delegates user slices to APs.
; Each process owns its page tables. BSP kernel work quiesces its AP users.

APP_TASK_EMPTY = 0
APP_TASK_LIVE = 1
APP_TASK_FAILED = 2
APP_TASK_WINDOW = 3              ; worker's compositor slot, never scheduled
APP_WINDOW_LIVE_BIT = 1          ; only LIVE and WINDOW have this bit
APP_PROCESS_LIMIT = SYSTEM_MAX_PROCESSES
APP_AUX_WINDOW_LIMIT = 15
APP_WINDOW_LIMIT = APP_PROCESS_LIMIT + APP_AUX_WINDOW_LIMIT
APP_DAMAGE_LIMIT = 8
; Catalog and path launches share every empty process slot.
APP_THREAD_LINK_WAIT = 1
APP_THREAD_EVENT_WAIT = 2
APP_THREAD_FUTEX_WAIT = 3
APP_THREAD_PIPE_WAIT = 4
APP_INLINE_STACKS = 4
APP_THREAD_LIMIT = PROCESS_THREAD_LIMIT
assert (APP_THREAD_LIMIT and (APP_THREAD_LIMIT-1)) = 0
assert APP_THREAD_LIMIT - APP_INLINE_STACKS = MM_NATIVE_STACK_SLOTS
APP_ARGUMENT_MAX = MM_PAGE_SIZE
APP_SHORT_ARGUMENT_MAX = 128
APP_MESSAGE_MAX = 128
APP_USER_ARGUMENT = APP_USER_STACK_TOP - APP_INLINE_STACKS * APP_USER_STACK_SIZE - MM_PAGE_SIZE
assert APP_USER_ARGUMENT = 0x1007ef000
APP_EXEC_MAGIC = 'K64APP01'
APP_EXEC_HEADER_SIZE = 24
APP_EXEC_LONG_ARGUMENTS = 1
APP_TASK_KEY_WORDS = 6
include 'xstate.inc'
WINDOW_EXT_BUTTON_CAP = 16

; Measure each slice on the logical CPU that runs it.
macro app_read_tsc
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
end macro

; Original core/sched.inc local priority countdown. Charge only a
; runnable candidate, never a sleeping thread or a returning syscall.
macro app_check_priority skip_target
        local selected
        mov     al, [r13 + thread_priority]
        test    al, al
        jz      selected
        dec     byte [r13 + thread_priority_left]
        jnz     skip_target
        mov     [r13 + thread_priority_left], al
selected:
end macro

virtual at 0
        thread_live      db ?
        thread_frame_ready db ?
        thread_blocked   db ?
        thread_priority  db ?
        thread_event_mask dd ?
        thread_key_locks_seen db ?
        thread_priority_left db ?
        thread_redraw_pending db ?
        thread_bgr_state db ?          ; 0 empty, 1 unread, 2 event pending
        thread_bgr_x dd ?
        thread_bgr_y dd ?
        align 4
        thread_futex_result dd ?
        thread_redraw_seen dd ?
        thread_ipc_pid   db ?          ; use process IDs in this receive queue
        thread_ipc_join  db ?          ; accepts launches of the same RX image
        rb 2
        align 8
        thread_tid       dq ?
        thread_window    dq ?
        thread_message   rb APP_MESSAGE_MAX
        thread_message_size dq ?
        thread_message_sender dq ?
        thread_signal_head dd ?
        thread_signal_count dd ?
        thread_region_refs rd MM_NATIVE_REGION_SLOTS
        thread_signals   rb PROCESS_SIGNAL_CAPACITY * (PROCESS_SIGNAL_BYTES + 8)
        thread_exc_handler dq ?
        thread_exc_mask dq ?
        thread_exc_stack dq ?
        thread_ipc_va    dq ?
        thread_ipc_page  dq ?
        thread_ipc_size  dq ?
        thread_ipc_pages rq (IPC_MAX_BYTES+MM_PAGE_SIZE-1)/MM_PAGE_SIZE + 1
        thread_rsp       dq ?
        thread_smp_cpu   dq ?
        thread_started_tsc dq ?
        thread_runtime_tsc dq ?
        thread_wake      dq ?
        thread_pcm_volume_seen dq ?
        thread_clip_seen dq ?
        thread_ip        dq ?
        thread_user_rsp  dq ?
        thread_stack_block dq ?         ; nonzero only for caller-owned stacks
        thread_stack_end dq ?
        thread_argument  dq ?
        thread_futex_word dq ?
        thread_futex_link rq 2          ; next, previous
        ; A syscall can only be queued on one pipe or futex at a time.
        thread_pipe_link = thread_futex_link
        thread_pipe_need = thread_futex_word
        thread_pipe_endpoint dq ?      ; linked until retry, termination or close
        thread_pipe_handle dq ?
        thread_event_child dq ?
        thread_event_udp dq ?
        thread_event_tcp dq ?
        thread_fs_base   dq ?
        thread_gs_base   dq ?
        thread_fs_sel    dw ?
        thread_gs_sel    dw ?
        align 8
        thread_cwd       dq ?
        align 64
        thread_fx:
                         rb APP_TASK_FX_SIZE
        ; The deepest dependency can enter the KPCK decoder with seven
        ; loader and linker pairs live. Keep FXSAVE and the LZMA call
        ; chain inside the per-thread stack, above thread_fx.
        thread_stack     rb 8192
        THREAD_SIZE = $
end virtual

virtual at 0
        task_pid         dq ?
        task_parent      dq ?
        task_console_owner dq ?
        task_console_child dq ?
        task_console_active dq ?       ; frontend's current foreground task
        task_console_input rb CONSOLE_QUEUE_SIZE
        task_console_output rb CONSOLE_QUEUE_SIZE
        task_console_scans rb CONSOLE_CAPACITY
        task_console_state dq ?        ; snapshot published by terminal
        task_console_key_mode dq ?     ; belongs to the current child, not its parent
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
        window_can_shade db ?
        window_shade_restore db ?
        window_composite db ?
        align 4
        window_pixels    dq ?
        window_left      dd ?
        window_top       dd ?
        window_width     dd ?
        window_height    dd ?
        ; 0 clean, 1 full, 2..APP_DAMAGE_LIMIT+1 encode count + 1.
        ; Half-open source edges. One staging slot for overflow selection.
        window_damage_x  dd ?
        window_damage_y  dd ?
        window_damage_x2 dd ?
        window_damage_y2 dd ?
        window_damage_more rd 4*APP_DAMAGE_LIMIT
        window_min_size  dd ?            ; nonzero enables client reflow
        window_normal_size dd ?          ; last requested unmaximized client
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
        window_focus_pending db ?      ; independent of synthetic key releases
        align 8
        window_shape_mask dq ?
        window_click_tick dq ?
        window_ext_head  dd ?
        window_ext_tail  dd ?
        window_ext_queue rb WINDOW_EXT_BUTTON_CAP * 16
        window_behind    dq ?
        window_tid       dq ?
        task_title       dq ?
        window_caption   rb WINDOW_TITLE_MAX + 1
        align 8
        task_keys        rq APP_TASK_KEY_WORDS
        task_hotkey_count dd ?
        task_hotkey_head dd ?
        task_hotkey_used dd ?
        task_hotkeys     rd PROCESS_HOTKEY_LIMIT
        task_hotkey_fifo rd PROCESS_HOTKEY_QUEUE
        align 8
        task_path        rb FS_PATH_MAX
        window_cursor_handle dq ?
        window_cursor_shape dq ?
        window_cursor_region dq ?
        window_cursor_pixels rd WINDOW_CURSOR_MAX * WINDOW_CURSOR_MAX
        window_button_index dd ?
        window_pointer_seen dd ?       ; logical desktop X | Y << 16
        align 16
        ; Worker windows only require this prefix, not the scheduler,
        ; filesystem, private page tables or an embedded large surface.
        APP_AUX_WINDOW_SIZE = $
        task_pml4        dq ?
        task_low_pdpt    dq ?
        task_smp_count   dd ?
        task_smp_poll    dd ?
        task_smp_next    dd ?
        task_stack_sweep dd ?
        task_stack_pages rd MM_NATIVE_STACK_SLOTS
        align 8
        task_main_stack_map dq ?         ; zeroed supervisor bitmap, optional
        task_main_stack_bytes dd ?       ; reserved at the top of the aperture
        task_main_stack_pages dd ?       ; resident pages only
        task_workspace_base dq ?
        task_image_base  dq ?
        task_rx_bytes    dd ?
        task_global_pages dd ?
        task_launch_tables dd ?
        task_code_pages  dd ?
        task_workspace_pages dd ?
        task_heap_pages  dd ?
        task_thread_next dd ?
        task_shared_pages dd ?
        task_shared_regions dd ?        ; installed mappings
        task_process_regions dd ?       ; references from process-wide opens
        task_image_mapped dd ?          ; installed image and data pages
        task_image_bytes dd ?           ; immutable file length for IPC_JOIN
        align 8
        task_rings       rq MM_NATIVE_RING_SLOTS ; span and installed leaf count
        task_block_pages dd ?           ; reserved + backed private block pages
        task_block_holes dd ?
        ; Zero, a 1..512-page reserved prefix, or an aligned low PA
        ; for a 2 MiB span with block heads or individual hole bits.
        task_block_leaves rd MM_NATIVE_BLOCK_PAGES/512
        align 8
        task_libraries   rb MM_NATIVE_LIBRARY_SLOTS * APP_LIBRARY_SLOT_BYTES
        ; Handle, packed shape, inline BGRA. The task slot is cleared on
        ; process creation, so stale tokens cannot survive slot reuse.
        APP_CURSOR_ENTRY = 16 + CURSOR_BITMAP_BYTES
        task_cursor_cache rb CURSOR_HANDLE_LIMIT * APP_CURSOR_ENTRY
        task_runtime_tsc dq ?
        task_last_tick   dq ?
        task_argument    rb APP_ARGUMENT_MAX
        task_argument_bytes dd ?
        task_debug_state db ?           ; 0 detached, otherwise APP_DEBUG_*
        task_step_armed db ?
        align 4
        task_step_left dd ?
        align 8
        task_step_thread dq ?
        task_step_target dq ?          ; immediate RUN_TO, zero otherwise
        task_step_count  dd ?
        align 8
        task_step_points rq CHILD_TARGET_LIMIT
        align 8
        task_message     rb APP_MESSAGE_MAX
        task_message_size dq ?
        task_message_sender dq ?
        task_loader      rb APP_TASK_STATE_SIZE
        task_fds         rb FS_MAX_FDS * FS_FD_SIZE
        task_fs_stream   rb FS_STREAM_SIZE
        task_tree_live   db ?
        align 8
        task_fs_job      rb FS_JOB_CONTEXT_SIZE
        task_tree_path   rb FS_PATH_MAX
        align 8
        task_pages       rq APP_LOAD_PAGES
        ; Additional kernel aliases for large image and stack frames.
        task_image_leaves rq APP_IMAGE_LEAVES
        align 16
        ; One outstanding ICMP echo or UDP trace per process. These
        ; links are live only until result collection or process exit.
        task_probe_next dq ?
        task_probe_prev dq ?
        task_ping_deadline dq ?
        task_ping_next_try dq ?
        task_ping_sent dq ?
        task_ping_elapsed dq ?
        task_trace_header dq ?
        task_ping_target dd ?
        task_ping_next_hop dd ?
        task_ping_length dd ?
        task_ping_timeout dd ?
        task_trace_peer dd ?
        task_ping_sequence dw ?
        task_ping_mac rb 6
        task_ping_phase db ?
        task_ping_ttl db ?
        task_trace_ttl db ?
        task_trace_result db ?
        task_trace_code db ?
        align 16
        task_futex_queue rq 2           ; circular private wait list
        task_futex_pages rq FUTEX_PAGE_COUNT
        task_futex_busy  rq PROCESS_FUTEX_OBJECT_LIMIT / 64
        align 64
        task_threads     rb THREAD_SIZE * APP_THREAD_LIMIT
        align 16
        task_loader_stack rb 16384
        task_loader_top:
        APP_TASK_SIZE = $
        assert (thread_fx or THREAD_SIZE or task_threads or APP_TASK_SIZE) mod 64 = 0
end virtual

task_tree_source = task_fs_job + (fs_job_source - fs_job_context)
task_tree_target = task_fs_job + (fs_job_target - fs_job_context)
task_tree_lost = task_fs_job + (fs_job_lost - fs_job_context)
task_tree_read_mask = task_fs_job + (fs_job_read_mask - fs_job_context)
task_tree_write_mask = task_fs_job + (fs_job_write_mask - fs_job_context)

; Install runtime hooks before any process enters ring 3.
app_runtime_init:
        app_enter
        lea     rcx,[app_default_skin]
        mov     edx,app_default_skin_end-app_default_skin
        call    app_skin_install
        mov     rax, [cpu_tss_rsp0]
        mov     [app_task_host_rsp0], rax
        mov     rax, [mm_vmm_state + MM_VMM_STATE.root_phys]
        mov     rax, [rax]
        and     rax, [mm_vmm_state + MM_VMM_STATE.pa_mask]
        mm_check_private_empty rax, .out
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
        ; Firmware may have left the task-switched bit set. OSFXSR
        ; also covers machines without an enabled YMM context.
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
        ; Catalog titles are immutable pointers. The window caption can
        ; change without altering the identity of a catalog launch.
        lea     rbp, [app_task_slots]
        mov     ebx, APP_PROCESS_LIMIT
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

APP_DEBUG_STOPPED = CHILD_STOPPED
APP_DEBUG_RUNNING = CHILD_RUNNING
APP_DEBUG_STEP = CHILD_STEPPING
APP_START_SERVICE = 4                ; independent, no initial window or parent
APP_START_CONSOLE = 1
APP_START_FOREGROUND = 2
APP_START_NOACTIVATE = 3             ; desktop popup, keep keyboard focus

; Kernel path, optional argument/title, preferred slot, R10D launch mode.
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
        lea     rbp, [app_task_slots]
        mov     ebx, APP_PROCESS_LIMIT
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
        lea     rcx,[rbp+task_threads]
        call    app_cwd_inherit
        test    eax,eax
        jnz     .full
        lea     rax, [rbp + task_futex_queue]
        mov     [rax], rax
        mov     [rax + 8], rax
        call    pmm_alloc_page
        test    eax, eax
        jnz     .full
        mov     [rbp + task_pml4], rdx
        call    pmm_alloc_page
        test    eax, eax
        jnz     .free_root
        mov     [rbp + task_low_pdpt], rdx
        ; Reserve the initial surface only for live tasks. The same slot
        ; mapping is resized on window changes and released on removal.
        mov     edx, APP_SURFACE_PIXELS
        call    app_window_resize_surface
        test    eax, eax
        jnz     .free_pdpt
        mov     rdi, [rbp + window_pixels]
        mov     ecx, APP_SURFACE_PIXELS / 2
        xor     eax, eax
        rep     stosq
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
        cmp     dword [rsp+32],APP_START_SERVICE
        jne     .normal_parent
        mov     byte [rbp+window_withdrawn],1
        jmp     .main
.normal_parent:
        mov     rax, [app_task_running]
        test    rax, rax
        jz      .main
        mov     rax, [rax + task_pid]
        mov     [rbp + task_parent], rax
        cmp     dword [rsp + 32], 0
        je      .main
        cmp     dword [rsp + 32], APP_START_NOACTIVATE
        je      .main
        cmp     dword [rsp + 32], APP_START_FOREGROUND
        jne     .bind_console
        mov     rax, [app_task_running]
        mov     rax, [rax + task_console_owner]
.bind_console:
        mov     [rbp + task_console_owner], rax
.main:
        lea     rcx, [rbp + task_threads]
        call    app_thread_reset
        mov     rax,[rcx+thread_tid]
        mov     [rbp+window_tid],rax
        mov     byte [rcx + thread_live], 1
        mov     rax, APP_USER_STACK_TOP
        mov     [rcx + thread_user_rsp], rax
        mov     dword [rbp + window_left], APP_BLIT_DST_X
        mov     dword [rbp + window_top], APP_WINDOW_TITLE_Y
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
        cmp     dword [rsp+32],APP_START_SERVICE
        je      .pid
        cmp     qword [rbp + task_console_owner], 0
        jne     .pid
        cmp     dword [rsp + 32],APP_START_NOACTIVATE
        jne     .activate
        call    app_window_stack_front
        jmp     .pid
.activate:
        call    app_window_raise
.pid:
        mov     rax, [rbp + task_pid]
        jmp     .out
.free_pdpt:
        mov     rcx, [rbp + task_low_pdpt]
        call    pmm_free_page
        test    eax, eax
        jnz     .quarantine_root
        mov     qword [rbp + task_low_pdpt], 0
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
        mov     rax,[irq_tick_count]
        mov     [rsp+32],rax
        lea     rbp, [app_task_slots]
        mov     ebx, APP_PROCESS_LIMIT
.next:
        cmp     byte [rbp + task_status], APP_TASK_LIVE
        jne     .advance
        cmp     byte [rbp+task_debug_state],APP_DEBUG_STOPPED
        jne     .runnable
        ; The loader must still run, and forced close must always drain.
        cmp     byte [rbp+task_started],0
        je      .runnable
        cmp     byte [rbp+window_close],0
        je      .advance
.runnable:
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
        cmp     byte [rbp + task_debug_state], APP_DEBUG_STEP
        jne     .check_live
        cmp     [rbp + task_step_thread], r13
        jne     .next_thread
.check_live:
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
        jbe     .eligible
        jmp     .next_thread
.event_wait:
        call    app_event_status
        jc      .next_thread
.eligible:
        app_check_priority .next_thread
        jmp     .run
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
        jmp     .checkpoint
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
.checkpoint:
        ; A batch of CPU-bound tasks can occupy several 10 ms slices.
        ; Once a task has restored the kernel root, FX state and BSP
        ; tables, offer the display a checkpoint between slices. Do not
        ; enter a second scheduler or consume button edges here.
        cmp     byte [desktop_fast_timer],0
        je      .advance
        mov     rax,[irq_tick_count]
        cmp     rax,[rsp+32]
        je      .advance
        mov     [rsp+32],rax
        call    desktop_frame_wake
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
        cmp     dword [rbp+task_stack_sweep],0
        jne     .quiesce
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
        lock inc qword [app_task_switches]
        ; The final qword of this BSP stack frame belongs to the current
        ; dispatch. Only a display deadline in user mode sets it nonzero.
        mov     qword [rsp+32], 0
.restore_slice:
        mov     [app_task_host_rsp], rsp
        mov     [app_task_running], rbp
        mov     [app_thread_running], r13
        mov     rax,[r13+thread_window]
        mov     [app_window_running],rax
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
        cmp     dword [rbp+task_stack_sweep],0
        je      .stacks_ready
        call    app_release_dead_stacks
.stacks_ready:
        lea     rcx, [r13 + THREAD_SIZE]
        call    cpu_set_rsp0
        app_xstate xsave64,fxsave64,app_task_host_fx
        mov     rcx, r13
        call    app_thread_restore_segments
        app_xstate xrstor64,fxrstor64,r13+thread_fx
        cmp     qword [rsp+32], 0
        je      .dispatch_user
        ; Continue the interrupted BSP slice with its original deadline.
        ; Do not offer it to an AP or advance the scheduler a second time.
        mov     qword [rsp+32], 0
        mov     byte [r13+thread_frame_ready], 0
        lea     rsp, [r13+THREAD_SIZE-CPU_FRAME_SIZE]
        jmp     cpu_iret_user_frame
.dispatch_user:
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
        call    app_thread_windows_release_all
        call    service_process_exit
        call    app_task_record_exit
        call    app_console_close
        call    app_screen_release
        call    app_input_release
        cmp     [input_mad_mouse_owner],rbp
        jne     .pointer_released
        mov     qword [input_mad_mouse_owner],0
.pointer_released:
        call    input_numpad_release_owner
        call    net_ping_release
        call    net_pppoe_release
        call    net_udp_release
        call    net_tcp_release
        call    app_futex_release
        call    app_pipe_release
        mov     rcx, rbp
        call    serial_release_task
        mov     rcx, rbp
        call    mpu401_release_task
        mov     rcx,[rbp+task_pid]
        call    pc_speaker_release_task
        mov     rcx,rbp
        call    pcm_capture_release
        cmp     byte [rbp+task_tree_live],0
        je      .tree_closed
        mov     rcx,rbp
        call    fs_job_cancel
.tree_closed:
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
        cmp     byte [rbp + task_debug_state], APP_DEBUG_STEP
        jne     .account
        cmp     byte [rcx + thread_live], 0
        jne     .account
        ; A thread-exit syscall has no return on which to finish a step.
        mov     byte [rbp + task_debug_state], APP_DEBUG_STOPPED
        mov     byte [rbp + task_step_armed], 0
.account:
        app_read_tsc
        sub     rax,[rcx+thread_started_tsc]
        add     [rcx+thread_runtime_tsc],rax
        lock add [rbp+task_runtime_tsc],rax
        add     [app_bsp_runtime_tsc],rax
        app_xstate xsave64,fxsave64,rcx+thread_fx
        call    app_thread_save_segments
        app_xstate xrstor64,fxrstor64,app_task_host_fx
        mov     rax, [mm_vmm_state + MM_VMM_STATE.root_phys]
        mov     cr3, rax
        cmp     byte [rbp + task_status], APP_TASK_EMPTY
        jne     .restore_stack
        mov     rcx, [rbp + task_low_pdpt]
        mm_check_private_empty rcx, .root_release_failed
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
        mov     qword [app_window_running], 0
        call    app_smp_publish
        mov     r13, [rsp+32]
        test    r13, r13
        jz      .defer
        ; Kernel CR3, RSP0 and FX state are restored. The frame pump
        ; neither dispatches another task nor consumes button transitions.
        call    desktop_frame_wake
        jmp     .restore_slice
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

; A short display interrupt returns to this exact user frame. The
; scheduler's stack is private to this dispatch and IF remains clear.
app_task_display_frame:
        mov     rax, [app_task_host_rsp]
        mov     rdx, [app_thread_running]
        mov     [rax+32], rdx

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

macro app_ipc_detach thread
        mov     qword [thread + thread_ipc_page], 0
        mov     qword [thread + thread_ipc_va], 0
        mov     qword [thread + thread_ipc_size], 0
        mov     dword [thread + thread_ipc_pid], 0
end macro

app_thread_reset:
        push    rdi
        mov     r8, rcx
        lea     rdi, [rcx + thread_region_refs]
        mov     ecx, MM_NATIVE_REGION_SLOTS
        xor     eax, eax
        cld
        rep     stosd
        lea     rdi, [r8 + thread_fx]
        mov     ecx, APP_TASK_FX_SIZE / 8
        rep     stosq
        mov     rcx, r8
        pop     rdi
        ; Allocated by the serialized kernel scheduler on every slot reuse.
        inc     qword [app_next_tid]
        mov     rax, [app_next_tid]
        bts     rax, PROCESS_THREAD_TAG
        mov     [rcx + thread_tid], rax
        mov     [rcx + thread_window], rbp
        mov     byte [rcx + thread_priority], 0
        mov     byte [rcx + thread_priority_left], 0
        mov     qword [rcx + thread_message_size], 0
        mov     qword [rcx + thread_message_sender], 0
        mov     dword [rcx + thread_event_mask], 0
        mov     dword [rcx+thread_signal_head],0
        mov     dword [rcx+thread_signal_count],0
        mov     qword [rcx+thread_exc_handler],0
        mov     qword [rcx+thread_exc_mask],0
        mov     qword [rcx+thread_exc_stack],0
        app_ipc_detach rcx
        mov     qword [rcx + thread_rsp], 0
        mov     qword [rcx + thread_stack_block], 0
        mov     qword [rcx + thread_stack_end], 0
        mov     qword [rcx + thread_smp_cpu], 0
        mov     qword [rcx + thread_runtime_tsc], 0
        mov     qword [rcx + thread_wake], 0
        mov     rax, [pcm_volume_sequence]
        mov     [rcx + thread_pcm_volume_seen], rax
        mov     rax, [app_clip_revision]
        mov     [rcx + thread_clip_seen], rax
        mov     eax, [app_redraw_generation]
        mov     [rcx + thread_redraw_seen], eax
        mov     byte [rcx + thread_redraw_pending], 0
        mov     byte [rcx + thread_bgr_state],0
        mov     al, [input_kbd_mods]
        and     al, INPUT_ACTIVITY_LOCKS
        mov     [rcx + thread_key_locks_seen], al
        mov     qword [rcx + thread_futex_word], 0
        mov     qword [rcx + thread_pipe_endpoint], 0
        mov     dword [rcx + thread_futex_result], 0
        mov     byte [rcx + thread_blocked], 0
        mov     byte [rcx + thread_frame_ready], 0
        mov     qword [rcx + thread_fs_base], 0
        mov     qword [rcx + thread_gs_base], 0
        mov     word [rcx + thread_fs_sel], 0
        mov     word [rcx + thread_gs_sel], 0
        ; Reset zeroed XSTATE_BV: XRSTOR initializes every enabled
        ; component. Provide the same defaults for FXRSTOR and MXCSR.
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
