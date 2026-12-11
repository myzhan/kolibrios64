; The same readiness check gates scheduling and completes the syscall.
; RBP = task, R13 = thread. Returns RAX = ready flags and RDX = ticks.
; CF is set while input and the deadline are both pending.
app_event_status:
        xor     eax, eax
        cmp     qword [rbp + task_message_size], 0
        je      .watched
        or      eax, EVENT_MESSAGE
.watched:
        test    word [r13 + thread_event_mask], EVENT_PIPE_READ or EVENT_CHILD_EXIT
        jz      .volume
        mov     r10d, eax
        sub     rsp, 40
        test    word [r13 + thread_event_mask], EVENT_PIPE_READ
        jz      .child
        mov     rcx, [rbp + task_pid]
        mov     rdx, [r13 + thread_pipe_handle]
        call    app_pipe_lookup
        test    rax, rax
        jz      .pipe_ready
        cmp     dword [rax + pipe_used], 0
        jne     .pipe_ready
        cmp     qword [rax + pipe_write_owner], 0
        jne     .child
.pipe_ready:
        or      r10d, EVENT_PIPE_READ
.child:
        test    word [r13 + thread_event_mask], EVENT_CHILD_EXIT
        jz      .watched_done
        mov     rcx, [r13 + thread_event_child]
        call    app_task_lookup
        test    rax, rax
        jnz     .watched_done
        or      r10d, EVENT_CHILD_EXIT
.watched_done:
        add     rsp, 40
        mov     eax, r10d
.volume:
        mov     r8, [pcm_volume_sequence]
        cmp     r8, [r13 + thread_pcm_volume_seen]
        je      .close
        or      eax, EVENT_PCM_VOLUME
.close:
        cmp     byte [rbp + window_close_pending], 0
        je      .input
        or      eax, EVENT_WINDOW_CLOSE
.input:
        cmp     qword [desktop_menu_flag], 0
        jne     .focus_lost
        cmp     dword [rbp+window_scroll],0
        je      .horizontal
        or      eax,EVENT_SCROLL
.horizontal:
        cmp     dword [rbp+window_hscroll],0
        je      .focus
        or      eax,EVENT_HSCROLL
.focus:
        cmp     rbp, [app_window_front]
        je      .pointer
        cmp     rbp, [app_input_panel]
        jne     .focus_lost
        cmp     byte [rbp + window_mode], APP_WINDOW_MIN
        je      .focus_lost
.pointer:
        test    byte [rbp + window_pressed], 8
        jz      .aux
        or      eax, EVENT_POINTER
.aux:
        test    byte [rbp + window_pressed], 0x30
        jz      .keyboard
        or      eax, EVENT_AUX_POINTER
.keyboard:
        cmp     rbp, [app_window_front]
        jne     .focus_lost
        mov     r8, [input_kbd_head]
        cmp     r8, [input_kbd_used]
        jb      .key_ready
.focus_lost:
        cmp     byte [rbp + task_focus_lost], 0
        je      .masked
.key_ready:
        or      eax, EVENT_KEY
.masked:
        mov     rdx, [irq_tick_count]
        movzx   r8d, word [r13 + thread_event_mask]
        and     eax, r8d
        jnz     .ready
        cmp     rdx, [r13 + thread_wake]
        ret
.ready:
        clc
        ret

app_h_wait_event:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     r13, [app_thread_running]
        mov     r14, [r12 + CPU_FRAME_RDI]
        test    r14, not (EVENT_MASK or EVENT_AUX_POINTER or EVENT_SCROLL or EVENT_HSCROLL or EVENT_WINDOW_CLOSE or EVENT_PCM_VOLUME or EVENT_MESSAGE or EVENT_PIPE_READ or EVENT_CHILD_EXIT)
        jnz     .invalid
        mov     r15, [r12 + CPU_FRAME_RSI]
        cmp     r15, EVENT_FOREVER
        je      .pipe
        cmp     r15, 0x7fffffff
        ja      .invalid
        add     r15, [irq_tick_count]
.pipe:
        test    r14d, EVENT_PIPE_READ
        jz      .child
        mov     rdx, [r12 + CPU_FRAME_RDX]
        test    dl, 1
        jnz     .invalid
        mov     rcx, [rbp + task_pid]
        call    app_pipe_lookup
        test    rax, rax
        jz      .missing
.child:
        test    r14d, EVENT_CHILD_EXIT
        jz      .set
        mov     rcx, [r12 + CPU_FRAME_R10]
        call    app_task_lookup
        test    rax, rax
        jz      .exited
        mov     rcx, [rbp + task_pid]
        cmp     [rax + task_parent], rcx
        jne     .missing
        jmp     .set
.exited:
        call    app_task_find_exit
        test    rax, rax
        jz      .missing
.set:
        mov     [r13 + thread_event_mask], r14w
        mov     [r13 + thread_wake], r15
        mov     rax, [r12 + CPU_FRAME_RDX]
        mov     [r13 + thread_pipe_handle], rax
        mov     rax, [r12 + CPU_FRAME_R10]
        mov     [r13 + thread_event_child], rax
.wait:
        call    app_event_status
        jnc     .done
        mov     byte [r13 + thread_blocked], APP_THREAD_EVENT_WAIT
        call    app_task_yield
        jmp     .wait
.done:
        test    eax, EVENT_WINDOW_CLOSE
        jz      .wake
        mov     byte [rbp + window_close_pending], 0
.wake:
        test    eax, EVENT_PCM_VOLUME
        jz      .resume
        mov     r8, [pcm_volume_sequence]
        mov     [r13 + thread_pcm_volume_seen], r8
.resume:
        mov     byte [r13 + thread_blocked], 0
        mov     qword [r13 + thread_wake], 0
        mov     [r12 + CPU_FRAME_RDX], rdx
        jmp     .out
.invalid:
        mov     rax, APP_EINVAL
        jmp     .out
.missing:
        mov     rax, APP_ENOENT
.out:
        app_leave
        ret
