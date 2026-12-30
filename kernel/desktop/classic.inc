; The runtime desktop uses the stock English KolibriOS layout.
CLASSIC_BAR_Y = 740
CLASSIC_MENU_X = 5
CLASSIC_MENU_W = 199
CLASSIC_MENU_STEP = 200
CLASSIC_MENU_PANELS = 4
CLASSIC_ROW_H = 26
CLASSIC_NAVIGATION = 256
CLASSIC_MENU_ITEM_SIZE = 24
CLASSIC_CELL = 68

desktop_classic_paint:
        desktop_enter
        cmp     byte [desktop_background_active],0
        je      .stock
        mov     rcx,[desktop_background_buffer]
        jmp     .with_shortcuts
.stock:
        ; The stock 4:3 frame embeds a crop. On a 16:9 viewport,
        ; take the complete original wallpaper and draw shortcuts separately.
        call    desktop_wide_wallpaper
        test    eax, eax
        jnz     .wide
        cmp     byte [icon_drop_valid],0
        jne     .adjusted
        cmp     dword [desktop_icons_custom],0
        jne     .adjusted
        lea     rcx, [desktop_wallpaper]
        cmp     dword [video_logical_width],DESKTOP_SCREEN_W
        jne     .adjusted
        cmp     dword [video_logical_height],DESKTOP_SCREEN_H
        jne     .adjusted
        cmp     dword [desktop_work_top],0
        jne     .adjusted
        cmp     dword [desktop_work_bottom],CLASSIC_BAR_Y
        jne     .adjusted
        cmp     dword [desktop_bar_w],DESKTOP_SCREEN_W
        jne     .adjusted
        cmp     dword [desktop_bar_folded],0
        jne     .adjusted
        xor     edx,edx
        xor     r8d,r8d
        mov     r9d,DESKTOP_SCREEN_W
        mov     dword [rsp+32],DESKTOP_SCREEN_H
        call    video_blit_rect
        test    eax,eax
        jnz     .out
        ; Reuse the wallpaper already in the image. Apply exact stock
        ; alpha-composited spans at the actual canvas stride. The taskbar
        ; is drawn separately by desktop_taskbar_draw below.
        lea     rsi,[classic_stock_runs]
        cld
.span:
        lodsd
        test    eax,eax
        jz      .input
        movzx   ecx,ax
        shr     eax,16
        imul    eax,[video_canvas_stride]
        mov     edi,eax
        lodsd
        add     rdi,rax
        add     rdi,[video_canvas_ptr]
        rep movsd
        jmp     .span
.wide:
        lea     rcx,[video_canvas]
        jmp     .with_shortcuts
.adjusted:
        lea     rcx,[desktop_wallpaper]
.with_shortcuts:
        call    desktop_background_fit
        call    desktop_shortcuts_draw
.input:
        call    desktop_taskbar_draw
        call    classic_input_status
        mov     r12, [classic_unavailable]
        test    r12, r12
        jz      .ok
        mov     ecx, 12
        mov     edx,[desktop_work_bottom]
        sub     edx,30
        mov     r8d, 264
        mov     r9d, 24
        mov     dword [rsp+32], 0x36455b
        call    video_fill_rect
        mov     ecx, 20
        mov     edx,[desktop_work_bottom]
        sub     edx,23
        mov     r8d, 0xffffff
        lea     r9, [classic_missing_text]
        call    classic_text
        mov     ecx, 116
        mov     edx,[desktop_work_bottom]
        sub     edx,23
        mov     r8d, 0xffffff
        mov     r9, r12
        call    classic_text
.ok:
        xor     eax, eax
.out:
        desktop_leave
        ret

classic_input_status:
        desktop_enter
        mov     ebx,[video_logical_width]
        shr     ebx,1
        sub     ebx,188
        movzx   eax,byte [input_usb_devices]
        cmp     byte [serial_mouse_state],1
        jne     .other_devices
        or      al,INPUT_DEVICE_POINTER
.other_devices:
        or      al, [i2c_online]
        cmp     eax, INPUT_DEVICE_KEYBOARD or INPUT_DEVICE_POINTER
        je      .usb_status
        lea     r12, [classic_no_input]
        lea     rdx,[classic_usb_pointer_keys]
        test    al,INPUT_DEVICE_KEYBOARD
        cmovnz  r12,rdx
        lea     rdx, [classic_usb_no_keyboard]
        test    al, INPUT_DEVICE_POINTER
        cmovnz  r12,rdx
