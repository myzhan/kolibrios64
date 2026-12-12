HOTKEY_RUN = HOTKEY_CLASSIC_BASE
HOTKEY_END = HOTKEY_RUN+1
HOTKEY_EASYSHOT = HOTKEY_END+1
HOTKEY_MOUSEMUL = HOTKEY_EASYSHOT+1
HOTKEY_HIDE_ALL = HOTKEY_MOUSEMUL+1
HOTKEY_CLOSE_WINDOW = HOTKEY_HIDE_ALL+1
HOTKEY_SWITCH_FORWARD = HOTKEY_CLOSE_WINDOW+1
HOTKEY_SWITCH_REVERSE = HOTKEY_SWITCH_FORWARD+1
HOTKEY_GOP_VIEWPORT = HOTKEY_SWITCH_REVERSE+1

; A lone Super toggles the menu on release. A chord suppresses that gesture.
desktop_super_key:
        sub     eax,0x15b
        test    r10b,INPUT_SCANCODE_BREAK
        jnz     .up
        cmp     byte [desktop_super_down],0
        jne     .hold
        cmp     dword [desktop_hotkey_mods],0
        setne   [desktop_super_used]
.hold:
        bts     dword [desktop_super_down],eax
        stc
        ret
.up:
        btr     dword [desktop_super_down],eax
        jnc     .consumed
        cmp     byte [desktop_super_down],0
        jne     .consumed
        cmp     byte [desktop_super_used],0
        jne     .consumed
        cmp     qword [app_fullscreen_owner],0
        jne     .consumed
        mov     byte [desktop_menu_key_pending],1
.consumed:
        stc
        ret

; EAX is a generic chord after the custom MyKey table has been consulted.
; Preserve EAX and RCX. Return a queued action in R11D when CF is set.
desktop_classic_hotkey:
        lea     rdx,[desktop_classic_chords]
        mov     r11d,HOTKEY_RUN
        cmp     byte [desktop_super_down],0
        je      .ordinary
        cmp     eax,0x13
        je      .match
        cmp     eax,0x20
        jne     .none
        mov     r11d,HOTKEY_HIDE_ALL
        jmp     .match
.ordinary:
        inc     r11d
.find:
        cmp     eax,[rdx]
        je      .match
        add     rdx,4
        inc     r11d
        cmp     r11d,HOTKEY_GOP_VIEWPORT
        jbe     .find
.none:
        clc
        ret
.match:
        cmp     r11d,HOTKEY_GOP_VIEWPORT
        jne     .switch
        cmp     byte [video_gpu_online],0
        jne     .none
        mov     edx,[video_gop_width]
        test    edx,edx
        jz      .none
        cmp     edx,VIDEO_SCANOUT_COLUMNS
        ja      .none
        jmp     .ordinary_match
.switch:
        cmp     r11d,HOTKEY_SWITCH_FORWARD
        jb      .ordinary_match
        or      byte [desktop_switch_release_pending],1
.ordinary_match:
        stc
        ret

desktop_classic_chords:
        dd HOTKEY_CTRL or HOTKEY_ALT or 0x58
        dd HOTKEY_CTRL or 0x137
        dd HOTKEY_ALT or HOTKEY_SHIFT or 0x45
        dd -1                           ; Super+D is handled above
        dd HOTKEY_ALT or 0x3e
        dd HOTKEY_ALT or 0x0f
        dd HOTKEY_ALT or HOTKEY_SHIFT or 0x0f
        dd HOTKEY_CTRL or HOTKEY_ALT or 0x43 ; F9, UEFI GOP scaling

desktop_classic_hotkey_pump:
        sub     eax,HOTKEY_RUN
        cmp     eax,HOTKEY_GOP_VIEWPORT-HOTKEY_RUN
        ja      .done
        jmp     qword [desktop_classic_actions+rax*8]
.done:
        ret

