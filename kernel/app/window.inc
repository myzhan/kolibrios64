; Backed process windows share the desktop. Window helpers take the task
; record in RBP. Focus and the compositor's layer determine input routing.

APP_WINDOW_NORMAL = 0
APP_WINDOW_MAX = 1
APP_WINDOW_MIN = 2
APP_WINDOW_TITLE_H = 24
APP_LARGE_SURFACE_PIXELS = APP_SCREEN_W * (APP_SCREEN_H - APP_WINDOW_TITLE_H)
APP_WINDOW_BUTTON_W = 24
APP_WINDOW_TITLE_Y = APP_BLIT_DST_Y - APP_WINDOW_TITLE_H
APP_WINDOW_TASK_X = 78
APP_WINDOW_TASK_W = 74
APP_WINDOW_TASK_STEP = 78
APP_WINDOW_TITLE_COLOR = 0x34465A
APP_WINDOW_BUTTON_COLOR = 0x40576C
APP_WINDOW_CLOSE_COLOR = 0x884647

; Copy the validated bounce row to the application's backing store.
; ecx = desktop x, edx = desktop y, r8d = width
app_window_copy_row:
        app_enter
        sub     ecx, APP_BLIT_DST_X
        sub     edx, APP_BLIT_DST_Y
        mov     rbp, [app_task_running]
        imul    edx, [rbp + window_width]
        add     ecx, edx
        mov     rdi, [rbp + window_pixels]
        lea     rdi, [rdi + rcx*4]
        lea     rsi, [app_bounce]
        mov     ecx, r8d
        cld
        rep     movsd
        app_leave
        ret

; r10d = left, r11d = title y, r9d = width for a visible window.
app_window_geometry:
        mov     r10d, [rbp + window_left]
        mov     r11d, [rbp + window_top]
        mov     r9d, [rbp + window_width]
        cmp     byte [rbp + window_mode], APP_WINDOW_MAX
        jne     .normal
        xor     r10d, r10d
        mov     r11d,[desktop_work_top]
        mov     r9d, APP_SCREEN_W
        ret
.normal:
        mov     eax,[desktop_work_bottom]
        sub     eax,APP_WINDOW_TITLE_H
        sub     eax,[rbp+window_height]
        cmp     r11d,eax
        cmovg   r11d,eax
        mov     eax,[desktop_work_top]
        cmp     r11d,eax
        cmovl   r11d,eax
.done:
        ret

; Normal client geometry after clamping the title and clipping the bottom.
app_window_normal_client:
        sub     rsp,40
        call    app_window_geometry
        add     rsp,40
        add     r11d,APP_WINDOW_TITLE_H
        mov     r8d,r9d
        mov     r9d,[desktop_work_bottom]
        sub     r9d,r11d
        cmp     r9d,[rbp+window_height]
        cmova   r9d,[rbp+window_height]
        ret

; Fit the backed client into the maximized viewport without changing its
; aspect ratio. R8D/R9D = fitted width/height, R10D/R11D = screen origin.
app_window_max_client:
        mov     r8d, APP_SCREEN_W
        mov     r9d,[desktop_work_bottom]
        sub     r9d,[desktop_work_top]
        sub     r9d,APP_WINDOW_TITLE_H
        imul    eax, [rbp + window_height], APP_SCREEN_W
        mov     ecx,[rbp+window_width]
        imul    ecx,r9d
        xor     edx, edx
        cmp     eax, ecx
        ja      .fit_height
        div     dword [rbp + window_width]
        mov     r9d, eax
        jmp     .center
.fit_height:
        mov     eax, ecx
        div     dword [rbp + window_height]
        mov     r8d, eax
.center:
        mov     r10d, APP_SCREEN_W
        sub     r10d, r8d
        shr     r10d, 1
        mov     r11d,[desktop_work_bottom]
        sub     r11d,[desktop_work_top]
        sub     r11d,APP_WINDOW_TITLE_H
        sub     r11d, r9d
        shr     r11d, 1
        add     r11d,[desktop_work_top]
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

; Defer drawing until all applications have yielded this tick.
app_window_present:
        mov     rax, [app_task_running]
        mov     byte [rax + window_dirty], 1
        ret

