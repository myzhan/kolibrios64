DOCK_CELL = 44
DOCK_IDLE = 0x34465a
DOCK_HOVER = 0x536e87
DOCK_BORDER = 0x8499ad

; Later input and composition passes consume one shared rectangle. It fits
; above the stock taskbar, including the bottom docking position.
desktop_dock_layout:
        mov     dword [dock_cell_size],DOCK_CELL
        mov     eax,[desktop_dock+DOCK_COUNT]
        imul    eax,DOCK_CELL
        mov     ecx,[desktop_dock+DOCK_EDGE]
        test    ecx,1
        jz      .vertical
        mov     edx,[video_logical_width]
        sub     edx,eax
        shr     edx,1
        mov     [dock_first],edx
        test    dword [desktop_dock+DOCK_FLAGS],DOCK_FULL
        jz      .horizontal_span
        xor     edx,edx
        mov     eax,[video_logical_width]
.horizontal_span:
        mov     [dock_left],edx
        mov     [dock_width],eax
        mov     dword [dock_height],DOCK_CELL
        mov     eax,[desktop_work_top]
        cmp     ecx,DOCK_TOP
        je      .horizontal_edge
        mov     eax,[desktop_work_bottom]
        sub     eax,DOCK_CELL
.horizontal_edge:
        mov     [dock_top],eax
        ret
.vertical:
        mov     r8d,[desktop_work_bottom]
        sub     r8d,[desktop_work_top]
        mov     edx,r8d
        cmp     eax,edx
        jbe     .vertical_center
        mov     eax,edx
        xor     edx,edx
        div     dword [desktop_dock+DOCK_COUNT]
        mov     [dock_cell_size],eax
        imul    eax,[desktop_dock+DOCK_COUNT]
.vertical_center:
        mov     edx,r8d
        sub     edx,eax
        shr     edx,1
        add     edx,[desktop_work_top]
        mov     [dock_first],edx
        test    dword [desktop_dock+DOCK_FLAGS],DOCK_FULL
        jz      .vertical_span
        mov     edx,[desktop_work_top]
        mov     eax,r8d
.vertical_span:
        mov     [dock_top],edx
        mov     [dock_height],eax
        mov     dword [dock_width],DOCK_CELL
        xor     eax,eax
        cmp     ecx,DOCK_LEFT
        je      .vertical_edge
        mov     eax,[video_logical_width]
        sub     eax,DOCK_CELL
.vertical_edge:
        mov     [dock_left],eax
        ret

; ECX/EDX = pointer. Return CF inside the rectangle, preserving inputs.
desktop_dock_rect:
        mov     eax,ecx
        sub     eax,[dock_left]
        cmp     eax,[dock_width]
        jae     .out
        mov     eax,edx
        sub     eax,[dock_top]
        cmp     eax,[dock_height]
        ret
.out:
        clc
        ret

desktop_dock_contains:
        cmp     byte [dock_visible],0
        je      .out
        cmp     qword [desktop_menu_flag],0
        jne     .out
        jmp     desktop_dock_rect
.out:
        clc
        ret

; A dormant dock opens at the screen edge and remains open while hovered.
desktop_dock_update:
        xor     r8d,r8d
        mov     r9d,-1
        cmp     dword [desktop_dock+DOCK_EDGE],DOCK_DISABLED
        je      .publish
        cmp     qword [app_fullscreen_owner],0
        jne     .publish
        cmp     qword [desktop_menu_flag],0
        jne     .publish
        mov     ecx,[input_mouse_x]
        mov     edx,[input_mouse_y]
        test    dword [desktop_dock+DOCK_FLAGS],DOCK_ALWAYS
        jnz     .show
        call    desktop_dock_rect
        jnc     .publish
        cmp     byte [dock_visible],0
        jne     .show
        mov     eax,[desktop_dock+DOCK_EDGE]
        cmp     eax,DOCK_TOP
        je      .top
        cmp     eax,DOCK_RIGHT
        je      .right
        cmp     eax,DOCK_BOTTOM
        je      .bottom
        cmp     ecx,2
        jbe     .show
        jmp     .publish
