; All positions are in logical desktop pixels. The work area excludes the bar.
include 'taskbar-buttons.inc'
TASKBAR_MENU_RIGHT = 55

; Original menu_handler passes six four-digit lowercase hex values.
; Button coordinates are relative to the panel, not the screen.
desktop_taskbar_menu_launch:
        desktop_enter
        ; Both toggle callers suspend the foreground window's input.
        ; A second Super or button press dismisses the active @MENU via
        ; its focus-lost handler without starting a second copy.
        cmp     byte [desktop_menu_original],0
        je      .launch
        mov     rax,[app_window_front]
        test    rax,rax
        jz      .launch
        mov     rcx,[desktop_menu_pid]
        cmp     rcx,[rax+task_pid]
        je      .done
.launch:
        lea     rdi,[desktop_menu_argument]
        mov     eax,TASKBAR_FOLD_W
        call    .hex
        mov     eax,TASKBAR_MENU_RIGHT-TASKBAR_FOLD_W
        call    .hex
        xor     eax,eax
        call    .hex
        mov     eax,[desktop_bar_h]
        call    .hex
        mov     eax,[desktop_bar_h]
        call    .hex
        xor     eax,eax
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_TOP
        setz    al
        call    .hex
        mov     byte [rdi],0
        lea     rcx,[desktop_menu_program]
        lea     rdx,[desktop_menu_argument]
        call    desktop_classic_launch
        mov     [desktop_menu_pid],rax
.done:
        desktop_leave
        ret
.hex:
        mov     ecx,4
        shl     eax,16
.digit:
        rol     eax,4
        mov     edx,eax
        and     edx,15
        cmp     dl,10
        jb      .decimal
        add     dl,'a'-'0'-10
.decimal:
        add     dl,'0'
        mov     [rdi],dl
        inc     rdi
        loop    .digit
        ret

desktop_taskbar_layout:
        ; Keep full-resolution scanout and absolute input mapping. Only
        ; panel geometry and the published work area reserve the inset.
        ; Clip input and window placement at the same visible edge.
        ; The compositor still fills every row at the native stride.
        mov     eax,[video_logical_height]
        cmp     byte [video_gpu_online],0
        jne     .height
        cmp     byte [video_gop_viewport],GOP_VIEW_FIT
        jne     .height
        cmp     eax,[video_gop_height]
        jne     .height
        mov     ecx,[video_logical_width]
        cmp     ecx,[video_gop_width]
        jne     .height
        cmp     qword [app_fullscreen_owner],0
        jne     .height
        mov     ecx,[video_gop_bottom]
        test    ecx,ecx
        jz      .height
        cmp     eax,ecx
        cmova   eax,ecx
.height:
        cmp     [video_pointer_height],eax
        je      .clamp
        mov     byte [app_cursor_dirty],1
        mov     [video_pointer_height],eax
.clamp:
        dec     eax
        cmp     [input_mouse_y],rax
        jbe     .panel
        mov     [input_mouse_y],rax
        mov     byte [app_cursor_dirty],1
.panel:
        mov     dword [desktop_bar_x],0
        mov     dword [desktop_bar_inset_y],0
        cmp     byte [video_gpu_online],0
        jne     .size
        cmp     byte [video_gop_viewport],GOP_VIEW_INSET
        jne     .size
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_ENABLED
        jz      .size
        mov     ecx,GOP_SAFE_INSET_DIVISOR
        mov     eax,[video_logical_width]
        xor     edx,edx
        div     ecx
        ; The widest menu branch must still fit on small canvases.
        mov     edx,[video_logical_width]
        sub     edx,CLASSIC_MENU_STEP*CLASSIC_MENU_PANELS
        shr     edx,1
        cmp     eax,edx
        cmova   eax,edx
        mov     [desktop_bar_x],eax
        mov     eax,[video_pointer_height]
        xor     edx,edx
        div     ecx
        mov     [desktop_bar_inset_y],eax
.size:
        call    desktop_taskbar_width
        xor     edx,edx
        mov     eax,[video_pointer_height]
        xor     ecx,ecx
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_ENABLED
        jz      .publish
        mov     ecx,[desktop_taskbar+TASKBAR_HEIGHT]
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_TOP
        jnz     .top
        sub     eax,ecx
        sub     eax,[desktop_bar_inset_y]
        jmp     .publish
.top:
        mov     edx,ecx
        add     edx,[desktop_bar_inset_y]