.draw_status:
        mov     ecx,ebx
        mov     edx,[desktop_work_top]
        add     edx,10
        mov     r8d, 376
        mov     r9d, 20
        mov     dword [rsp+32], 0x36455b
        call    video_fill_rect
        lea     ecx,[rbx+10]
        mov     edx,[desktop_work_top]
        add     edx,15
        mov     r8d, 0xffffff
        mov     r9, r12
        call    classic_text
.usb_status:
        cmp     byte [serial_mouse_state],1
        je      .diag
        cmp     byte [i2c_online],0
        jne     .diag
        test    byte [input_usb_devices], INPUT_DEVICE_POINTER
        jnz     .diag
        ; Useful on physical systems with no COM1: distinguish missing
        ; controller, failed startup, and a running host without a mouse.
        movzx   eax, byte [xhci_host_stage]
        lea     rcx, [classic_usb_status]
        mov     r12, [rcx+rax*8]
        cmp     eax, XHCI_STAGE_READY
        jne     .draw_usb
        cmp     byte [xhci_ports_ppc], 0
        je      .draw_usb
        mov     eax, [xhci_ports]
        cmp     al, [xhci_ports_powered]
        je      .draw_usb
        lea     r12, [classic_usb_power]
.draw_usb:
        mov     ecx,ebx
        mov     edx, [desktop_work_top]
        add     edx, 30
        mov     r8d, 376
        mov     r9d, 14
        mov     dword [rsp+32], 0x36455b
        call    video_fill_rect
        lea     ecx,[rbx+10]
        mov     edx, [desktop_work_top]
        add     edx, 32
        mov     r8d, 0xffffff
        mov     r9, r12
        call    classic_text
.diag:
if defined K64_USB_DIAG
        mov     eax,[video_logical_width]
        sub     eax,XHCI_DIAG_TEXT_W+20
        cmp     ebx,eax
        cmova   ebx,eax
        sub     rsp, 144
        lea     r12,[classic_usb_formatters]
        mov     r13d,[desktop_work_top]
        add     r13d,46
        mov     r14d,4
        cmp     byte [xhci2.xhci_host_stage],XHCI_STAGE_ABSENT
        jne     .dual_diag
        lea     r12,[classic_usb_single]
        cmp     qword [xhci_hub_probe_mask],0
        je      .diag_size
        inc     r14d
        jmp     .diag_size
.dual_diag:
        add     r14d,4
        mov     rax,[xhci_hub_probe_mask]
        or      rax,[xhci2.xhci_hub_probe_mask]
        jz      .diag_size
        add     r14d,2
.diag_size:
        mov     ecx,ebx
        mov     edx,r13d
        mov     r8d,XHCI_DIAG_TEXT_W + 20
        imul    r9d,r14d,14
        mov     dword [rsp+32], 0x36455b
        call    video_fill_rect
.diag_row:
        lea     rcx,[rsp+40]
        call    qword [r12]
        lea     ecx,[rbx+10]
        lea     edx,[r13+2]
        mov     r8d,0xffffff
        lea     r9,[rsp+40]
        call    classic_text
        add     r12,8
        add     r13d,14
        dec     r14d
        jnz     .diag_row
        add     rsp, 144
end if
        desktop_leave
        ret
if defined K64_USB_DIAG
classic_usb_single:
        dq xhci_format_desktop_diag, xhci_format_root_masks, xhci_format_links, xhci_format_input, xhci_format_hubs
classic_usb_formatters:
        dq xhci_format_desktop_diag, xhci_format_root_masks, xhci_format_links
        dq xhci2.xhci_format_desktop_diag, xhci2.xhci_format_root_masks, xhci2.xhci_format_links
        dq xhci_format_input, xhci2.xhci_format_input
        dq xhci_format_hubs, xhci2.xhci_format_hubs
end if
classic_no_input db 'Keyboard and mouse unavailable',0
classic_usb_pointer_keys db 'Mouse unavailable: Alt+arrows move, Alt+Enter clicks', 0
classic_usb_no_keyboard db 'Keyboard unavailable', 0

