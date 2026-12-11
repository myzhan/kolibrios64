; Read the composed logical desktop, including the cursor at its last
; drawn position. The clipped video helper only sees a kernel buffer.
app_h_screen:
        app_enter
        mov     r12, rcx
        mov     eax, [r12 + CPU_FRAME_RDI]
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
        cmp     eax, SYSTEM_WINDOW_GEOMETRY
        je      .geometry
        cmp     eax, SYSTEM_WINDOW_TITLE
        je      .title
        cmp     eax, SYSTEM_WINDOW_VISIBLE
        je      .visibility
        cmp     eax, SYSTEM_WINDOW_CONTROL
        je      .control_window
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
.bounds:
        test    ebx, ebx
        jz      .invalid
        test    r13d, r13d
        jz      .invalid
        lea     eax, [r14 + rbx]
        cmp     eax, APP_SCREEN_W
        ja      .invalid
        cmp     eax, [video_fb_state + VIDEO_FB_STATE.width]
        ja      .notready
        lea     eax, [rbp + r13]
        cmp     eax, APP_SCREEN_H
        ja      .invalid
        cmp     eax, [video_fb_state + VIDEO_FB_STATE.height]
        ja      .notready
        mov     r15d, r13d
        imul    r15d, ebx
        cmp     r15d, SCREEN_READ_MAX_PIXELS
        ja      .invalid
        shl     r15d, 2
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r15
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_SCREEN_CAPTURE_READ
        je      .from_capture
        lea     rcx, [app_screen_readback]
        mov     edx, r14d
        mov     r8d, ebp
        mov     r9d, ebx
        mov     [rsp + 32], r13d
        call    video_readback_rect
        test    eax, eax
        jnz     .notready
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_SCREEN_PICK
        jne     .copy
        cmp     byte [app_fullscreen_hidden], 0
        jne     .copy
        call    .without_cursor
        jmp     .copy
.from_capture:
        call    .read_capture
        test    eax, eax
        jnz     .signed
.copy:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [app_screen_readback]
        mov     r8, r15
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .signed
        mov     eax, r15d
        jmp     .out
.info:
        mov     eax, APP_SCREEN_W or (APP_SCREEN_H shl 16)
        jmp     .out
.title:
        mov     rbp, [app_task_running]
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
        mov     byte [rbp + window_caption + rbx], 0
        mov     byte [app_window_dirty], 1
        xor     eax, eax
        jmp     .out
.geometry:
        mov     rbp, [app_task_running]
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
        shl     r9d, 16
        or      r9d, r8d
        mov     [r12 + CPU_FRAME_RDX], r9
        mov     eax, r11d
        shl     eax, 16
        or      eax, r10d
        jmp     .out
.visibility:
        mov     rbp, [app_task_running]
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
        cmp     rbx,WINDOW_ACTIVATE
        ja      .invalid
        mov     rcx,[r12+CPU_FRAME_RDX]
        mov     rbp,[app_task_running]
        test    rcx,rcx
        jz      .window_target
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
        mov     byte [app_window_dirty],1
        jmp     .visibility_done
.no_window:
        mov     eax,APP_ENOENT
        jmp     .signed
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
        mov     eax, APP_SCREEN_W
        sub     eax, ebx
        cmp     r14d, eax
        cmova   r14d, eax
        mov     eax, APP_SCREEN_H
        sub     eax, ebx
        cmp     ebp, eax
        cmova   ebp, eax
        lea     eax, [rbp + rcx]
        shl     eax, 16
        add     eax, r14d
        add     eax, ecx
        mov     [r12 + CPU_FRAME_R8], rax
        jmp     .bounds
.pointer_window:
        mov     r13d, [input_mouse_x]
        mov     r14d, [input_mouse_y]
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
        jmp     .out
