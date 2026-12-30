; Backed process windows share the desktop. Window helpers take the task
; record in RBP. Focus and the compositor's layer determine input routing.

APP_WINDOW_NORMAL = 0
APP_WINDOW_MAX = 1
APP_WINDOW_MIN = 2
APP_WINDOW_SHADED = THREAD_WINDOW_SHADED
APP_WINDOW_TITLE_H = 24
; Reserve one VA range per process or worker window. Primary windows
; use their embedded surface for small clients. Worker surfaces grow on demand.
APP_SURFACES_VA = 0xffffc00050000000
assert APP_SURFACES_VA + APP_WINDOW_LIMIT * VIDEO_MAX_FRAME <= MM_WINDOW_LIMIT
APP_WINDOW_BUTTON_W = 24
APP_WINDOW_TITLE_Y = APP_BLIT_DST_Y - APP_WINDOW_TITLE_H
APP_WINDOW_TASK_X = 78
APP_WINDOW_TASK_GAP = 4
APP_WINDOW_TRAY_W = 91
APP_BAR = 8
include 'window-drag.inc'
include 'window-replay.inc'
include 'window-overlay.inc'
include 'skin.inc'
include 'thread-window.inc'
include 'task-menu.inc'
; r10d = left, r11d = title y, r9d = width for a visible window.
app_window_geometry:
        mov     r10d, [rbp + window_left]
        mov     r11d, [rbp + window_top]
        mov     r9d, [rbp + window_width]
        cmp     byte [rbp + window_mode], APP_WINDOW_MAX
        jne     .normal
        mov     r10d,[app_work_left]
        mov     r11d,[app_work_top]
        mov     r9d,[app_work_width]
        ret
.normal:
        ; Preserve the requested placement for when the desktop grows again.
        mov     eax,[video_logical_width]
        cmp     r9d,eax
        cmova   r9d,eax
        sub     eax,r9d
        cmp     r10d,eax
        cmova   r10d,eax
        mov     eax,[desktop_work_bottom]
        sub     eax,APP_WINDOW_TITLE_H
        cmp     byte [rbp+window_mode],APP_WINDOW_SHADED
        je      .clamp
        sub     eax,[rbp+window_height]
.clamp:
        cmp     r11d,eax
        cmovg   r11d,eax
        mov     eax,[desktop_work_top]
        cmp     r11d,eax
        cmovl   r11d,eax
.done:
        ret

; RBP = task. R8D = requested packed client size, or zero if unchanged.
; Preserve the old surface until the application accepts the new geometry.
; Called by the event scheduler as well as the window control syscall.
app_window_resize_target:
        xor     r8d,r8d
        cmp     dword [rbp+window_min_size],0
        je      .done
        cmp     byte [rbp+window_withdrawn],0
        jne     .done
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        ja      .done
        jne     .normal
        mov     r8d,[app_work_width]
        mov     r9d,[app_work_height]
        sub     r9d,APP_WINDOW_TITLE_H
        jmp     .pack
.normal:
        mov     r8d,[video_logical_width]
        mov     r9d,[desktop_work_bottom]
        sub     r9d,[desktop_work_top]
        sub     r9d,APP_WINDOW_TITLE_H
        movzx   edx,word [rbp+window_normal_size]
        cmp     r8d,edx
        cmova   r8d,edx
        movzx   edx,word [rbp+window_normal_size+2]
        cmp     r9d,edx
        cmova   r9d,edx
.pack:
        movzx   edx,word [rbp+window_min_size]
        cmp     r8d,edx
        cmovl   r8d,edx
        movzx   edx,word [rbp+window_min_size+2]
        cmp     r9d,edx
        cmovl   r9d,edx
        cmp     r8d,[rbp+window_width]
        jne     .changed
        cmp     r9d,[rbp+window_height]
        jne     .changed
        xor     r8d,r8d
        ret
.changed:
        shl     r9d,16
        or      r8d,r9d
.done:
        ret

; Normal client geometry after clamping the title and clipping the bottom.
app_window_normal_client:
        sub     rsp,40
        call    app_window_geometry
        add     rsp,40
        add     r11d,APP_WINDOW_TITLE_H
        mov     r8d,r9d
        xor     r9d,r9d
        cmp     byte [rbp+window_mode],APP_WINDOW_SHADED
        je      .out
        mov     r9d,[desktop_work_bottom]
        sub     r9d,r11d
        cmp     r9d,[rbp+window_height]
        cmova   r9d,[rbp+window_height]
.out:
        ret

; Fit the backed client into the maximized viewport without changing its
; aspect ratio. R8D/R9D = fitted width/height, R10D/R11D = screen origin.
app_window_max_client:
        mov     r8d,[app_work_width]
        mov     r9d,[app_work_height]
        sub     r9d,APP_WINDOW_TITLE_H
        mov     eax, [rbp + window_height]
        imul    eax, r8d
        mov     ecx,[rbp+window_width]
        imul    ecx,r9d
        xor     edx, edx
        cmp     eax, ecx
        ja      .fit_height
        div     dword [rbp + window_width]
        test    eax,eax
        jnz     .height
        inc     eax                     ; at least one row for a thin client
.height:
        mov     r9d, eax
        jmp     .center
.fit_height:
        mov     eax, ecx
        div     dword [rbp + window_height]
        test    eax,eax
        jnz     .width
        inc     eax
.width:
        mov     r8d, eax
.center:
        mov     r10d,[app_work_width]
        sub     r10d, r8d
        shr     r10d, 1
        add     r10d,[app_work_left]
        mov     r11d,[app_work_height]
        sub     r11d,APP_WINDOW_TITLE_H
        sub     r11d, r9d
        shr     r11d, 1
        add     r11d,[app_work_top]
        add     r11d,APP_WINDOW_TITLE_H
        ret

; Unlink RBP from the window order. The link can be the list head.
app_window_unlink:
        lea     rdx, [app_window_order]
.next:
        mov     rax, [rdx]
        test    rax, rax
        jz      .out
        cmp     rax, rbp
        je      .unlink
        lea     rdx, [rax + window_behind]
        jmp     .next
.unlink:
        mov     rax, [rbp + window_behind]
        mov     [rdx], rax
.out:
        ret

include 'window-damage.inc'
include 'window-upload.inc'
include 'window-tiles.inc'
include 'window-motion.inc'
include 'window-scale.inc'

; Repaint the base after a window changes geometry or order. Otherwise
; composite only changed clients and any window covering them.
app_window_flush:
        app_enter
        call    cfl_cursor_poll
        call    desktop_cursor_sync
        mov     byte [desktop_frame_pending],0
        cmp     byte [app_fullscreen_visible], 0
        jne     .out
        ; Coalesce client writes and saved drags before any canvas work.
        ; Order, lifecycle, resize and grab release stay synchronous.
        cmp     byte [video_gpu_online],0
        jne     .compose
        test    byte [app_window_dirty],0xff-APP_OVERLAY
        jnz     .compose
        cmp     byte [app_window_dirty],APP_OVERLAY
        je      .admit
        cmp     dword [app_drag_moved],0
        je      .client
        cmp     qword [app_window_drag_owner],0
        je      .compose
        jmp     .admit
.client:
        cmp     byte [desktop_scene_changed],0
        je      .compose
