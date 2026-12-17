; The original 0x110 modifier rule accepts one Ctrl and one Alt, with
; neither Shift. It matches the low Set 1 code of arrows and keypad keys.
; EAX = generic chord, CF and R11B = queued command on a match.
desktop_hotkey_volume_chord:
        ; Explicit application hotkeys have already had first refusal.
        mov     r11d,HOTKEY_MEDIA_BASE + PCM_VOLUME_UP
        cmp     eax,0x130
        je      .match
        mov     r11d,HOTKEY_MEDIA_BASE + PCM_VOLUME_DOWN
        cmp     eax,0x12e
        je      .match
        mov     r11d,HOTKEY_MEDIA_BASE + PCM_VOLUME_TOGGLE
        cmp     eax,0x120
        je      .match
        mov     edx, eax
        and     edx, HOTKEY_GROUP_MASK
        cmp     edx, HOTKEY_CTRL or HOTKEY_ALT
        jne     .none
        popcnt  edx, dword [desktop_hotkey_mods]
        cmp     edx, 2
        jne     .none
        mov     edx, eax
        and     edx, 0x7f
        mov     r11d, HOTKEY_VOLUME_BASE + PCM_VOLUME_UP
        cmp     edx, 0x4d
        je      .match
        mov     r11d, HOTKEY_VOLUME_BASE + PCM_VOLUME_DOWN
        cmp     edx, 0x4b
        je      .match
        mov     r11d, HOTKEY_VOLUME_BASE + PCM_VOLUME_TOGGLE
        cmp     edx, 0x50
        je      .match
.none:
        clc
        ret
.match:
        stc
        ret

; Apply the command in the desktop loop even if every process slot is
; occupied. If a volume window is live, wake it and raise the same task.
desktop_volume_hotkey:
        desktop_enter
        cld
        ; Dedicated media keys can share a packet with ordinary keys.
        ; Display the level without flushing the focused app's input queue.
        xor     r13d,r13d
        lea     ecx,[rax-HOTKEY_VOLUME_BASE]
        cmp     eax,HOTKEY_MEDIA_BASE
        jb      .apply
        lea     ecx,[rax-HOTKEY_MEDIA_BASE]
        mov     r13d,APP_START_NOACTIVATE
.apply:
        mov     r12, [pcm_volume_sequence]
        call    pcm_volume_control
        cmp     r12, [pcm_volume_sequence]
        jne     .find
        inc     qword [pcm_volume_sequence] ; refresh the popup at the end stops
.find:
        mov     qword [desktop_menu_flag], 0
        mov     byte [app_window_dirty], 1
        lea     rbp, [app_task_slots]
        mov     ebx, APP_PROCESS_LIMIT
.task:
        cmp     byte [rbp + task_status], APP_TASK_LIVE
        jne     .next
        cmp     byte [rbp + window_close], 0
        jne     .next
        cmp     qword [rbp + task_console_owner], 0
        jne     .next
        lea     rsi, [rbp + task_path]
        cmp     word [rsi], '0:'
        jne     .path
        add     rsi, 2
.path:
        lea     rdi, [desktop_volume_path]
.char:
        lodsb
        cmp     al, 'a'
        jb      .compare
        cmp     al, 'z'
        ja      .compare
        sub     al, 32
.compare:
        scasb
        jne     .next
        test    al, al
        jnz     .char
        test    r13d,r13d
        jz      .activate
        call    app_window_stack_front
        jmp     .out
.activate:
        call    app_window_raise
        jmp     .out
.next:
        add     rbp, APP_TASK_SIZE
        dec     ebx
        jnz     .task
        lea     rcx, [desktop_volume_path]
        xor     edx, edx
        xor     r8d, r8d
        xor     r9d, r9d
        mov     r10d, r13d
        call    app_task_start_path
.out:
        desktop_leave
        ret

desktop_volume_path db '/PROGRAMS/VOLUME.BIN', 0