classic_usb_status dq classic_usb_absent, classic_usb_bar, classic_usb_regs, classic_usb_handoff
                   dq classic_usb_reset, classic_usb_dma, classic_usb_commands, classic_usb_enum, classic_usb_no_mouse
assert $ - classic_usb_status = (XHCI_STAGE_READY + 1) * 8
classic_usb_absent   db 'USB: no PCI xHCI controller found', 0
classic_usb_bar      db 'USB xHCI: could not map PCI BAR0', 0
classic_usb_regs     db 'USB xHCI: invalid controller registers', 0
classic_usb_handoff  db 'USB xHCI: firmware handoff failed', 0
classic_usb_reset    db 'USB xHCI: controller reset failed', 0
classic_usb_dma      db 'USB xHCI: controller or DMA setup failed', 0
classic_usb_commands db 'USB xHCI: command ring failed', 0
classic_usb_enum     db 'USB xHCI: enumeration failed', 0
classic_usb_no_mouse db 'USB xHCI: running, no USB mouse detected', 0
classic_usb_power    db 'USB xHCI: some root ports report power off', 0

; EAX = page id. Return its table and height at the bottom of the screen.
classic_menu_geometry:
        shl     eax, 4
        lea     rdx, [classic_pages]
        mov     r12, [rdx + rax]
        mov     r13d, [rdx + rax + 8]
        mov     eax,r13d
        imul    eax,[classic_menu_row_h]
        mov     r14d,[desktop_work_top]
        test    r14d,r14d
        jnz     .positioned
        mov     r14d,[desktop_work_bottom]
        dec     r14d
        sub     r14d, eax
.positioned:
        ret

desktop_classic_menu_draw:
        desktop_enter
        xor     ebp, ebp
.panel:
        mov     eax, [classic_page]
        cmp     ebp, [classic_depth]
        je      .position
        mov     eax, [classic_parents + rbp * 4]
.position:
        call    classic_menu_geometry
        imul    r15d, ebp, CLASSIC_MENU_STEP
        add     r15d,[classic_menu_left]
        mov     ecx, r15d
        mov     edx, r14d
        mov     r8d, CLASSIC_MENU_W
        mov     r9d,r13d
        imul    r9d,[classic_menu_row_h]
        inc     r9d
        mov     dword [rsp+32], 0xbcb5aa
        call    app_overlay_fill
        inc     r14d
.item:
        lea     ecx, [r15d + 1]
        mov     edx, r14d
        mov     r8d, CLASSIC_MENU_W - 2
        mov     r9d,[classic_menu_row_h]
        sub     r9d,2
        mov     eax, 0xddd7cf
        mov     r10d, 0xf7f1e9
        cmp     r12, [classic_selection + rbp*8]
        cmove   eax, r10d
        mov     [rsp+32], eax
        call    video_fill_rect
        lea     ecx, [r15d + 1]
        lea     edx,[r14-1]
        add     edx,[classic_menu_row_h]
        mov     r8d, CLASSIC_MENU_W - 2
        mov     r9d, 1
        mov     dword [rsp+32], 0xf2efec
        call    video_fill_rect
        lea     ecx, [r15d + 4]
        lea     edx, [r14d + 3]
        mov     r8d, [r12 + 16]
        call    classic_icon
        lea     ecx, [r15d + 30]
        lea     edx, [r14d + 4]
        mov     r8d, 0x101010
        cmp     qword [r12 + 8], 0
        jne     .label_color
        mov     r8d, 0x54524c
.label_color:
        mov     r9, [r12]
        call    video_puts
        cmp     qword [r12 + 8], CLASSIC_NAVIGATION
        jb      .next
        lea     ecx, [r15d + CLASSIC_MENU_W - 15]
        lea     edx, [r14d + 8]
        mov     r8d, 0x101010
        lea     r9, [classic_arrow]
        call    classic_text
.next:
        add     r12, CLASSIC_MENU_ITEM_SIZE
        add     r14d,[classic_menu_row_h]
        dec     r13d
        jnz     .item
        inc     ebp
        cmp     ebp, [classic_depth]
        jbe     .panel
        xor     eax, eax
        desktop_leave
        ret

