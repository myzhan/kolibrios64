; Read the composed logical desktop, including the cursor at its last
; drawn position. The clipped video helper only sees a kernel buffer.
app_h_screen:
        app_enter
        mov     r12, rcx
        mov     eax, [r12 + CPU_FRAME_RDI]
        cmp     eax, SYSTEM_SCREEN_OWNER
        je      .owner
        cmp     eax, SYSTEM_SCREEN_PIXEL
        je      .pixel
        cmp     eax, SYSTEM_CENTER_POINTER
        je      .center_pointer
        cmp     eax, SYSTEM_SET_WORKAREA
        je      .set_workarea
        cmp     eax, SYSTEM_SCREEN_WORKAREA
        je      .workarea
        cmp     eax, SYSTEM_SCREEN_INFO
        je      .info
        cmp     eax, SYSTEM_SCREEN_POINTER
        je      .pointer
        cmp     eax, SYSTEM_SCREEN_CAPTURE
        je      .capture
        cmp     eax, SYSTEM_SCREEN_DROP
        je      .drop
        cmp     eax, SYSTEM_SCREEN_WINDOW
        je      .window
        cmp     eax, SYSTEM_WINDOW_PLACE
        je      .place
        cmp     eax, SYSTEM_POINTER_WINDOW
        je      .pointer_window
        cmp     eax, SYSTEM_SCREEN_PICK
        je      .pick
        cmp     eax, SYSTEM_POINTER_CLIENT
        je      .geometry
        cmp     eax, SYSTEM_WINDOW_GEOMETRY
        je      .geometry
        cmp     eax, SYSTEM_WINDOW_TITLE
        je      .title
        cmp     eax, SYSTEM_WINDOW_VISIBLE
        je      .visibility
        cmp     eax, SYSTEM_WINDOW_CONTROL
        je      .control_window
        cmp     eax, SYSTEM_WINDOW_COMPOSITE
        je      .composite
        cmp     eax, SYSTEM_DIGITIZER_SAMPLE
        je      .digitizer
        mov     rax, [r12 + CPU_FRAME_RDX]
        mov     rdx, [r12 + CPU_FRAME_R10]
        mov     rcx, rax
        or      rcx, rdx
        shr     rcx, 32
        jnz     .invalid
        movzx   r14d, ax                ; x
        shr     eax, 16
        mov     ebp, eax                ; y
        movzx   ebx, dx                 ; width
        shr     edx, 16
        mov     r13d, edx               ; height
        jmp     .bounds
.pixel:
        ; Convert the original linear logical index. Reject wide or
        ; out-of-range input before narrowing the quotient to a row.
        mov     rax,[r12+CPU_FRAME_RSI]
        mov     ecx,[video_logical_width]
        test    ecx,ecx
        jz      .notready
        xor     edx,edx
        div     rcx
        mov     ecx,[video_logical_height]
        cmp     rax,rcx
        jae     .invalid
        mov     r14d,edx
        mov     ebp,eax
        mov     ebx,1
        mov     r13d,1
.bounds:
        test    ebx, ebx
        jz      .invalid
        test    r13d, r13d
        jz      .invalid
        ; A snapshot remains readable at its original size when a
        ; fullscreen application temporarily changes desktop geometry.
        mov     ecx,[video_logical_width]
        mov     edx,[video_logical_height]
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_SCREEN_CAPTURE_READ
        jne     .live
        mov     rax,[app_task_running]
        cmp     rax,[app_screen_owner]
        jne     .no_snapshot
        mov     ecx,[app_capture_width]
        mov     edx,[app_capture_height]
.live:
        lea     eax, [r14 + rbx]
        cmp     eax, ecx
        ja      .invalid
        cmp     eax, [video_fb_state + VIDEO_FB_STATE.width]
        ja      .notready
        lea     eax, [rbp + r13]
        cmp     eax, edx
        ja      .invalid
        cmp     eax, [video_fb_state + VIDEO_FB_STATE.height]
        ja      .notready
        mov     r15d, r13d
        imul    r15d, ebx
        cmp     r15d, SCREEN_READ_MAX_PIXELS
        ja      .invalid
        shl     r15d, 2
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_SCREEN_PIXEL
        je      .read_rect
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r15
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_SCREEN_CAPTURE_READ
        je      .from_capture