.top:
        mov     eax,[desktop_work_top]
        add     eax,2
        cmp     edx,eax
        jbe     .show
        jmp     .publish
.right:
        lea     eax,[rcx+3]
        cmp     eax,[video_logical_width]
        jae     .show
        jmp     .publish
.bottom:
        mov     eax,[desktop_work_bottom]
        sub     eax,3
        cmp     edx,eax
        jb      .publish
.show:
        mov     r8d,1
        call    desktop_dock_rect
        jnc     .publish
        call    desktop_dock_index
        mov     r9d,eax
.publish:
        cmp     [dock_visible],r8b
        jne     .changed
        cmp     [dock_hover_index],r9d
        je      .done
.changed:
        mov     [dock_visible],r8b
        mov     [dock_hover_index],r9d
        or      byte [app_window_dirty],APP_OVERLAY
.done:
        ret

; ECX/EDX inside the dock. EAX pin index, or -1 for the empty strip.
desktop_dock_index:
        mov     eax,edx
        test    dword [desktop_dock+DOCK_EDGE],1
        cmovnz  eax,ecx
        sub     eax,[dock_first]
        jb      .none
        push    rdx
        push    rcx
        xor     edx,edx
        div     dword [dock_cell_size]
        pop     rcx
        pop     rdx
        cmp     eax,[desktop_dock+DOCK_COUNT]
        jae     .none
        ret
.none:
        mov     eax,-1
        ret

; Return 1 if the dock used the click, including empty cells.
desktop_dock_click:
        desktop_enter
        call    desktop_dock_contains
        jnc     .skip
        call    desktop_dock_index
        test    eax,eax
        js      .used
        imul    eax,DOCK_WIDE_PIN_BYTES
        lea     rcx,[desktop_dock+DOCK_PINS+DOCK_PIN_PATH+rax]
        cmp     byte [rcx],0
        je      .used
        lea     rdx,[rcx+DOCK_WIDE_TEXT_BYTES]
        xor     r8d,r8d
        xor     r9d,r9d
        xor     r10d,r10d
        call    app_task_start_path
.used:
        mov     eax,1
        jmp     .out
.skip:
        xor     eax,eax
.out:
        desktop_leave
        ret

desktop_dock_draw:
        cmp     byte [dock_visible],0
        je      .hidden
        cmp     qword [desktop_menu_flag],0
        jne     .hidden
        desktop_enter
        mov     ecx,[dock_left]
        mov     edx,[dock_top]
        mov     r8d,[dock_width]
        mov     r9d,[dock_height]
        mov     dword [rsp+32],DOCK_BORDER
        call    app_overlay_fill
        mov     ecx,[dock_left]
        mov     edx,[dock_top]
        inc     ecx
        inc     edx
        mov     r8d,[dock_width]
        mov     r9d,[dock_height]
        sub     r8d,2
        sub     r9d,2
        mov     dword [rsp+32],DOCK_IDLE
        call    video_fill_rect
        xor     ebx,ebx
        lea     r15,[desktop_dock+DOCK_PINS]
.pin:
        mov     r12d,[dock_left]
        mov     r13d,[dock_top]
        mov     eax,[dock_cell_size]
        imul    eax,ebx
        add     eax,[dock_first]
        test    dword [desktop_dock+DOCK_EDGE],1
        cmovnz  r12d,eax
        cmovz   r13d,eax
        cmp     ebx,[dock_hover_index]
        jne     .icon
        lea     ecx,[r12+1]
        lea     edx,[r13+1]
        mov     r8d,DOCK_CELL-2
        mov     r9d,[dock_cell_size]
        sub     r9d,2
        mov     dword [rsp+32],DOCK_HOVER
        call    video_fill_rect
