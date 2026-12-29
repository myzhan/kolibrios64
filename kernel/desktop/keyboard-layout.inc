; EAX is a validated stock index. Raw scan codes are independent of it.
desktop_keyboard_select:
        cmp     [desktop_keyboard_layout],eax
        je      .done
        mov     [desktop_keyboard_layout],eax
        mov     dword [input_keymap_overrides],0
        or      byte [app_window_dirty],APP_BAR
.done:
        ret

desktop_keyboard_cycle:
        mov     edx,[desktop_keyboard_layout]
        xor     ecx,ecx
.find:
        cmp     [desktop_keyboard_cycle_keys+rcx],dl
        je      .found
        inc     ecx
        cmp     ecx,3
        jb      .find
        mov     ecx,2
.found:
        mov     edx,3
.next:
        inc     ecx
        cmp     ecx,3
        jb      .try
        xor     ecx,ecx
.try:
        movzx   eax,byte [desktop_keyboard_cycle_keys+rcx]
        cmp     eax,KEYBOARD_LAYOUT_COUNT
        jb      desktop_keyboard_select
        dec     edx
        jnz     .next
        ret

; Original taskbar Alt+digit order, as in LANG.INI.
desktop_keyboard_alt_layout:
        mov     edx,eax
        and     edx,HOTKEY_RAW_MASK
        sub     edx,2
        cmp     edx,10
        jae     .miss
        movzx   edx,byte [desktop_keyboard_alt_keys+rdx]
        cmp     edx,KEYBOARD_LAYOUT_COUNT
        jae     .miss
        mov     eax,edx
        call    desktop_keyboard_select
        stc
        ret
.miss:
        clc
        ret

; Load the original taskbar settings from the boot volume. The saver
; uses this scratch buffer later in the same initialization sequence.
desktop_keyboard_restore:
        desktop_enter
        mov     r14d,[fs_active_volume]
        lea     rcx,[desktop_keyboard_map_path]
        mov     r8d,KEYBOARD_STOCK_BYTES+1
        call    desktop_read_settings
        cmp     eax,KEYBOARD_STOCK_BYTES
        jne     .ini
        cld
        lea     rsi,[desktop_saver_text]
        lea     rdi,[input_stock_keymaps]
        mov     ecx,KEYBOARD_STOCK_BYTES/8
        repe    cmpsq
        je      .ini
        lea     rsi,[desktop_saver_text]
        lea     rdi,[input_custom_stock_keymaps]
        mov     ecx,KEYBOARD_STOCK_BYTES/8
        rep     movsq
        lea     rax,[input_custom_stock_keymaps]
        mov     [input_stock_keymaps_active],rax
        mov     byte [input_custom_stock_loaded],1
.ini:
        lea     rcx,[desktop_keyboard_ini_path]
        mov     r8d,4097
        call    desktop_read_settings
        test    eax,eax
        jle     .done
        cmp     eax,4096
        ja      .done
        mov     r13d,eax
        lea     rbx,[desktop_keyboard_ini_entries]
.setting:
        lea     rdi,[desktop_saver_text]
        mov     ecx,r13d
        mov     rsi,[rbx]
        mov     rdx,[rbx+8]
        call    ini_value
        jc      .next_setting
        cmp     ecx,1
        jne     .next_setting
        movzx   eax,byte [rsi]
        sub     eax,'0'
        cmp     eax,KEYBOARD_LAYOUT_COUNT
        ja      .next_setting
        dec     eax
        mov     rdx,[rbx+16]
        test    rdx,rdx
        jz      .start
        mov     [rdx],al
        jmp     .next_setting
.start:
        test    eax,eax
        js      .next_setting
        mov     [desktop_taskbar+TASKBAR_KEYBOARD],eax
        call    desktop_keyboard_select
.next_setting:
        add     rbx,24
        cmp     rbx,desktop_keyboard_ini_end
        jb      .setting
.done:
        test    r14d,r14d
        js      .out
        mov     eax,r14d
        call    fs_select_volume
.out:
        desktop_leave
        ret

; RCX path, R8D capacity; return byte count or -1.
desktop_read_settings:
        lea     rdx,[desktop_saver_text]
desktop_read_settings_into:
        push    rdx
        sub     rsp,48
        mov     [rsp+32],r8d
        xor     edx,edx
        call    fs_open
        test    eax,eax
        jnz     .read_error
        mov     ebp,edx
        mov     ecx,edx
        mov     rdx,[rsp+48]
        mov     r8d,[rsp+32]
        call    fs_read
        test    eax,eax
        mov     ebx,-1
        cmovz   ebx,edx
        mov     ecx,ebp
        call    fs_close
        mov     eax,ebx
        add     rsp,56
        ret
.read_error:
        mov     eax,-1
        add     rsp,56
        ret

desktop_keyboard_map_path db '/SETTINGS/KEYMAP.KEY',0
desktop_keyboard_ini_path db '/SETTINGS/LANG.INI',0
keyboard_section_start db 'start',0
keyboard_section_cycle db 'comkey',0
keyboard_section_alt db 'altkey',0
keyboard_key_start db 'startlng',0
keyboard_cycle_1 db 'ccomkey1',0
keyboard_cycle_2 db 'ccomkey2',0
keyboard_cycle_3 db 'ccomkey3',0
keyboard_alt_1 db 'altkey1',0
keyboard_alt_2 db 'altkey2',0
keyboard_alt_3 db 'altkey3',0
keyboard_alt_4 db 'altkey4',0
keyboard_alt_5 db 'altkey5',0
keyboard_alt_6 db 'altkey6',0
keyboard_alt_7 db 'altkey7',0
keyboard_alt_8 db 'altkey8',0
keyboard_alt_9 db 'altkey9',0
keyboard_alt_0 db 'altkey0',0
desktop_keyboard_ini_entries:
        dq keyboard_section_start,keyboard_key_start,0
        dq keyboard_section_cycle,keyboard_cycle_1,desktop_keyboard_cycle_keys
        dq keyboard_section_cycle,keyboard_cycle_2,desktop_keyboard_cycle_keys+1
        dq keyboard_section_cycle,keyboard_cycle_3,desktop_keyboard_cycle_keys+2
        dq keyboard_section_alt,keyboard_alt_1,desktop_keyboard_alt_keys
        dq keyboard_section_alt,keyboard_alt_2,desktop_keyboard_alt_keys+1
        dq keyboard_section_alt,keyboard_alt_3,desktop_keyboard_alt_keys+2
        dq keyboard_section_alt,keyboard_alt_4,desktop_keyboard_alt_keys+3
        dq keyboard_section_alt,keyboard_alt_5,desktop_keyboard_alt_keys+4
        dq keyboard_section_alt,keyboard_alt_6,desktop_keyboard_alt_keys+5
        dq keyboard_section_alt,keyboard_alt_7,desktop_keyboard_alt_keys+6
        dq keyboard_section_alt,keyboard_alt_8,desktop_keyboard_alt_keys+7
        dq keyboard_section_alt,keyboard_alt_9,desktop_keyboard_alt_keys+8
        dq keyboard_section_alt,keyboard_alt_0,desktop_keyboard_alt_keys+9
desktop_keyboard_ini_end:

desktop_keyboard_labels db 'En',0,'Fi',0,'De',0,'Ru',0,'Fr',0,'Et',0,'Ua',0,'It',0,'Be',0
desktop_keyboard_caps db 'EN',0,'FI',0,'DE',0,'RU',0,'FR',0,'ET',0,'UA',0,'IT',0,'BE',0