.read_rect:
        lea     rcx, [app_screen_readback]
        mov     edx, r14d
        mov     r8d, ebp
        mov     r9d, ebx
        mov     [rsp + 32], r13d
        call    video_readback_rect
        test    eax, eax
        jnz     .notready
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_SCREEN_PIXEL
        je      .without_overlay
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_SCREEN_PICK
        je      .without_overlay
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_SCREEN_READ_CLEAN
        jne     .copy
.without_overlay:
        cmp     byte [app_fullscreen_hidden], 0
        jne     .copy
        call    .without_cursor
        jmp     .copy
.from_capture:
        call    .read_capture
.copy:
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_SCREEN_PIXEL
        jne     .copy_rect
        mov     eax,[app_screen_readback]
        and     eax,0xffffff
        jmp     .out
.copy_rect:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [app_screen_readback]
        mov     r8, r15
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .signed
        mov     eax, r15d
        jmp     .out
.set_workarea:
        ; gui/window.inc .setScreenWorkingArea. Stage both axes before
        ; publishing them so even an entirely clipped request is atomic.
        mov     r8d,[app_work_left]
        mov     r9d,[app_work_width]
        mov     r10d,[app_work_top]
        mov     r11d,[app_work_height]
        mov     eax,[r12+CPU_FRAME_RSI]
        movsx   edx,ax
        sar     eax,16
        cmp     eax,edx
        jge     .vertical
        xor     ecx,ecx
        test    eax,eax
        cmovs   eax,ecx
        inc     edx
        cmp     edx,[video_logical_width]
        cmovg   edx,[video_logical_width]
        sub     edx,eax
        cmp     edx,128
        jl      .invalid
        mov     r8d,eax
        mov     r9d,edx
.vertical:
        mov     eax,[r12+CPU_FRAME_RDX]
        movsx   edx,ax
        sar     eax,16
        cmp     eax,edx
        jge     .publish_area
        cmp     eax,[desktop_work_top]
        cmovl   eax,[desktop_work_top]
        inc     edx
        cmp     edx,[desktop_work_bottom]
        cmovg   edx,[desktop_work_bottom]
        sub     edx,eax
        cmp     edx,APP_WINDOW_TITLE_H
        jle     .invalid
        mov     r10d,eax
        mov     r11d,edx
.publish_area:
        cmp     r8d,[app_work_left]
        jne     .apply_area
        cmp     r9d,[app_work_width]
        jne     .apply_area
        cmp     r10d,[app_work_top]
        jne     .apply_area
        cmp     r11d,[app_work_height]
        je      .area_done
.apply_area:
        mov     [app_work_left],r8d
        mov     [app_work_width],r9d
        mov     [app_work_top],r10d
        mov     [app_work_height],r11d
        mov     byte [app_window_dirty],1
        inc     dword [app_redraw_generation]
        call    video_request_full_redraw
.area_done:
        xor     eax,eax
        jmp     .out
.workarea:
        ; gui/window.inc .getScreenWorkingArea uses inclusive endpoints.
        imul    eax,[app_work_left],0x10001
        add     eax,[app_work_width]
        dec     eax
        imul    edx,[app_work_top],0x10001
        add     edx,[app_work_height]
        dec     edx
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     qword [r12+CPU_FRAME_R8],APP_WINDOW_TITLE_H
        jmp     .out
.info:
        mov     eax, [video_logical_height]
        shl     eax, 16
        or      eax, [video_logical_width]
        jmp     .out
.digitizer:
        mov     rax,[xhci_digitizer_owner]
        test    rax,rax
        jz      .out
        mov     eax,[rax+XHCI_HID_DIGITIZER+HID_DIGITIZER_SAMPLE_OFFSET]
        jmp     .out
.composite:
        mov     rbp,[app_window_running]
        cmp     qword [rbp+task_console_owner],0
        jne     .unsupported
        mov     rax,[r12+CPU_FRAME_RSI]
        cmp     rax,WINDOW_COMPOSITE_OR
        ja      .invalid
        cmp     [rbp+window_composite],al
        je      .composite_done
        mov     [rbp+window_composite],al
        mov     byte [app_window_dirty],1
.composite_done:
        xor     eax,eax
        jmp     .out