; Repaint the base after a window changes geometry or order. Otherwise
; composite only changed clients and any window covering them.
app_window_flush:
        app_enter
        call    desktop_cursor_sync
        cmp     byte [app_fullscreen_visible], 0
        jne     .out
        mov     r12, [app_window_front]
        call    app_window_layer_floor
        mov     r15d,eax
        cmp     byte [app_window_dirty], 0
        jne     .full
        mov     rax, [app_input_panel]
        test    rax, rax
        jz      .ordinary
        cmp     byte [rax + window_mode], APP_WINDOW_MIN
        je      .ordinary
        cmp     byte [rax + window_dirty], 0
        jne     .full
.ordinary:
        xor     r13d,r13d
        mov     rax,[app_window_order]
.background:
        test    rax,rax
        jz      .front
        cmp     rax,r12
        je      .behind
        cmp     byte [rax+window_mode],APP_WINDOW_MIN
        je      .behind
        test    r12,r12
        jz      .background_dirty
        movsx   edx,byte [rax+window_layer]
        cmp     edx,r15d
        jl      .behind
        cmp     dl,[r12+window_layer]
        jg      .upper_layer
        cmp     byte [r12+window_mode],APP_WINDOW_MAX
        jne     .background_dirty
        cmp     qword [r12+window_shape_mask],0
        je      .behind
        jmp     .background_dirty
.upper_layer:
        mov     r13d,1
.background_dirty:
        cmp     byte [rax+window_dirty],0
        jne     .full
.behind:
        mov     rax,[rax+window_behind]
        jmp     .background
.front:
        test    r12,r12
        jz      .out
        mov     rbp, r12
        cmp     byte [rbp + window_dirty], 0
        je      .out
        test    r13d, r13d
        jnz     .full
        cmp     qword [rbp+window_shape_mask],0
        jne     .full
        call    app_window_erase_pointer
        call    app_window_draw_client
        jmp     .overlay
.full:
        mov     byte [app_window_dirty], 0
        call    desktop_repaint_base
        cmp     dword [desktop_bar_h],0
        je      .windows
        lea     rbp, [app_task_slots]
        mov     ebx, APP_PROCESS_LIMIT
.task:
        cmp     byte [rbp + task_status], APP_TASK_LIVE
        jne     .next
        cmp     qword [rbp + task_console_owner], 0
        jne     .next
        cmp     byte [rbp + window_withdrawn], 0
        jne     .next
        call    app_window_draw_task
.next:
        add     rbp, APP_TASK_SIZE
        dec     ebx
        jnz     .task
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
        mov     rbp, [app_input_panel]
        test    rbp, rbp
        jz      .overlay
        call    app_window_draw
.overlay:
        cmp     qword [desktop_menu_flag], 0
        je      .pointer
        call    desktop_menu_open
.pointer:
        call    desktop_dock_draw
        call    desktop_notify_draw
        mov     byte [video_gpu_dirty], 1
        call    app_window_place_pointer
.out:
        lea     rax, [app_task_slots]
        mov     ecx, APP_PROCESS_LIMIT
.clear:
        mov     byte [rax + window_dirty], 0
        add     rax, APP_TASK_SIZE
        dec     ecx
        jnz     .clear
        app_leave
        ret

app_window_paint_order:
        test    rcx, rcx
        jz      .done
        app_enter
        mov     rbp, rcx
        mov     ebx, edx
        mov     rcx, [rbp + window_behind]
        call    app_window_paint_order
        cmp     rbp, [app_input_panel]
        je      .skip
        cmp     [rbp + window_layer], bl
        jne     .skip
        call    app_window_draw
.skip:
        app_leave
.done:
        ret

app_window_task_x:
        mov     rax, rbp
        lea     rdx, [app_task_slots]
        sub     rax, rdx
        xor     edx, edx
        mov     ecx, APP_TASK_SIZE
        div     ecx
        imul    ecx, eax, APP_WINDOW_TASK_STEP
        add     ecx, APP_WINDOW_TASK_X
        ret

