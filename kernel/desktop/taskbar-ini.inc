; Import stock settings first. The validated native BarsCfg record can then
; override geometry and flags without replacing custom launch paths.
TASKBAR_INI_CAP = 65536

; The keyboard setting comes from LANG.INI or KTB1, never TASKBAR.INI.
; A reload must discard removed paths, colors, widths and button overrides.
macro taskbar_defaults_copy save
        local cursor
        cursor = desktop_bar_defaults
        iterate <first,limit>, desktop_taskbar,desktop_taskbar+TASKBAR_KEYBOARD, desktop_bar_bottom_offset,desktop_bar_w, desktop_bar_palette,desktop_bar_fold_color
                if save
                        lea     rsi,[first]
                        lea     rdi,[cursor]
                else
                        lea     rsi,[cursor]
                        lea     rdi,[first]
                end if
                mov     ecx,(limit-first)/4
                rep     movsd
                cursor = cursor + (limit-first)
        end iterate
        assert cursor = desktop_taskbar_text
end macro

desktop_taskbar_ini_restore:
        push    rsi
        push    rdi
        cld
        taskbar_defaults_copy 1
        pop     rdi
        pop     rsi
        sub     rsp,40
        call    desktop_taskbar_ini_reload
        add     rsp,40
        test    eax,eax
        jz      desktop_taskbar_layout
        ; A user may install MENU.DAT without installing TASKBAR.INI.
        jmp     desktop_taskbar_find_menu

desktop_taskbar_ini_reload:
        desktop_enter
        cld
        mov     r14d,[fs_active_volume]
        mov     r15d,APP_EINVAL
        lea     rcx,[taskbar_original_path]
        lea     rdx,[desktop_taskbar_text]
        mov     r8d,TASKBAR_INI_CAP+1
        call    desktop_read_settings_into
        test    eax,eax
        jns     .loaded
        lea     rcx,[taskbar_ini_path]
        lea     rdx,[desktop_taskbar_text]
        mov     r8d,TASKBAR_INI_CAP+1
        call    desktop_read_settings_into
.loaded:
        test    eax,eax
        jle     .done
        cmp     eax,TASKBAR_INI_CAP
        ja      .done
        mov     r13d,eax
        taskbar_defaults_copy 0
        lea     rbx,[taskbar_app_paths]
.clear_path:
        mov     rdi,[rbx+8]
        mov     byte [rdi],0
        add     rbx,24
        cmp     rbx,taskbar_app_paths_end
        jb      .clear_path
        lea     rdx,[taskbar_clean_key]
        call    .boolean
        jc      .apps
        mov     [desktop_bar_show_desktop],eax
.apps:
        lea     rdx,[taskbar_buttons_key]
        call    .boolean
        jc      .flags
        mov     [desktop_bar_show_apps],eax
.flags:
        lea     rbx,[taskbar_ini_flags]
.flag:
        mov     rdx,[rbx]
        call    .boolean
        jc      .next
        ; Original Attachment is zero for the top and one for the bottom.
        cmp     dword [rbx+8],TASKBAR_TOP
        jne     .publish_flag
        xor     eax,1
.publish_flag:
        neg     eax
        and     eax,[rbx+8]
        mov     edx,[rbx+8]
        not     edx
        and     [desktop_taskbar+TASKBAR_FLAGS],edx
        or      [desktop_taskbar+TASKBAR_FLAGS],eax
.next:
        add     rbx,12
        cmp     rbx,taskbar_ini_flags_end
        jb      .flag
        lea     rbx,[taskbar_ini_sizes]
.size:
        lea     rsi,[taskbar_variables_section]
        mov     rdx,[rbx]
        call    .lookup
        jc      .advance
        lea     eax,[rcx-1]
        cmp     eax,4
        ja      .advance
        xor     edx,edx
.digit:
        movzx   eax,byte [rsi]
        inc     rsi
        sub     eax,'0'
        cmp     eax,9
        ja      .advance
        imul    edx,10
        add     edx,eax
        loop    .digit
        movzx   eax,word [rbx+9]
        cmp     edx,eax
        jb      .advance
        movzx   eax,word [rbx+11]
        cmp     edx,eax
        ja      .advance
        movzx   eax,byte [rbx+8]
        lea     rcx,[desktop_taskbar]
        mov     [rcx+rax],edx
.advance:
        add     rbx,13
        cmp     rbx,taskbar_ini_sizes_end
        jb      .size
        lea     rbx,[taskbar_color_keys]
        lea     rbp,[desktop_bar_palette]
.color:
        lea     rsi,[taskbar_colors_section]
        mov     rdx,[rbx]
        call    .lookup
        jc      .next_color
        call    desktop_taskbar_rgb
        jc      .next_color
        mov     [rbp],eax