; ECX x, EDX y, R8D color, R9 ASCII. Six pixel advance, nine rows.
classic_text:
        desktop_enter
        mov     r12d, ecx
        mov     r13d, edx
        mov     r14d, r8d
        mov     r15, r9
.next:
        movzx   eax, byte [r15]
        test    eax, eax
        jz      .out
        imul    eax, 9
        lea     rsi, [classic_font + rax]
        xor     edi, edi
.row:
        movzx   ebp, byte [rsi + rdi]
        xor     ebx, ebx
.pixel:
        test    ebp, 1
        jz      .skip
        lea     ecx, [r12d + ebx]
        lea     edx, [r13d + edi]
        mov     r8d, r14d
        call    video_putpixel
.skip:
        shr     ebp, 1
        inc     ebx
        cmp     ebx, 5
        jb      .pixel
        inc     edi
        cmp     edi, 9
        jb      .row
        inc     r15
        add     r12d, 6
        jmp     .next
.out:
        desktop_leave
        ret

; ECX x, EDX y, R8D index into the stock 18x18 menu icon sheet.
classic_icon:
        desktop_enter
        mov     r12d, ecx
        mov     r13d, edx
        imul    eax, r8d, 18 * 18 * 4
        lea     r15, [classic_menu_icons + rax]
        xor     edi, edi
.row:
        xor     ebx, ebx
.pixel:
        mov     r8d, [r15]
        test    r8d, 0xff000000
        jnz     .skip
        lea     ecx, [r12d + ebx]
        lea     edx, [r13d + edi]
        call    video_putpixel
.skip:
        add     r15, 4
        inc     ebx
        cmp     ebx, 18
        jb      .pixel
        inc     edi
        cmp     edi, 18
        jb      .row
        desktop_leave
        ret

; ECX/EDX = pointer press. Return 1 when the menu or bar consumes it.
desktop_classic_menu_click:
        desktop_enter
        mov     esi, ecx
        mov     edi, edx
        test    ecx, ecx
        js      .unused
        call    desktop_taskbar_contains
        jnc     .item
        cmp     dword [desktop_bar_folded],0
        jne     .expand
        sub     ecx,[desktop_bar_x]      ; controls use panel-relative coordinates
        cmp     ecx,TASKBAR_FOLD_W
        jae     .menu
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_MIN_LEFT
        jz      .panel_empty
        mov     dword [desktop_bar_folded],-1
        jmp     .bar_changed
.expand:
        mov     dword [desktop_bar_folded],0
        jmp     .bar_changed
.menu:
        cmp     ecx,TASKBAR_MENU_RIGHT
        jae     .clean
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_MENU
        jnz     .toggle
        jmp     .panel_empty
.clean:
        cmp     ecx,76
        jae     .pages
        cmp     dword [desktop_bar_show_desktop],0
        jne     .hide
        jmp     .panel_empty
.pages:
        cmp     dword [desktop_bar_show_apps],0
        je      .min_right
        mov     eax,[desktop_bar_slots]
        cmp     eax,[app_button_count]
        jae     .min_right
        lea     edx,[rcx-APP_WINDOW_TASK_X]
        cmp     edx,TASKBAR_PAGE_W
        jae     .next_page
        cmp     dword [desktop_bar_first],0
        je      .close
        sub     [desktop_bar_first],eax
        jmp     .page_changed
.next_page:
        lea     edx,[rcx+APP_WINDOW_TRAY_W+TASKBAR_PAGE_W]
        sub     edx,[desktop_bar_w]
        cmp     edx,TASKBAR_PAGE_W
        jae     .min_right
        add     eax,[desktop_bar_first]
        cmp     eax,[app_button_count]
        jae     .close
        mov     [desktop_bar_first],eax
.page_changed:
        or      byte [app_window_dirty],APP_BAR
        jmp     .close
.min_right:
        add     ecx,DESKTOP_SCREEN_W
        sub     ecx,[desktop_bar_w]
        jb      .panel_empty
        lea     eax,[rcx-933]
        cmp     eax,15
        jae     .clock
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_MIN_RIGHT
        jz      .panel_empty
        mov     dword [desktop_bar_folded],1
        jmp     .bar_changed
.clock:
        lea     eax,[rcx-953]
        cmp     eax,18
        jae     .cpu_meter
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_LANGUAGE
        jnz     .language
