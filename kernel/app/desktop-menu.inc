; The desktop and taskbar share a single modal popup. Real TIDs are positive.
DESKTOP_MENU_TID = -1

; Non-pointer command IDs. Other rows carry a native program path.
POP_REDRAW = 1
POP_FIXED = 2
POP_ADD = 3
POP_OPEN = 4
POP_PROPERTIES = 5
POP_REMOVE = 6
POP_CANCEL = 7
POP_CONFIRM = 8
POP_ALIGN = 9

desktop_commands:
        dq .background,.pic4
        dq .desktop,.deskcfg
        dq .icons,.icon
        dq .devices,.setup
        dq .debug,app_board_path
        dq .tasks,app_cpu_path
        dq .theme,.skincfg
        dq .panel,app_syspanel_path
.actions:
        dq .redraw,POP_REDRAW
        dq .align,POP_ALIGN
        dq .lock,POP_FIXED
        dq .add,POP_ADD
DESKTOP_ACTIONS = ($-desktop_commands.actions)/16
DESKTOP_COMMANDS = ($-desktop_commands)/16
.redraw db 'Redraw',0
.align db 'Snap to grid',0
.lock db 'Fix the icons',0
.unlock db 'Unfix the icons',0
.add db 'Add shortcut',0
.background db 'Background',0
.desktop db 'Desktop',0
.icons db 'Icon manager',0
.devices db 'Device setup',0
.debug db 'Debug board',0
.tasks db 'Processes',0
.theme db 'Theme settings',0
.panel db 'System panel',0
.pic4 db '/PROGRAMS/PIC4.BIN',0
.deskcfg db '/PROGRAMS/DESKCFG.BIN',0
.icon db '/PROGRAMS/ICON.BIN',0
.setup db '/PROGRAMS/SETUP.BIN',0
.skincfg db '/PROGRAMS/SKINCFG.BIN',0

icon_commands:
        dq .open,POP_OPEN
        dq .properties,POP_PROPERTIES
        dq desktop_commands.icons,desktop_commands.icon
        dq desktop_commands.redraw,POP_REDRAW
        dq desktop_commands.lock,POP_FIXED
        dq .remove,POP_REMOVE
        dq desktop_commands.align,POP_ALIGN
ICON_COMMANDS = ($-icon_commands)/16
.open db 'Open',0
.properties db 'Properties',0
.remove db 'Remove shortcut',0

confirm_commands:
        dq .cancel,POP_CANCEL
        dq .remove,POP_CONFIRM
CONFIRM_COMMANDS = ($-confirm_commands)/16
.cancel db 'Cancel',0
.remove db 'Remove shortcut',0

; Use the same row count for painting, navigation, clipping and clicks.
app_desktop_menu_bind:
        mov     [app_popup_rows],rbx
        mov     [app_popup_count],eax
        imul    eax,TASK_MENU_ROW_H
        add     eax,TASK_MENU_CLOSE_Y+1
        mov     [app_popup_height],eax
        mov     dword [app_popup_selection],0
        mov     dword [app_popup_point],-1
        or      byte [app_window_dirty],APP_OVERLAY
        ret

app_desktop_menu_open:
        app_enter
        mov     ecx,r12d
        mov     edx,r13d
        call    desktop_dock_contains
        jc      .out
        mov     ecx,r12d
        mov     edx,r13d
        call    desktop_icon_at_point
        mov     [app_popup_icon],rax
        mov     rcx,[desktop_icons_revision]
        mov     [app_popup_revision],rcx
        mov     dword [app_popup_width],TASK_MENU_W
        test    rax,rax
        jnz     .icon
        call    app_desktop_menu_config
        test    eax,eax
        js      .out                   ; external RB accepted this click
        lea     rbx,[desktop_custom_rows]
        test    eax,eax
        jnz     .bind
        lea     rbx,[desktop_commands]
        mov     eax,DESKTOP_COMMANDS
        jmp     .bind
.icon:
        lea     rbx,[icon_commands]
        mov     eax,ICON_COMMANDS