.next_color:
        add     rbx,8
        add     rbp,4
        cmp     rbx,taskbar_color_keys_end
        jb      .color
        lea     rbx,[taskbar_app_paths]
.program:
        mov     rdx,[rbx]
        call    .path
        add     rbx,24
        cmp     rbx,taskbar_app_paths_end
        jb      .program
        call    desktop_taskbar_find_menu
        xor     r15d,r15d
.done:
        test    r14d,r14d
        js      .out
        mov     eax,r14d
        call    fs_select_volume
.out:
        movsxd  rax,r15d
        desktop_leave
        ret
.boolean:
        lea     rsi,[taskbar_flags_section]
        call    .lookup
        jc      .invalid
        cmp     ecx,1
        jne     .invalid
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,1
        ja      .invalid
        clc
        ret
.invalid:
        stc
        ret
.path:
        lea     rsi,[taskbar_apps_section]
        call    .lookup
        jc      .skip
        lea     eax,[rcx-2]
        cmp     eax,FS_PATH_MAX-3
        ja      .skip
        cmp     byte [rsi],'/'
        jne     .skip
        ; Never match or launch a truncated prefix of a binary INI value.
        mov     rdi,rsi
        mov     edx,ecx
        xor     eax,eax
        repne scasb
        je      .skip
        mov     ecx,edx
        ; Stock paths select the existing native action, including the
        ; built-in menu. A stock /sys alias need not exist on this disk.
        mov     rdi,[rbx+16]
        test    rdi,rdi
        jz      .copy
        mov     r8,rsi
        lea     r9,[rsi+rcx]
        call    ini_value.matches
        je      .skip
        cmp     qword [rbx],taskbar_shot_key
        jne     .custom
        lea     rdi,[taskbar_shot_alt]
        call    ini_value.matches
        je      .skip
.custom:
        mov     rsi,r8
.copy:
        mov     rdi,[rbx+8]
        rep     movsb
        mov     byte [rdi],0
.skip:
        ret
.lookup:
        lea     rdi,[desktop_taskbar_text]
        mov     ecx,r13d
        jmp     ini_value

; Select the configurable launcher at boot or INI reload, off the input
; path. Keep explicit overrides and the built-in menu on minimal volumes.
desktop_taskbar_find_menu:
        mov     byte [desktop_menu_original],0
        cmp     byte [desktop_menu_program],0
        jne     .done
        desktop_enter
        sub     rsp,FS_STAT_SIZE
        mov     ebx,[fs_active_volume]
        lea     rcx,[taskbar_original_menu]
        lea     rdx,[rsp+32]
        call    fs_stat
        test    eax,eax
        jnz     .restore
        test    byte [rsp+40],FS_ATTR_DIRECTORY
        jnz     .restore
        lea     rcx,[taskbar_menu_default]
        lea     rdx,[rsp+32]
        call    fs_stat
        test    eax,eax
        jnz     .restore
        test    byte [rsp+40],FS_ATTR_DIRECTORY
        jnz     .restore
        lea     rsi,[taskbar_menu_default]
        lea     rdi,[desktop_menu_program]
        mov     ecx,taskbar_menu_default_end-taskbar_menu_default
        cld
        rep     movsb
        mov     byte [desktop_menu_original],1
.restore:
        test    ebx,ebx
        js      .out
        mov     eax,ebx
        call    fs_select_volume
.out:
        add     rsp,FS_STAT_SIZE
        desktop_leave
.done:
        ret

; Trimmed RSI/ECX byte span. Exactly three comma-separated decimal
; components. An invalid entry never replaces even part of the default.
desktop_taskbar_rgb:
        xor     r8d,r8d
        mov     r9d,3
.component:
        xor     edx,edx
        xor     r10d,r10d
.next:
        test    ecx,ecx
        jz      .finish
        lodsb
        dec     ecx
        cmp     al,' '
        je      .space
        cmp     al,9
        je      .space
        cmp     al,','
        je      .comma
        sub     al,'0'
        cmp     al,9
        ja      .invalid
        cmp     r10d,3
        jae     .invalid
        inc     r10d
        imul    edx,10
        movzx   eax,al
        add     edx,eax
        cmp     edx,255
        jbe     .next
.invalid:
        stc
        ret
.space:
        test    r10d,r10d
        jz      .next
        mov     r10d,4
        jmp     .next
.comma:
        test    r10d,r10d
        jz      .invalid
        dec     r9d
        jz      .invalid
        or      r8d,edx
        shl     r8d,8
        jmp     .component
.finish:
        test    r10d,r10d
        jz      .invalid
        cmp     r9d,1
        jne     .invalid
        lea     eax,[r8+rdx]
        clc
        ret