.cpu_meter:
        lea     eax,[rcx-973]
        cmp     eax,8
        jae     .calendar_region
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_CPU
        jnz     .cpu_monitor
.calendar_region:
        cmp     ecx, 983
        jb      .panel_empty
        test    dword [desktop_taskbar+TASKBAR_FLAGS],TASKBAR_CLOCK
        jnz     .calendar
.panel_empty:
        cmp     qword [desktop_menu_flag], 0
        je      .unused
        jmp     .close
.item:
        cmp     qword [desktop_menu_flag], 0
        je      .unused
        call    classic_menu_item_at
        jc      .close
        call    app_window_suspend_input
        xor     edi, edi
        call    classic_menu_activate
        jmp     .consumed
.hide:
        call    app_window_toggle_desktop
        jmp     .close
.calendar:
        lea     rcx,[desktop_clock_program]
        cmp     byte [rcx],0
        jne     .tray_program
        mov     qword [desktop_app_launch_requested], 3
        jmp     .close
.language:
        call    desktop_keyboard_cycle
        jmp     .close
.cpu_monitor:
        lea     rcx,[desktop_monitor_program]
        cmp     byte [rcx],0
        jne     .tray_program
        lea     rcx,[taskbar_monitor_path]
.tray_program:
        call    app_window_suspend_input   ; preserves RCX
        xor     edx,edx
        xor     r8d,r8d
        xor     r9d,r9d
        xor     r10d,r10d
        call    app_task_start_path
        mov     qword [desktop_menu_flag],0
        jmp     .consumed
.toggle:
        call    app_window_suspend_input
        call    desktop_classic_toggle_state
        jmp     .consumed
.bar_changed:
        mov     byte [app_window_dirty],1
.close:
        mov     qword [desktop_menu_flag], 0
        call    app_window_suspend_input
.consumed:
        mov     qword [classic_last_shortcut], 0
        or      byte [app_window_dirty],APP_OVERLAY
        mov     eax, 1
        jmp     .out
.unused:
        xor     eax, eax
.out:
        desktop_leave
        ret

desktop_classic_toggle_state:
        cmp     byte [desktop_menu_program],0
        jne     desktop_taskbar_menu_launch
        xor     qword [desktop_menu_flag], 1
        mov     dword [classic_page], 0
        mov     dword [classic_depth], 0
        mov     dword [classic_hover_point], -1
        mov     qword [classic_selection], 0
classic_clear_unavailable:
        cmp     qword [classic_unavailable],0
        je      .done
        mov     byte [app_window_dirty],1
        mov     qword [classic_unavailable],0
.done:
        ret

; ECX/EDX = screen coordinates. Return whether the classic menu covers them.
desktop_classic_menu_contains:
        cmp     qword [desktop_menu_flag], 0
        je      .no
        call    desktop_taskbar_contains
        jc      .no
        desktop_enter
        mov     esi, ecx
        mov     edi, edx
        call    classic_menu_item_at
        setnc   al
        movzx   eax, al
        desktop_leave
        ret
.no:
        xor     eax, eax
        ret

desktop_classic_menu_hover:
        cmp     qword [desktop_menu_flag], 0
        je      .closed
        desktop_enter
        mov     esi, [input_mouse_x]
        mov     edi, [input_mouse_y]
        mov     eax, edi
        shl     eax, 16
        or      eax, esi
        cmp     eax, [classic_hover_point]
        je      .out
        mov     [classic_hover_point], eax
        call    classic_menu_item_at
        jc      .out
        cmp     ebx, [classic_depth]
        jne     .out                    ; parents keep the open branch selected
        cmp     r12, [classic_selection + rbx*8]
        je      .out
        mov     [classic_selection + rbx*8], r12
        or      byte [app_window_dirty],APP_OVERLAY
.out:
        desktop_leave
.closed:
        ret

desktop_classic_menu_keys:
        desktop_enter
