; Native desktop implementation of the @SS idle monitor. Timeout is in
; minutes, and every completed input event starts a new idle interval.
desktop_touchpad_reload:
        cmp     byte [i2c_online],0
        je      .absent
        test    dword [i2c_context+2052],2
        jz      .absent
        mov     eax,2
        jmp     desktop_saver_read
.absent:
        mov     rax,APP_ENOENT
        ret
desktop_saver_configure:
        mov     eax,1
        jmp     desktop_saver_read
desktop_saver_reload:
        xor     eax,eax
desktop_saver_read:
        desktop_enter
        mov     r15d,eax
        mov     r14d,[fs_active_volume]
        lea     rcx,[desktop_saver_ini]
        mov     r8d,SETUP_INI_CAP+1
        call    desktop_read_settings
        cmp     eax,SETUP_INI_CAP
        ja      .failed
        mov     r13d,eax
        test    r15d,r15d
        jz      .settings
        mov     ecx,eax
        call    i2chid_settings
        cmp     r15d,2
        jne     .mouse
        xor     ebx,ebx
        jmp     .restore
.mouse:
        mov     ecx,r13d
        call    desktop_mouse_configure
.settings:
        mov     qword [desktop_saver_interval],15*60*EVENT_TICKS_PER_SECOND
        mov     byte [desktop_saver_program],0
        lea     rdx,[desktop_saver_key_time]
        call    .lookup
        jc      .program
        test    ecx,ecx
        jz      .program
        xor     eax,eax
.digit:
        movzx   edx,byte [rsi]
        inc     rsi
        sub     edx,'0'
        cmp     edx,9
        ja      .program
        imul    rax,10
        add     rax,rdx
        cmp     rax,0x7fffffff
        ja      .program
        loop    .digit
        imul    rax,60*EVENT_TICKS_PER_SECOND
        mov     [desktop_saver_interval],rax
.program:
        lea     rdx,[desktop_saver_key_prog]
        call    .lookup
        jc      .reset
        cmp     ecx,FS_PATH_MAX
        jae     .reset
        lea     rdi,[desktop_saver_program]
        rep     movsb
        mov     byte [rdi],0
.reset:
        call    desktop_saver_reset
        xor     ebx,ebx
        jmp     .restore
.failed:
        mov     ebx,-1
.restore:
        test    r14d,r14d
        js      .done
        mov     eax,r14d
        call    fs_select_volume
.done:
        movsxd  rax,ebx
        desktop_leave
        ret
.lookup:
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[desktop_saver_section]
        jmp     ini_value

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
        jmp     desktop_saver_reload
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
        call    desktop_saver_reload  ; pick up edits before launching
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
desktop_saver_section  db 'screensaver', 0
desktop_saver_key_time db 'timeout', 0
desktop_saver_key_prog db 'program', 0
desktop_saver_spiral   db '/sys/demos/spiral', 0
desktop_saver_web      db '/sys/demos/web', 0
desktop_saver_zeroline db '/sys/demos/zeroline', 0
desktop_saver_zeroline_path db '/PROGRAMS/ZEROLINE.BIN', 0
desktop_saver_crown    db '/sys/3d/crownscr', 0
desktop_saver_argument db '@ss', 0
align 8
desktop_saver_aliases dq desktop_saver_spiral, app_spiral_path
                      dq desktop_saver_web, app_web_path
                      dq desktop_saver_zeroline, desktop_saver_zeroline_path
                      dq desktop_saver_crown, app_crownscr_path
                      dq 0