.admit:
        call    video_frame_due
        jnc     .compose
        mov     byte [desktop_frame_pending],1
        mov     byte [desktop_burst],12
        inc     qword [video_frame_deferred]
        app_leave
        ret
.compose:
        mov     byte [desktop_scene_changed],0
        mov     r12, [app_window_front]
        call    app_window_layer_floor
        mov     r15d,eax
        ; The taskbar is disjoint from windows and transient layers.
        ; Refresh it once, even with no windows and no base cache.
        test    byte [app_window_dirty],APP_BAR
        jz      .scene
        test    byte [app_window_dirty],1 or APP_RESTACK
        jnz     .scene
        and     byte [app_window_dirty],0xff-APP_BAR
        cmp     dword [desktop_bar_h],0
        je      .scene
        cmp     dword [desktop_bar_folded],0
        jne     .scene
        call    app_window_erase_pointer
        call    app_window_collect_buttons
        call    app_bar_update
        call    app_bar_buttons
        call    app_window_place_pointer
.scene:
        mov     al,[app_window_dirty]
        mov     [app_overlay_changed],al
        test    al,0xff-APP_OVERLAY
        jnz     .rebuild
        xor     r13d,r13d
        mov     rax, [app_input_panel]
        test    rax, rax
        jz      .ordinary
        cmp     byte [rax + window_mode], APP_WINDOW_MIN
        je      .ordinary
        cmp     byte [rax + window_dirty], 0
        jne     .stack_update
        ; The panel floats above even a focused top-layer window.
        mov     r13d,1
.ordinary:
        xor     r14d,r14d               ; front-to-back traversal has passed focus
        mov     rax,[app_window_order]
.background:
        test    rax,rax
        jz      .front
        cmp     rax,r12
        jne     .other_window
        inc     r14d
        jmp     .behind
.other_window:
        cmp     byte [rax+window_mode],APP_WINDOW_MIN
        je      .behind
        test    r12,r12
        jz      .background_dirty
        movsx   edx,byte [rax+window_layer]
        cmp     edx,r15d
        jl      .behind
        cmp     dl,[r12+window_layer]
        jg      .upper_layer
        jl      .lower
        ; A passive popup can precede the focus in the same layer.
        ; Painting the focused client alone would overwrite the popup.
        test    r14d,r14d
        jz      .upper_layer
.lower:
        cmp     byte [r12+window_mode],APP_WINDOW_MAX
        jne     .background_dirty
        cmp     byte [r12+window_composite],WINDOW_COMPOSITE_OPAQUE
        jne     .background_dirty
        cmp     qword [r12+window_shape_mask],0
        jne     .background_dirty
        call    app_window_full_workarea
        je      .behind
        jmp     .background_dirty
.upper_layer:
        mov     r13d,1
.background_dirty:
        cmp     byte [rax+window_dirty],0
        jne     .stack_update
.behind:
        mov     rax,[rax+window_behind]
        jmp     .background
.front:
        cmp     dword [app_drag_moved],0
        je      .stationary
        ; The traversal above already rejected dirty background clients.
        ; A higher layer or a focus change requires ordinary composition.
        test    r13d,r13d
        jnz     .full
        xor     r14d,r14d
.drag:
        test    r12,r12
        jz      .full
        cmp     r12,[app_drag_saved]
        jne     .full
        cmp     r12,[app_window_drag_owner]
        je      .captured
        ; A real release can end a drag before the last coalesced
        ; position is painted. Retain the validated snapshot for this
        ; pass only. A cancelled grab or a new owner cannot use it.
        cmp     qword [app_window_drag_owner],0
        jne     .full
        cmp     dword [app_drag_moved],APP_DRAG_FINAL
        jne     .full
.captured:
        mov     rbp,r12
        call    app_overlay_clients
        jc      .full
        cmp     dword [app_drag_moved],0
        je      .held
        call    app_drag_scroll
        jc      .full
        test    r14d,r14d
        jz      .drag_draw
        ; Scroll first, so a lower client's new pixels are routed using
        ; the new window position, including just exposed edges.
        call    app_stack_update
        jc      .full
.drag_draw:
        call    app_drag_title_paint
        jc      .redraw_title
        call    app_motion_begin
        call    app_window_draw_client
        jmp     .drag_done
.redraw_title:
        mov     r10d,[app_drag_x]
        mov     r11d,[app_drag_y]
        mov     r8d,[app_drag_w]
        mov     r9d,APP_WINDOW_TITLE_H
        call    video_damage_rect
        call    app_motion_begin
        call    app_window_draw
.drag_done:
        call    app_motion_end
        call    app_replay_track
        jmp     .overlay
.idle:
        cmp     byte [app_overlay_changed],0
        je      .out
        call    app_overlay_uncover
        jc      .full
        jmp     .overlay
.stationary:
        test    r12,r12
        jz      .idle
        mov     rbp, r12
        cmp     byte [rbp + window_dirty], 0
        je      .idle
        test    r13d, r13d
        jnz     .stack_update
        cmp     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        jne     .full
        cmp     qword [rbp+window_shape_mask],0
        jne     .full
        call    app_overlay_clients
        jc      .full
        cmp     byte [rbp+window_mode],APP_WINDOW_NORMAL
        jne     .max_damage
        xor     ecx,ecx                ; no window above the foreground client
        call    app_client_update
        jmp     .overlay
.stack_update:
        mov     r14d,1
        cmp     qword [app_drag_saved],0
        jne     .drag
        cmp     qword [app_window_drag_owner],0
        jne     .full
        call    app_overlay_clients
        jc      .full
        call    app_stack_update
        jc      .full
        jmp     .overlay
.held:
        ; A stationary grab should not cause an unrelated background
        ; animation to repaint either the entire front client or desktop.
        call    app_drag_bounds
        jc      .full
        cmp     r10d,[app_drag_x]
        jne     .full
        cmp     r11d,[app_drag_y]
        jne     .full
        cmp     r8d,[app_drag_w]
        jne     .full
        cmp     r9d,[app_drag_h]
        jne     .full
        call    app_stack_update
        jc      .full
        cmp     byte [rbp+window_dirty],0
        je      .overlay
        xor     ecx,ecx
        call    app_client_update
        jmp     .overlay
.max_damage:
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        jne     .overlay                ; shaded windows have no client
        call    app_scale_ready
        jc      .unscaled_damage
        xor     ecx,ecx
        call    app_client_update
        jmp     .overlay
.unscaled_damage:
        cmp     byte [app_overlay_kept],0
        je      @f
        call    app_overlay_peel
@@:
        call    app_window_max_client
        call    video_damage_rect
        call    app_window_draw_client
        jmp     .overlay
.full:
        mov     byte [app_window_dirty],1
.rebuild:
        mov     qword [app_drag_saved],0
        call    app_window_collect_buttons
        call    desktop_taskbar_follow_switch
        xor     eax,eax
        xchg    al,[app_window_dirty]
        and     al,0xff-APP_OVERLAY-APP_BAR
        cmp     al,APP_RESTACK
        jne     .base
        call    app_replay_begin
        jnc     .buttons
.base:
        mov     byte [app_overlay_kept],0
        mov     byte [video_gpu_dirty],1
        call    desktop_repaint_base
        call    app_base_snapshot