.publish:
        mov     [desktop_work_top],edx
        mov     [desktop_work_bottom],eax
        ; Display changes and panel layout changes replace any 48.6 override.
        mov     r9d,[desktop_bar_x]
        mov     [app_work_left],r9d
        mov     r9d,[desktop_bar_inset_y]
        cmp     r9d,edx
        cmovb   r9d,edx
        mov     [app_work_top],r9d
        mov     r9d,[desktop_bar_x]
        mov     r8d,[video_logical_width]
        sub     r8d,r9d
        sub     r8d,r9d
        mov     [app_work_width],r8d
        mov     r8d,[video_pointer_height]
        sub     r8d,[desktop_bar_inset_y]
        cmp     r8d,eax
        cmova   r8d,eax
        sub     r8d,[app_work_top]
        mov     [app_work_height],r8d
        test    edx,edx
        jz      .bar
        mov     eax,[desktop_bar_inset_y]
.bar:
        mov     [desktop_bar_y],eax
        mov     [desktop_bar_h],ecx
        ; Subtract both insets as in drawbutt.inc. Clamp them before
        ; subtraction so short or disabled panels cannot wrap dimensions.
        test    ecx,ecx
        jz      .button
        sub     ecx,9
        mov     eax,[desktop_taskbar+TASKBAR_OFFSET]
        cmp     eax,ecx
        cmova   eax,ecx
        sub     ecx,eax
        add     eax,[desktop_bar_y]
        mov     [desktop_bar_button_y],eax
        mov     edx,[desktop_bar_bottom_offset]
        cmp     edx,ecx
        cmova   edx,ecx
        sub     ecx,edx
        add     ecx,9
        ; Center the nine-pixel label. For an even height, round
        ; toward the top for applications and down for tray controls.
        lea     edx,[rcx-9]
        shr     edx,1
        add     edx,eax
        mov     [desktop_bar_label_y],edx
.button:
        mov     [desktop_bar_button_h],ecx
        ; Keep all four menu panels and the tallest page inside the work area.
        mov     eax,[video_logical_width]
        sub     eax,CLASSIC_MENU_STEP*CLASSIC_MENU_PANELS
        mov     ecx,CLASSIC_MENU_X
        add     ecx,[desktop_bar_x]
        cmp     eax,ecx
        cmova   eax,ecx
        mov     [classic_menu_left],eax
        mov     eax,[desktop_work_bottom]
        sub     eax,[desktop_work_top]
        mov     r8d,eax
        xor     edx,edx
        mov     ecx,6                  ; three rows anchored to either edge
        div     ecx
        mov     ecx,CLASSIC_CELL
        cmp     eax,ecx
        cmova   eax,ecx
        mov     [classic_shortcut_step],eax
        call    desktop_icon_cancel
        lea     eax,[r8-1]
        xor     edx,edx
        mov     ecx,CLASSIC_MAX_ROWS
        div     ecx
        mov     ecx,CLASSIC_ROW_H
        cmp     eax,ecx
        cmova   eax,ecx
        mov     [classic_menu_row_h],eax
        ret

; CF set if ECX/EDX is inside the visible part of the panel.
desktop_taskbar_contains:
        cmp     dword [desktop_bar_folded],0
        je      .full
        mov     eax,ecx
        jge     .right
        sub     eax,[desktop_bar_x]
        jmp     .tab
.right:
        sub     eax,[video_logical_width]
        add     eax,[desktop_bar_x]
        add     eax,TASKBAR_FOLD_W
.tab:
        cmp     eax,TASKBAR_FOLD_W
        jae     .outside
        jmp     .vertical
.full:
        mov     eax,ecx
        sub     eax,[desktop_bar_x]
        cmp     eax,[desktop_bar_w]
        jae     .outside
.vertical:
        mov     eax,edx
        sub     eax,[desktop_bar_y]
        cmp     eax,[desktop_bar_h]
.outside:
        ret

