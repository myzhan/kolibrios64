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
        cmp     r8d,INPUT_MOUSE_XMAX
        jne     .reset
        mov     eax,2
.vertical:
        test    r9d,r9d
        jz      .armed
        cmp     r9d,INPUT_MOUSE_YMAX
        jne     .reset
        inc     eax
.armed:
        cmp     byte [desktop_angle_state],2
        je      .done
.launch:
        mov     byte [desktop_angle_state],2
        imul    eax,HOT_ANGLES_ACTION_BYTES
        lea     rcx,[desktop_angles+HOT_ANGLES_ACTIONS+rax]
        cmp     byte [rcx],0
        je      .done
        cmp     word [rcx],'-'
        je      .done
        lea     rdx,[rcx+HOT_ANGLES_TEXT]
        mov     qword [desktop_menu_flag],0
        mov     byte [app_window_dirty],1
        xor     r8d,r8d
        xor     r9d,r9d
        xor     r10d,r10d
        jmp     app_task_start_path
.reset:
        mov     byte [desktop_angle_state],0
.done:
        ret

desktop_angles_restore:
        desktop_enter
        mov     r14d,[fs_active_volume]
        xor     eax,eax
        call    fs_select_volume
        lea     rcx,[desktop_angles_path]
        xor     edx,edx
        call    fs_open
        test    eax,eax
        jnz     .done
        mov     ebx,edx
        mov     ecx,ebx
        lea     rdx,[desktop_angles_stage]
        mov     r8d,HOT_ANGLES_BYTES+1
        call    fs_read
        test    eax,eax
        jnz     .close
        cmp     edx,HOT_ANGLES_BYTES
        jne     .close
        call    desktop_angles_validate
        test    eax,eax
        jnz     .close
        call    desktop_angles_publish
.close:
        mov     ecx,ebx
        call    fs_close
.done:
        test    r14d,r14d
        js      .leave
        mov     eax,r14d
        call    fs_select_volume
.leave:
        desktop_leave
        ret

desktop_angles_validate:
        lea     r9,[desktop_angles_stage]
        cmp     dword [r9],HOT_ANGLES_MAGIC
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
        mov     ecx,HOT_ANGLES_TEXT
        repne   scasb
        jne     .bad
        lea     rdi,[r9+HOT_ANGLES_TEXT]
        mov     ecx,HOT_ANGLES_TEXT
        repne   scasb
        jne     .bad
        add     r9,HOT_ANGLES_ACTION_BYTES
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
        mov     ecx,HOT_ANGLES_BYTES/8
        rep     movsq
        ; A mode change while the key or corner is held requires re-arming.
        mov     byte [desktop_angle_state],2
        ret

; R12 = saved system-call frame.
desktop_angles_system:
        desktop_enter
        cld
        mov     r13,[r12+CPU_FRAME_RDX]
        mov     rax,[r12+CPU_FRAME_RSI]
        test    rax,rax
        jz      .read
        cmp     rax,1
        jne     .invalid
        mov     rcx,r13
        mov     edx,HOT_ANGLES_BYTES
        xor     r8d,r8d
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        lea     rdx,[desktop_angles_stage]
        mov     r8d,HOT_ANGLES_BYTES
        call    app_copy_from_user
        test    eax,eax
        jnz     .out
        call    desktop_angles_validate
        test    eax,eax
        jnz     .out
        mov     r14d,[fs_active_volume]
        xor     eax,eax
        call    fs_select_volume
        lea     rcx,[desktop_angles_path]
        lea     rdx,[desktop_angles_stage]
        mov     r8d,HOT_ANGLES_BYTES
        xor     r9d,r9d
        call    fs_write_file
        mov     ebx,eax
        test    r14d,r14d
        js      .result
        mov     eax,r14d
        call    fs_select_volume
.result:
        mov     eax,ebx
        test    eax,eax
        jnz     .out
        call    desktop_angles_publish
        xor     eax,eax
        jmp     .out
.read:
        mov     rcx,r13
        mov     edx,HOT_ANGLES_BYTES
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,r13
        lea     rdx,[desktop_angles]
        mov     r8d,HOT_ANGLES_BYTES
        call    fsys_copy_to_user
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        cdqe
        desktop_leave
        ret

desktop_angles_path db '/SETTINGS/HA64.CFG',0