.icon:
        ; Fit compressed vertical cells without drawing across the next pin.
        mov     r11d,[dock_cell_size]
        sub     r11d,2
        mov     eax,32
        cmp     r11d,eax
        cmova   r11d,eax
        mov     ecx,DOCK_CELL
        sub     ecx,r11d
        shr     ecx,1
        add     ecx,r12d
        mov     edx,[dock_cell_size]
        sub     edx,r11d
        shr     edx,1
        add     edx,r13d
        mov     r8d,[r15+DOCK_PIN_ICON]
        call    desktop_dock_icon
        cmp     dword [r15+DOCK_PIN_SEPARATOR],1
        jne     .next_pin
        ; One pixel on either side of the boundary, including compressed rows.
        lea     ecx,[r12+4]
        lea     edx,[r13+4]
        mov     r8d,DOCK_CELL-8
        mov     r9d,2
        test    dword [desktop_dock+DOCK_EDGE],1
        jz      .vertical_divider
        lea     ecx,[r12+DOCK_CELL-1]
        xchg    r8d,r9d
        jmp     .divider
.vertical_divider:
        mov     edx,[dock_cell_size]
        lea     edx,[r13+rdx-1]
.divider:
        mov     dword [rsp+32],DOCK_BORDER
        call    video_fill_rect
.next_pin:
        add     r15,DOCK_WIDE_PIN_BYTES
        inc     ebx
        cmp     ebx,[desktop_dock+DOCK_COUNT]
        jb      .pin
        call    desktop_dock_caption
        desktop_leave
.hidden:
        ret

; Source tiles are BGRA. The destination rectangle is inside the canvas.
desktop_dock_icon:
        imul    edx,[video_canvas_stride]
        mov     r9,[video_canvas_ptr]
        add     r9,rdx
        lea     r9,[r9+rcx*4]
        shl     r8d,12
        lea     r10,[desktop_dock_icons+r8]
        cmp     r11d,32
        jb      .scaled
        mov     r11d,32
.row:
        xor     ecx,ecx
.pixel:
        mov     eax,[r10+rcx*4]
        test    eax,0xff000000
        jz      .next
        and     eax,0xffffff
        mov     [r9+rcx*4],eax
.next:
        inc     ecx
        cmp     ecx,32
        jb      .pixel
        add     r10,128
        mov     eax,[video_canvas_stride]
        add     r9,rax
        dec     r11d
        jnz     .row
        ret

.scaled:
        xor     r8d,r8d
.scaled_row:
        mov     eax,r8d
        shl     eax,5
        xor     edx,edx
        div     r11d
        shl     eax,7
        push    r10
        add     r10,rax
        xor     ecx,ecx
.scaled_pixel:
        mov     eax,ecx
        shl     eax,5
        xor     edx,edx
        div     r11d
        mov     eax,[r10+rax*4]
        test    eax,0xff000000
        jz      .scaled_next
        and     eax,0xffffff
        mov     [r9+rcx*4],eax
.scaled_next:
        inc     ecx
        cmp     ecx,r11d
        jb      .scaled_pixel
        pop     r10
        mov     eax,[video_canvas_stride]
        add     r9,rax
        inc     r8d
        cmp     r8d,r11d
        jb      .scaled_row
        ret

desktop_dock_caption:
        mov     eax,[dock_hover_index]
        test    eax,eax
        js      .return
        imul    eax,DOCK_WIDE_PIN_BYTES
        lea     r15,[desktop_dock+DOCK_PINS+DOCK_PIN_NAME+rax]
        cmp     byte [r15],0
        je      .return
        xor     r14d,r14d
.length:
        cmp     byte [r15+r14],0
        je      .label
        inc     r14d
        jmp     .length
