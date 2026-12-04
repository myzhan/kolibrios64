; Native desktop implementation of the @SS idle monitor. Timeout is in
; minutes, and every completed input event starts a new idle interval.
desktop_saver_configure:
        desktop_enter
        mov     qword [desktop_saver_interval], 15*60*EVENT_TICKS_PER_SECOND
        mov     byte [desktop_saver_program], 0
        lea     rcx, [desktop_saver_ini]
        xor     edx, edx
        call    fs_open
        test    eax, eax
        jnz     .done
        mov     ebp, edx
        mov     ecx, edx
        lea     rdx, [desktop_saver_text]
        mov     r8d, 4096
        call    fs_read
        mov     ebx, eax
        mov     r14d, edx
        mov     ecx, ebp
        call    fs_close
        test    ebx, ebx
        jnz     .done
        mov     ecx,r14d
        call    desktop_mouse_configure
        lea     rsi, [desktop_saver_text]
        mov     byte [rsi + r14], 0
        xor     ebp, ebp                ; inside [screensaver]
.line:
        mov     al, [rsi]
        test    al, al
        jz      .done
        inc     rsi
        cmp     al, ' '
        jbe     .line
        lea     rbx, [rsi - 1]          ; first nonblank character
.scan:
        lodsb
        test    al, al
        jz      .end_line
        cmp     al, 10
        je      .end_line
        cmp     al, 13
        jne     .scan
.end_line:
        lea     rdi, [rsi - 1]
        test    al, al
        jnz     .trim
        dec     rsi                     ; next pass sees end of input
.trim:
        cmp     rdi, rbx
        je      .line
        cmp     byte [rdi - 1], ' '
        ja      .terminate
        dec     rdi
        jmp     .trim
.terminate:
        mov     byte [rdi], 0
        cmp     byte [rbx], '['
        jne     .setting
        lea     rdx, [desktop_saver_section]
        mov     rcx, rbx
        call    desktop_saver_match
        mov     ebp, 0
        jne     .line
        cmp     byte [rcx], 0
        sete    bpl
        jmp     .line
.setting:
        test    ebp, ebp
        jz      .line
        mov     rcx, rbx
        lea     rdx, [desktop_saver_key_time]
        call    desktop_saver_match
        jne     .program
        xor     eax, eax
.digit:
        movzx   edx, byte [rcx]
        test    dl, dl
        jz      .set_time
        sub     edx, '0'
        cmp     edx, 9
        ja      .line
        imul    rax, 10
        add     rax, rdx
        cmp     rax, 0x7fffffff
        ja      .line
        inc     rcx
        jmp     .digit
.set_time:
        imul    rax, 60*EVENT_TICKS_PER_SECOND
        mov     [desktop_saver_interval], rax
        jmp     .line
.program:
        mov     rcx, rbx
        lea     rdx, [desktop_saver_key_prog]
        call    desktop_saver_match
        jne     .line
        sub     rdi, rcx
        cmp     rdi, FS_PATH_MAX
        jae     .line
        mov     r8, rsi
        mov     rsi, rcx
        lea     rcx, [rdi + 1]
        lea     rdi, [desktop_saver_program]
        rep movsb
        mov     rsi, r8
        jmp     .line
.done:
        call    desktop_saver_reset
        desktop_leave
        ret

; Match a lowercase literal at RCX, leaving RCX after its prefix.
; Return ZF on success. Callers matching whole lines also check the end.
desktop_saver_match:
.next:
        movzx   eax, byte [rdx]
        test    eax, eax
        jz      .done
        movzx   r8d, byte [rcx]
        cmp     r8b, 'A'
        jb      .compare
        cmp     r8b, 'Z'
        ja      .compare
        add     r8b, 'a' - 'A'
.compare:
        inc     rcx
        inc     rdx
        cmp     al, r8b
        je      .next
.done:
        ret

desktop_saver_reset:
        mov     rax, [input_activity_sequence]
        mov     [desktop_saver_last], rax
        mov     rax, [irq_tick_count]
        add     rax, [desktop_saver_interval]
        mov     [desktop_saver_deadline], rax
        ret

desktop_saver_pump:
        mov     rcx, [desktop_saver_pid]
        test    rcx, rcx
        jz      .idle
        call    app_task_lookup
        test    rax, rax
        jnz     .out
        mov     qword [desktop_saver_pid], 0
        jmp     desktop_saver_configure
.idle:
        cmp     byte [desktop_saver_program], 0
        je      .out
        cmp     qword [desktop_saver_interval], 0
        je      .out
        mov     rax, [input_activity_sequence]
        cmp     rax, [desktop_saver_last]
        jne     desktop_saver_reset
        mov     rax, [irq_tick_count]
        cmp     rax, [desktop_saver_deadline]
        jb      .out
        cmp     qword [app_fullscreen_owner], 0
        jne     .out
        call    desktop_saver_configure  ; pick up edits before launching
        cmp     qword [desktop_saver_interval], 0
        je      .out
        cmp     byte [desktop_saver_program], 0
        je      .out
        lea     r10, [desktop_saver_aliases]
.alias:
        mov     rdx, [r10]
        test    rdx, rdx
        jz      .native
        lea     rcx, [desktop_saver_program]
        call    desktop_saver_match
        jne     .next
        cmp     byte [rcx], 0
        jne     .next
        mov     rcx, [r10 + 8]
        jmp     .launch
.next:
        add     r10, 16
        jmp     .alias
.native:
        lea     rcx, [desktop_saver_program]
.launch:
        lea     rdx, [desktop_saver_argument]
        xor     r8d, r8d
        xor     r9d, r9d
        xor     r10d, r10d
        call    app_task_start_path
        test    rax, rax
        jle     .out
        mov     [desktop_saver_pid], rax
.out:
        ret

desktop_saver_ini      db '/SETTINGS/SYSTEM.INI', 0
desktop_saver_section  db '[screensaver]', 0
desktop_saver_key_time db 'timeout=', 0
desktop_saver_key_prog db 'program=', 0
desktop_saver_spiral   db '/sys/demos/spiral', 0
desktop_saver_web      db '/sys/demos/web', 0
desktop_saver_crown    db '/sys/3d/crownscr', 0
desktop_saver_argument db '@ss', 0
align 8
desktop_saver_aliases dq desktop_saver_spiral, app_spiral_path
                      dq desktop_saver_web, app_web_path
                      dq desktop_saver_crown, app_crownscr_path
                      dq 0
