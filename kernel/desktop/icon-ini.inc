; icon_new/LoadIconsData. Read the same file for shortcuts and [rbmenu].
; No changes are published until the entire native record validates.
ICON_INI_CAP = 640*1024
desktop_icon_original db '/SYS/SETTINGS/ICON.INI',0
desktop_menu_file db '/SETTINGS/ICON.INI',0
desktop_icon_text rb ICON_INI_CAP+1

desktop_icon_read_ini:
        desktop_enter
        cld
        mov     r14d,[fs_active_volume]
        test    r14d,r14d
        js      .bad
        xor     eax,eax
        call    fs_select_volume
        lea     rcx,[desktop_icon_original]
        lea     rdx,[desktop_icon_text]
        mov     r8d,ICON_INI_CAP+1
        call    desktop_read_settings_into
        test    eax,eax
        jns     .loaded
        lea     rcx,[desktop_menu_file]
        lea     rdx,[desktop_icon_text]
        mov     r8d,ICON_INI_CAP+1
        call    desktop_read_settings_into
.loaded:
        mov     r13d,eax
        mov     eax,r14d
        call    fs_select_volume
        lea     eax,[r13-1]
        cmp     eax,ICON_INI_CAP-1
        ja      .bad
        lea     rdi,[desktop_icon_text]
        mov     ecx,r13d
        xor     eax,eax
        repne scasb
        je      .bad
        mov     rax,rdi
        jmp     .out
.bad:
        xor     eax,eax
.out:
        desktop_leave
        ret

; RSI/ECX path span, RDI destination (ICON_TEXT_BYTES). Resolve the
; original application by its path even when the caption has changed.
desktop_icon_program:
        push    rbx
        push    r10
        push    r11
        mov     r10,rdi
        mov     r8,rsi
        lea     r9,[rsi+rcx]
        lea     eax,[rcx-1]
        cmp     eax,ICON_TEXT_BYTES-1
        jae     .bad
        lea     rbx,[desktop_icon_sources]
        lea     r11,[desktop_icons_defaults+ICONS_ITEMS+ICON_PATH]
.alias:
        mov     rdi,rbx
        call    ini_value.matches
        je      .known
.skip:
        inc     rbx
        cmp     byte [rbx-1],0
        jne     .skip
        add     r11,ICON_BYTES
        cmp     r11,desktop_icons_defaults+ICONS_ITEMS+ICON_PATH+ICON_BYTES*CLASSIC_SHORTCUT_COUNT
        jb      .alias
        mov     rsi,r8
        mov     rdi,r10
        cmp     byte [rsi],'/'
        je      .copy
        cmp     ecx,3
        jb      .bare
        cmp     word [rsi+1],':/'
        je      .copy
.bare:
        cmp     ecx,ICON_TEXT_BYTES-15
        ja      .bad
        mov     rdx,'/PROGRAM'
        mov     [rdi],rdx
        mov     word [rdi+8],'S/'
        add     rdi,10
        rep movsb
        mov     edx,[rdi-4]
        or      edx,20202000h
        cmp     edx,'.bin'
        je      .terminate
        mov     dword [rdi],'.BIN'
        add     rdi,4
        jmp     .terminate
.known:
        mov     rdi,r10
        mov     rsi,r11
        mov     ecx,ICON_TEXT_BYTES
        rep movsb
        jmp     .ok
.copy:
        rep movsb
.terminate:
        mov     byte [rdi],0
.ok:
        clc
        jmp     .out
.bad:
        stc
.out:
        pop     r11
        pop     r10
        pop     rbx
        ret

desktop_icons_import:
        desktop_enter
        cld
        call    desktop_icon_read_ini
        test    rax,rax
        jz      .out
        mov     r13,rax
        lea     r12,[desktop_icon_text]
        lea     rdi,[desktop_icons_stage]
        xor     eax,eax
        mov     ecx,ICONS_BYTES/8
        rep stosq
        mov     dword [desktop_icons_stage],ICONS_MAGIC
        lea     rbx,[desktop_icons_stage+ICONS_ITEMS]
        lea     rax,[r12+3]
        cmp     rax,r13
        ja      .line
        cmp     word [r12],0xbbef
        jne     .line
        cmp     byte [r12+2],0xbf
        jne     .line
        add     r12,3