.title:
        mov     rbp, [app_window_running]
        cmp     qword [rbp + task_console_owner], 0
        jne     .unsupported
        mov     rbx, [r12 + CPU_FRAME_RDX]
        cmp     rbx, WINDOW_TITLE_MAX
        ja      .invalid
        test    ebx, ebx
        jz      .title_done
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, rbx
        xor     r8d, r8d
        call    app_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [rbp + window_caption]
        mov     r8, rbx
        call    app_copy_from_user
        test    eax, eax
        jnz     .signed
.title_done:
        mov     byte [app_drag_title_valid],0
        mov     byte [rbp + window_caption + rbx], 0
        or      byte [app_window_dirty],APP_RESTACK
        xor     eax, eax
        jmp     .out
.geometry:
        mov     rbp, [app_window_running]
        cmp     qword [rbp + task_console_owner], 0
        jne     .unsupported
        cmp     byte [rbp + window_withdrawn], 0
        jne     .notready
        cmp     byte [rbp + window_mode], APP_WINDOW_MIN
        je      .notready
        cmp     byte [rbp + window_mode], APP_WINDOW_MAX
        jne     .normal_geometry
        call    app_window_max_client
        jmp     .geometry_result
.normal_geometry:
        call    app_window_normal_client
.geometry_result:
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_POINTER_CLIENT
        je      .client_pointer
        shl     r9d, 16
        or      r9d, r8d
        mov     [r12 + CPU_FRAME_RDX], r9
        mov     eax, r11d
        shl     eax, 16
        or      eax, r10d
        jmp     .out
; Original gui/mouse.inc .mswin. Sample with the same client origin as
; WINDOW_GEOMETRY. Keep the full signed distance when outside the window,
; independent of the hit test and the per-window click queue.
.client_pointer:
        test    r9d,r9d
        jz      .notready
        test    r8d,r8d
        jz      .notready
        shl     r9d,16
        or      r9d,r8d
        mov     [r12+CPU_FRAME_R8],r9
        movzx   eax,word [input_mouse_x]
        movzx   edx,word [input_mouse_y]
        shl     eax,16
        mov     ax,dx
        mov     [r12+CPU_FRAME_R9],rax
        ; Independent word subtraction avoids borrowing from X for Y<0.
        sub     ax,r11w
        shl     r10d,16
        sub     eax,r10d
        mov     rdx,[input_mouse_buttons]
        mov     [r12+CPU_FRAME_RDX],rdx
        jmp     .out
.visibility:
        mov     rbp, [app_window_running]
        cmp     qword [rbp + task_console_owner], 0
        jne     .unsupported
        cmp     rbp, [app_input_panel]
        je      .unsupported
        mov     rax, [r12 + CPU_FRAME_RSI]
        cmp     rax, 1
        ja      .invalid
        test    eax, eax
        jnz     .show_window
        cmp     byte [rbp + window_withdrawn], 0
        jne     .visibility_done
        mov     byte [rbp + window_withdrawn], 1
        call    app_window_unlink
        call    app_window_unfocus
        jmp     .visibility_done
.show_window:
        cmp     byte [rbp + window_withdrawn], 0
        je      .visibility_done
        mov     byte [rbp + window_withdrawn], 0
        call    app_window_raise
.visibility_done:
        xor     eax, eax
        jmp     .out
.control_window:
        mov     rbx,[r12+CPU_FRAME_RSI]
        mov     rcx,[r12+CPU_FRAME_RDX]
        cmp     rbx,WINDOW_TOGGLE_MAXIMIZE
        ja      .invalid
        cmp     ebx,WINDOW_REQUEST_REDRAW
        jae     .select_target
        cmp     ebx,WINDOW_ATTACH
        jae     .bind_window
        cmp     ebx,WINDOW_CHANGE
        je      .select_target
        cmp     ebx,WINDOW_GET_ACTIVE
        jae     .global_window
.select_target:
        mov     rbp,[app_window_running]
        test    rcx,rcx
        jz      .window_target
        bt      rcx,PROCESS_THREAD_TAG
        jnc     .window_pid
        call    app_thread_lookup
        test    rax,rax
        jz      .no_window
        mov     rbp,[rax+thread_window]
        jmp     .window_target
.window_pid:
        call    app_task_lookup
        test    rax,rax
        jz      .no_window
        mov     rbp,rax
