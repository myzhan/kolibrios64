; Boot always starts with a complete layout. A missing, malformed or
; wrong-sized settings file cannot leave the desktop partially populated.
assert ICONS_BYTES mod 8 = 0
include 'icon-ini.inc'
desktop_icons_restore:
        desktop_enter
        cld
        mov     dword [desktop_icons_custom],0
        lea     rsi,[desktop_icons_defaults]
        lea     rdi,[desktop_icons]
        mov     ecx,ICONS_BYTES/8
        rep movsq
        call    desktop_icons_restore_file
        cmp     qword [desktop_icons_revision],0
        jne     .done
        call    desktop_icons_import
.done:
        desktop_leave
        ret

desktop_icons_reset:
        cmp     rbx,2
        jne     .invalid
        lea     rsi,[desktop_icons_defaults]
        lea     rdi,[desktop_icons_stage]
        mov     ecx,ICONS_BYTES/8
        rep movsq
        xor     eax,eax
        ret
.invalid:
        mov     eax,APP_EINVAL
        ret

desktop_icons_validate:
        desktop_enter
        cld
        lea     rsi,[desktop_icons_stage]
        cmp     dword [rsi],ICONS_MAGIC
        jne     .invalid
        mov     ebp,[rsi+ICONS_COUNT]
        cmp     ebp,ICONS_MAX
        ja      .invalid
        add     rsi,ICONS_ITEMS
        test    ebp,ebp
        jz      .ok
.next:
        mov     eax,[rsi+ICON_X]
        add     eax,128
        cmp     eax,255
        ja      .invalid
        mov     eax,[rsi+ICON_Y]
        add     eax,128
        cmp     eax,255
        ja      .invalid
        cmp     dword [rsi+ICON_IMAGE],ICON_COUNT
        jae     .invalid
        cmp     dword [rsi+ICON_RESERVED],0
        je      .grid
        cmp     word [rsi+ICON_OFFSET_TAG],'PX'
        jne     .invalid
        movsx   eax,byte [rsi+ICON_DX]
        add     eax,34
        cmp     eax,68
        ja      .invalid
        movsx   eax,byte [rsi+ICON_DY]
        add     eax,34
        cmp     eax,68
        ja      .invalid
.grid:
        mov     rax,[rsi+ICON_X]
        lea     rdi,[desktop_icons_stage+ICONS_ITEMS]
.position:
        cmp     rdi,rsi
        je      .label
        cmp     [rdi+ICON_X],rax
        je      .invalid
        add     rdi,ICON_BYTES
        jmp     .position
.label:
        xor     ecx,ecx
.char:
        movzx   eax,byte [rsi+rcx+ICON_LABEL]
        test    eax,eax
        jz      .end_label
        sub     eax,32
        cmp     eax,94
        ja      .invalid
        inc     ecx
        cmp     ecx,ICON_LABEL_MAX
        jbe     .char
        jmp     .invalid
.end_label:
        test    ecx,ecx
        jz      .invalid
        lea     rdi,[rsi+ICON_ARGUMENT]
        mov     ecx,ICON_TEXT_BYTES
        repne scasb
        jne     .invalid
        ; Resolve only absolute native paths. A drive may be absent at
        ; boot, so validate the syntax without opening or mounting it.
        lea     rdi,[rsi+ICON_PATH]
        lea     r12,[rdi+ICON_TEXT_BYTES]
        cmp     byte [rdi],'/'
        je      .slash
        movzx   eax,byte [rdi]
        sub     eax,'0'
        cmp     eax,FS_MAX_VOLUMES
        jae     .invalid
        cmp     word [rdi+1],':/'
        jne     .invalid
        add     rdi,2
.slash:
        inc     rdi
        mov     r13,rdi
.path:
        cmp     rdi,r12
        jae     .invalid
        mov     al,[rdi]
        test    al,al
        jz      .component
        cmp     al,'/'
        je      .component
        cmp     al,32
        jb      .invalid
        cmp     al,127
        je      .invalid
        cmp     al,92
        je      .invalid
        cmp     al,':'
        je      .invalid
        inc     rdi
        jmp     .path
.component:
        mov     rdx,rdi
        sub     rdx,r13
        jz      .invalid
        cmp     edx,2
        ja      .checked
        cmp     byte [r13],'.'
        jne     .checked
        cmp     edx,1
        je      .invalid
        cmp     byte [r13+1],'.'
        je      .invalid
.checked:
        ; FAT32 limits each UTF-8 component separately, not the entire path.
        mov     rcx,r13
        call    fs_lfn_prepare
        test    eax,eax
        jnz     .invalid
        cmp     byte [rdi],0
        jne     .slash
        add     rsi,ICON_BYTES
        dec     ebp
        jnz     .next