.line:
        cmp     r12,r13
        jae     .finish
        mov     r8,r12
.scan:
        cmp     r12,r13
        jae     .span
        mov     al,[r12]
        cmp     al,10
        je      .span
        cmp     al,13
        je      .span
        inc     r12
        jmp     .scan
.span:
        mov     r9,r12
        cmp     r12,r13
        jae     .trim
        inc     r12
.trim:
        call    ini_value.strip
        sub     r9,r8
        cmp     r9,4
        jne     .line
        cmp     byte [r8],'['
        jne     .line
        cmp     byte [r8+3],']'
        jne     .line
        cmp     dword [desktop_icons_stage+ICONS_COUNT],ICONS_MAX
        jae     .out
        lea     rdx,[.name]
        call    .lookup
        jc      .out
        cmp     ecx,ICON_LABEL_MAX
        ja      .out
        lea     rdi,[rbx+ICON_LABEL]
        rep movsb
        lea     rdx,[.path]
        call    .lookup
        jc      .out
        lea     rdi,[rbx+ICON_PATH]
        call    desktop_icon_program
        jc      .out
        lea     rdx,[.param]
        call    .lookup
        cmp     ecx,ICON_TEXT_BYTES
        jae     .out
        lea     rdi,[rbx+ICON_ARGUMENT]
        rep movsb
        lea     rdx,[.ico]
        call    .number
        jc      .out
        mov     [rbx+ICON_IMAGE],eax
        lea     rdx,[.x]
        call    .coordinate
        jc      .out
        mov     [rbx+ICON_X],eax
        mov     [rbx+ICON_DX],dl
        lea     rdx,[.y]
        call    .coordinate
        jc      .out
        mov     [rbx+ICON_Y],eax
        mov     [rbx+ICON_DY],dl
        cmp     word [rbx+ICON_DX],0
        je      .next
        mov     word [rbx+ICON_OFFSET_TAG],'PX'
.next:
        add     rbx,ICON_BYTES
        inc     dword [desktop_icons_stage+ICONS_COUNT]
        jmp     .line
.finish:
        cmp     dword [desktop_icons_stage+ICONS_COUNT],0
        je      .out
        call    desktop_icons_validate
        test    eax,eax
        jnz     .out
        call    desktop_icons_publish
.out:
        desktop_leave
        ret
.lookup:
        mov     rdi,r12
        mov     rcx,r13
        sub     rcx,r12
        xor     esi,esi
        jmp     ini_value
.coordinate:
        call    .number
        jc      .bad
        ; Original negative coordinates count from the last usable pixel.
        cdq
        add     eax,edx
        mov     r8d,eax
        xor     eax,edx
        sub     eax,edx
        add     eax,CLASSIC_CELL/2
        xor     edx,edx
        mov     ecx,CLASSIC_CELL
        div     ecx
        test    r8d,r8d
        jns     .offset
        neg     eax
.offset:
        imul    edx,eax,-CLASSIC_CELL
        add     edx,r8d
        clc
        ret
.number:
        call    .lookup
        jc      .bad
        xor     r8d,r8d
        test    ecx,ecx
        jz      .bad
        cmp     byte [rsi],'-'
        jne     .digits
        inc     rsi
        dec     ecx
        dec     r8d
.digits:
        lea     eax,[rcx-1]
        cmp     eax,4
        ja      .bad
        xor     eax,eax
.digit:
        movzx   edx,byte [rsi]
        inc     rsi
        sub     edx,'0'
        cmp     edx,9
        ja      .bad
        imul    eax,10
        add     eax,edx
        loop    .digit
        xor     eax,r8d
        sub     eax,r8d
        clc
        ret
.bad:
        stc
        ret
.name db 'name',0
.path db 'path',0
.param db 'param',0
.ico db 'ico',0
.x db 'x',0
.y db 'y',0