desktop_taskbar_draw:
        cmp     dword [desktop_bar_h],0
        je      .hidden
        cmp     dword [desktop_bar_folded],0
        jne     desktop_taskbar_fold_draw
        desktop_enter
        xor     r15d,r15d
        cmp     dword [desktop_taskbar+TASKBAR_HEIGHT],TASKBAR_DEFAULT_HEIGHT
        jne     .custom
        mov     eax,[desktop_taskbar+TASKBAR_FLAGS]
        and     eax,not (TASKBAR_TOP or TASKBAR_CPU)
        cmp     eax,TASKBAR_DEFAULT
        jne     .custom
        cmp     dword [desktop_taskbar+TASKBAR_OFFSET],3
        jne     .custom
        cmp     dword [desktop_bar_bottom_offset],3
        jne     .custom
        cmp     dword [desktop_taskbar+TASKBAR_SOFTEN],4
        jne     .custom
        cmp     dword [desktop_bar_show_desktop],1
        jne     .custom
        cmp     dword [desktop_bar_menu_color],0x006400
        jne     .custom
        cmp     dword [desktop_bar_clean_color],0x0080ff
        jne     .custom
        cmp     dword [desktop_bar_clock_color],0x0080ff
        jne     .custom
        cmp     dword [desktop_bar_lang_color],0x0080ff
        jne     .custom
        cmp     dword [desktop_bar_text_color],0xffffff
        jne     .custom
        ; Keep both bitmap ends at native size. Each row is a constant
        ; colour between the launcher and the tray in the stock asset.
        lea     rsi,[classic_bar]
        mov     edx,[desktop_bar_y]
        imul    edx,[video_canvas_stride]
        mov     r8,[video_canvas_ptr]
        add     r8,rdx
        mov     edx,[desktop_bar_x]
        lea     r8,[r8+rdx*4]
        mov     r9d,[video_canvas_stride]
        mov     edx,TASKBAR_DEFAULT_HEIGHT
        cld
.stock_row:
        mov     rdi,r8
        mov     ecx,78
        rep     movsd
        mov     eax,[rsi]
        mov     ecx,[desktop_bar_w]
        sub     ecx,78+91
        rep     stosd
        add     rsi,(933-78)*4
        mov     ecx,91
        rep     movsd
        add     r8,r9
        dec     edx
        jnz     .stock_row
        mov     r15d,1
        jmp     .clock_text
.custom:
        xor     ebx,ebx
        mov     r12d,[desktop_taskbar+TASKBAR_FLAGS]
        mov     r13d,[desktop_taskbar+TASKBAR_SOFTEN]
.row:
        mov     eax,r13d
        test    r12d,TASKBAR_SOFT_TOP
        jz      .lower
        cmp     ebx,eax
        cmovb   eax,ebx
.lower:
        test    r12d,TASKBAR_SOFT_BOTTOM
        jz      .shade
        mov     edx,[desktop_bar_h]
        dec     edx
        sub     edx,ebx
        cmp     edx,eax
        cmovb   eax,edx
.shade:
        sub     eax,r13d
        imul    eax,0x040404
        add     eax,0x687796
        mov     [rsp+32],eax
        mov     ecx,[desktop_bar_x]
        mov     edx,[desktop_bar_y]
        add     edx,ebx
        mov     r8d,[desktop_bar_w]
        mov     r9d,1
        call    video_fill_rect
        inc     ebx
        cmp     ebx,[desktop_bar_h]
        jb      .row
        lea     rbx,[taskbar_controls]
.control:
        cmp     dword [rbx],0
        jne     .configured
        cmp     dword [desktop_bar_show_desktop],0
        je      .next
        jmp     .enabled
.configured:
        test    [rbx],r12d
        jz      .next
.enabled:
        mov     r14d,[rbx+4]
        cmp     r14d,933
        jb      .control_x
        sub     r14d,DESKTOP_SCREEN_W
        add     r14d,[desktop_bar_w]
.control_x:
        add     r14d,[desktop_bar_x]
        mov     ecx,r14d
        mov     edx,[desktop_bar_button_y]
        mov     r8d,[rbx+8]
        mov     r9d,[desktop_bar_button_h]
        mov     eax,[rbx+12]
        lea     r11,[desktop_bar_palette]
        mov     eax,[r11+rax]
        mov     [rsp+32],eax
        call    video_fill_rect
        lea     ecx,[r14+3]
        mov     edx,[desktop_bar_label_y]
        mov     r8d,[desktop_bar_text_color]
        mov     r9,[rbx+16]
        call    classic_text
.next:
        add     rbx,24
        cmp     rbx,taskbar_controls_end
        jb      .control
.clock_text:
        call    desktop_taskbar_pages
        call    desktop_taskbar_language
        call    desktop_cpu_meter_draw
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_CLOCK
        jz      .done
        mov     ecx,[desktop_bar_w]
        add     ecx,[desktop_bar_x]
        sub     ecx,DESKTOP_SCREEN_W-987
        mov     edx,[desktop_bar_button_h]
        shr     edx,1
        add     edx,[desktop_bar_button_y]
        sub     edx,4
        mov     r8d,[desktop_bar_text_color]
        lea     r9,[classic_clock_text]
        call    classic_text
.done:
        desktop_leave
.hidden:
        ret

desktop_taskbar_language:
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_LANGUAGE
        jz      .done
        mov     eax,[desktop_keyboard_layout]
        test    r15d,r15d
        jz      .paint
        test    eax,eax
        jnz     .paint
        test    qword [input_kbd_mods],INPUT_MOD_CAPS
        jz      .done