.label:
        imul    r14d,6
        add     r14d,12
        mov     ecx,[dock_left]
        mov     edx,[dock_top]
        mov     eax,[dock_hover_index]
        imul    eax,[dock_cell_size]
        add     eax,[dock_first]
        mov     r8d,[dock_cell_size]
        shr     r8d,1
        add     eax,r8d
        cmp     dword [desktop_dock+DOCK_EDGE],DOCK_LEFT
        je      .left
        cmp     dword [desktop_dock+DOCK_EDGE],DOCK_RIGHT
        je      .right
        mov     ecx,r14d
        shr     ecx,1
        sub     eax,ecx
        mov     ecx,eax
        add     edx,DOCK_CELL+3
        cmp     dword [desktop_dock+DOCK_EDGE],DOCK_TOP
        je      .clamp
        mov     edx,[dock_top]
        sub     edx,21
        jmp     .clamp
.left:
        add     ecx,DOCK_CELL+3
        jmp     .side
.right:
        sub     ecx,r14d
        sub     ecx,3
.side:
        lea     edx,[rax-9]
.clamp:
        xor     eax,eax
        cmp     ecx,eax
        cmovl   ecx,eax
        mov     eax,[video_logical_width]
        sub     eax,r14d
        cmp     ecx,eax
        cmovg   ecx,eax
        mov     eax,[desktop_work_top]
        cmp     edx,eax
        cmovl   edx,eax
        mov     eax,[desktop_work_bottom]
        sub     eax,18
        cmp     edx,eax
        cmovg   edx,eax
        mov     r12d,ecx
        mov     r13d,edx
        mov     r8d,r14d
        mov     r9d,18
        sub     rsp,40
        mov     dword [rsp+32],DOCK_IDLE
        call    app_overlay_fill
        add     rsp,40
        lea     ecx,[r12+6]
        lea     edx,[r13+5]
        mov     r8d,0xffffff
        mov     r9,r15
        jmp     classic_text
.return:
        ret

desktop_dock_validate:
        lea     r9,[desktop_dock_stage]
        cmp     dword [r9],DOCK_WIDE_MAGIC
        jne     .invalid
        cmp     dword [r9+DOCK_EDGE],DOCK_RIGHT
        ja      .invalid
        mov     eax,[r9+DOCK_FLAGS]
        test    eax,not (DOCK_FULL or DOCK_ALWAYS or DOCK_SAVED_EDGE_MASK)
        jnz     .invalid
        shr     eax,DOCK_SAVED_EDGE_SHIFT
        cmp     eax,DOCK_RIGHT
        ja      .invalid
        mov     r10d,[r9+DOCK_COUNT]
        lea     eax,[r10d-1]
        cmp     eax,DOCK_MAX_PINS-1
        ja      .invalid
        add     r9,DOCK_PINS
.pin:
        cmp     dword [r9+DOCK_PIN_ICON],DOCK_ICON_COUNT
        jae     .invalid
        xor     eax,eax
        lea     rdi,[r9+DOCK_PIN_NAME]
        mov     ecx,DOCK_NAME_BYTES
        repne   scasb
        jne     .invalid
        mov     al,[r9+DOCK_PIN_PATH]
        test    al,al
        jz      .strings
        cmp     al,'/'
        je      .strings
        cmp     word [r9+DOCK_PIN_PATH+1],':/'
        jne     .invalid
.strings:
        xor     eax,eax
        lea     rdi,[r9+DOCK_PIN_PATH]
        mov     ecx,DOCK_WIDE_TEXT_BYTES
        repne   scasb
        jne     .invalid
        lea     rdi,[r9+DOCK_WIDE_PIN_ARG]
        mov     ecx,DOCK_WIDE_TEXT_BYTES
        repne   scasb
        jne     .invalid
        add     r9,DOCK_WIDE_PIN_BYTES
        dec     r10d
        jnz     .pin
        ; The active edge needs no duplicate. When stopping a running dock,
        ; remember its edge even for callers using the old settings flags.
        lea     r9,[desktop_dock_stage]
        cmp     dword [r9+DOCK_EDGE],DOCK_DISABLED
        jne     .active
        mov     eax,[desktop_dock+DOCK_EDGE]
        test    eax,eax
        jz      .valid
        shl     eax,DOCK_SAVED_EDGE_SHIFT
        and     dword [r9+DOCK_FLAGS],not DOCK_SAVED_EDGE_MASK
        or      [r9+DOCK_FLAGS],eax
        jmp     .valid