.window_target:
        cmp     qword [rbp+task_console_owner],0
        jne     .unsupported
        cmp     rbp,[app_input_panel]
        je      .unsupported
        cmp     byte [rbp+window_close],0
        jne     .no_window
        test    ebx,ebx
        jz      .get_layer
        cmp     ebx,WINDOW_SET_LAYER
        je      .set_layer
        cmp     ebx,WINDOW_MINIMIZE
        je      .hide
        cmp     ebx,WINDOW_RESTORE
        je      .restore_window
        cmp     ebx,WINDOW_DEACTIVATE
        je      .deactivate_window
        cmp     ebx,WINDOW_TOGGLE_MAXIMIZE
        je      .toggle_maximize
        cmp     ebx,WINDOW_REQUEST_REDRAW
        je      .request_redraw
        cmp     ebx,WINDOW_ALLOW_RESIZE
        jae     .resize_control
        cmp     ebx,WINDOW_ALLOW_SHADE
        jae     .shade_window
        cmp     byte [rbp+window_withdrawn],0
        jne     .no_window
        mov     rax,[app_fullscreen_owner]
        test    rax,rax
        jz      .activate_window
        cmp     rax,rbp
        jne     .busy
        jmp     .visibility_done
.activate_window:
        call    app_window_raise
        jmp     .visibility_done
.restore_window:
        call    app_window_restore
        jmp     .visibility_done
.deactivate_window:
        cmp     byte [rbp+window_withdrawn],0
        jne     .no_window
        cmp     rbp,[app_fullscreen_owner]
        je      .busy
        call    app_window_deactivate
        jmp     .visibility_done
.toggle_maximize:
        cmp     qword [r12+CPU_FRAME_RDX],0
        jne     .invalid
        cmp     qword [r12+CPU_FRAME_R10],0
        jne     .invalid
        cmp     byte [rbp+window_withdrawn],0
        jne     .busy
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        je      .busy
        cmp     qword [app_fullscreen_owner],0
        jne     .busy
        call    app_window_toggle_maximize
        jmp     .visibility_done
.request_redraw:
        cmp     qword [r12+CPU_FRAME_R10],0
        jne     .invalid
        mov     rcx,[app_task_running]
        mov     rax,[rcx+task_pid]
        cmp     rax,[rbp+task_pid]
        jne     .foreign_window
        call    .post_redraw
        jmp     .visibility_done
.foreign_window:
        mov     eax,APP_EPERM
        jmp     .signed
.bind_window:
        or      rcx,[r12+CPU_FRAME_R10]
        jnz     .invalid
        cmp     dword [app_thread_id],0
        je      .unsupported
        mov     rbp,[app_task_running]
        cmp     qword [rbp+task_console_owner],0
        jne     .unsupported
        cmp     rbp,[app_input_panel]
        je      .unsupported
        mov     r13,[app_thread_running]
        cmp     ebx,WINDOW_DETACH
        je      .detach
        cmp     [r13+thread_window],rbp
        jne     .busy
        cmp     qword [app_fullscreen_owner],0
        jne     .busy
        call    app_thread_window_attach
        jmp     .signed
.detach:
        cmp     [r13+thread_window],rbp
        je      .notready
        mov     rcx,r13
        call    app_thread_window_release
        jmp     .visibility_done
.global_window:
        test    rcx,rcx
        jnz     .invalid
        cmp     ebx,WINDOW_MINIMIZE_ALL
        je      .minimize_all
        mov     rbp,[app_window_front]
        cmp     ebx,WINDOW_MINIMIZE_ACTIVE
        je      .minimize_active
        xor     eax,eax
        xor     edx,edx
        test    rbp,rbp
        jz      .active_result
        mov     rax,[rbp+task_pid]
        mov     rdx,[rbp+window_tid]
.active_result:
        mov     [r12+CPU_FRAME_R8],rdx
        jmp     .window_result
.minimize_active:
        xor     eax,eax
        test    rbp,rbp
        jz      .window_result
        call    app_window_hide
        mov     eax,1
        jmp     .window_result
.minimize_all:
        call    app_window_minimize_all
.window_result:
        mov     [r12+CPU_FRAME_RDX],rax
        jmp     .visibility_done