.next:
        mov     rax, [input_kbd_head]
        cmp     rax, [input_kbd_used]
        jae     .out
        inc     qword [input_kbd_head]
        input_kbd_slot
        mov     edx, [input_kbd_buf + rax + 8]
        mov     ebx, [classic_depth]
        cmp     edx, INPUT_RAW_E0_FLAG or 0x48
        je      .up
        cmp     edx, INPUT_RAW_E0_FLAG or 0x50
        je      .down
        cmp     edx, INPUT_RAW_E0_FLAG or 0x4d
        je      .enter_child
        cmp     edx, INPUT_RAW_E0_FLAG or 0x4b
        je      .parent_only
        cmp     edx, 1
        je      .back
        cmp     edx, 0x1c
        jne     .next
        xor     edi, edi
        jmp     .activate
.enter_child:
        mov     edi, 1
.activate:
        mov     r12, [classic_selection + rbx*8]
        test    r12, r12
        jz      .next
        mov     ebp, [classic_page]
        call    classic_menu_activate
        cmp     qword [desktop_menu_flag], 0
        jne     .next
        jmp     .closed
.parent_only:
        test    ebx, ebx
        jz      .next
.back:
        test    ebx, ebx
        jz      .close
        dec     ebx
        mov     eax, [classic_parents + rbx*4]
        mov     [classic_depth], ebx
        mov     [classic_page], eax
        jmp     .dirty
.up:
        mov     rdi, -CLASSIC_MENU_ITEM_SIZE
        jmp     .step
.down:
        mov     edi, CLASSIC_MENU_ITEM_SIZE
.step:
        mov     eax, [classic_page]
        call    classic_menu_geometry
        imul    r13d, CLASSIC_MENU_ITEM_SIZE
        lea     rdx, [r12 + r13]
        mov     rcx, [classic_selection + rbx*8]
        add     rcx, rdi
        cmp     rcx, r12
        jb      .wrap
        cmp     rcx, rdx
        jb      .selected
.wrap:
        mov     rcx, r12
        test    edi, edi
        jns     .selected
        lea     rcx, [rdx - CLASSIC_MENU_ITEM_SIZE]
.selected:
        mov     [classic_selection + rbx*8], rcx
.dirty:
        or      byte [app_window_dirty],APP_OVERLAY
        jmp     .next
.close:
        mov     qword [desktop_menu_flag], 0
.closed:
        call    app_window_suspend_input
        or      byte [app_window_dirty],APP_OVERLAY
.out:
        desktop_leave
        ret

; R12 = selected row, EBX/EBP = panel/page. EDI nonzero opens only submenus.
classic_menu_activate:
        mov     eax, [r12 + 8]
        cmp     eax, CLASSIC_NAVIGATION
        jae     .submenu
        test    edi, edi
        jnz     .out
        mov     r9, [r12]
        sub     rsp, 40
        call    classic_launch
        add     rsp, 40
        mov     qword [desktop_menu_flag], 0
        jmp     .changed
.submenu:
        cmp     ebx, CLASSIC_MENU_PANELS - 1
        jae     .out
        mov     [classic_selection + rbx*8], r12
        mov     qword [classic_selection + rbx*8 + 8], 0
        mov     [classic_parents + rbx*4], ebp
        lea     ecx, [rbx + 1]
        mov     [classic_depth], ecx
        sub     eax, CLASSIC_NAVIGATION
        mov     [classic_page], eax
.changed:
        mov     qword [classic_last_shortcut], 0
        or      byte [app_window_dirty],APP_OVERLAY
.out:
        ret

; ESI/EDI = mouse x/y. Return menu entry in R12, panel/page in EBX/EBP,
; or carry set when the point is outside the menu.
classic_menu_item_at:
        mov     eax,esi
        sub     eax,[classic_menu_left]
        js      .miss
        xor     edx, edx
        mov     ecx, CLASSIC_MENU_STEP
        div     ecx
        cmp     edx, CLASSIC_MENU_W
        jae     .miss
        cmp     eax, [classic_depth]
        ja      .miss
        mov     ebx, eax
        mov     ebp, [classic_page]
        cmp     ebx, [classic_depth]
        je      .geometry
        mov     ebp, [classic_parents + rbx * 4]
.geometry:
        mov     eax, ebp
        sub     rsp, 40
        call    classic_menu_geometry
        add     rsp, 40
        lea     eax, [rdi - 1]
        sub     eax, r14d
        jb      .miss
        xor     edx, edx
        mov     ecx,[classic_menu_row_h]
        div     ecx
        cmp     eax, r13d
        jae     .miss
        imul    eax, CLASSIC_MENU_ITEM_SIZE
        add     r12, rax
        clc
        ret
