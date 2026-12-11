; All positions are in logical desktop pixels. The work area excludes the bar.
desktop_taskbar_layout:
        xor     edx,edx
        mov     eax,DESKTOP_SCREEN_H
        xor     ecx,ecx
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_ENABLED
        jz      .publish
        mov     ecx,[desktop_taskbar+TASKBAR_HEIGHT]
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_TOP
        jnz     .top
        sub     eax,ecx
        jmp     .publish
.top:
        mov     edx,ecx
.publish:
        mov     [desktop_work_top],edx
        mov     [desktop_work_bottom],eax
        test    edx,edx
        jz      .bar
        xor     eax,eax
.bar:
        mov     [desktop_bar_y],eax
        mov     [desktop_bar_h],ecx
        sub     ecx,15
        mov     eax,[desktop_taskbar+TASKBAR_OFFSET]
        cmp     eax,ecx
        cmova   eax,ecx
        add     eax,[desktop_bar_y]
        mov     [desktop_bar_button_y],eax
        mov     ecx,[desktop_bar_y]
        add     ecx,[desktop_bar_h]
        sub     ecx,eax
        cmp     ecx,22
        jbe     .button
        mov     ecx,22
.button:
        mov     [desktop_bar_button_h],ecx
        ret

; CF set if EDX is inside the panel. Preserves the sampled position.
desktop_taskbar_contains:
        mov     eax,edx
        sub     eax,[desktop_bar_y]
        cmp     eax,[desktop_bar_h]
        ret

desktop_taskbar_draw:
        cmp     dword [desktop_bar_h],0
        je      .hidden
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
        cmp     dword [desktop_taskbar+TASKBAR_SOFTEN],4
        jne     .custom
        lea     rcx,[classic_frame+CLASSIC_BAR_Y*DESKTOP_SCREEN_W*4]
        xor     edx,edx
        mov     r8d,[desktop_bar_y]
        mov     r9d,DESKTOP_SCREEN_W
        mov     dword [rsp+32],TASKBAR_DEFAULT_HEIGHT
        call    video_blit_rect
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
        xor     ecx,ecx
        mov     edx,[desktop_bar_y]
        add     edx,ebx
        mov     r8d,DESKTOP_SCREEN_W
        mov     r9d,1
        call    video_fill_rect
        inc     ebx
        cmp     ebx,[desktop_bar_h]
        jb      .row
        lea     rbx,[taskbar_controls]
.control:
        test    [rbx],r12d
        jz      .next
        mov     ecx,[rbx+4]
        mov     edx,[desktop_bar_button_y]
        mov     r8d,[rbx+8]
        mov     r9d,[desktop_bar_button_h]
        mov     eax,[rbx+12]
        mov     [rsp+32],eax
        call    video_fill_rect
        mov     ecx,[rbx+4]
        add     ecx,3
        mov     edx,[desktop_bar_button_y]
        add     edx,6
        mov     r8d,0xffffff
        mov     r9,[rbx+16]
        call    classic_text
.next:
        add     rbx,24
        cmp     rbx,taskbar_controls_end
        jb      .control
.clock_text:
        call    desktop_taskbar_language
        call    desktop_cpu_meter_draw
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_CLOCK
        jz      .done
        mov     ecx,987
        mov     edx,[desktop_bar_button_y]
        add     edx,7
        mov     r8d,0xffffff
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
        mov     ecx,953
        mov     edx,[desktop_bar_button_y]
        mov     r8d,18
        mov     r9d,[desktop_bar_button_h]
        mov     dword [rsp+32],0x0080ff
        call    video_fill_rect
        mov     eax,[desktop_keyboard_layout]
        imul    eax,3
        lea     r9,[desktop_keyboard_labels+rax]
        lea     rcx,[desktop_keyboard_caps+rax]
        test    qword [input_kbd_mods],INPUT_MOD_CAPS
        cmovnz  r9,rcx
        mov     ecx,955
        mov     edx,[desktop_bar_button_y]
        add     edx,7
        mov     r8d,0xffffff
        call    classic_text
        add     rsp,40
.done:
        ret

taskbar_controls:
        dd TASKBAR_MENU,13,41,0x006400
        dq taskbar_menu_label
        dd TASKBAR_MIN_LEFT,60,15,0x0080ff
        dq taskbar_min_label
        dd TASKBAR_MIN_RIGHT,933,15,0x0080ff
        dq taskbar_min_label
        dd TASKBAR_CLOCK,983,38,0x0080ff
        dq taskbar_empty_label
taskbar_controls_end:
taskbar_menu_label db 'Menu',0
taskbar_min_label db '^',0
taskbar_empty_label db 0
taskbar_monitor_path db '/PROGRAMS/SYSMON.BIN',0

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
        mov     qword [desktop_menu_flag],0
        mov     qword [app_window_drag_owner],0
        mov     byte [app_window_dirty],1
        call    desktop_taskbar_layout
        call    desktop_dock_layout
        jmp     desktop_dock_update

desktop_taskbar_path db '/SETTINGS/TASKBAR64.CFG',0
desktop_settings_io desktop_taskbar_restore, desktop_taskbar_system, desktop_taskbar_path, desktop_taskbar, desktop_taskbar_stage, TASKBAR_BYTES, desktop_taskbar_validate, desktop_taskbar_publish