.resize_control:
        cmp     rbp,[app_window_running]
        jne     .unsupported
        cmp     rbp,[app_fullscreen_owner]
        je      .busy
        mov     rax,[r12+CPU_FRAME_R10]
        cmp     ebx,WINDOW_CHANGE
        je      .change
        cmp     ebx,WINDOW_RESIZE
        je      .accept_resize
        mov     rcx,rax
        shr     rcx,32
        jnz     .invalid
        movzx   ecx,ax
        cmp     ecx,128
        jb      .invalid
        cmp     ecx,[rbp+window_width]
        ja      .invalid
        mov     ecx,eax
        shr     ecx,16
        jz      .invalid
        cmp     ecx,[rbp+window_height]
        ja      .invalid
        mov     [rbp+window_min_size],eax
        mov     eax,[rbp+window_height]
        shl     eax,16
        or      eax,[rbp+window_width]
        mov     [rbp+window_normal_size],eax
        jmp     .visibility_done
.accept_resize:
        cmp     dword [rbp+window_min_size],0
        je      .unsupported
        call    app_window_resize_target
        test    rax,rax
        jnz     .commit_resize
        mov     eax,r8d
        jmp     .out
.commit_resize:
        cmp     rax,r8
        jne     .busy
        movzx   ebx,ax
        shr     eax,16
        mov     r13d,eax
        jmp     .new_surface
.shade_window:
        cmp     rbp,[app_window_running]
        jne     .unsupported
        cmp     ebx,WINDOW_ALLOW_SHADE
        jne     .toggle_shade
        mov     byte [app_drag_title_valid],0
        mov     byte [rbp+window_can_shade],1
        or      byte [app_window_dirty],APP_RESTACK
        jmp     .visibility_done
.toggle_shade:
        cmp     byte [rbp+window_can_shade],0
        je      .unsupported
        cmp     rbp,[app_fullscreen_owner]
        je      .busy
        call    app_window_toggle_shade
        jmp     .visibility_done
.get_layer:
        movsx   rax,byte [rbp+window_layer]
        mov     [r12+CPU_FRAME_RDX],rax
        jmp     .visibility_done
.set_layer:
        mov     rax,[r12+CPU_FRAME_R10]
        cmp     rax,WINDOW_LAYER_DESKTOP
        jl      .invalid
        cmp     rax,WINDOW_LAYER_TOP
        jg      .invalid
        cmp     [rbp+window_layer],al
        je      .visibility_done
        mov     [rbp+window_layer],al
        or      byte [app_window_dirty],APP_RESTACK
        jmp     .visibility_done
.no_window:
        mov     eax,APP_ENOENT
        jmp     .signed
.center_pointer:
        ; Return both positions from the same BSP sample. No event can
        ; slip between reading the delta and sysfn_centermouse.
        mov     rbp,[app_window_running]
        cmp     rbp,[app_window_front]
        jne     .busy
        cmp     qword [rbp+task_console_owner],0
        jne     .unsupported
        cmp     byte [rbp+window_withdrawn],0
        jne     .notready
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        jae     .notready
        cmp     qword [desktop_menu_flag],0
        jne     .busy
        cmp     qword [app_task_menu_tid],0
        jne     .busy
        cmp     qword [app_window_drag_owner],0
        jne     .busy
        cmp     qword [input_mouse_buttons],0
        jne     .busy
        mov     eax,[input_mouse_y]
        shl     eax,16
        mov     ax,[input_mouse_x]
        mov     [r12+CPU_FRAME_RDX],rax
        mov     eax,[video_logical_width]
        mov     edx,[video_logical_height]
        shr     eax,1
        shr     edx,1
        mov     [input_mouse_x],rax
        mov     [input_mouse_y],rdx
        shl     edx,16
        or      eax,edx
        mov     [r12+CPU_FRAME_R8],rax
        xor     eax,eax
        jmp     .out
.pointer:
        movzx   eax, word [input_mouse_y]
        shl     eax, 16
        mov     ax, [input_mouse_x]
        mov     rdx, [input_mouse_buttons]
        mov     [r12 + CPU_FRAME_RDX], rdx
        jmp     .out
.pick:
        mov     rbx, [r12 + CPU_FRAME_R10]
        cmp     rbx, 63
        ja      .invalid
        test    bl, 1
        jz      .invalid
        mov     r13d, ebx
        movzx   eax, word [input_mouse_y]
        shl     eax, 16
        mov     ax, [input_mouse_x]
        mov     rdx, [input_mouse_edge_write]
        mov     ecx, INPUT_MOUSE_EDGE_CAP
.press_edge:
        test    rdx, rdx
        jz      .sample_point
        lea     r8, [rdx - 1]
        and     r8d, INPUT_MOUSE_EDGE_CAP - 1
        shl     r8d, 4
        mov     r9, [input_mouse_edges + r8]
        bt      r9, 32
        jc      .found_press
        dec     rdx
        loop    .press_edge
        xor     edx, edx
        jmp     .sample_point