.buttons:
        call    app_bar_buttons
.windows:
        mov     r13d,r15d
.layer:
        mov     rcx,[app_window_order]
        mov     edx,r13d
        call    app_window_paint_order
        inc     r13d
        cmp     r13d,WINDOW_LAYER_TOP
        jle     .layer
.panel:
        cmp     byte [app_replaying],0
        je      .input_panel
        call    app_replay_finish
        jc      .base
        jmp     .track
.input_panel:
        mov     rbp, [app_input_panel]
        test    rbp, rbp
        jz      .track
        call    app_window_draw
.track:
        call    app_replay_track
.overlay:
        mov     al,[app_overlay_kept]
        mov     byte [app_overlay_kept],0
        cmp     al,1
        je      .place
        ja      .full
        and     byte [app_window_dirty],0xff-APP_OVERLAY
        mov     dword [app_overlay_count],0
        mov     dword [app_overlay_used],0
        mov     eax,[video_logical_width]
        mov     [app_overlay_width],eax
        mov     eax,[video_logical_height]
        mov     [app_overlay_height],eax
        cmp     qword [desktop_menu_flag], 0
        je      .pointer
        call    desktop_menu_open
.pointer:
        call    desktop_dock_draw
        call    desktop_notify_draw
        call    app_task_menu_draw
        call    app_overlay_trim
.place:
        call    app_window_place_pointer
.out:
        mov     dword [app_drag_moved],0
        cmp     dword [app_drag_mapped],0
        je      .clear_windows
        cmp     qword [app_window_drag_owner],0
        jne     .clear_windows
        call    app_drag_release
.clear_windows:
        mov     rax,[app_window_order]
.clear:
        test    rax,rax
        jz      .cleared
        ; A stationary grab can also receive a client update. Invalidate
        ; learned translations before consuming the producer's dirty bit.
        cmp     rax,[app_drag_saved]
        jne     .consume
        cmp     byte [rax+window_dirty],0
        je      .consume
        call    app_motion_invalidate
.consume:
        mov     byte [rax+window_dirty],0
        mov     rax,[rax+window_behind]
        jmp     .clear
.cleared:
        app_leave
        ret

app_bar_buttons:
        app_enter
        cmp     dword [desktop_bar_h],0
        je      .done
        cmp     dword [desktop_bar_show_apps],0
        je      .done
        cmp     dword [desktop_bar_folded],0
        jne     .done
        xor     ebx,ebx
.task:
        cmp     ebx,[app_button_count]
        jae     .done
        mov     rbp,[app_button_list+rbx*8]
        call    app_window_draw_task
        inc     ebx
        jmp     .task
.done:
        app_leave
        ret

app_window_paint_order:
        ; The BSP compositor is serialized. Use a bounded scratch list so
        ; a tall stack of overlapping worker windows cannot exhaust RSP.
        app_enter
        xor     ebx,ebx
.next:
        test    rcx,rcx
        jz      .draw
        cmp     rcx,[app_input_panel]
        je      .skip
        cmp     [rcx+window_layer],dl
        jne     .skip
        mov     [app_paint_list+rbx*8],rcx
        inc     ebx
.skip:
        mov     rcx,[rcx+window_behind]
        jmp     .next
.draw:
        test    ebx,ebx
        jz      .done
        dec     ebx
        mov     rbp,[app_paint_list+rbx*8]
        cmp     byte [app_replaying],0
        je      .regular
        cmp     rbp,[app_replay_grab]
        je      .draw
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        je      .draw
        call    app_replay_title
        jmp     .draw
.regular:
        cmp     rbp,[app_window_drag_owner]
        jne     .paint
        call    app_drag_save
.paint:
        call    app_window_draw
        jmp     .draw
.done:
        app_leave
        ret

; ECX = button left, R8D = width. Keep the tray clear even with every
; process slot occupied. The last button needs no trailing gap.
app_window_task_x:
        mov     eax,[rbp+window_button_index]
        sub     eax,[desktop_bar_first]
        cmp     eax,[desktop_bar_slots]
        jae     .off_page
        mov     ecx,[desktop_bar_task_step]
        lea     r8d,[rcx-APP_WINDOW_TASK_GAP]
        imul    ecx,eax
        add     ecx,[desktop_bar_tasks_left]
        clc
        ret
.off_page:
        stc
        ret

app_window_draw_task:
        app_enter
        call    app_window_task_x
        jc      .done
        mov     edx,[desktop_bar_button_y]
        mov     r9d,[desktop_bar_button_h]
        mov     eax, 0x475676
        mov     r10,[rbp+window_tid]
        cmp     r10,[desktop_switch_tid]
        jne     .focused
        mov     eax,[desktop_bar_switch_color]
        jmp     .draw
.focused:
        cmp     rbp, [app_window_front]
        jne     .draw
        mov     eax, 0x7484a5
.draw:
        mov     [rsp+32], eax
        call    video_fill_rect
        call    app_window_task_x
        cmp     r8d,8
        jb      .done
        add     ecx, 4
        ; Six pixels per glyph, allow the last glyph to use the gap.
        lea     eax,[r8-2]
        xor     edx,edx
        mov     r10d,6
        div     r10d
        mov     r10d,12                ; 16-byte local label includes NUL
        cmp     eax,r10d
        cmovb   r10d,eax
        mov     edx,[desktop_bar_label_y]
        mov     r8d,[desktop_bar_text_color]
        mov     r9, [rbp + task_title]
        lea     rax, [rbp + window_caption]
        cmp     byte [rax], 0
        cmovne  r9, rax
        ; Draw at most twelve characters within the task button.
        mov     rsi, r9
        sub     rsp, 16
        lea     rdi, [rsp]
        mov     r9, rdi
.copy:
        lodsb
        stosb
        test    al, al
        jz      .label
        dec     r10d
        jnz     .copy
        mov     byte [rdi], 0
.label:
        ; Supply the renderer with an aligned frame below the local label.
        sub     rsp, 32
        call    classic_text
        add     rsp, 48
.done:
        app_leave
        ret

app_window_toggle_desktop:
        app_enter
        xor     ecx, ecx
        call    app_window_focus
        mov     qword [app_window_drag_owner], 0
        mov     rbp,[app_window_order]
        xor     ebx,ebx
.next:
        test    rbp,rbp
        jz      .hidden
        mov     rax,rbp
        call    app_window_switchable
        jc      .advance
        mov     al, [rbp + window_mode]
        cmp     al, APP_WINDOW_MIN
        je      .advance
        mov     [rbp + window_restore], al
        mov     byte [rbp + window_mode], APP_WINDOW_MIN
        inc     ebx
.advance:
        mov     rbp,[rbp+window_behind]
        jmp     .next
.hidden:
        test    ebx,ebx
        jnz     .done
        mov     rax,[app_window_order]
        xor     ecx,ecx
.restore:
        test    rax,rax
        jz      .focus
        call    app_window_switchable
        jc      .below
        mov     dl,[rax+window_restore]
        mov     [rax+window_mode],dl
        test    rcx,rcx
        cmovz   rcx,rax
.below:
        mov     rax,[rax+window_behind]
        jmp     .restore