desktop_classic_actions:
        dq desktop_classic_run,desktop_classic_end,desktop_classic_easyshot
        dq desktop_classic_mousemul,desktop_classic_hide,desktop_classic_close
        dq desktop_switch_forward,desktop_switch_reverse
        dq video_gop_cycle_viewport

desktop_classic_run:
        mov     ecx,1+(app_catalog_run-app_catalog)/APP_CATALOG_ENTRY_BYTES
        jmp     desktop_classic_catalog
desktop_classic_end:
        mov     ecx,1+(app_catalog_end-app_catalog)/APP_CATALOG_ENTRY_BYTES
desktop_classic_catalog:
        mov     qword [desktop_menu_flag],0
        mov     byte [app_window_dirty],1
        jmp     app_task_start
desktop_classic_easyshot:
        lea     rcx,[app_easyshot_path]
        lea     rdx,[desktop_classic_shot_arg]
        jmp     desktop_classic_launch
desktop_classic_mousemul:
        cmp     qword [input_numpad_owner],0
        jne     desktop_classic_hotkey_pump.done
        lea     rcx,[desktop_classic_mousemul_path]
        xor     edx,edx
desktop_classic_launch:
        mov     qword [desktop_menu_flag],0
        mov     byte [app_window_dirty],1
        xor     r8d,r8d
        xor     r9d,r9d
        xor     r10d,r10d
        jmp     app_task_start_path

desktop_classic_shot_arg db 'DIRECT',0
desktop_classic_mousemul_path db '/PROGRAMS/MOUSEMUL.BIN',0

desktop_classic_hide:
        cmp     qword [app_fullscreen_owner],0
        jne     desktop_classic_hotkey_pump.done
        mov     qword [desktop_menu_flag],0
        jmp     app_window_toggle_desktop

desktop_classic_close:
        desktop_enter
        mov     rbp,[app_window_front]
        test    rbp,rbp
        jz      .done
        call    app_window_request_close
.done:
        desktop_leave
        ret

desktop_switch_forward:
        mov     r9d,1
        jmp     desktop_switch_step
desktop_switch_reverse:
        mov     r9d,-1
desktop_switch_step:
        cmp     qword [app_fullscreen_owner],0
        jne     .done
        mov     ecx,[desktop_switch_count]
        test    ecx,ecx
        jnz     .select
        mov     rax,[app_window_order]
        mov     rdx,[app_window_front]
        mov     dword [desktop_switch_index],-1
.next:
        test    rax,rax
        jz      .snapshot
        call    app_window_switchable
        jc      .below
        mov     r8,[rax+task_pid]
        mov     [desktop_switch_list+rcx*8],r8
        cmp     rax,rdx
        jne     .found
        mov     [desktop_switch_index],ecx
.found:
        inc     ecx
.below:
        mov     rax,[rax+window_behind]
        jmp     .next
.snapshot:
        test    ecx,ecx
        jz      .done
        mov     [desktop_switch_count],ecx
        mov     qword [desktop_menu_flag],0
.select:
        mov     eax,[desktop_switch_index]
        add     eax,r9d
        test    eax,eax
        js      .last
        cmp     eax,ecx
        jb      .highlight
        xor     eax,eax
        jmp     .highlight
.last:
        lea     eax,[ecx-1]
.highlight:
        mov     [desktop_switch_index],eax
        mov     rdx,[desktop_switch_list+rax*8]
        mov     [desktop_switch_pid],rdx
        mov     byte [app_window_dirty],1
.done:
        ret

desktop_switch_commit:
        xor     ecx,ecx
        xchg    rcx,[desktop_switch_pid]
        test    rcx,rcx
        jz      .done
        mov     dword [desktop_switch_count],0
        mov     byte [app_window_dirty],1
        desktop_enter
        call    app_task_lookup
        test    rax,rax
        jz      .leave
        mov     rbp,rax
        call    app_window_raise
.leave:
        desktop_leave
.done:
        ret
