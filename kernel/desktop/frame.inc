; The full desktop pass handles events, device management and applications.
; Short wakes service only xHCI completions, pointer motion and a due frame.
; Never move a grab past an unconsumed button transition.
desktop_frame_wake:
        desktop_enter
        call    xhci_frame_poll
        call    xhci2.xhci_frame_poll
        call    cfl_flip_poll
        mov     rax,[input_mouse_edge_write]
        cmp     rax,[app_window_edge_read]
        jne     .events
        mov     eax,[input_mouse_x]
        cmp     eax,[app_cursor_input_x]
        jne     .motion
        mov     eax,[input_mouse_y]
        cmp     eax,[app_cursor_input_y]
        je      .pending
.motion:
        mov     rbp,[app_window_drag_owner]
        test    rbp,rbp
        jz      .compose
        test    dword [rbp+window_grab_x],80000000h
        jnz     .events
        mov     ecx,[input_mouse_x]
        mov     edx,[input_mouse_y]
        call    app_window_drag
        jmp     .compose
.pending:
        cmp     byte [desktop_scene_changed],0
        jne     .check
        cmp     byte [desktop_frame_pending],0
        jne     .check
        cmp     byte [video_gpu_dirty],0
        je      .done
.check:
        call    video_frame_due
        jc      .done
.compose:
        call    desktop_frame_pass
.done:
        desktop_leave
        clc
        ret
.events:
        desktop_leave
        stc
        ret

; Keep the latency-critical path together. No network or audio maintenance
; between composition and presentation. A hardware cursor can move even
; while a client update waits for the next scanout.
desktop_frame_pass:
        desktop_enter
        ; Preserve the submitted canvas until the copy engine retires.
        ; Input and client backing surfaces keep accumulating changes.
        cmp     byte [bcs_pending],0
        jne     .done
        call    desktop_read_tsc
        mov     r12,rax
        call    app_window_flush
        cmp     byte [video_gpu_online],0
        jne     .done
        cmp     byte [video_gpu_dirty],0
        je      .done
        mov     byte [desktop_burst],12
        call    desktop_read_tsc
        sub     rax,r12
        add     [video_compose_cycles],rax
        call    video_gop_pump
.done:
        desktop_leave
        ret
