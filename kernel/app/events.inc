assert INPUT_ACTIVITY_LOCKS = (INPUT_MOD_CAPS or INPUT_MOD_NUM or INPUT_MOD_SCROLL)

macro app_pointer_sample dst
        mov     dst,[input_mouse_y]
        shl     dst,16
        or      dst,[input_mouse_x]
end macro

; The same readiness check gates scheduling and completes the syscall.
; RBP = task, R13 = thread. Returns RAX = ready flags and RDX = ticks.
; CF is set while input and the deadline are both pending.
app_event_status:
        xor     eax, eax
        cmp     dword [r13+thread_signal_count],0
        je      .ipc
        or      eax,EVENT_SIGNAL
.ipc:
        test    dword [r13 + thread_event_mask], EVENT_IPC
        jz      .thread_mailbox
        mov     r8, [r13 + thread_ipc_page]
        test    r8, r8
        jz      .ipc_ready              ; unmap wakes a blocked recipient
        cmp     dword [r8 + IPC_USED], IPC_HEADER
        jbe     .thread_mailbox
.ipc_ready:
        or      eax, EVENT_IPC
.thread_mailbox:
        cmp     qword [r13 + thread_message_size], 0
        je      .process_mailbox
        or      eax, EVENT_THREAD_MESSAGE
.process_mailbox:
        cmp     qword [rbp + task_message_size], 0
        je      .watched
        or      eax, EVENT_MESSAGE
.watched:
        test    dword [r13+thread_event_mask],EVENT_PPPOE
        jz      .uart
        cmp     [pppoe_owner],rbp
        jne     .ppp_ready
        cmp     byte [pppoe_count],0
        je      .uart
.ppp_ready:
        or      eax,EVENT_PPPOE
.uart:
        ; UART and USB queues are contiguous. Check ownership on every
        ; pass so a close, unplug or reassignment cannot leave stale events.
        test    dword [r13 + thread_event_mask], EVENT_SERIAL_RX
        jz      .pipe_child
        lea     r8, [serial_ports]
        lea     rdx, [serial_queues_end]
.serial:
        cmp     [r8 + serial_owner], rbp
        jne     .next_port
        mov     ecx, [r8 + serial_rx_head]
        cmp     ecx, [r8 + serial_rx_tail]
        jne     .serial_ready
.next_port:
        add     r8, SERIAL_PORT_BYTES
        cmp     r8, rdx
        jb      .serial
        jmp     .pipe_child
.serial_ready:
        or      eax, EVENT_SERIAL_RX
.pipe_child:
        test    dword [r13 + thread_event_mask], EVENT_PIPE_READ or EVENT_PIPE_WRITE or EVENT_CHILD_EXIT
        jz      .volume
        mov     r10d, eax
        sub     rsp, 40
        test    dword [r13 + thread_event_mask], EVENT_PIPE_READ or EVENT_PIPE_WRITE
        jz      .child
        mov     rcx, [rbp + task_pid]
        mov     rdx, [r13 + thread_pipe_handle]
        call    app_pipe_lookup
        test    rax, rax
        jz      .lost
        cmp     dword [rax + pipe_duplex], 0
        je      .simple
        and     edx, 1
        mov     ecx, edx
        xor     edx, 1
        cmp     qword [rax + pipe_read_owner + rdx*8], 0
        je      .lost                   ; EOF/data and broken write
        imul    ecx, ecx, PAIR_RING_SIZE
        cmp     dword [rax + pair_rings + pair_used + rcx], 0
        je      .peer
        or      r10d, EVENT_PIPE_READ
.peer:
        imul    edx, edx, PAIR_RING_SIZE
        cmp     dword [rax + pair_rings + pair_used + rdx], PROCESS_SOCKET_BYTES
        jb      .writable
        jmp     .child
.simple:
        cmp     qword [rax + pipe_read_owner], 0
        je      .lost
        cmp     qword [rax + pipe_write_owner], 0
        je      .lost
        cmp     dword [rax + pipe_used], 0
        je      .writable
        or      r10d, EVENT_PIPE_READ
        cmp     dword [rax + pipe_used], PROCESS_PIPE_BYTES
        je      .child
.writable:
        or      r10d, EVENT_PIPE_WRITE
        jmp     .child
.lost:
        ; The final mask keeps only requested directions.
        or      r10d, EVENT_PIPE_READ or EVENT_PIPE_WRITE
.child:
        test    dword [r13 + thread_event_mask], EVENT_CHILD_EXIT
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
        test    dword [r13+thread_event_mask],EVENT_DGRAM_READ or EVENT_STREAM_READ or EVENT_STREAM_WRITE
        jz      .background
        sub     rsp,40
        call    app_socket_events
        add     rsp,40
.background:
        cmp     byte [r13+thread_bgr_state],2
        jne     .check_redraw
        or      eax,EVENT_BACKGROUND