.found_press:
        mov     rcx, [r12 + CPU_FRAME_RDX]
        cmp     rcx, -1
        je      .sample_point
        cmp     rcx, rdx
        je      .sample_point
        mov     eax, r9d
.sample_point:
        mov     [r12 + CPU_FRAME_RDX], rdx
        movzx   r14d, ax
        shr     eax, 16
        mov     ebp, eax
        mov     ecx, ebx
        shr     ecx, 1
        xor     edx, edx
        sub     r14d, ecx
        cmovs   r14d, edx
        sub     ebp, ecx
        cmovs   ebp, edx
        mov     eax, [video_logical_width]
        sub     eax, ebx
        cmp     r14d, eax
        cmova   r14d, eax
        mov     eax, [video_logical_height]
        sub     eax, ebx
        cmp     ebp, eax
        cmova   ebp, eax
        lea     eax, [rbp + rcx]
        shl     eax, 16
        add     eax, r14d
        add     eax, ecx
        mov     [r12 + CPU_FRAME_R8], rax
        jmp     .bounds
.owner:
        mov     r13,[r12+CPU_FRAME_RSI]
        mov     r14,[r12+CPU_FRAME_RDX]
        xor     eax,eax
        mov     [r12+CPU_FRAME_R9],rax
        mov     [r12+CPU_FRAME_R8],rax
        mov     [r12+CPU_FRAME_RDX],rax
        mov     ecx,[video_logical_width]
        cmp     r13,rcx
        jae     .out
        mov     ecx,[video_logical_height]
        cmp     r14,rcx
        jae     .out
        jmp     .point
.pointer_window:
        mov     r13d, [input_mouse_x]
        mov     r14d, [input_mouse_y]
.point:
        xor     ebx, ebx
        mov     eax, r14d
        shl     eax, 16
        or      eax, r13d
        mov     [r12 + CPU_FRAME_R8], rax
        mov     r15d, eax
        cmp     byte [app_fullscreen_visible], 0
        mov     rbp, [app_fullscreen_owner]
        jnz     .pointer_pid
        mov     ecx, r13d
        mov     edx, r14d
        call    desktop_classic_menu_contains
        test    eax, eax
        jnz     .pointer_result
        mov     ecx, r13d
        mov     edx, r14d
        call    app_window_at_point
        test    rax, rax
        jz      .pointer_result
        mov     rbp, rax
        call    app_window_geometry
        mov     eax, r14d
        sub     eax, r11d
        shl     eax, 16
        mov     edx, r13d
        sub     edx, r10d
        or      eax, edx
        mov     [r12 + CPU_FRAME_R8], rax
.pointer_pid:
        mov     rbx, [rbp + task_pid]
.pointer_result:
        mov     [r12 + CPU_FRAME_RDX], rbx
        mov     eax, r15d
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_SCREEN_OWNER
        jne     .out
        xor     eax,eax
        test    rbx,rbx
        jz      .out
        mov     rcx,[rbp+window_tid]
        mov     [r12+CPU_FRAME_R9],rcx
        call    app_thread_lookup
        test    rax,rax
        jz      .out
        mov     rax,rdx
        call    app_thread_slot_number
        jmp     .out
; Native equivalent of function 67. A minimized or rolled-up frame
; may itself restore to a maximized window. Leave that layout untouched.
.change:
        mov     dl,[rbp+window_mode]
        cmp     dl,APP_WINDOW_MIN
        jne     .unrolled
        mov     dl,[rbp+window_restore]
.unrolled:
        cmp     dl,APP_WINDOW_SHADED
        jne     .check_max
        mov     dl,[rbp+window_shade_restore]
.check_max:
        cmp     dl,APP_WINDOW_MAX
        je      .visibility_done
        movzx   r14d,ax
        cmp     r14d,WINDOW_KEEP
        cmove   r14d,[rbp+window_left]
        shr     rax,16
        movzx   r15d,ax
        cmp     r15d,WINDOW_KEEP
        cmove   r15d,[rbp+window_top]
        shr     rax,16
        movzx   ebx,ax
        cmp     ebx,WINDOW_KEEP
        cmove   ebx,[rbp+window_width]
        shr     eax,16
        mov     r13d,eax
        cmp     eax,WINDOW_KEEP
        cmove   r13d,[rbp+window_height]
        cmp     bx,word [rbp+window_min_size]
        jb      .invalid
        cmp     r13w,word [rbp+window_min_size+2]
        jb      .invalid
        jmp     .bounds_place