.focus:
        call    app_window_focus
.done:
        or      byte [app_window_dirty],APP_RESTACK
        app_leave
        ret

; RAX is a window from app_window_order. CF skips non-interactive entries.
app_window_switchable:
        cmp     rax,[app_input_panel]
        je      .skip
        test    byte [rax+task_status],APP_WINDOW_LIVE_BIT
        jz      .skip
        cmp     byte [rax+window_close],0
        jne     .skip
        cmp     byte [rax+window_withdrawn],0
        jne     .skip
        cmp     qword [rax+task_console_owner],0
        jne     .skip
        clc
        ret
.skip:
        stc
        ret

app_window_draw:
        test    byte [rbp + task_status],APP_WINDOW_LIVE_BIT
        jz      .hidden
        cmp     byte [rbp + window_close], 0
        jne     .hidden
        cmp     byte [rbp + window_mode], APP_WINDOW_MIN
        je      .hidden
        app_enter
        cmp     qword [rbp+window_shape_mask],0
        je      .frame
        call    app_window_shape_save
        test    eax,eax
        jz      .done
.frame:
        ; Replay composites the fitted client and margins together,
        ; after clipping both against the new stack.
        cmp     byte [app_replaying],0
        jne     .title
        cmp     byte [rbp + window_mode], APP_WINDOW_MAX
        jne     .title
        cmp     qword [rbp+window_shape_mask],0
        jne     .title
        cmp     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        jne     .title
        ; An opaque client filling the viewport will overwrite every
        ; pixel. Clear only when aspect fitting leaves visible margins.
        call    app_window_max_client
        cmp     r8d,[app_work_width]
        jne     .matte
        add     r9d,APP_WINDOW_TITLE_H
        cmp     r9d,[app_work_height]
        je      .title
.matte:
        mov     ecx,[app_work_left]
        mov     edx,[app_work_top]
        add     edx,APP_WINDOW_TITLE_H
        mov     r8d,[app_work_width]
        mov     r9d,[app_work_height]
        sub     r9d,APP_WINDOW_TITLE_H
        mov     dword [rsp+32], 0
        call    video_fill_rect
.title:
        call    app_window_geometry
        mov     r12d, r10d
        mov     r13d, r11d
        lea     r14d, [r10d + r9d - 3 * APP_WINDOW_BUTTON_W]
        cmp     byte [rbp+window_can_shade],0
        je      .title_box
        sub     r14d,APP_WINDOW_BUTTON_W
.title_box:
        call    app_skin_draw
        sub     rsp, 128
        lea     rdi, [rsp + 32]
        mov     rsi, [rbp + task_title]
        lea     rax, [rbp + window_caption]
        cmp     byte [rax], 0
        cmovne  rsi, rax
        mov     ecx, r14d
        sub     ecx, r12d
        sub     ecx, 8
        shr     ecx, 3
        mov     eax, WINDOW_TITLE_MAX
        cmp     ecx,eax
        cmova   ecx,eax
        xor     r10d,r10d
        jecxz   .terminate_title
.title_char:
        lodsb
        test    al,al
        jns     .title_store
        ; Limit the displayed cell count, not the source UTF-8 byte count.
        call    app_caption_oem
        mov     r10d,1
.title_store:
        stosb
        test    al, al
        jz      .title_ready
        dec     ecx
        jnz     .title_char
.terminate_title:
        mov     byte [rdi], 0
.title_ready:
        lea     ecx, [r12d + 8]
        mov     edx,r13d
        mov     r8d,[app_colors+SC_GRAB_TEXT]
        lea     r9,[rsp+32]
        call    app_caption_text
        add     rsp, 128
        cmp     byte [rbp+window_can_shade],0
        je      .client
        lea     ecx,[r14+8]
        lea     edx,[r13+4]
        mov     r8d,[app_colors+SC_GRAB_TEXT]
        lea     r9,[app_window_shade_label]
        call    video_puts
.client:
        call    app_drag_title_save
        cmp     qword [rbp+window_shape_mask],0
        je      .ordinary
        ; Restore the title, then draw only the opaque client pixels.
        call    app_window_shape_restore
        call    app_window_shape_client
        jmp     .done
.ordinary:
        cmp     byte [app_replaying],0
        jne     .done
        call    app_window_draw_client
.done:
        app_leave
.hidden:
        ret

app_window_draw_client:
        cmp     byte [rbp+window_mode],APP_WINDOW_SHADED
        je      .shaded
        app_enter
        cmp     byte [rbp + window_mode], APP_WINDOW_MAX
        je      .maximized
        call    app_window_normal_client
        cmp     rbp,[app_drag_saved]
        jne     .packed
        call    app_client_surface
        jmp     .done
.packed:
        mov     rcx,[rbp+window_pixels]
        mov     edx,r10d
        mov     [rsp+32],r9d
        ; A wider backing always starts at x=0. Blit at its original
        ; stride into the full canvas, scanout clips the hidden columns.
        mov     r9d,[rbp+window_width]
        mov     r8d,r11d
        call    app_window_blit_client
        jmp     .done
.maximized:
        call    app_window_max_client
        ; Resizable applications commonly supply a native-size surface.
        ; Preserve the original stride and OR mode in the regular blit.
        cmp     r8d,[rbp+window_width]
        jne     .scale
        cmp     r9d,[rbp+window_height]
        je      .packed
.scale:
        mov     edi,-1                  ; source row cached in app_window_row
        mov     r13d, r8d
        mov     r14d, r9d
        mov     r15d, r10d
        mov     ebx, r11d
        xor     r12d, r12d
.row:
        mov     eax, r12d
        imul    eax, [rbp + window_height]
        xor     edx, edx
        div     r14d
        cmp     eax,edi
        je      .emit
        mov     r11d,eax
        imul    eax, [rbp + window_width]
        mov     rsi, [rbp + window_pixels]
        lea     rsi, [rsi + rax*4]
        lea     rdi, [app_window_row]
        mov     ecx, r13d
        xor     r10d, r10d
        cld
.pixel:
        mov     eax, [rsi]
        stosd
        add     r10d, [rbp + window_width]
.advance_source:
        cmp     r10d, r13d
        jb      .next
        sub     r10d, r13d
        add     rsi, 4
        jmp     .advance_source
.next:
        dec     ecx
        jnz     .pixel
        mov     edi,r11d                ; blit preserves RDI across rows
.emit:
        lea     rcx, [app_window_row]
        mov     edx, r15d
        lea     r8d, [r12 + rbx]
        mov     r9d, r13d
        mov     dword [rsp+32], 1
        call    app_window_blit_client
        inc     r12d
        cmp     r12d, r14d
        jb      .row
.done:
        app_leave
.shaded:
        ret

; Keep the clipping and packing rules identical for both client modes.
app_window_blit_client:
        cmp     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        jne     video_or_rect
        jmp     video_blit_rect

app_window_pump:
        app_enter
        call    app_task_menu_pump
        mov     r13, [input_mouse_edge_write]
        cmp     qword [app_fullscreen_owner], 0
        jne     .overflow
        mov     r14, [app_window_edge_read]
        mov     rax, r13
        sub     rax, r14
        cmp     rax, INPUT_MOUSE_EDGE_CAP
        ja      .overflow