.place:
        mov     rbp, [app_task_running]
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
        cmp     ebx, 128
        jb      .invalid
        cmp     ebx, APP_SCREEN_W
        ja      .invalid
        test    r13d, r13d
        jz      .invalid
        ; Narrow portrait windows share the same packed surface allocation.
        mov     eax, ebx
        imul    eax, r13d
        cmp     eax, APP_LARGE_SURFACE_PIXELS
        ja      .invalid
        lea     eax, [r14 + rbx]
        cmp     eax, APP_SCREEN_W
        ja      .invalid
        lea     eax, [r15 + r13 + APP_WINDOW_TITLE_H]
        cmp     eax,APP_SCREEN_H
        ja      .invalid
        cmp     ebx, [rbp + window_width]
        jne     .new_surface
        cmp     r13d, [rbp + window_height]
        je      .position
.new_surface:
        mov     eax, ebx
        imul    eax, r13d
        cmp     eax, APP_SURFACE_PIXELS
        jbe     .small
        xor     ecx, ecx
        cmp     eax, APP_MEDIUM_SURFACE_PIXELS
        seta    cl
        lea     eax, [rcx + 1]
        cmp     eax, [rbp + window_pool]
        je      .clear_surface
        mov     [rsp + 32], eax
        lea     rax, [app_large_surfaces]
        mov     rdx, [rax + rcx*8]
        test    rdx, rdx
        jz      .allocate_large
        mov     r8, [rdx]
        mov     [rax + rcx*8], r8
        jmp     .large_ready
.allocate_large:
        test    ecx, ecx
        mov     ecx, APP_MEDIUM_SURFACE_PIXELS * 4
        mov     eax, APP_LARGE_SURFACE_PIXELS * 4
        cmovnz  ecx, eax
        xor     edx, edx
        call    heap_alloc
        test    eax, eax
        jnz     .signed
.large_ready:
        ; Acquire the replacement before releasing the current surface.
        mov     r10, rdx
        call    app_window_release_large
        mov     [rbp + window_pixels], r10
        mov     eax, [rsp + 32]
        mov     [rbp + window_pool], eax
        jmp     .clear_surface
.small:
        call    app_window_release_large
.clear_surface:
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
        mov     al, [r12 + CPU_FRAME_R10]
        mov     [rbp + window_layer], al
        mov     [rbp + window_left], r14d
        mov     [rbp + window_top], r15d
        mov     byte [rbp + window_pressed], 0
        mov     byte [app_window_dirty], 1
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
        cmp     dword [video_fb_state + VIDEO_FB_STATE.width], APP_SCREEN_W
        jb      .notready
        cmp     dword [video_fb_state + VIDEO_FB_STATE.height], APP_SCREEN_H
        jb      .notready
        lea     rcx, [app_screen_capture]
        xor     edx, edx
        xor     r8d, r8d
        mov     r9d, APP_SCREEN_W
        mov     dword [rsp + 32], APP_SCREEN_H
        call    video_readback_rect
        test    eax, eax
        jnz     .notready
        mov     [app_screen_owner], rbx
        jmp     .out
.drop:
        mov     rbp, [app_task_running]
        call    app_screen_release
        xor     eax, eax
        jmp     .out
.window:
        mov     rbp, [app_task_running]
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
        mov     rax, [app_task_running]
        cmp     rax, [app_screen_owner]
        jne     .missing
        mov     eax, ebp
        imul    eax, APP_SCREEN_W
        add     eax, r14d
        lea     rsi, [app_screen_capture + rax * 4]
        lea     rdi, [app_screen_readback]
        mov     edx, APP_SCREEN_W
        sub     edx, ebx
        shl     edx, 2
.row:
        mov     ecx, ebx
        rep     movsd
        add     rsi, rdx
        dec     r13d
        jnz     .row
        xor     eax, eax
        ret
.missing:
        mov     eax, APP_ENOENT
        ret

; RBP is the current or exiting task.
app_screen_release:
        cmp     [app_screen_owner], rbp
        jne     .out
        mov     qword [app_screen_owner], 0
.out:
        ret