.check_redraw:
        cmp     byte [r13 + thread_redraw_pending], 0
        jne     .redraw
        mov     r8d, [app_redraw_generation]
        cmp     r8d, [r13 + thread_redraw_seen]
        je      .resize
.redraw:
        or      eax, EVENT_REDRAW
.resize:
        push    rbp
        mov     rbp,[r13+thread_window]
        test    dword [r13+thread_event_mask],EVENT_WINDOW_RESIZE
        jz      .pcm
        sub     rsp,32
        call    app_window_resize_target
        add     rsp,32
        test    r8d,r8d
        jz      .pcm
        or      eax,EVENT_WINDOW_RESIZE
.pcm:
        mov     r8, [pcm_volume_sequence]
        cmp     r8, [r13 + thread_pcm_volume_seen]
        je      .clipboard
        or      eax, EVENT_PCM_VOLUME
.clipboard:
        mov     r8, [app_clip_revision]
        cmp     r8, [r13 + thread_clip_seen]
        je      .locks
        or      eax, EVENT_CLIPBOARD
.locks:
        mov     r8b, [input_kbd_mods]
        and     r8b, INPUT_ACTIVITY_LOCKS
        cmp     r8b, [r13 + thread_key_locks_seen]
        je      .close
        or      eax, EVENT_KEY_LOCKS
.close:
        cmp     byte [rbp + window_close_pending], 0
        je      .input
        or      eax, EVENT_WINDOW_CLOSE
.input:
        cmp     byte [rbp+window_focus_pending],0
        je      .hotkeys
        or      eax,EVENT_FOCUS_LOST
.hotkeys:
        cmp     dword [rbp+task_hotkey_used],0
        je      .ordinary
        or      eax,EVENT_KEY
.ordinary:
        cmp     qword [app_task_menu_tid],0
        jne     .focus_lost
        cmp     qword [desktop_menu_flag], 0
        jne     .focus_lost
        mov     r8d,[rbp+window_ext_head]
        cmp     r8d,[rbp+window_ext_tail]
        je      .vertical
        or      eax,EVENT_EXT_BUTTONS
.vertical:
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
        test    dword [r13+thread_event_mask],EVENT_POINTER_MOVE
        jz      .keys
        app_pointer_sample r8d
        cmp     r8d,[rbp+window_pointer_seen]
        je      .keys
        or      eax,EVENT_POINTER_MOVE
.keys:
        mov     r8, [input_kbd_head]
        cmp     r8, [input_kbd_used]
        jb      .key_ready
        cmp     dword [app_paste_left],0
        je      .focus_lost
        cmp     rbp,[app_paste_target]
        jne     .focus_lost
        test    dword [input_kbd_mods],INPUT_MOD_CTRL or INPUT_MOD_ALT
        jz      .key_ready
.focus_lost:
        cmp     byte [rbp + task_focus_lost], 0
        je      .masked
.key_ready:
        or      eax, EVENT_KEY
.masked:
        pop     rbp
        mov     rdx, [irq_tick_count]
        mov     r8d, [r13 + thread_event_mask]
        and     eax, r8d
        jnz     .ready
        cmp     rdx, [r13 + thread_wake]
        ret
.ready:
        clc
        ret

; The scheduler rechecks ownership by handle, never by a saved socket
; pointer. If another thread closed a watched socket, wake the waiter so
; its next I/O reports the stale handle. No receive or accept is consumed.
app_socket_events:
        push    r13
        push    rsi
        sub     rsp,40
        mov     r10d,eax
        mov     r8d,[r13+thread_event_mask]
        test    r8d,EVENT_DGRAM_READ
        jz      .tcp
        mov     r11,[r13+thread_event_udp]
        call    net_udp_lookup
        test    rax,rax
        jz      .datagram
        cmp     byte [rax+udp_rx_count],0
        jne     .datagram
        cmp     byte [rax+udp_tx_error],0
        je      .tcp
.datagram:
        or      r10d,EVENT_DGRAM_READ
.tcp:
        test    r8d,EVENT_STREAM_READ or EVENT_STREAM_WRITE
        jz      .out
        mov     r11,[r13+thread_event_tcp]
        call    net_tcp_lookup
        test    r13,r13
        jz      .failed
        cmp     byte [r13+tcp_state],TCP_FAILED
        je      .failed
        cmp     byte [r13+tcp_state],TCP_LISTEN
        jne     .stream
        call    tcp_oldest_pending
        test    rsi,rsi
        jnz     .readable
        jmp     .out
.stream:
        cmp     byte [r13+tcp_state],TCP_CONNECTED
        jne     .out
        cmp     dword [r13+tcp_tx_len],TCP_TX_CAPACITY
        jae     .read
        or      r10d,EVENT_STREAM_WRITE
.read:
        cmp     dword [r13+tcp_rx_len],0
        jne     .readable
        cmp     byte [r13+tcp_peer_fin],0
        je      .out
.readable:
        or      r10d,EVENT_STREAM_READ
        jmp     .out