.edge:
        cmp     r14, r13
        je      .move
        mov     eax, r14d
        and     eax, INPUT_MOUSE_EDGE_CAP - 1
        shl     eax, 4
        lea     rdx, [input_mouse_edges]
        mov     r12, [rdx + rax]
        mov     r15, [rdx + rax + 8]
        inc     r14
        mov     [app_window_edge_read], r14
        mov     rax,r12
        shr     rax,48
        test    al,al
        jnz     .client_edge
        bt      r12,57
        jc      .client_edge
.primary:
        bt      r12, 35                 ; finish a left drag on its sampled release
        jnc     .presses
        bt      r12, 32
        jc      .presses
        cmp     qword [icon_capture],0
        je      .release_window
        movzx   ecx,r12w
        mov     edx,r12d
        shr     edx,16
        call    desktop_icon_release
.release_window:
        mov     rbp, [app_window_drag_owner]
        test    rbp, rbp
        jz      .presses
        movzx   ecx, r12w
        mov     edx, r12d
        shr     edx, 16
        call    app_window_drag_finish
.presses:
        mov     r9, r12
        shr     r9, 32
        mov     eax, r9d
        and     eax, 7
        jz      .edge
        shr     r9d, 8
        lea     r9d, [r9+rax*8]          ; held bits 0..2, new presses 3..5
        movzx   ecx, r12w
        mov     edx, r12d
        shr     edx, 16
        call    app_window_route_click
        cmp     qword [desktop_app_launch_requested], 0
        jne     .done
        test    eax, eax
        jz      .edge
        jmp     .done
.client_edge:
        ; Wheels and extended buttons share client hit testing, without
        ; raising the window. A primary chord also takes the normal path.
        cmp     qword [desktop_menu_flag],0
        jne     .miss_client
        movzx   ecx,r12w
        mov     edx,r12d
        shr     edx,16
        call    app_window_at_point
        test    rax,rax
        jz      .miss_client
        mov     rbp,rax
        movzx   ecx,r12w
        mov     edx,r12d
        shr     edx,16
        call    app_window_client_point
        cmp     eax,-1
        je      .miss_client
        bt      r12,57
        jnc     .scroll
        mov     ecx,[rbp+window_ext_tail]
        mov     edx,ecx
        sub     edx,[rbp+window_ext_head]
        cmp     edx,WINDOW_EXT_BUTTON_CAP
        jb      .room
        inc     dword [rbp+window_ext_head]
.room:
        and     ecx,WINDOW_EXT_BUTTON_CAP-1
        shl     ecx,4
        lea     rcx,[rbp+window_ext_queue+rcx]
        lea     edx,[r14-1]
        and     edx,INPUT_MOUSE_EDGE_CAP-1
        mov     rdx,[input_mouse_extended+rdx*8]
        mov     [rcx],rdx
        mov     [rcx+8],eax
        mov     [rcx+12],r15d
        inc     dword [rbp+window_ext_tail]
        jmp     .primary
.miss_client:
        bt      r12,57
        jc      .primary
        jmp     .edge
.scroll:
        lea     rdx,[rbp+window_scroll]
        lea     rcx,[rbp+window_hscroll]
        bt      r12,56
        cmovc   rdx,rcx
        mov     [rdx+4],eax
        mov     rax,r12
        shr     rax,48
        movsx   eax,al
        add     eax,[rdx]
        mov     ecx,127
        cmp     eax,ecx
        cmovg   eax,ecx
        neg     ecx
        cmp     eax,ecx
        cmovl   eax,ecx
        mov     [rdx],eax
        jmp     .edge
.move:
        mov     ecx,[input_mouse_x]
        mov     edx,[input_mouse_y]
        call    desktop_icon_motion
        call    desktop_classic_menu_hover
        mov     rbp, [app_window_drag_owner]
        test    rbp, rbp
        jz      .done
        mov     ecx, dword [input_mouse_x]
        mov     edx, dword [input_mouse_y]
        call    app_window_drag
        jmp     .done
.overflow:
        call    desktop_icon_cancel
        ; A stale release must never leave a captured title dragging.
        mov     [app_window_edge_read], r13
        mov     qword [app_window_drag_owner], 0
.done:
        app_leave
        ret

; Visit the taskbar and menu first, then hit-test visible windows in
; reverse paint order. ecx/edx = sampled position, r15 = sampled tick.
app_window_route_click:
        app_enter
        mov     r12d, ecx
        mov     r13d, edx
        mov     r14d, r9d
        cmp     qword [app_task_menu_tid],0
        je      .normal_click
        test    r14b,8
        jz      .dismiss
        call    app_task_menu_click
        jmp     .ignored
.dismiss:
        call    app_task_menu_dismiss
        test    r14b,16
        jz      .ignored
        mov     ecx,r12d
        mov     edx,r13d
        call    desktop_taskbar_contains
        jc      .taskbar
        jmp     .ignored
.normal_click:
        call    desktop_notify_hit
        test    eax,eax
        jnz     .ignored
        test    r14b, 8
        jnz     .primary
        cmp     qword [desktop_menu_flag], 0
        jne     .ignored
        test    r14b,16
        jz      .windows
        mov     ecx,r12d
        mov     edx,r13d
        call    desktop_taskbar_contains
        jc      .taskbar
        jmp     .windows
.primary:
        mov     ecx,r12d
        mov     edx,r13d
        call    desktop_click_pump
        test    eax, eax
        jnz     .ignored
        mov     ecx,r12d
        mov     edx,r13d
        call    desktop_dock_click
        test    eax,eax
        jnz     .ignored
        mov     ecx,r12d
        mov     edx,r13d
        call    desktop_taskbar_contains
        jc      .taskbar
.windows:
        mov     ecx, r12d
        mov     edx, r13d
        call    app_window_at_point
        test    rax, rax
        jz      .shortcut
        mov     rbp, rax
        mov     qword [classic_last_shortcut], 0
        call    app_window_raise
        mov     ecx, r12d
        mov     edx, r13d
        mov     r8, r15
        call    app_window_press
        movzx   eax, byte [rbp + window_pressed]
        jmp     .out
.shortcut:
        test    r14b,16
        jz      .primary_shortcut
        call    app_desktop_menu_open
        jmp     .ignored
.primary_shortcut:
        test    r14b, 8
        jz      .ignored
        mov     ecx, r12d
        mov     edx, r13d
        call    desktop_classic_shortcut
        jmp     .ignored
.taskbar:
        cmp     dword [desktop_bar_folded],0
        jne     .ignored
        cmp     dword [desktop_bar_show_apps],0
        je      .ignored
        xor     ebx,ebx
.button:
        cmp     ebx,[app_button_count]
        jae     .ignored
        mov     rbp,[app_button_list+rbx*8]
        mov     rax,[app_button_tid+rbx*8]
        cmp     [rbp+window_tid],rax
        jne     .next
        test    byte [rbp+task_status],APP_WINDOW_LIVE_BIT
        jz      .next
        cmp     byte [rbp+window_withdrawn],0
        jne     .next
        cmp     qword [rbp+task_console_owner],0
        jne     .next
        call    app_window_task_x
        jc      .next
        mov     eax,r12d
        sub     eax,ecx
        cmp     eax,r8d
        jb      .task_clicked
