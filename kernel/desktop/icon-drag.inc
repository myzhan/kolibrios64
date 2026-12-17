; Native equivalent of icon_new/Moving.inc. Keep the source record intact
; during capture. Only the compositor uses the tentative cell.
desktop_icon_cancel:
        mov     qword [icon_capture],0
        cmp     byte [icon_drag_active],0
        je      .done
        mov     byte [icon_drag_active],0
        mov     byte [icon_drop_valid],0
        mov     byte [app_window_dirty],1
.done:
        ret

; ECX/EDX = sampled pointer. Snap to the nearer screen edge so a shortcut
; dropped on the right or bottom keeps its anchor after a mode change.
desktop_icon_motion:
        cmp     qword [icon_capture],0
        je      .done
        desktop_enter
        mov     esi,ecx
        mov     edi,edx
        cmp     byte [icon_drag_active],0
        jne     .moving
        mov     eax,ecx
        sub     eax,[icon_press_x]
        add     eax,4
        cmp     eax,8
        ja      .start
        mov     eax,edx
        sub     eax,[icon_press_y]
        add     eax,4
        cmp     eax,8
        jbe     .out
.start:
        mov     byte [icon_drag_active],1
        mov     qword [classic_last_shortcut],0
.moving:
        cmp     qword [desktop_menu_flag],0
        jne     .invalid
        call    desktop_taskbar_contains
        jc      .invalid
        mov     ecx,esi
        mov     edx,edi
        call    desktop_dock_contains
        jc      .invalid
        mov     ecx,esi
        mov     edx,edi
        call    app_window_at_point
        test    rax,rax
        jnz     .invalid
        cmp     esi,[video_logical_width]
        jae     .invalid
        cmp     edi,[desktop_work_top]
        jb      .invalid
        cmp     edi,[desktop_work_bottom]
        jae     .invalid
        mov     eax,esi
        mov     ebx,CLASSIC_CELL
        mov     ecx,[video_logical_width]
        call    .snap
        mov     [rsp+32+ICON_X],eax
        mov     eax,edi
        sub     eax,[desktop_work_top]
        mov     ecx,[desktop_work_bottom]
        sub     ecx,[desktop_work_top]
        mov     ebx,[classic_shortcut_step]
        test    ebx,ebx
        jz      .invalid
        call    .snap
        mov     [rsp+32+ICON_Y],eax
        lea     r12,[rsp+32]
        call    desktop_icon_position_grid
        jc      .invalid
        mov     esi,r10d
        mov     edi,r11d
        mov     ebx,[desktop_icons+ICONS_COUNT]
        lea     r12,[desktop_icons+ICONS_ITEMS]
.next:
        cmp     r12,[icon_capture]
        je      .advance
        call    desktop_icon_position
        jc      .advance
        ; Opposite anchors can overlap without identical signed coordinates.
        sub     r10d,esi
        add     r10d,CLASSIC_CELL-1
        cmp     r10d,2*CLASSIC_CELL-2
        ja      .advance
        sub     r11d,edi
        mov     eax,[classic_shortcut_step]
        dec     eax
        add     r11d,eax
        add     eax,eax
        cmp     r11d,eax
        jbe     .invalid
.advance:
        add     r12,ICON_BYTES
        dec     ebx
        jnz     .next
        mov     rax,[rsp+32]
        cmp     byte [icon_drop_valid],0
        je      .preview
        cmp     rax,[icon_drop_grid]
        je      .out
.preview:
        mov     [icon_drop_grid],rax
        mov     [icon_drop_x],esi
        mov     [icon_drop_y],edi
        mov     byte [icon_drop_valid],1
        mov     byte [app_window_dirty],1
        jmp     .out
.invalid:
        cmp     byte [icon_drop_valid],0
        je      .out
        mov     byte [icon_drop_valid],0
        mov     byte [app_window_dirty],1
.out:
        desktop_leave
.done:
        ret

; EAX = coordinate relative to start, ECX = extent, EBX = cell size.
.snap:
        lea     edx,[rax+rax]
        cmp     edx,ecx
        jb      .near
        sub     ecx,eax
        lea     eax,[rcx-1]
        xor     edx,edx
        div     ebx
        not     eax
        ret
.near:
        xor     edx,edx
        div     ebx
        ret

desktop_icon_release:
        desktop_enter
        cld
        call    desktop_icon_motion
        mov     rbx,[icon_capture]
        cmp     byte [icon_drop_valid],0
        je      .cancel
        mov     rax,[icon_drop_grid]
        cmp     [rbx+ICON_X],rax
        jne     .move
        cmp     dword [rbx+ICON_RESERVED],0
        je      .cancel
.move:
        mov     r12,rbx
        call    desktop_icon_position
        jc      .cancel
        mov     r13d,r10d
        mov     r14d,r11d
        mov     rax,[icon_drop_grid]
        lea     rsi,[desktop_icons]
        lea     rdi,[desktop_icons_stage]
        sub     rbx,rsi
        mov     ecx,ICONS_BYTES/8
        rep movsq
        mov     [desktop_icons_stage+rbx+ICON_X],rax
        mov     dword [desktop_icons_stage+rbx+ICON_RESERVED],0
        ; A write failure retains both the previous hit map and its pixels.
        call    desktop_icons_system.commit
        test    rax,rax
        jnz     .cancel
        ; As in icon_new, invalidate the former and new tile together.
        mov     ecx,[icon_drop_x]
        cmp     ecx,r13d
        jae     @f
        xchg    ecx,r13d
@@:
        shl     r13d,16
        add     ecx,CLASSIC_CELL-1
        or      ecx,r13d
        mov     edx,[icon_drop_y]
        cmp     edx,r14d
        jae     @f
        xchg    edx,r14d
@@:
        shl     r14d,16
        add     edx,[classic_shortcut_step]
        dec     edx
        or      edx,r14d
        xor     r10d,r10d
        call    app_background_notify
.cancel:
        call    desktop_icon_cancel
        desktop_leave
        ret
