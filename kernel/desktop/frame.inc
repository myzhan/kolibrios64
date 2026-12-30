; BSP short LAPIC wake in CPL3. CF clear only when the desktop has work
; and can use a frame now. No polling, drawing, or scheduling on this stack.
desktop_frame_user_due:
        cmp     byte [video_gpu_online],0
        jne     .skip
        cmp     byte [video_gop_seeded],0
        je      .skip
        mov     rax,[app_task_running]
        test    rax,rax
        jz      .skip
        cmp     byte [rax+task_debug_state],0
        jne     .skip
        mov     rax,[input_mouse_edge_write]
        cmp     rax,[app_window_edge_read]
        jne     .skip
        cmp     byte [desktop_frame_pending],0
        jne     .due
        cmp     byte [desktop_scene_changed],0
        jne     .due
        cmp     byte [video_gpu_dirty],0
        jne     .due
        cmp     dword [app_drag_moved],0
        jne     .due
        ; A new report may be the first indication that a drag moved.
        ; Avoid parking on every millisecond of an idle grab.
        sub     rsp,40
        call    xhci_frame_ready
        je      .check
        call    xhci2.xhci_frame_ready
.check:
        lea     rsp,[rsp+40]
        jne     .skip
.due:
        jmp     video_frame_due
.skip:
        stc
        ret

; The full desktop pass handles events, device management and applications.
; Short wakes service only xHCI completions, pointer motion and a due frame.
; Never move a grab past an unconsumed button transition.
desktop_frame_wake:
        desktop_enter
        call    xhci_frame_poll
        call    xhci2.xhci_frame_poll
        call    cfl_flip_poll
        desktop_leave
        jmp     desktop_frame_input

; On a short wake, consume the latest position only when its pixels can
; be shown. Keep updating captured geometry at input rate, independently
; of sprite drawing, so the final release always uses its own sample.
desktop_frame_input:
        desktop_enter
        mov     rax,[input_mouse_edge_write]
        cmp     rax,[app_window_edge_read]
        jne     .events
        ; A round trip can end on the last painted pixel while the
        ; pending grab or a hardware cursor is still at its midpoint.
        cmp     dword [app_drag_moved],0
        jne     .motion
        cmp     byte [app_cursor_dirty],0
        jne     .motion
        mov     eax,[input_mouse_x]
        cmp     eax,[app_cursor_input_x]
        jne     .motion
        mov     eax,[input_mouse_y]
        cmp     eax,[app_cursor_input_y]
        je      .pending
.motion:
        mov     rbp,[app_window_drag_owner]
        test    rbp,rbp
        jz      .pointer
        test    dword [rbp+window_grab_x],80000000h
        jnz     .events
        mov     ecx,[input_mouse_x]
        mov     edx,[input_mouse_y]
        call    app_window_drag
.pointer:
        cmp     byte [video_gpu_online],0
        jne     .compose
        mov     byte [desktop_burst],12
        cmp     byte [cfl_cursor_active],0
        jne     .compose
        ; Software sprites touch the canvas, so avoid a save, restore,
        ; hit test and window traversal for every intermediate report.
        mov     byte [desktop_frame_pending],1
        jmp     .check
.pending:
        cmp     byte [desktop_scene_changed],0
        jne     .check
        cmp     byte [desktop_frame_pending],0
        jne     .check
        cmp     byte [video_gpu_dirty],0
        je      .done
.check:
        cmp     byte [bcs_pending],0
        jne     .done
        cmp     byte [cfl_flip_pending],0
        jne     .done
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
        je      .ready
        call    cfl_cursor_motion
        jmp     .done
.ready:
        call    desktop_read_tsc
        mov     r12,rax
        call    app_window_flush
        cmp     byte [video_gpu_online],0
        jne     .done
        cmp     byte [video_gpu_dirty],0
        jne     .dirty
        ; An identical client repaint did not create a frame. It must
        ; not credit its workers to an unrelated later pointer update.
        mov     dword [video_tile_helpers],0
        jmp     .done
.dirty:
        mov     byte [desktop_burst],12
        call    desktop_read_tsc
        sub     rax,r12
        add     [video_compose_cycles],rax
        call    video_gop_pump
.done:
        desktop_leave
        ret
