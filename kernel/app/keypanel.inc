app_h_keypanel:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_INPUT_PANEL
        je      .register
        cmp     rbp, [app_input_panel]
        jne     .denied
        cmp     byte [rbp + window_mode], APP_WINDOW_MIN
        je      .denied
        cmp     qword [desktop_menu_flag], 0
        jne     .no_target
        cmp     qword [app_window_front], 0
        je      .no_target
        mov     rbx, [r12 + CPU_FRAME_RSI]
        cmp     rbx, INPUT_RAW_E0_FLAG or 0x7f
        ja      .invalid
        test    bl, 0x80
        jnz     .invalid
        test    bl, bl
        jz      .invalid
        mov     r13, [r12 + CPU_FRAME_RDX]
        cmp     r13, PANEL_SHIFT or PANEL_CTRL or PANEL_ALT or PANEL_CAPS or PANEL_SCAN_ONLY
        ja      .invalid
        mov     rax, [input_kbd_used]
        sub     rax, [input_kbd_head]
        cmp     rax, INPUT_KBD_CAP - 8  ; enough for all modifier wire events
        ja      .busy

        mov     r14d, r13d
        mov     r15, [input_kbd_mods]
        test    r15d, INPUT_MOD_LSHIFT or INPUT_MOD_RSHIFT
        jz      .physical_ctrl
        and     r14d, not PANEL_SHIFT
.physical_ctrl:
        test    r15d, INPUT_MOD_CTRL
        jz      .physical_alt
        and     r14d, not PANEL_CTRL
.physical_alt:
        test    r15d, INPUT_MOD_ALT
        jz      .makes
        and     r14d, not PANEL_ALT
.makes:
        ; Overlay synthetic modifiers only on this sequence. Physical
        ; keyboard state stays intact, including keys held after release.
        xor     r8d, r8d
        mov     r10d, INPUT_SC_LSHIFT
        test    r14b, PANEL_SHIFT
        jz      .ctrl_down
        or      r15d, INPUT_MOD_LSHIFT
        call    .enqueue
.ctrl_down:
        mov     r10d, INPUT_SC_CTRL
        test    r14b, PANEL_CTRL
        jz      .alt_down
        or      r15d, INPUT_MOD_CTRL
        call    .enqueue
.alt_down:
        mov     r10d, INPUT_SC_ALT
        test    r14b, PANEL_ALT
        jz      .key
        or      r15d, INPUT_MOD_ALT
        call    .enqueue
.key:
        mov     r10d, ebx
        test    r13b,PANEL_CAPS
        jz      .translate
        xor     r15d,INPUT_MOD_CAPS
.translate:
        ; A raw tap still sends modifier transitions and the matching
        ; break. No change to the physical keyboard or receiver mode.
        test    r13b, PANEL_SCAN_ONLY
        jnz     .make
        test    ebx, INPUT_RAW_E0_FLAG
        jnz     .make
        mov     r11d,r15d
        mov     r9d,ebx
        call    input_translate_layout
.make:
        call    .enqueue
        xor     r8d, r8d
        or      r10d, INPUT_SCANCODE_BREAK
        call    .enqueue
        mov     r10d, INPUT_SC_ALT or INPUT_SCANCODE_BREAK
        test    r14b, PANEL_ALT
        jz      .ctrl_up
        and     r15d, not INPUT_MOD_ALT
        call    .enqueue
.ctrl_up:
        mov     r10d, INPUT_SC_CTRL or INPUT_SCANCODE_BREAK
        test    r14b, PANEL_CTRL
        jz      .shift_up
        and     r15d, not INPUT_MOD_CTRL
        call    .enqueue
.shift_up:
        mov     r10d, INPUT_SC_LSHIFT or INPUT_SCANCODE_BREAK
        test    r14b, PANEL_SHIFT
        jz      .ok
        and     r15d, not INPUT_MOD_LSHIFT
        call    .enqueue
        jmp     .ok
.register:
        cmp     qword [rbp + task_console_owner], 0
        jne     .denied
        cmp     byte [rbp + window_withdrawn], 0
        jne     .denied
        mov     rax, [app_input_panel]
        cmp     rax, rbp
        je      .ok
        test    rax, rax
        jnz     .busy
        mov     [app_input_panel], rbp
        mov     dword [rbp + window_left], APP_BLIT_DST_X
        mov     eax,[desktop_work_bottom]
        sub     eax,APP_FB_HEIGHT+APP_WINDOW_TITLE_H
        mov     [rbp+window_top],eax
        call    app_window_unfocus
.ok:
        xor     eax, eax
        jmp     .out
.invalid:
        mov     rax, APP_EINVAL
        jmp     .out
.denied:
        mov     rax, APP_EPERM
        jmp     .out
.no_target:
        mov     rax, APP_ENOTREADY
        jmp     .out
.busy:
        mov     rax, FS_EBUSY
.out:
        app_leave
        ret
.enqueue:
        mov     r11d,r15d
        jmp     input_publish_key.with_modifiers

; RBP is the exiting task.
app_input_release:
        cmp     [input_session_owner],rbp
        jne     .panel
        sub     rsp,40
        call    input_session_cancel
        add     rsp,40
.panel:
        cmp     [app_input_panel], rbp
        jne     .done
        mov     qword [app_input_panel], 0
.done:
        ret