.place:
        mov     rbp, [app_window_running]
        cmp     qword [rbp + task_console_owner], 0
        jne     .unsupported
        cmp     qword [r12 + CPU_FRAME_R10], WINDOW_TOPMOST
        ja      .invalid
        mov     rax, [r12 + CPU_FRAME_RSI]
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     rcx, rax
        or      rcx, rdx
        shr     rcx, 32
        jnz     .invalid
        movzx   ebx, ax
        shr     eax, 16
        mov     r13d, eax
        movzx   r14d, dx
        shr     edx, 16
        mov     r15d, edx
.bounds_place:
        cmp     ebx, 128
        jb      .invalid
        test    r13d,r13d
        jz      .invalid
        ; Preserve default placements on a reduced desktop. Otherwise the
        ; current logical size bounds both the backing and its placement.
        mov     ecx,APP_SCREEN_W
        cmp     ecx,[video_logical_width]
        cmovb   ecx,[video_logical_width]
        lea     eax, [r14 + rbx]
        cmp     eax,ecx
        ja      .invalid
        mov     ecx,APP_SCREEN_H
        cmp     ecx,[video_logical_height]
        cmovb   ecx,[video_logical_height]
        lea     eax, [r15 + r13 + APP_WINDOW_TITLE_H]
        cmp     eax,ecx
        ja      .invalid
        cmp     ebx, [rbp + window_width]
        jne     .new_surface
        cmp     r13d, [rbp + window_height]
        je      .position
.new_surface:
        mov     edx,ebx
        imul    edx,r13d
        call    app_window_resize_surface
        test    eax,eax
        jnz     .signed
        mov     qword [rbp+window_shape_mask],0
        mov     [rbp + window_width], ebx
        mov     [rbp + window_height], r13d
        mov     rdi, [rbp + window_pixels]
        mov     ecx, ebx
        imul    ecx, r13d
        xor     eax, eax
        cld
        rep stosd
.position:
        or      byte [app_window_dirty],APP_RESTACK
        cmp     dword [r12+CPU_FRAME_RDI],SYSTEM_WINDOW_CONTROL
        jne     .explicit_placement
        cmp     qword [r12+CPU_FRAME_RSI],WINDOW_CHANGE
        je      .changed
        mov     eax,[r12+CPU_FRAME_R10]
        jmp     .out
.changed:
        ; Preserve unmodified normal dimensions across host resizes.
        cmp     dword [rbp+window_min_size],0
        je      .notify_window
        cmp     word [r12+CPU_FRAME_R10+4],WINDOW_KEEP
        je      .keep_width
        mov     word [rbp+window_normal_size],bx
.keep_width:
        cmp     word [r12+CPU_FRAME_R10+6],WINDOW_KEEP
        je      .notify_window
        mov     word [rbp+window_normal_size+2],r13w
.notify_window:
        call    .post_redraw
        jmp     .set_origin

; RBP = one of the caller's windows. Coalesce per bound thread. Do not
; disturb keyboard focus, stacking order or input queued for this window.
.post_redraw:
        mov     rcx,[app_task_running]
        add     rcx,task_threads
        mov     edx,APP_THREAD_LIMIT
.notify_thread:
        cmp     byte [rcx+thread_live],0
        je      .next_thread
        cmp     [rcx+thread_window],rbp
        jne     .next_thread
        mov     byte [rcx+thread_redraw_pending],1
.next_thread:
        add     rcx,THREAD_SIZE
        dec     edx
        jnz     .notify_thread
        ret
.explicit_placement:
        ; An explicit placement starts a new normal layout.
        mov     dword [rbp+window_min_size],0
        mov     al, [r12 + CPU_FRAME_R10]
        mov     [rbp + window_layer], al
.set_origin:
        mov     [rbp + window_left], r14d
        mov     [rbp + window_top], r15d
        mov     byte [rbp + window_pressed], 0
        mov     qword [rbp+window_ext_head],0
        cmp     rbp, [app_window_drag_owner]
        jne     .placed
        mov     qword [app_window_drag_owner], 0
.placed:
        xor     eax, eax
        jmp     .out