app_window_draw_task:
        app_enter
        call    app_window_task_x
        mov     edx,[desktop_bar_button_y]
        mov     r8d, APP_WINDOW_TASK_W
        mov     r9d,[desktop_bar_button_h]
        mov     eax, 0x475676
        mov     r10,[rbp+task_pid]
        cmp     r10,[desktop_switch_pid]
        jne     .focused
        mov     eax,0xff8000
        jmp     .draw
.focused:
        cmp     rbp, [app_window_front]
        jne     .draw
        mov     eax, 0x7484a5
.draw:
        mov     [rsp+32], eax
        call    video_fill_rect
        call    app_window_task_x
        add     ecx, 4
        mov     edx,[desktop_bar_button_y]
        add     edx,6
        mov     r8d, DESKTOP_TITLE_COLOR
        mov     r9, [rbp + task_title]
        lea     rax, [rbp + window_caption]
        cmp     byte [rax], 0
        cmovne  r9, rax
        ; Draw at most twelve characters within the task button.
        mov     rsi, r9
        sub     rsp, 16
        lea     rdi, [rsp]
        mov     r9, rdi
        mov     r10d, 12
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
        mov     byte [app_window_dirty], 1
        app_leave
        ret

; RAX is a window from app_window_order. CF skips non-interactive entries.
app_window_switchable:
        cmp     rax,[app_input_panel]
        je      .skip
        cmp     byte [rax+task_status],APP_TASK_LIVE
        jne     .skip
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
        cmp     byte [rbp + task_status], APP_TASK_LIVE
        jne     .hidden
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
        cmp     byte [rbp + window_mode], APP_WINDOW_MAX
        jne     .title
        xor     ecx, ecx
        mov     edx,[desktop_work_top]
        add     edx,APP_WINDOW_TITLE_H
        mov     r8d, APP_SCREEN_W
        mov     r9d,[desktop_work_bottom]
        sub     r9d,edx
        mov     dword [rsp+32], 0
        call    video_fill_rect
.title:
        call    app_window_geometry
        mov     r12d, r10d
        mov     r13d, r11d
        lea     r14d, [r10d + r9d - 3 * APP_WINDOW_BUTTON_W]
        mov     ecx, r12d
        mov     edx, r13d
        mov     r8d, r9d
        mov     r9d, APP_WINDOW_TITLE_H
        mov     dword [rsp+32], APP_WINDOW_TITLE_COLOR
        call    video_fill_rect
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
.title_char:
        lodsb
        stosb
        test    al, al
        jz      .title_ready
        dec     ecx
        jnz     .title_char
        mov     byte [rdi], 0
.title_ready:
        lea     ecx, [r12d + 8]
        lea     edx, [r13d + 4]
        mov     r8d, DESKTOP_TITLE_COLOR
        lea     r9, [rsp + 32]
        call    video_puts
        add     rsp, 128
        lea     r15, [app_window_button_labels]
        mov     ebx, 3
.button:
        mov     ecx, r14d
        mov     edx, r13d
        mov     r8d, APP_WINDOW_BUTTON_W - 1
        mov     r9d, APP_WINDOW_TITLE_H
        mov     eax, APP_WINDOW_BUTTON_COLOR
        cmp     ebx, 1
        jne     .color
        mov     eax, APP_WINDOW_CLOSE_COLOR
.color:
        mov     [rsp+32], eax
        call    video_fill_rect
        lea     ecx, [r14d + 4]
        lea     edx, [r13d + 4]
        mov     r8d, DESKTOP_TITLE_COLOR
        mov     r9, r15
        call    video_puts
        add     r14d, APP_WINDOW_BUTTON_W
        add     r15, 3
        dec     ebx
        jnz     .button
        call    app_window_draw_client
        cmp     qword [rbp+window_shape_mask],0
        je      .done
        call    app_window_shape_restore
.done:
        app_leave
.hidden:
        ret

app_window_draw_client:
        app_enter
        cmp     byte [rbp + window_mode], APP_WINDOW_MAX
        je      .maximized
        call    app_window_normal_client
        mov     rcx,[rbp+window_pixels]
        mov     edx,r10d
        mov     [rsp+32],r9d
        mov     r9d,r8d
        mov     r8d,r11d
        call    video_blit_rect
        jmp     .done