.active:
        and     dword [r9+DOCK_FLAGS],not DOCK_SAVED_EDGE_MASK
.valid:
        xor     eax,eax
        ret
.invalid:
        mov     eax,APP_EINVAL
        ret

desktop_dock_publish:
        lea     rsi,[desktop_dock_stage]
        lea     rdi,[desktop_dock]
        mov     ecx,DOCK_WIDE_BYTES/8
        rep     movsq
        mov     byte [dock_visible],0
        or      byte [app_window_dirty],APP_OVERLAY
        call    desktop_dock_layout
        jmp     desktop_dock_update

; RBX control operation, R13 optional edge. The settings syscall validates
; and commits this stage before publishing it to the compositor.
desktop_dock_patch:
        cmp     rbx,DOCK_CONTROL_STOP
        ja      .invalid
        lea     rsi,[desktop_dock]
        lea     rdi,[desktop_dock_stage]
        mov     ecx,DOCK_WIDE_BYTES/8
        rep movsq
        lea     r9,[desktop_dock_stage]
        cmp     ebx,DOCK_CONTROL_EDGE
        je      .edge
        cmp     ebx,DOCK_CONTROL_FULL
        je      .full
        cmp     ebx,DOCK_CONTROL_STOP
        je      .stop
        mov     eax,[r9+DOCK_EDGE]
        test    eax,eax
        jnz     .done
        mov     eax,[r9+DOCK_FLAGS]
        shr     eax,DOCK_SAVED_EDGE_SHIFT
        mov     ecx,DOCK_DEFAULT_EDGE
        cmovz   eax,ecx
        jmp     .set_edge
.edge:
        lea     rax,[r13-1]
        cmp     rax,DOCK_RIGHT-1
        ja      .invalid
        mov     eax,r13d
        cmp     dword [r9+DOCK_EDGE],DOCK_DISABLED
        jne     .set_edge
        shl     eax,DOCK_SAVED_EDGE_SHIFT
        and     dword [r9+DOCK_FLAGS],not DOCK_SAVED_EDGE_MASK
        or      [r9+DOCK_FLAGS],eax
        jmp     .done
.full:
        xor     dword [r9+DOCK_FLAGS],DOCK_FULL
        jmp     .done
.stop:
        xor     eax,eax
.set_edge:
        mov     [r9+DOCK_EDGE],eax
.done:
        xor     eax,eax
        ret
.invalid:
        mov     eax,APP_EINVAL
        ret

desktop_action_copy dock_expand, DOCK_MAGIC, DOCK_WIDE_MAGIC, DOCK_TEXT_BYTES, DOCK_WIDE_TEXT_BYTES, DOCK_PIN_PATH, DOCK_MAX_PINS
desktop_action_copy dock_pack, DOCK_WIDE_MAGIC, DOCK_MAGIC, DOCK_WIDE_TEXT_BYTES, DOCK_TEXT_BYTES, DOCK_PIN_PATH, DOCK_MAX_PINS
desktop_settings_io desktop_dock_restore, desktop_dock_system, desktop_dock_path, desktop_dock, desktop_dock_stage, DOCK_WIDE_BYTES, desktop_dock_validate, desktop_dock_publish, desktop_dock_patch, DOCK_READ_WIDE, DOCK_BYTES, dock_expand, dock_pack
desktop_dock_path db '/SETTINGS/DOCKY64.CFG',0

align 16
desktop_dock_icons file 'assets/dock-icons.bgra'
assert $-desktop_dock_icons = DOCK_ICON_COUNT*32*32*4