.bind:
        call    app_desktop_menu_bind
        mov     eax,[video_logical_width]
        sub     eax,[app_popup_width]
        jc      .out
        cmp     eax,r12d
        cmova   eax,r12d
        mov     [app_task_menu_x],eax
        mov     eax,[desktop_work_bottom]
        sub     eax,[app_popup_height]
        jc      .out
        cmp     eax,[desktop_work_top]
        jb      .out
        cmp     eax,r13d
        cmova   eax,r13d
        cmp     eax,[desktop_work_top]
        cmovb   eax,[desktop_work_top]
        mov     [app_task_menu_y],eax
        mov     qword [app_task_menu_tid],DESKTOP_MENU_TID
        mov     qword [classic_last_shortcut],0
        mov     qword [app_window_drag_owner],0
        call    app_window_suspend_input
        or      byte [app_window_dirty],APP_OVERLAY
.out:
        app_leave
        ret

; Selection is one-based. Ignore a stationary pointer during key navigation.
app_desktop_menu_pump:
        mov     rax,[app_popup_revision]
        cmp     rax,[desktop_icons_revision]
        jne     app_task_menu_dismiss
        mov     ecx,[input_mouse_x]
        mov     edx,[input_mouse_y]
        mov     eax,edx
        shl     eax,16
        or      eax,ecx
        cmp     eax,[app_popup_point]
        je      .key
        mov     [app_popup_point],eax
        sub     ecx,[app_task_menu_x]
        xor     eax,eax
        cmp     ecx,[app_popup_width]
        jae     .hover
        sub     edx,[app_task_menu_y]
        sub     edx,TASK_MENU_CLOSE_Y
        imul    r8d,[app_popup_count],TASK_MENU_ROW_H
        cmp     edx,r8d
        jae     .hover
        mov     eax,edx
        xor     edx,edx
        mov     ecx,TASK_MENU_ROW_H
        div     ecx
        inc     eax
.hover:
        cmp     eax,[app_popup_selection]
        je      .key
.select:
        mov     [app_popup_selection],eax
        or      byte [app_window_dirty],APP_OVERLAY
.key:
        mov     rax,[input_kbd_head]
        cmp     rax,[input_kbd_used]
        jae     .out
        inc     qword [input_kbd_head]
        input_kbd_slot
        mov     edx,[input_kbd_buf+rax+8]
        cmp     edx,1
        je      app_task_menu_dismiss
        mov     eax,[app_popup_selection]
        cmp     edx,INPUT_RAW_E0_FLAG or 0x48
        je      .up
        cmp     edx,INPUT_RAW_E0_FLAG or 0x50
        je      .down
        cmp     edx,0x1c
        jne     .key
        dec     eax
        js      .key
        jmp     app_desktop_menu_launch
.up:
        dec     eax
        jg      .select
        mov     eax,[app_popup_count]
        jmp     .select
.down:
        inc     eax
        cmp     eax,[app_popup_count]
        jbe     .select
        mov     eax,1
        jmp     .select
.out:
        ret

app_desktop_menu_click:
        sub     eax,TASK_MENU_CLOSE_Y
        imul    edx,[app_popup_count],TASK_MENU_ROW_H
        cmp     eax,edx
        jae     app_task_menu_dismiss
        xor     edx,edx
        mov     ecx,TASK_MENU_ROW_H
        div     ecx
app_desktop_menu_launch:
        app_enter
        mov     rcx,[app_popup_revision]
        cmp     rcx,[desktop_icons_revision]
        jne     .dismiss
        cmp     eax,[app_popup_count]
        jae     .dismiss
        shl     eax,4
        mov     rbx,[app_popup_rows]
        add     rbx,rax
        mov     rsi,[rbx+8]
        cmp     rsi,POP_REMOVE
        je      .prompt
        call    app_task_menu_dismiss
        mov     r12,[app_popup_icon]
        cmp     rsi,POP_REDRAW
        je      .redraw
        cmp     rsi,POP_ALIGN
        je      .align
        cmp     rsi,POP_FIXED
        je      .lock
        cmp     rsi,POP_ADD
        je      .add
        cmp     rsi,POP_OPEN
        je      .open
        cmp     rsi,POP_PROPERTIES
        je      .properties
        cmp     rsi,POP_CANCEL
        je      .out
        cmp     rsi,POP_CONFIRM
        je      .remove
        mov     rcx,rsi
        xor     edx,edx