.ok:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        desktop_leave
        ret

desktop_icons_publish:
        inc     qword [desktop_icons_revision]
        call    desktop_icon_cancel
        lea     rsi,[desktop_icons_stage]
        lea     rdi,[desktop_icons]
        mov     ecx,ICONS_BYTES/8
        rep movsq
        lea     rsi,[desktop_icons_defaults]
        lea     rdi,[desktop_icons]
        mov     ecx,ICONS_BYTES/8
        xor     eax,eax
        repe cmpsq
        setne   al
        mov     [desktop_icons_custom],eax
        mov     qword [classic_unavailable],0
        mov     qword [classic_last_shortcut],0
        mov     byte [app_window_dirty],1
        ret

desktop_icons_path db '/SETTINGS/ICONS64.CFG',0
desktop_action_copy icons_expand, ICONS_LEGACY_MAGIC, ICONS_MAGIC, 128, ICON_TEXT_BYTES, ICON_PATH, ICONS_MAX, ICONS_ITEMS
desktop_action_copy icons_pack, ICONS_MAGIC, ICONS_LEGACY_MAGIC, ICON_TEXT_BYTES, 128, ICON_PATH, ICONS_MAX, ICONS_ITEMS
desktop_settings_io desktop_icons_restore_file, desktop_icons_system, desktop_icons_path, desktop_icons, desktop_icons_stage, ICONS_BYTES, desktop_icons_validate, desktop_icons_publish, desktop_icons_reset, ICONS_WIDE_SNAPSHOT, ICONS_LEGACY_BYTES, icons_expand, icons_pack

; Serialize the revision check with the existing desktop transaction on
; the BSP. Preserve the legacy selectors and their register contract.
desktop_icons_request:
        desktop_enter
        mov     r15,[r12+CPU_FRAME_RSI]
        cmp     r15,ICONS_RELOAD_INI
        je      .reload
        cmp     r15,ICONS_WIDE_SNAPSHOT
        jb      .legacy
        je      .invoke
        cmp     r15,ICONS_WIDE_RESET_CHECKED
        ja      .invoke
        cmp     r15,ICONS_WIDE_SAVE_CHECKED
        je      .check
        mov     qword [r12+CPU_FRAME_RSI],2
        jmp     .check
.legacy:
        cmp     r15,ICONS_SNAPSHOT
        jb      .invoke
        cmp     r15,ICONS_RESET_CHECKED
        ja      .invoke
        cmp     r15,ICONS_SNAPSHOT
        je      .map
.check:
        mov     rax,[r12+CPU_FRAME_R10]
        cmp     rax,[desktop_icons_revision]
        jne     .conflict
        cmp     r15,ICONS_WIDE_SNAPSHOT
        jae     .invoke
.map:
        sub     qword [r12+CPU_FRAME_RSI],ICONS_SNAPSHOT
.invoke:
        call    desktop_icons_system
        mov     rbx,[r12+CPU_FRAME_RSI]
        cmp     rbx,ICONS_WIDE_SNAPSHOT
        jne     .restore
        xor     ebx,ebx
.restore:
        mov     [r12+CPU_FRAME_RSI],r15
        test    rax,rax
        jnz     .out
        cmp     r15,ICONS_SNAPSHOT
        jb      .notify
        mov     rdx,[desktop_icons_revision]
        mov     [r12+CPU_FRAME_R8],rdx
.notify:
        test    rbx,rbx
        jz      .out
.changed:
        call    app_background_changed
        xor     eax,eax
        jmp     .out
.reload:
        mov     rbx,[desktop_icons_revision]
        call    desktop_icons_import
        cmp     rbx,[desktop_icons_revision]
        jne     .changed
        mov     rax,APP_EINVAL
        jmp     .out
.conflict:
        mov     [r12+CPU_FRAME_RSI],r15
        mov     rax,FS_EBUSY
.out:
        desktop_leave
        ret

; Original icon_new Fix the icons. Keep the independent preference separate
; from the KIC1 layout, including when the manager restores its defaults.
desktop_fixed_validate:
        xor     eax,eax
        cmp     byte [desktop_fixed_stage],1
        jbe     @f
        mov     eax,APP_EINVAL
@@:
        ret
desktop_fixed_publish:
        mov     al,[desktop_fixed_stage]
        mov     [desktop_icons_fixed],al
        jmp     desktop_icon_cancel
desktop_fixed_path db '/SETTINGS/ICONLOCK.CFG',0
desktop_settings_io desktop_fixed_restore, desktop_fixed_system, desktop_fixed_path, desktop_icons_fixed, desktop_fixed_stage, 1, desktop_fixed_validate, desktop_fixed_publish
