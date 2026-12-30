; SETUP, @SS and pointer configuration share one bounded read at boot.
; Probe again on explicit reload so an original installed later takes effect.
; Only ENOENT permits a fallback. Empty or unreadable originals never do.
; The caller preserves the active volume and the nonvolatile registers.
desktop_read_system_ini:
        sub     rsp,40
        lea     rcx,[desktop_original_ini]
        xor     edx,edx
        call    fs_open
        cmp     eax,FS_ENOENT
        jne     .opened
        lea     rcx,[desktop_saver_ini]
        xor     edx,edx
        call    fs_open
.opened:
        test    eax,eax
        jnz     .done
        mov     ebx,edx
        mov     ecx,edx
        lea     rdx,[desktop_saver_text]
        mov     r8d,DESKTOP_SYSTEM_INI_CAP+1
        call    fs_read
        mov     r13d,edx
        mov     ebp,eax
        mov     ecx,ebx
        call    fs_close
        mov     eax,ebp
        test    eax,eax
        jnz     .done
        cmp     r13d,DESKTOP_SYSTEM_INI_CAP
        jbe     .done
        mov     eax,FS_EINVAL
.done:
        add     rsp,40
        ret

desktop_setup_restore:
        desktop_enter
        mov     r14d,[fs_active_volume]
        call    desktop_read_system_ini
        test    eax,eax
        jnz     .restore_volume
        mov     edx,POINTER_DOUBLE_CLICK+1
        cmp     byte [desktop_saver_ready],0
        jne     .mouse
        ; Parse the untouched file before the skin lookup adds a terminator.
        call    desktop_saver_parse
        mov     ecx,r13d
        call    i2chid_settings
        mov     edx,POINTER_SETTING_COUNT
.mouse:
        mov     ecx,r13d
        call    desktop_mouse_configure
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[setup_section]
        lea     rdx,[setup_language_key]
        call    ini_value
        jc      .speaker
        cmp     ecx,2
        jne     .speaker
        mov     ax,[rsi]
        or      ax,0x2020
        lea     rdx,[setup_language_codes]
        xor     ecx,ecx
.find:
        cmp     ax,[rdx+rcx*2]
        je      .matched
        inc     ecx
        cmp     ecx,SETUP_LANGUAGE_COUNT
        jb      .find
        jmp     .speaker
.matched:
        mov     [desktop_language],cl
.speaker:
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[setup_section]
        lea     rdx,[setup_speaker_key]
        call    ini_value
        call    .flag_value
        test    eax,eax
        js      .font_height
        mov     ecx,eax
        call    pc_speaker_mute
.font_height:
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[setup_section]
        lea     rdx,[setup_height_key]
        call    ini_value
        jc      .font_smooth
        lea     eax,[rcx-1]
        cmp     eax,1
        ja      .font_smooth
        xor     edx,edx
.digit:
        lodsb
        sub     al,'0'
        cmp     al,9
        ja      .font_smooth
        imul    edx,10
        movzx   eax,al
        add     edx,eax
        loop    .digit
        cmp     edx,SETUP_FONT_MIN
        jb      .font_smooth
        cmp     edx,SETUP_FONT_MAX
        ja      .font_smooth
        mov     [desktop_font_height],dl
.font_smooth:
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[setup_section]
        lea     rdx,[setup_smooth_key]
        call    ini_value
        jc      .low_level
        cmp     ecx,3
        jne     .smooth_flag
        mov     ax,[rsi]
        or      ax,0x2020
        cmp     ax,'sb'
        jne     .smooth_flag
        mov     al,[rsi+2]
        or      al,0x20
        cmp     al,'p'
        jne     .low_level
        mov     byte [desktop_font_smoothing],2
        jmp     .low_level
.smooth_flag:
        clc
        call    .flag_value
        test    eax,eax
        js      .low_level
        mov     [desktop_font_smoothing],al
.low_level:
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[setup_low_level_section]
        lea     rdx,[setup_lba_key]
        call    ini_value
        call    .flag_value
        test    eax,eax
        js      .pci
        mov     [desktop_lba_flag],al
.pci:
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[setup_low_level_section]
        lea     rdx,[setup_pci_key]
        call    ini_value
        call    .flag_value
        test    eax,eax
        js      .style
        mov     [desktop_pci_access],al
.style:
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[setup_style]
        lea     rdx,[setup_gradient_key]
        call    ini_value
        jc      .skin
        cmp     ecx,1
        jne     .skin
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,1
        ja      .skin
        cmp     eax,[app_button_style]
        je      .skin
        mov     [app_button_style],eax
        inc     dword [app_redraw_generation]
.skin:
        ; ESkin reads [style] skin before opening desktop applications.
        ; A missing or incomplete file leaves the installed skin untouched.
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        lea     rsi,[setup_style]
        lea     rdx,[setup_skin_key]
        call    ini_value
        jc      .restore_volume
        lea     eax,[rcx-1]
        cmp     eax,254
        ja      .restore_volume
        cmp     byte [rsi],'/'
        jne     .restore_volume
        mov     byte [rsi+rcx],0       ; last lookup in this private INI copy
        mov     rcx,rsi
        call    app_skin_load
        test    eax,eax
        jnz     .restore_volume
        inc     dword [app_redraw_generation]
.restore_volume:
        test    r14d,r14d
        js      .done
        mov     eax,r14d
        call    fs_select_volume
.done:
        desktop_leave
        ret

; Consume the carry flag and span returned by ini_value.
.flag_value:
        jc      .invalid_flag
        cmp     ecx,2
        jne     .flag_off
        mov     ax,[rsi]
        or      ax,0x2020
        cmp     ax,'on'
        jne     .invalid_flag
        mov     eax,1
        ret
.flag_off:
        cmp     ecx,3
        jne     .invalid_flag
        movzx   eax,word [rsi]
        movzx   edx,byte [rsi+2]
        shl     edx,16
        or      eax,edx
        or      eax,0x202020
        cmp     eax,'off'
        jne     .invalid_flag
        xor     eax,eax
        ret
.invalid_flag:
        mov     eax,-1
        ret

setup_gradient_key db 'buttons_gradient',0
setup_style db 'style',0
setup_skin_key db 'skin',0
setup_section db 'system',0
setup_language_key db 'language',0
setup_speaker_key db 'speaker mute',0
setup_height_key db 'font height',0
setup_smooth_key db 'font smoothing',0
setup_low_level_section db 'low-level',0
setup_lba_key db 'LBA',0
setup_pci_key db 'PCI',0
include '../../user/common/setup-languages.inc'