.maximized:
        call    app_window_max_client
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
        cmp     r10d, r13d
        jb      .next
        sub     r10d, r13d
        add     rsi, 4
.next:
        dec     ecx
        jnz     .pixel
        lea     rcx, [app_window_row]
        mov     edx, r15d
        lea     r8d, [r12 + rbx]
        mov     r9d, r13d
        mov     dword [rsp+32], 1
        call    video_blit_rect
        inc     r12d
        cmp     r12d, r14d
        jb      .row
.done:
        app_leave
        ret

app_window_pump:
        app_enter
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
        jnz     .scroll
        bt      r12, 35                 ; finish a left drag on its sampled release
        jnc     .presses
        bt      r12, 32
        jc      .presses
        mov     rbp, [app_window_drag_owner]
        test    rbp, rbp
        jz      .presses
        movzx   ecx, r12w
        mov     edx, r12d
        shr     edx, 16
        call    app_window_drag
        mov     qword [app_window_drag_owner], 0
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
.scroll:
        cmp     qword [desktop_menu_flag],0
        jne     .edge
        movzx   ecx,r12w
        mov     edx,r12d
        shr     edx,16
        call    app_window_at_point
        test    rax,rax
        jz      .edge
        mov     rbp,rax
        movzx   ecx,r12w
        mov     edx,r12d
        shr     edx,16
        call    app_window_client_point
        cmp     eax,-1
        je      .edge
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
        call    desktop_classic_menu_hover
        mov     rbp, [app_window_drag_owner]
        test    rbp, rbp
        jz      .done
        mov     ecx, dword [input_mouse_x]
        mov     edx, dword [input_mouse_y]
        call    app_window_drag
        jmp     .done
.overflow:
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
        call    desktop_notify_hit
        test    eax,eax
        jnz     .ignored
        test    r14b, 8
        jnz     .primary
        cmp     qword [desktop_menu_flag], 0
        jne     .ignored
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
        test    r14b, 8
        jz      .ignored
        mov     ecx, r12d
        mov     edx, r13d
        call    desktop_classic_shortcut
        jmp     .ignored
.taskbar:
        lea     rbp, [app_task_slots]
        mov     ebx, APP_PROCESS_LIMIT
.button:
        cmp     byte [rbp + task_status], APP_TASK_LIVE
        jne     .next
        cmp     qword [rbp + task_console_owner], 0
        jne     .next
        cmp     byte [rbp + window_withdrawn], 0
        jne     .next
        call    app_window_task_x
        mov     eax, r12d
        sub     eax, ecx
        cmp     eax, APP_WINDOW_TASK_W
        jb      .task_clicked
.next:
        add     rbp, APP_TASK_SIZE
        dec     ebx
        jnz     .button
        jmp     .ignored
.task_clicked:
        call    app_window_raise
.ignored:
        xor     eax, eax
.out:
        app_leave
        ret

; ECX/EDX = screen coordinates. RAX = visible window or zero.
app_window_at_point:
        app_enter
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
        cmp     byte [rbp + task_status], APP_TASK_LIVE
        jne     .miss
        cmp     byte [rbp + window_close], 0
        jne     .miss
        cmp     byte [rbp + window_mode], APP_WINDOW_MIN
        je      .miss
        cmp     byte [rbp + window_mode], APP_WINDOW_MAX
        je      .maximized
        mov     eax, r12d
        sub     eax, [rbp + window_left]
        cmp     eax, [rbp + window_width]
        jae     .miss
        call    app_window_geometry
        mov     eax, r13d
        sub     eax,r11d
        mov     ecx, [rbp + window_height]
        add     ecx, APP_WINDOW_TITLE_H
        cmp     eax, ecx
        jae     .miss
        mov     ecx,r12d
        sub     ecx,r10d
        mov     edx,eax
        jmp     .shape
