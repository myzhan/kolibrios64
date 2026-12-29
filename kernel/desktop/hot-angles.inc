; Capture the origin at the input event, even if the desktop pass is delayed.
desktop_angle_key:
        cmp     dword [desktop_angles+HOT_ANGLES_MODE],HOT_ANGLES_HELD
        jb      .done
        mov     eax,r10d
        and     eax,HOTKEY_RAW_MASK
        cmp     eax,[desktop_angles+HOT_ANGLES_KEY]
        jne     .done
        test    r10b,INPUT_SCANCODE_BREAK
        jnz     .released
        cmp     dword [desktop_angles+HOT_ANGLES_MODE],HOT_ANGLES_GESTURE
        jne     .done
        cmp     byte [desktop_angle_state],0
        jne     .done
        mov     eax,[input_mouse_x]
        mov     [desktop_angle_x],eax
        mov     eax,[input_mouse_y]
        mov     [desktop_angle_y],eax
        mov     byte [desktop_angle_state],1
        ret
.released:
        mov     byte [desktop_angle_state],0
.done:
        ret

; All launching and configuration I/O runs on the desktop's BSP.
desktop_angles_pump:
        mov     eax,[desktop_angles+HOT_ANGLES_MODE]
        test    eax,eax
        jz      .done
        cmp     qword [app_fullscreen_owner],0
        jne     .reset
        mov     r8d,[input_mouse_x]
        mov     r9d,[input_mouse_y]
        cmp     eax,HOT_ANGLES_CORNER
        je      .corner
        mov     eax,[desktop_angles+HOT_ANGLES_KEY]
        call    desktop_hotkey_modifier
        test    edx,edx
        jns     .modifier
        lea     rdx,[desktop_hotkey_down]
        cmp     byte [rdx+rax],0
        je      .reset
        jmp     .held
.modifier:
        bt      [desktop_hotkey_mods],edx
        jnc     .reset
.held:
        cmp     dword [desktop_angles+HOT_ANGLES_MODE],HOT_ANGLES_HELD
        je      .corner
        cmp     byte [desktop_angle_state],0
        je      .anchor
        cmp     byte [desktop_angle_state],1
        jne     .done
        sub     r8d,[desktop_angle_x]
        sub     r9d,[desktop_angle_y]
        test    r8d,r8d
        jz      .done
        test    r9d,r9d
        jz      .done
        mov     eax,r8d
        mov     edx,r9d
        imul    eax,eax
        imul    edx,edx
        add     eax,edx
        mov     edx,[desktop_angles+HOT_ANGLES_RADIUS]
        imul    edx,edx
        cmp     eax,edx
        jbe     .done
        xor     eax,eax
        test    r8d,r8d
        setg    al
        add     eax,eax
        test    r9d,r9d
        setg    dl
        or      al,dl
        jmp     .launch
.anchor:
        mov     [desktop_angle_x],r8d
        mov     [desktop_angle_y],r9d
        mov     byte [desktop_angle_state],1
        ret
.corner:
        xor     eax,eax
        test    r8d,r8d
        jz      .vertical
        lea     edx,[r8+1]
        cmp     edx,[video_logical_width]
        jne     .reset
        mov     eax,2
.vertical:
        test    r9d,r9d
        jz      .armed
        lea     edx,[r9+1]
        cmp     edx,[video_logical_height]
        jne     .reset
        inc     eax
.armed:
        cmp     byte [desktop_angle_state],2
        je      .done
.launch:
        mov     byte [desktop_angle_state],2
        imul    eax,HOT_ANGLES_WIDE_ACTION_BYTES
        lea     rcx,[desktop_angles+HOT_ANGLES_ACTIONS+rax]
        cmp     byte [rcx],0
        je      .done
        cmp     word [rcx],'-'
        je      .done
        lea     rdx,[rcx+HOT_ANGLES_WIDE_TEXT]
        mov     qword [desktop_menu_flag],0
        or      byte [app_window_dirty],APP_OVERLAY
        xor     r8d,r8d
        xor     r9d,r9d
        xor     r10d,r10d
        jmp     app_task_start_path
.reset:
        mov     byte [desktop_angle_state],0
.done:
        ret

desktop_angles_validate:
        lea     r9,[desktop_angles_stage]
        cmp     dword [r9],HOT_ANGLES_WIDE_MAGIC
        jne     .bad
        cmp     dword [r9+HOT_ANGLES_MODE],HOT_ANGLES_GESTURE
        ja      .bad
        mov     eax,[r9+HOT_ANGLES_KEY]
        test    eax,eax
        jz      .bad
        test    eax,not HOTKEY_RAW_MASK
        jnz     .bad
        and     eax,0x7f
        jz      .bad
        mov     eax,[r9+HOT_ANGLES_RADIUS]
        dec     eax
        cmp     eax,HOT_ANGLES_MAX_RADIUS-1
        ja      .bad
        add     r9,HOT_ANGLES_ACTIONS
        mov     r10d,HOT_ANGLES_COUNT
.record:
        mov     al,[r9]
        test    al,al
        jz      .strings
        cmp     word [r9],'-'
        je      .strings
        cmp     al,'/'
        je      .strings
        cmp     word [r9+1],':/'
        jne     .bad
.strings:
        mov     rdi,r9
        xor     eax,eax
        mov     ecx,HOT_ANGLES_WIDE_TEXT
        repne   scasb
        jne     .bad
        lea     rdi,[r9+HOT_ANGLES_WIDE_TEXT]
        mov     ecx,HOT_ANGLES_WIDE_TEXT
        repne   scasb
        jne     .bad
        add     r9,HOT_ANGLES_WIDE_ACTION_BYTES
        dec     r10d
        jnz     .record
        xor     eax,eax
        ret
.bad:
        mov     eax,APP_EINVAL
        ret

desktop_angles_publish:
        lea     rsi,[desktop_angles_stage]
        lea     rdi,[desktop_angles]
        mov     ecx,HOT_ANGLES_WIDE_BYTES/8
        rep     movsq
        ; A mode change while the key or corner is held requires re-arming.
        mov     byte [desktop_angle_state],2
        ret

desktop_action_copy angles_expand, HOT_ANGLES_MAGIC, HOT_ANGLES_WIDE_MAGIC, HOT_ANGLES_TEXT, HOT_ANGLES_WIDE_TEXT, 0, HOT_ANGLES_COUNT
desktop_action_copy angles_pack, HOT_ANGLES_WIDE_MAGIC, HOT_ANGLES_MAGIC, HOT_ANGLES_WIDE_TEXT, HOT_ANGLES_TEXT, 0, HOT_ANGLES_COUNT
desktop_settings_io desktop_angles_restore, desktop_angles_system, desktop_angles_path, desktop_angles, desktop_angles_stage, HOT_ANGLES_WIDE_BYTES, desktop_angles_validate, desktop_angles_publish, 0, HOT_ANGLES_READ_WIDE, HOT_ANGLES_BYTES, angles_expand, angles_pack
desktop_angles_path db '/SETTINGS/HA64.CFG',0