.miss:
        stc
        ret

; Check shortcuts after ordinary window hit testing. R15 is the click tick.
; ECX/EDX = logical point. RAX is the topmost record or null.
desktop_icon_at_point:
        desktop_enter
        mov     ebx,[desktop_icons+ICONS_COUNT]
        imul    eax,ebx,ICON_BYTES
        lea     r12,[desktop_icons+ICONS_ITEMS+rax]
        test    ebx,ebx
        jz      .miss
.next:
        ; The last tile drawn wins if opposite anchors meet after resize.
        sub     r12,ICON_BYTES
        call    desktop_icon_position
        jc      .skip
        mov     eax,ecx
        sub     eax,r10d
        cmp     eax,CLASSIC_CELL
        jae     .skip
        mov     eax,edx
        sub     eax,r11d
        cmp     eax,[classic_shortcut_step]
        jb      .hit
.skip:
        dec     ebx
        jnz     .next
.miss:
        xor     eax,eax
        jmp     .out
.hit:
        mov     rax,r12
.out:
        desktop_leave
        ret

desktop_classic_shortcut:
        desktop_enter
        call    desktop_icon_at_point
        mov     r12,rax
        test    rax,rax
        jnz     .clicked
        mov     qword [classic_last_shortcut], 0
        cmp     qword [classic_unavailable], 0
        je      .done
        mov     qword [classic_unavailable], 0
        mov     byte [app_window_dirty], 1
        jmp     .done
.clicked:
        cmp     r12, [classic_last_shortcut]
        jne     .remember
        mov     rax, r15
        sub     rax, [classic_shortcut_tick]
        cmp     rax, [input_pointer_settings+POINTER_DOUBLE_CLICK*8]
        ja      .remember
        mov     qword [classic_last_shortcut], 0
        call    desktop_icon_launch
        mov     byte [app_window_dirty], 1
        jmp     .done
.remember:
        cmp     byte [desktop_icons_fixed],0
        jne     .click_only
        mov     [icon_capture],r12
        mov     [icon_press_x],ecx
        mov     [icon_press_y],edx
.click_only:
        mov     [classic_last_shortcut], r12
        mov     [classic_shortcut_tick], r15
.done:
        desktop_leave
        ret

classic_launch:
        call    classic_clear_unavailable
        test    eax, eax
        jz      .missing
        mov     [desktop_app_launch_requested], rax
        ret
.missing:
        mov     byte [app_window_dirty],1
        mov     [classic_unavailable], r9
        ret

; Update the tray clock once per second. Read-only CMOS, including 12h mode.
desktop_classic_clock:
        desktop_enter
        mov     rax, [irq_tick_count]
        cmp     rax, [classic_clock_next]
        jb      .out
        add     rax, 100
        mov     [classic_clock_next], rax
        call    app_rtc_time
        test    eax, eax
        js      .out
        movzx   edx, ah
        mov     r12d, edx
        shr     eax, 16
        imul    ecx, eax, 60
        add     ecx, r12d
        cmp     ecx, [classic_clock_minute]
        je      .out
        mov     [classic_clock_minute], ecx
        lea     rdi, [classic_clock_text]
        mov     ecx, 10
        xor     edx, edx
        div     ecx
        add     ax, '0'
        add     dl, '0'
        mov     [rdi], al
        mov     [rdi + 1], dl
        mov     eax, r12d
        xor     edx, edx
        div     ecx
        add     ax, '0'
        add     dl, '0'
        mov     [rdi + 3], al
        mov     [rdi + 4], dl
        or      byte [app_window_dirty],APP_BAR
.out:
        desktop_leave
        ret

classic_missing_text db 'Not yet ported', 0
classic_arrow        db '>', 0
align 16
classic_bar:         file 'assets/classic-base.bgrx':CLASSIC_BAR_Y*DESKTOP_SCREEN_W*4,(DESKTOP_SCREEN_H-CLASSIC_BAR_Y)*DESKTOP_SCREEN_W*4
classic_stock_runs:  file 'assets/classic-stock.runs'
classic_font:        file 'assets/classic-font.raw'
classic_menu_icons:  file 'assets/classic-menu.bgrx'
include 'classic-catalog.inc'