.maximized:
        mov     ecx,r12d
        mov     edx,r13d
        sub     edx,[desktop_work_top]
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
        cmp     byte [rbp + window_close], 0
        jne     .done
        cmp     byte [rbp + window_withdrawn], 0
        jne     .done
        sub     rsp,40
        call    app_window_restore
        cmp     rbp,[app_input_panel]
        je      .panel
        call    app_window_unlink
        add     rsp,40
        mov     rax, [app_window_order]
        mov     [rbp + window_behind], rax
        mov     [app_window_order], rbp
        mov     rcx, rbp
        jmp     app_window_focus
.panel:
        add     rsp,40
.done:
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
        mov     byte [app_window_dirty], 1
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
        mov     rax, [input_kbd_used]
        mov     [input_kbd_head], rax
        mov     rax, [app_window_front]
        test    rax, rax
        jz      .done
        mov     byte [rax + task_focus_lost], 1
        mov     byte [rax + window_pressed], 0
.done:
        ret

; When the front window is hidden or closes, expose the other visible
; window. Clear any capture held by the disappearing window.
app_window_unfocus:
        app_enter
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
        cmp     byte [rax + task_status], APP_TASK_LIVE
        jne     .below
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
        mov     byte [app_window_dirty], 1
        app_leave
        ret

; Fixed-size large buffers are shared between lifetimes. The kernel heap
; is a bump allocator, so keep a free list rather than losing blocks on exit.
app_window_release_large:
        mov     ecx, [rbp + window_pool]
        test    ecx, ecx
        jz      .done
        dec     ecx
        mov     rdx, [rbp + window_pixels]
        lea     rax, [rbp + task_surface]
        mov     [rbp + window_pixels], rax
        mov     dword [rbp + window_pool], 0
        lea     rax, [app_large_surfaces]
        mov     r8, [rax + rcx*8]
        mov     [rdx], r8
        mov     [rax + rcx*8], rdx
.done:
        ret

app_window_remove:
        app_enter
        call    app_window_release_large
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
        mov     byte [app_window_dirty],1
.done:
        ret

; A focused maximized window covers all lower layers in the work area.
app_window_layer_floor:
        mov     eax,WINDOW_LAYER_DESKTOP
        mov     rcx,[app_window_front]
        test    rcx,rcx
        jz      .out
        cmp     byte [rcx+window_mode],APP_WINDOW_MAX
        jne     .out
        cmp     qword [rcx+window_shape_mask],0
        jne     .out
        movsx   eax,byte [rcx+window_layer]
.out:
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
        jb      .pickup
        sub     ecx, r9d
        cmp     ecx, 2 * APP_WINDOW_BUTTON_W
        jae     .close
        cmp     ecx, APP_WINDOW_BUTTON_W
        jae     .maximize
        call    app_window_hide
        jmp     .done
.maximize:
        xor     byte [rbp + window_mode], APP_WINDOW_MAX
        mov     byte [app_window_dirty], 1
        jmp     .done
.close:
        call    app_window_request_close
        jmp     .done
.pickup:
        cmp     byte [rbp + window_mode], APP_WINDOW_NORMAL
        jne     .done
        mov     [rbp + window_grab_x], ecx
        mov     [rbp + window_grab_y], eax
        mov     [app_window_drag_owner], rbp
        jmp     .done
.client:
        call    app_window_client_point
        cmp     eax, -1
        je      .done
        mov     [rbp + window_click_xy], eax
        mov     [rbp + window_click_tick], r8
        mov     [rbp + window_pressed], r14b
.done:
        app_leave
        ret

; ecx/edx = screen position. Clamp the whole frame to the desktop.
app_window_drag:
        sub     ecx, [rbp + window_grab_x]
        sub     edx, [rbp + window_grab_y]
        xor     eax, eax
        cmp     ecx, eax
        cmovl   ecx, eax
        mov     eax, APP_SCREEN_W
        sub     eax, [rbp + window_width]
        cmp     ecx, eax
        cmovg   ecx, eax
        mov     eax,[desktop_work_bottom]
        sub     eax,APP_WINDOW_TITLE_H
        sub     eax, [rbp + window_height]
        cmp     edx, eax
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
        mov     byte [app_window_dirty], 1
.done:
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

app_window_button_labels:
        db      '-', 0, 0, '[', ']', 0, 'X', 0, 0