.start:
        xor     r8d,r8d
        xor     r9d,r9d
        xor     r10d,r10d
        call    app_task_start_path
        test    eax,eax
        jns     .out
.error:
        mov     rax,[rbx]
        mov     [classic_unavailable],rax
        jmp     .out
.open:
        call    desktop_icon_launch
        jmp     .out
.redraw:
        call    app_background_changed
        jmp     .out
.align:
        ; Import already stored the nearest grid cell for each offset.
        ; Commit once, leaving the visible positions intact on I/O failure.
        cld
        lea     rsi,[desktop_icons]
        lea     rdi,[desktop_icons_stage]
        mov     ecx,ICONS_BYTES/8
        rep movsq
        mov     ecx,[desktop_icons_stage+ICONS_COUNT]
        lea     rdi,[desktop_icons_stage+ICONS_ITEMS]
        xor     eax,eax
        test    ecx,ecx
        jz      .out
.snap:
        or      eax,[rdi+ICON_RESERVED]
        mov     dword [rdi+ICON_RESERVED],0
        add     rdi,ICON_BYTES
        loop    .snap
        test    eax,eax
        jz      .out
        call    desktop_icons_system.commit
        test    eax,eax
        jnz     .error
        jmp     .redraw
.lock:
        mov     al,[desktop_icons_fixed]
        xor     al,1
        mov     [desktop_fixed_stage],al
        call    desktop_fixed_system.commit
        test    eax,eax
        jnz     .error
        jmp     .out
.add:
        lea     rdx,[.add_arg]
        jmp     .manager
.properties:
        ; @NN:<16 hex digits> binds the index to this layout revision.
        ; The manager checks again when it gets scheduled.
        lea     rdi,[app_popup_argument]
        mov     byte [rdi],'@'
        lea     rdx,[desktop_icons+ICONS_ITEMS]
        mov     rax,r12
        sub     rax,rdx
        xor     edx,edx
        mov     ecx,ICON_BYTES
        div     ecx
        mov     cl,10
        div     cl
        add     ax,'00'
        mov     [rdi+1],ax
        mov     byte [rdi+3],':'
        add     rdi,4
        mov     rdx,[app_popup_revision]
        mov     ecx,16
        lea     r8,[.hex]
.digit:
        rol     rdx,4
        mov     eax,edx
        and     eax,15
        mov     al,[r8+rax]
        stosb
        loop    .digit
        mov     byte [rdi],0
        lea     rdx,[app_popup_argument]
.manager:
        lea     rcx,[desktop_commands.icon]
        jmp     .start
.prompt:
        lea     rbx,[confirm_commands]
        mov     eax,CONFIRM_COMMANDS
        call    app_desktop_menu_bind
        ; The click which opened this prompt lies below its shorter
        ; frame. Keep Cancel selected until the pointer actually moves.
        mov     eax,[input_mouse_y]
        shl     eax,16
        or      eax,[input_mouse_x]
        mov     [app_popup_point],eax
        mov     dword [app_popup_selection],1
        jmp     .out
.remove:
        ; Remove only the shortcut record. The executable is never opened.
        cld
        lea     rsi,[desktop_icons]
        lea     rdi,[desktop_icons_stage]
        sub     r12,rsi
        mov     ecx,ICONS_BYTES/8
        rep movsq
        dec     dword [desktop_icons_stage+ICONS_COUNT]
        lea     rsi,[desktop_icons_stage+r12+ICON_BYTES]
        mov     rcx,rdi
        sub     rcx,rsi
        lea     rdi,[rsi-ICON_BYTES]
        rep movsb
        xor     eax,eax
        mov     ecx,ICON_BYTES/8
        rep stosq
        call    desktop_icons_system.commit
        test    eax,eax
        jnz     .error
        jmp     .redraw
.dismiss:
        call    app_task_menu_dismiss
.out:
        app_leave
        ret
.add_arg db '@add',0
.hex db '0123456789ABCDEF'

include 'desktop-menu-ini.inc'