.next:
        inc     ebx
        jmp     .button
.task_clicked:
        test    r14b,8
        jnz     .primary_task
        call    app_task_menu_open
        jmp     .ignored
.primary_task:
        ; TASKBAR.ASM switches by window slot. A second click on the
        ; focused button minimizes only that window, even for siblings
        ; with the same PID. A minimized window keeps its saved mode.
        cmp     rbp,[app_window_front]
        jne     .select_task
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        je      .select_task
        call    app_window_hide
        jmp     .ignored
.select_task:
        call    app_window_raise
.ignored:
        xor     eax, eax
.out:
        app_leave
        ret

; ECX/EDX = screen coordinates. RAX = visible window or zero.
app_window_at_point:
        app_enter
        cmp     qword [app_task_menu_tid],0
        jne     .desktop
        call    desktop_taskbar_contains
        jc      .desktop
        call    desktop_dock_contains
        jc      .desktop
        mov     r12d, ecx
        mov     r13d, edx
        mov     rbp, [app_input_panel]
        test    rbp, rbp
        jz      .topmost
        call    .hit
        jnc     .found
.topmost:
        call    app_window_layer_floor
        mov     r15d,eax
        mov     r14d,WINDOW_LAYER_TOP
.layers:
        call    .layer
        jnc     .found
        dec     r14d
        cmp     r14d,r15d
        jge     .layers
        jmp     .desktop
.layer:
        mov     rbp, [app_window_order]
.next:
        test    rbp, rbp
        jz      .miss
        cmp     [rbp + window_layer], r14b
        jne     .lower
        call    .hit
        jnc     .layer_hit
.lower:
        mov     rbp, [rbp + window_behind]
        jmp     .next
.layer_hit:
        ret
.found:
        mov     rax, rbp
        jmp     .out
.desktop:
        xor     eax, eax
.out:
        app_leave
        ret
.hit:
        test    byte [rbp + task_status],APP_WINDOW_LIVE_BIT
        jz      .miss
        cmp     byte [rbp + window_close], 0
        jne     .miss
        cmp     byte [rbp + window_mode], APP_WINDOW_MIN
        je      .miss
        cmp     byte [rbp + window_mode], APP_WINDOW_MAX
        je      .maximized
        call    app_window_geometry
        mov     eax, r12d
        sub     eax, r10d
        cmp     eax, r9d
        jae     .miss
        mov     eax, r13d
        sub     eax,r11d
        mov     ecx,APP_WINDOW_TITLE_H
        cmp     byte [rbp+window_mode],APP_WINDOW_SHADED
        je      .height_ready
        add     ecx,[rbp+window_height]
.height_ready:
        cmp     eax,ecx
        jae     .miss
        mov     ecx,r12d
        sub     ecx,r10d
        mov     edx,eax
        jmp     .shape
.maximized:
        mov     ecx,r12d
        sub     ecx,[app_work_left]
        cmp     ecx,[app_work_width]
        jae     .miss
        mov     edx,r13d
        sub     edx,[app_work_top]
        cmp     edx,[app_work_height]
        jae     .miss
.shape:
        cmp     qword [rbp+window_shape_mask],0
        jne     app_window_shape_point
        clc
        ret
.miss:
        stc
        ret

; Give a visible window focus and put it in front within its layer. Keys
; already queued for the old focus cannot be delivered to its successor.
app_window_raise:
        sub     rsp,40
        call    app_window_stack_front
        lea     rsp,[rsp+40]
        jc      .done
        mov     rcx,rbp
        jmp     app_window_focus
.done:
        ret

; Move RBP to the front of its layer without changing keyboard ownership.
; CF is set for a closing, withdrawn or separate input panel window.
app_window_stack_front:
        cmp     byte [rbp + window_close], 0
        jne     .skip
        cmp     byte [rbp + window_withdrawn], 0
        jne     .skip
        sub     rsp,40
        call    app_window_restore
        cmp     rbp,[app_input_panel]
        je      .panel
        ; Repeated clicks in the front client need neither a list
        ; mutation nor a new frame. Restore and focus invalidate separately.
        cmp     rbp,[app_window_order]
        je      .front
        call    app_window_unlink
        mov     rax, [app_window_order]
        mov     [rbp + window_behind], rax
        mov     [app_window_order], rbp
        or      byte [app_window_dirty],APP_RESTACK
.front:
        add     rsp,40
        clc
        ret
.panel:
        add     rsp,40
.skip:
        stc
        ret

app_window_focus:
        cmp     qword [app_fullscreen_owner], 0
        jne     .done
        cmp     rcx, [app_window_front]
        je      .done
        sub     rsp, 40
        call    app_window_suspend_input
        add     rsp, 40
        mov     [app_window_front], rcx
        or      byte [app_window_dirty],APP_RESTACK
.done:
        ret

; RBP is the target window. Use the same close notification as its button.
app_window_request_close:
        cmp     byte [rbp+window_close_events],0
        je      .force
        mov     byte [rbp+window_close_pending],1
        ret
.force:
        mov     byte [rbp+window_close],1
        jmp     app_window_unfocus

; Called on focus change and when the Start menu intercepts input.
; Preserves RCX (the next focus, if any).
app_window_suspend_input:
        mov     qword [app_paste_owner],0
        mov     dword [app_paste_left],0
        call    desktop_icon_cancel
        ; Original gui/window.inc reset_vars on activation/deactivation.
        mov     dword [input_mouse_scroll_v],0
        mov     rax, [input_kbd_used]
        mov     [input_kbd_head], rax
        mov     rax, [app_window_front]
        test    rax, rax
        jz      .done
        mov     byte [rax + task_focus_lost], 1
        mov     byte [rax + window_focus_pending], 1
        mov     byte [rax + window_pressed], 0
        mov     qword [rax+window_ext_head],0
.done:
        ret

; When the front window is hidden or closes, expose the other visible
; window. Clear any capture held by the disappearing window.
app_window_unfocus:
        app_enter
        mov     rax,[rbp+window_tid]
        cmp     rax,[app_task_menu_tid]
        jne     .reset_input
        call    app_task_menu_dismiss
.reset_input:
        mov     qword [rbp+window_ext_head],0
        mov     dword [rbp+window_scroll],0
        mov     dword [rbp+window_hscroll],0
        call    app_fullscreen_release
        cmp     rbp, [app_window_drag_owner]
        jne     .focus
        mov     qword [app_window_drag_owner], 0
.focus:
        cmp     rbp, [app_window_front]
        jne     .done
        xor     ecx, ecx
        mov     rax, [app_window_order]
.candidate:
        test    rax, rax
        jz      .publish
        cmp     rax, [app_input_panel]
        je      .below
        test    byte [rax + task_status],APP_WINDOW_LIVE_BIT
        jz      .below
        cmp     byte [rax + window_mode], APP_WINDOW_MIN
        je      .below
        cmp     byte [rax + window_close], 0
        jne     .below
        mov     rcx, rax
        jmp     .publish
.below:
        mov     rax, [rax + window_behind]
        jmp     .candidate
.publish:
        call    app_window_focus
.done:
        or      byte [app_window_dirty],APP_RESTACK
        app_leave
        ret

