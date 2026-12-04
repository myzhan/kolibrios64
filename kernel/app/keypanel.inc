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
        cmp     r13, PANEL_SHIFT or PANEL_CTRL or PANEL_ALT or PANEL_CAPS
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
        xor     r8d, r8d
        mov     r10d, INPUT_SC_LSHIFT
        test    r14b, PANEL_SHIFT
        jz      .ctrl_down
        call    .enqueue
.ctrl_down:
        mov     r10d, INPUT_SC_CTRL
        test    r14b, PANEL_CTRL
        jz      .alt_down
        call    .enqueue
.alt_down:
        mov     r10d, INPUT_SC_ALT
        test    r14b, PANEL_ALT
        jz      .key
        call    .enqueue
.key:
        mov     r10d, ebx
        test    ebx, INPUT_RAW_E0_FLAG
        jnz     .make
        lea     rcx, [input_keymap_shift]
        test    r13b, PANEL_SHIFT
        jnz     .translate
        test    r15b, INPUT_MOD_LSHIFT or INPUT_MOD_RSHIFT
        jnz     .translate
        lea     rcx, [input_keymap]
.translate:
        movzx   r8d, byte [rcx + rbx]
        mov     eax, r8d
        or      eax, 0x20
        sub     eax, 'a'
        cmp     eax, 25
        ja      .make
        test    r15b, INPUT_MOD_CAPS
        jz      .caps
        xor     r13d, PANEL_CAPS
.caps:
        test    r13b, PANEL_CAPS
        jz      .make
        xor     r8b, 0x20
.make:
        call    .enqueue
        xor     r8d, r8d
        or      r10d, INPUT_SCANCODE_BREAK
        call    .enqueue
        mov     r10d, INPUT_SC_ALT or INPUT_SCANCODE_BREAK
        test    r14b, PANEL_ALT
        jz      .ctrl_up
        call    .enqueue
.ctrl_up:
        mov     r10d, INPUT_SC_CTRL or INPUT_SCANCODE_BREAK
        test    r14b, PANEL_CTRL
        jz      .shift_up
        call    .enqueue
.shift_up:
        mov     r10d, INPUT_SC_LSHIFT or INPUT_SCANCODE_BREAK
        test    r14b, PANEL_SHIFT
        jz      .ok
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
        mov     dword [rbp + window_top], CLASSIC_BAR_Y - APP_FB_HEIGHT - APP_WINDOW_TITLE_H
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
        mov     rax, [input_kbd_used]
        input_kbd_slot
        lea     rdx, [input_kbd_buf]
        mov     [rdx + rax], r8
        mov     [rdx + rax + 8], r10
        inc     qword [input_kbd_used]
        ret

; RBP is the exiting task.
app_input_release:
        cmp     [app_input_panel], rbp
        jne     .done
        mov     qword [app_input_panel], 0
.done:
        ret