.failed:
        or      r10d,EVENT_STREAM_READ or EVENT_STREAM_WRITE
.out:
        mov     eax,r10d
        add     rsp,40
        pop     rsi
        pop     r13
        ret

app_h_wait_event:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     r13, [app_thread_running]
        mov     r14, [r12 + CPU_FRAME_RDI]
        test    r14, not (EVENT_MASK or EVENT_FOCUS_LOST or EVENT_POINTER_MOVE or EVENT_AUX_POINTER or EVENT_SCROLL or EVENT_HSCROLL or EVENT_WINDOW_CLOSE or EVENT_PCM_VOLUME or EVENT_MESSAGE or EVENT_THREAD_MESSAGE or EVENT_PIPE_READ or EVENT_PIPE_WRITE or EVENT_CHILD_EXIT or EVENT_KEY_LOCKS or EVENT_REDRAW or EVENT_WINDOW_RESIZE or EVENT_CLIPBOARD or EVENT_EXT_BUTTONS or EVENT_IPC or EVENT_SIGNAL or EVENT_SERIAL_RX or EVENT_BACKGROUND or EVENT_DGRAM_READ or EVENT_STREAM_READ or EVENT_STREAM_WRITE or EVENT_PPPOE)
        jnz     .invalid
        mov     r15, [r12 + CPU_FRAME_RSI]
        cmp     r15, EVENT_FOREVER
        je      .pipe
        cmp     r15, 0x7fffffff
        ja      .invalid
        add     r15, [irq_tick_count]
.pipe:
        test    r14d, EVENT_PIPE_READ or EVENT_PIPE_WRITE
        jz      .child
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     rcx, [rbp + task_pid]
        call    app_pipe_lookup
        test    rax, rax
        jz      .missing
        cmp     dword [rax + pipe_duplex], 0
        jne     .child
        mov     eax, EVENT_PIPE_WRITE
        mov     ecx, EVENT_PIPE_READ
        test    dl, 1
        cmovnz  eax, ecx
        test    r14d, eax
        jnz     .invalid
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
        test    r14d,EVENT_PPPOE
        jz      .udp
        cmp     [pppoe_owner],rbp
        jne     .missing
.udp:
        test    r14d,EVENT_DGRAM_READ
        jz      .stream
        mov     r11,[r12+CPU_FRAME_R8]
        mov     eax,r11d
        cmp     rax,r11
        jne     .invalid
        call    net_udp_lookup
        test    rax,rax
        jz      .missing
        mov     [r13+thread_event_udp],r11
.stream:
        test    r14d,EVENT_STREAM_READ or EVENT_STREAM_WRITE
        jz      .store
        mov     r11,[r12+CPU_FRAME_R9]
        mov     [r13+thread_event_tcp],r11
        call    net_tcp_lookup
        mov     rax,r13
        mov     r13,[app_thread_running]
        test    rax,rax
        jz      .missing
        cmp     byte [rax+tcp_state],TCP_BOUND
        je      .invalid
        test    r14d,EVENT_STREAM_WRITE
        jz      .store
        cmp     byte [rax+tcp_state],TCP_LISTEN
        je      .invalid
.store:
        mov     [r13 + thread_event_mask], r14d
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
        test    eax, EVENT_IPC
        jz      .window_close
        cmp     qword [r13 + thread_ipc_page], 0
        jne     .window_close
        mov     rax, APP_ENOTREADY
        jmp     .resume
.window_close:
        mov     r8,[r13+thread_window]
        test    eax,EVENT_FOCUS_LOST
        jz      .motion
        mov     byte [r8+window_focus_pending],0
.motion:
        test    eax,EVENT_POINTER_MOVE
        jz      .close
        app_pointer_sample r9d
        mov     [r8+window_pointer_seen],r9d
.close:
        test    eax, EVENT_WINDOW_CLOSE
        jz      .wake
        mov     byte [r8 + window_close_pending], 0
.wake:
        test    eax,EVENT_BACKGROUND
        jz      .consume_redraw
        mov     byte [r13+thread_bgr_state],1
.consume_redraw:
        test    eax, EVENT_REDRAW
        jz      .pcm
        mov     r8d, [app_redraw_generation]
        mov     [r13 + thread_redraw_seen], r8d
        mov     byte [r13 + thread_redraw_pending], 0
.pcm:
        test    eax, EVENT_PCM_VOLUME
        jz      .clipboard
        mov     r8, [pcm_volume_sequence]
        mov     [r13 + thread_pcm_volume_seen], r8
.clipboard:
        test    eax, EVENT_CLIPBOARD
        jz      .key_locks
        mov     r8, [app_clip_revision]
        mov     [r13 + thread_clip_seen], r8
.key_locks:
        test    eax, EVENT_KEY_LOCKS
        jz      .resume
        mov     r8b, [input_kbd_mods]
        and     r8b, INPUT_ACTIVITY_LOCKS
        mov     [r13 + thread_key_locks_seen], r8b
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