; RBP = task, EDX = requested pixel count (zero on removal).
; The mapped length belongs to the slot, not the process. If an unmap
; cannot complete on every CPU, its pages remain tracked across slot reuse.
app_window_resize_surface:
        app_enter
        mov     edi,edx
        call    app_window_slot_index
        lea     r8,[app_surface_mapped+rax*4]
        imul    eax,VIDEO_MAX_FRAME
        mov     rcx,APP_SURFACES_VA
        add     rcx,rax
        mov     rsi,rcx
        lea     edx,[rdi*4]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .out
        mov     [rbp+window_pixels],rsi
        ; Resize, or detach and reattach, can replace the backing twice
        ; before a flush, ending at exactly the original dimensions.
        mov     byte [rbp+window_dirty],1
.out:
        app_leave
        ret

app_window_remove:
        app_enter
        xor     edx,edx
        call    app_window_resize_surface
        call    app_window_unlink
        call    app_window_unfocus
        app_leave
        ret

; Restore the saved geometry without changing the input focus.
app_window_restore:
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        jne     .done
        mov     al,[rbp+window_restore]
        mov     [rbp+window_mode],al
        or      byte [app_window_dirty],APP_RESTACK
.done:
        ret

; ZF set if maximized windows can cover the entire desktop.
app_window_full_workarea:
        ; Insets can expose a dirty lower window even when maximized.
        mov     r8d,[app_work_width]
        cmp     r8d,[video_logical_width]
        jne     .out
        mov     r8d,[app_work_top]
        cmp     r8d,[desktop_work_top]
        jne     .out
        add     r8d,[app_work_height]
        cmp     r8d,[desktop_work_bottom]
.out:
        ret

; A focused maximized window covers all lower layers in the work area.
app_window_layer_floor:
        mov     eax,WINDOW_LAYER_DESKTOP
        mov     rcx,[app_window_front]
        test    rcx,rcx
        jz      .out
        cmp     byte [rcx+window_mode],APP_WINDOW_MAX
        jne     .out
        cmp     byte [rcx+window_composite],WINDOW_COMPOSITE_OPAQUE
        jne     .out
        cmp     qword [rcx+window_shape_mask],0
        jne     .out
        call    app_window_full_workarea
        jne     .out
        movsx   eax,byte [rcx+window_layer]
.out:
        ret

; Original 18.1 moves the target to the back. Unlink while selecting
; the next keyboard owner so a lone window can release focus as well.
app_window_deactivate:
        sub     rsp,40
        call    app_window_unlink
        call    app_window_unfocus
        lea     rdx,[app_window_order]
.tail:
        mov     rax,[rdx]
        test    rax,rax
        jz      .append
        lea     rdx,[rax+window_behind]
        jmp     .tail
.append:
        mov     qword [rbp+window_behind],0
        mov     [rdx],rbp
        add     rsp,40
        ret

; Original 18.23. Walk only linked windows. Hiding keeps the order and
; saved mode intact, so the desktop can restore minimized clients later.
app_window_minimize_all:
        app_enter
        mov     rbp,[app_window_order]
        xor     ebx,ebx
.loop:
        test    rbp,rbp
        jz      .done
        cmp     rbp,[app_input_panel]
        je      .next
        test    byte [rbp+task_status],APP_WINDOW_LIVE_BIT
        jz      .next
        cmp     byte [rbp+window_close],0
        jne     .next
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        je      .next
        ; The image basename determines residency, independent of any
        ; replacement title set by the app after launch.
        lea     rsi,[rbp+task_path]
        mov     rdi,rsi
.name:
        mov     al,[rsi]
        inc     rsi
        cmp     al,'/'
        cmove   rdi,rsi
        test    al,al
        jnz     .name
        cmp     byte [rdi],'@'
        je      .next
        call    app_window_hide
        inc     ebx
.next:
        mov     rbp,[rbp+window_behind]
        jmp     .loop
.done:
        mov     eax,ebx
        app_leave
        ret

app_window_hide:
        mov     al, [rbp + window_mode]
        cmp     al, APP_WINDOW_MIN
        je      .done
        mov     [rbp + window_restore], al
        mov     byte [rbp + window_mode], APP_WINDOW_MIN
        jmp     app_window_unfocus
.done:
        ret

; Keep the backing surface and normal placement when rolling the window.
; If minimized, change the mode that will be restored by the task button.
app_window_toggle_shade:
        lea     rdx,[rbp+window_mode]
        lea     rcx,[rbp+window_restore]
        cmp     byte [rdx],APP_WINDOW_MIN
        cmove   rdx,rcx
        mov     al,[rdx]
        cmp     al,APP_WINDOW_SHADED
        je      .expand
        mov     [rbp+window_shade_restore],al
        mov     byte [rdx],APP_WINDOW_SHADED
        jmp     .changed
.expand:
        mov     al,[rbp+window_shade_restore]
        mov     [rdx],al
.changed:
        mov     byte [rbp+window_pressed],0
        mov     qword [rbp+window_ext_head],0
        mov     dword [rbp+window_scroll],0
        mov     dword [rbp+window_hscroll],0
        or      byte [app_window_dirty],APP_RESTACK
        mov     byte [app_cursor_dirty],1
        ret

app_window_toggle_maximize:
        cmp     byte [rbp+window_mode],APP_WINDOW_SHADED
        je      .maximize_shaded
        xor     byte [rbp + window_mode], APP_WINDOW_MAX
        or      byte [app_window_dirty],APP_RESTACK
        mov     byte [app_cursor_dirty], 1
        ret
.maximize_shaded:
        call    app_window_toggle_shade
        mov     byte [rbp+window_mode],APP_WINDOW_MAX
        ret

; ecx/edx = sampled screen position, r8 = sampled tick.
app_window_press:
        app_enter
        call    app_window_geometry
        mov     eax, edx
        sub     eax, r11d
        cmp     eax, APP_WINDOW_TITLE_H
        jae     .client
        test    r14b, 8
        jz      .done
        sub     ecx, r10d
        cmp     ecx, r9d
        jae     .done
        sub     r9d, 3 * APP_WINDOW_BUTTON_W
        cmp     ecx, r9d
        jae     .buttons
        cmp     byte [rbp+window_can_shade],0
        je      .pickup
        lea     edi,[r9d-APP_WINDOW_BUTTON_W]
        cmp     ecx,edi
        jb      .pickup
        call    app_window_toggle_shade
        jmp     .done
.buttons:
        sub     ecx, r9d
        cmp     ecx, 2 * APP_WINDOW_BUTTON_W
        jae     .close
        cmp     ecx, APP_WINDOW_BUTTON_W
        jae     .maximize
        call    app_window_hide
        jmp     .done
.maximize:
        call    app_window_toggle_maximize
        jmp     .done
.close:
        call    app_window_request_close
        jmp     .done
.pickup:
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        je      .done
        mov     [rbp + window_grab_x], ecx
        mov     [rbp + window_grab_y], eax
        mov     [app_window_drag_owner], rbp
        mov     byte [app_motion_pending],1
        ; Capture an underlay even if this title already had focus.
        or      byte [app_window_dirty],APP_RESTACK
        jmp     .done