.paint:
        sub     rsp,40
        mov     ecx,[desktop_bar_w]
        add     ecx,[desktop_bar_x]
        sub     ecx,DESKTOP_SCREEN_W-953
        mov     edx,[desktop_bar_button_y]
        mov     r8d,18
        mov     r9d,[desktop_bar_button_h]
        mov     eax,[desktop_bar_lang_color]
        mov     [rsp+32],eax
        call    video_fill_rect
        mov     eax,[desktop_keyboard_layout]
        imul    eax,3
        lea     r9,[desktop_keyboard_labels+rax]
        lea     rcx,[desktop_keyboard_caps+rax]
        test    qword [input_kbd_mods],INPUT_MOD_CAPS
        cmovnz  r9,rcx
        mov     ecx,[desktop_bar_w]
        add     ecx,[desktop_bar_x]
        sub     ecx,DESKTOP_SCREEN_W-955
        mov     edx,[desktop_bar_button_h]
        shr     edx,1
        add     edx,[desktop_bar_button_y]
        sub     edx,4
        mov     r8d,[desktop_bar_text_color]
        call    classic_text
        add     rsp,40
.done:
        ret

taskbar_controls:
        dd TASKBAR_MENU,13,41,desktop_bar_menu_color-desktop_bar_palette
        dq taskbar_menu_label
        dd 0,60,15,desktop_bar_clean_color-desktop_bar_palette
        dq taskbar_min_label
        dd TASKBAR_MIN_LEFT,0,10,desktop_bar_fold_color-desktop_bar_palette
        dq taskbar_left_arrow
        dd TASKBAR_MIN_RIGHT,933,15,desktop_bar_fold_color-desktop_bar_palette
        dq taskbar_right_arrow
        dd TASKBAR_CLOCK,983,38,desktop_bar_clock_color-desktop_bar_palette
        dq taskbar_empty_label
taskbar_controls_end:
taskbar_menu_label db 'Menu',0
taskbar_min_label db '^',0
taskbar_empty_label db 0
taskbar_monitor_path db '/PROGRAMS/GMON.BIN',0
include 'taskbar-ini.inc'

desktop_taskbar_validate:
        lea     rax,[desktop_taskbar_stage]
        cmp     dword [rax],TASKBAR_MAGIC
        jne     .invalid
        test    dword [rax+TASKBAR_FLAGS],not TASKBAR_MASK
        jnz     .invalid
        mov     ecx,[rax+TASKBAR_HEIGHT]
        sub     ecx,TASKBAR_MIN_HEIGHT
        cmp     ecx,TASKBAR_MAX_HEIGHT-TASKBAR_MIN_HEIGHT
        ja      .invalid
        cmp     dword [rax+TASKBAR_SOFTEN],16
        ja      .invalid
        cmp     dword [rax+TASKBAR_OFFSET],TASKBAR_MAX_HEIGHT-1
        ja      .invalid
        cmp     dword [rax+TASKBAR_KEYBOARD],KEYBOARD_LAYOUT_COUNT
        jae     .invalid
        xor     eax,eax
        ret
.invalid:
        mov     eax,APP_EINVAL
        ret

desktop_taskbar_publish:
        mov     r11d,[desktop_taskbar+TASKBAR_KEYBOARD]
        lea     rsi,[desktop_taskbar_stage]
        lea     rdi,[desktop_taskbar]
        mov     ecx,TASKBAR_BYTES/8
        rep     movsq
        mov     eax,[desktop_taskbar+TASKBAR_KEYBOARD]
        cmp     eax,r11d
        je      .geometry
        call    desktop_keyboard_select
.geometry:
        mov     dword [desktop_bar_folded],0
        mov     qword [desktop_menu_flag],0
        mov     qword [app_window_drag_owner],0
        mov     byte [app_window_dirty],1
        call    desktop_taskbar_layout
        call    desktop_dock_layout
        jmp     desktop_dock_update

desktop_taskbar_control:
        cmp     qword [r12+CPU_FRAME_RSI],TASKBAR_RELOAD_INI
        jne     desktop_taskbar_system
        desktop_enter
        call    desktop_taskbar_ini_reload
        test    eax,eax
        jnz     .out
        call    desktop_taskbar_publish.geometry
        xor     eax,eax
.out:
        desktop_leave
        ret

desktop_taskbar_path db '/SETTINGS/TASKBAR64.CFG',0
desktop_settings_io desktop_taskbar_restore, desktop_taskbar_system, desktop_taskbar_path, desktop_taskbar, desktop_taskbar_stage, TASKBAR_BYTES, desktop_taskbar_validate, desktop_taskbar_publish