.capture:
        mov     rbx, [app_task_running]
        mov     rax, [app_screen_owner]
        test    rax, rax
        jz      .take
        cmp     rax, rbx
        jne     .busy
.take:
        mov     r13d,[video_logical_width]
        mov     r14d,[video_logical_height]
        cmp     [video_fb_state + VIDEO_FB_STATE.width], r13d
        jb      .notready
        cmp     [video_fb_state + VIDEO_FB_STATE.height], r14d
        jb      .notready
        mov     ecx,r13d
        mov     edx,r14d
        call    video_resize_capture
        test    eax,eax
        jnz     .signed
        mov     rcx, [video_capture_ptr]
        xor     edx, edx
        xor     r8d, r8d
        mov     r9d, r13d
        mov     [rsp + 32], r14d
        call    video_readback_rect
        test    eax, eax
        jnz     .notready
        mov     [app_capture_width],r13d
        mov     [app_capture_height],r14d
        shl     r14d,16
        or      r14d,r13d
        mov     [r12+CPU_FRAME_RDX],r14
        mov     [app_screen_owner], rbx
        jmp     .out
.drop:
        mov     rbp, [app_task_running]
        call    app_screen_release
        xor     eax, eax
        jmp     .out
.window:
        mov     rbp, [app_window_running]
        cmp     qword [rbp + task_console_owner], 0
        jne     .unsupported
        mov     rax, [r12 + CPU_FRAME_RSI]
        cmp     rax, 1
        ja      .invalid
        je      .hide
        call    app_window_raise
        xor     eax, eax
        jmp     .out
.hide:
        call    app_window_hide
        xor     eax, eax
        jmp     .out
.busy:
        mov     eax, FS_EBUSY
        jmp     .signed
.unsupported:
        mov     eax, APP_ENOTSUP
        jmp     .signed
.invalid:
        mov     eax, APP_EINVAL
        jmp     .signed
.notready:
        mov     eax, APP_ENOTREADY
.signed:
        cdqe
.out:
        app_leave
        ret

; Replace cursor pixels in the sampled rectangle with their saved background.
; EBX/R13D = width/height, R14D/EBP = rectangle origin.
.without_cursor:
        mov     rsi,[app_cursor_saved]
        test    rsi,rsi
        jz      .cursor_done
        mov     r8d,[app_cursor_saved_x]
        sub     r8d,r14d
        mov     r9d,[app_cursor_saved_y]
        sub     r9d,ebp
        lea     rdi, [app_screen_readback]
        xor     r10d, r10d
.cursor_row:
        lea     eax, [r9 + r10]
        cmp     eax, r13d
        jae     .next_cursor_row
        imul    eax, ebx
        lea     rdx, [rdi + rax*4]
        xor     r11d, r11d
.cursor_pixel:
        lea     eax, [r8 + r11]
        cmp     eax, ebx
        jae     .next_cursor_pixel
        mov     ecx, [rsi + r11*4]
        mov     [rdx + rax*4], ecx
.next_cursor_pixel:
        inc     r11d
        cmp     r11d,[app_cursor_saved_w]
        jb      .cursor_pixel
.next_cursor_row:
        mov     eax,[app_cursor_saved_w]
        lea     rsi,[rsi+rax*4]
        inc     r10d
        cmp     r10d,[app_cursor_saved_h]
        jb      .cursor_row
.cursor_done:
        ret

; EBX width, R13D height, R14D x, EBP y. Caller validated the bounds.
.read_capture:
        mov     eax, ebp
        imul    eax, [app_capture_width]
        add     eax, r14d
        mov     rsi, [video_capture_ptr]
        lea     rsi, [rsi + rax * 4]
        lea     rdi, [app_screen_readback]
        mov     edx, [app_capture_width]
        sub     edx, ebx
        shl     edx, 2
.row:
        mov     ecx, ebx
        rep     movsd
        add     rsi, rdx
        dec     r13d
        jnz     .row
        ret
.no_snapshot:
        mov     eax, APP_ENOENT
        jmp     .signed

; RBP is the current or exiting task.
app_screen_release:
        cmp     [app_screen_owner], rbp
        jne     .out
        mov     qword [app_screen_owner], 0
        cmp     dword [video_capture_mapped],0
        je      .out
        xor     edx,edx
        xor     ecx,ecx
        jmp     video_resize_capture
.out:
        ret