.client:
        call    app_window_client_point
        cmp     eax, -1
        je      .done
        cmp     dword [rbp+window_min_size],0
        je      .queue
        cmp     byte [rbp+window_mode],APP_WINDOW_NORMAL
        jne     .queue
        test    r14b,8
        jz      .queue
        ; Capture a bottom-right grip. Store the pointer offset relative to
        ; the original width/height so a stationary press never changes size.
        movzx   ecx,ax
        mov     edx,eax
        shr     edx,16
        add     ecx,12
        cmp     ecx,[rbp+window_width]
        jb      .queue
        add     edx,12
        cmp     edx,[rbp+window_height]
        jb      .queue
        add     ecx,r10d
        add     edx,r11d
        sub     ecx,12
        sub     edx,12
        sub     ecx,[rbp+window_width]
        sub     edx,[rbp+window_height]
        mov     [rbp+window_left],r10d
        sub     r11d,APP_WINDOW_TITLE_H
        mov     [rbp+window_top],r11d
        or      ecx,0x80000000
        mov     [rbp+window_grab_x],ecx
        mov     [rbp+window_grab_y],edx
        mov     [app_window_drag_owner],rbp
        jmp     .done
.queue:
        mov     [rbp + window_click_xy], eax
        mov     [rbp + window_click_tick], r8
        mov     [rbp + window_pressed], r14b
.done:
        app_leave
        ret

; Consume the release coordinates before dropping the capture. The
; compositor still checks order, opacity, bounds and dimensions, then
; releases the mapping after painting the endpoint.
APP_DRAG_FINAL = 2
app_window_drag_finish:
        sub     rsp,40
        call    app_window_drag
        add     rsp,40
        mov     qword [app_window_drag_owner],0
        mov     byte [app_cursor_dirty],1
        cmp     rbp,[app_drag_saved]
        jne     .out
        cmp     dword [app_drag_moved],1
        jne     .out
        mov     dword [app_drag_moved],APP_DRAG_FINAL
.out:
        ret

; ecx/edx = screen position. Clamp the whole frame to the desktop.
app_window_drag:
        test    dword [rbp+window_grab_x],0x80000000
        jnz     .size
        sub     ecx, [rbp + window_grab_x]
        sub     edx, [rbp + window_grab_y]
        mov     eax, [video_logical_width]
        sub     eax, [rbp + window_width]
        cmp     ecx, eax
        cmovg   ecx, eax
        xor     eax, eax
        cmp     ecx, eax
        cmovl   ecx, eax
        mov     eax,[desktop_work_bottom]
        sub     eax,APP_WINDOW_TITLE_H
        cmp     byte [rbp+window_mode],APP_WINDOW_SHADED
        je      .clamp
        sub     eax,[rbp+window_height]
.clamp:
        cmp     edx,eax
        cmovg   edx, eax
        mov     eax,[desktop_work_top]
        cmp     edx,eax
        cmovl   edx,eax
        cmp     ecx, [rbp + window_left]
        jne     .changed
        cmp     edx, [rbp + window_top]
        je      .done
.changed:
        mov     [rbp + window_left], ecx
        mov     [rbp + window_top], edx
        ; A focus click without actual movement preserves the previous
        ; measurement. Recapturing the underlay does not start a new drag.
        cmp     byte [app_motion_pending],0
        je      .motion_clock
        mov     byte [app_motion_pending],0
        mov     qword [video_drag_paints],0
        mov     qword [video_drag_reused],0
        mov     qword [video_drag_candidates],0
        mov     qword [video_drag_skipped],0
.motion_clock:
        ; Start at the first accepted title movement. Later samples may
        ; replace its position but cannot hide time waiting in the queue.
        cmp     byte [video_gpu_online],0
        jne     .snapshot
        cmp     qword [video_motion_start],0
        jne     .snapshot
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     [video_motion_start],rax
.snapshot:
        cmp     rbp,[app_drag_saved]
        jne     .redraw
        mov     dword [app_drag_moved],1
        ret
.redraw:
        or      byte [app_window_dirty],APP_RESTACK
.done:
        ret

.size:
        movsx   eax,word [rbp+window_grab_x]
        sub     ecx,eax
        sub     edx,[rbp+window_grab_y]
        mov     eax,[video_logical_width]
        sub     eax,[rbp+window_left]
        cmp     ecx,eax
        cmovg   ecx,eax
        mov     eax,[desktop_work_bottom]
        sub     eax,APP_WINDOW_TITLE_H
        sub     eax,[rbp+window_top]
        cmp     edx,eax
        cmovg   edx,eax
        movzx   eax,word [rbp+window_min_size]
        cmp     ecx,eax
        cmovl   ecx,eax
        movzx   eax,word [rbp+window_min_size+2]
        cmp     edx,eax
        cmovl   edx,eax
        shl     edx,16
        or      ecx,edx
        mov     [rbp+window_normal_size],ecx
        ret

; Convert screen position to the same coordinates as the backed pixels.
; eax = x | y<<16, or -1 outside. Preserves r8 (event time).
app_window_client_point:
        cmp     byte [rbp + window_mode], APP_WINDOW_MIN
        je      .outside
        cmp     byte [rbp + window_mode], APP_WINDOW_MAX
        je      .maximized
        sub     rsp,40
        mov     [rsp+32],r8
        call    app_window_normal_client
        sub     ecx,r10d
        sub     edx,r11d
        cmp     ecx,r8d
        mov     r8,[rsp+32]
        lea     rsp,[rsp+40]
        jae     .outside
        cmp     edx,r9d
        jae     .outside
        jmp     .pack
.maximized:
        push    r8
        push    rcx
        push    rdx
        sub     rsp, 32
        call    app_window_max_client
        add     rsp, 32
        pop     rdx
        pop     rcx
        sub     ecx, r10d
        sub     edx, r11d
        cmp     ecx, r8d
        jae     .max_outside
        cmp     edx, r9d
        jae     .max_outside
        mov     r10d, edx
        mov     eax, ecx
        imul    eax, [rbp + window_width]
        xor     edx, edx
        div     r8d
        mov     ecx, eax
        mov     eax, r10d
        imul    eax, [rbp + window_height]
        xor     edx, edx
        div     r9d
        mov     edx, eax
        pop     r8
        jmp     .pack
.max_outside:
        pop     r8
        jmp     .outside
.pack:
        shl     edx, 16
        lea     eax, [edx + ecx]
        ret
.outside:
        mov     rax, -1
        ret

app_window_poll_client:
        cmp     byte [rbp + window_pressed], 0
        je      .position
        movzx   ecx, byte [rbp + window_pressed]
        mov     byte [rbp + window_pressed], 0
        mov     edx, ecx
        and     edx, 7
        and     ecx, 0x38
        shl     ecx, 5
        or      edx, ecx
        mov     eax, [rbp + window_click_xy]
        mov     r8, [rbp + window_click_tick]
        ret
.position:
        mov     ecx, [input_mouse_x]
        mov     edx, [input_mouse_y]
        sub     rsp, 40
        call    app_window_client_point
        add     rsp, 40
        xor     edx, edx
        cmp     rax, -1
        je      .done
        mov     edx, [input_mouse_buttons]
        and     edx,7
.done:
        ret

app_window_shade_label db '^',0

include 'caption-font.inc'