taskbar_original_path db '/SYS/SETTINGS/TASKBAR.INI',0
taskbar_ini_path db '/SETTINGS/TASKBAR.INI',0
taskbar_flags_section db 'Flags',0
taskbar_variables_section db 'Variables',0
taskbar_apps_section db 'ApplicationsPaths',0
taskbar_clock_key db 'Clock',0
taskbar_cpu_key db 'CpuUsage',0
taskbar_run_key db 'Run',0
taskbar_end_key db 'End',0
taskbar_menu_path_key db 'Menu',0
taskbar_shot_key db 'PrnScr',0
taskbar_mouse_key db 'MouseEmul',0
taskbar_run_default db '/sys/RUN',0
taskbar_end_default db '/sys/END',0
taskbar_original_menu db '/SYS/SETTINGS/MENU.DAT',0
taskbar_menu_default db '/SYS/@MENU',0
taskbar_menu_default_end:
taskbar_shot_default db '/sys/SCRSHOOT',0
taskbar_shot_alt db '/sys/easyshot',0
taskbar_mouse_default db '/sys/MOUSEMUL',0
align 8
taskbar_app_paths:
        dq taskbar_clock_key,desktop_clock_program,0
        dq taskbar_cpu_key,desktop_monitor_program,0
        dq taskbar_run_key,desktop_run_program,taskbar_run_default
        dq taskbar_end_key,desktop_end_program,taskbar_end_default
        dq taskbar_menu_path_key,desktop_menu_program,taskbar_menu_default
        dq taskbar_shot_key,desktop_shot_program,taskbar_shot_default
        dq taskbar_mouse_key,desktop_mouse_program,taskbar_mouse_default
taskbar_app_paths_end:
taskbar_menu_key db 'MenuButton',0
taskbar_language_key db 'ChangeLang',0
taskbar_left_key db 'MinLeftButton',0
taskbar_right_key db 'MinRightButton',0
taskbar_upper_key db 'SoftenUp',0
taskbar_lower_key db 'SoftenDown',0
taskbar_height_key db 'PanelHeight',0
taskbar_soft_key db 'SoftenHeight',0
taskbar_offset_key db 'ButtonTopOffset',0
taskbar_bottom_key db 'ButtonBottOffset',0
taskbar_attachment_key db 'Attachment',0
taskbar_buttons_key db 'RunApplButtons',0
align 8
taskbar_colors_section db 'Colors',0
taskbar_clean_key db 'ClnDesktButton',0
taskbar_width_key db 'PanelWidth',0
taskbar_idle_key db 'CpuUsageBckgr',0
taskbar_page_key db 'PageList',0
taskbar_text_key db 'Text',0
taskbar_switch_key db 'AltTab',0
align 8
taskbar_color_keys:
        dq taskbar_menu_key, taskbar_clean_key, taskbar_clock_key
        dq taskbar_cpu_key, taskbar_idle_key, taskbar_language_key
        dq taskbar_page_key, taskbar_text_key, taskbar_switch_key
taskbar_color_keys_end:
assert (taskbar_color_keys_end-taskbar_color_keys)/8 = (desktop_bar_switch_color-desktop_bar_palette)/4+1
taskbar_ini_flags:
        dq taskbar_attachment_key
        dd TASKBAR_TOP
        dq taskbar_menu_key
        dd TASKBAR_MENU
        dq taskbar_clock_key
        dd TASKBAR_CLOCK
        dq taskbar_cpu_key
        dd TASKBAR_CPU
        dq taskbar_language_key
        dd TASKBAR_LANGUAGE
        dq taskbar_left_key
        dd TASKBAR_MIN_LEFT
        dq taskbar_right_key
        dd TASKBAR_MIN_RIGHT
        dq taskbar_upper_key
        dd TASKBAR_SOFT_TOP
        dq taskbar_lower_key
        dd TASKBAR_SOFT_BOTTOM
taskbar_ini_flags_end:
taskbar_ini_sizes:
        dq taskbar_height_key
        db TASKBAR_HEIGHT
        dw TASKBAR_MIN_HEIGHT,TASKBAR_MAX_HEIGHT
        dq taskbar_soft_key
        db TASKBAR_SOFTEN
        dw 0,16
        dq taskbar_offset_key
        db TASKBAR_OFFSET
        dw 0,TASKBAR_MAX_HEIGHT-1
        dq taskbar_bottom_key
        db desktop_bar_bottom_offset-desktop_taskbar
        dw 2,10
        dq taskbar_width_key
        db desktop_bar_width_request-desktop_taskbar
        dw 201,65535
taskbar_ini_sizes_end:
