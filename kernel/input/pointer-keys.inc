; Fallback for a working keyboard and no pointing device.
; R10D = raw key, CF set when the key belongs to the pointer.
input_pointer_key:
        mov     eax, r10d
        and     eax, not INPUT_SCANCODE_BREAK
        cmp     eax, 0x1c
        je      .click
        cmp     eax, 0x14b
        je      .left
        cmp     eax, 0x14d
        je      .right
        cmp     eax, 0x148
        je      .up
        cmp     eax, 0x150
        je      .down
        clc
        ret
.left:
        lea     rdx, [input_mouse_x]
        mov     ecx, -16
        mov     r11d, [video_logical_width]
        dec     r11d
        jmp     .move
.right:
        lea     rdx, [input_mouse_x]
        mov     ecx, 16
        mov     r11d, [video_logical_width]
        dec     r11d
        jmp     .move
.up:
        lea     rdx, [input_mouse_y]
        mov     ecx, -16
        mov     r11d, [video_logical_height]
        dec     r11d
        jmp     .move
.down:
        lea     rdx, [input_mouse_y]
        mov     ecx, 16
        mov     r11d, [video_logical_height]
        dec     r11d
.move:
        test    r10d, INPUT_SCANCODE_BREAK
        jnz     .used
        add     rcx, [rdx]
        movsxd  rcx, ecx
        xor     eax, eax
        test    rcx, rcx
        cmovs   rcx, rax
        cmp     rcx, r11
        cmova   rcx, r11
        mov     [rdx], rcx
        mov     qword [input_mouse_transition],0
        cmp     qword [input_mad_mouse_owner],0
        je      .used
        mov     rdx,[input_mouse_x]
        mov     rcx,[input_mouse_y]
        call    input_mad_mouse_jump
        mov     [input_mouse_x],rdx
        mov     [input_mouse_y],rcx
.used:
        stc
        ret
.click:
        test    r10d, INPUT_SCANCODE_BREAK
        jnz     .used
        mov     edx, 1
        mov     ecx, 1
        call    input_mouse_publish_buttons
        xor     edx, edx
        mov     ecx, 1
        call    input_mouse_publish_buttons
        jmp     .used

; EDX = held buttons, ECX = changed buttons. Store the new presses,
; transitions and actual chord with the position sampled by the device.
input_mouse_publish_buttons:
        ; gui/mouse.inc left_button_press_handler times consecutive left
        ; presses against mouse_doubleclick_delay, in centiseconds. Keep
        ; this separate from any window-specific title-bar click state.
        mov     [input_mouse_transition],ecx
        mov     dword [input_mouse_report_flags],0
        mov     eax,ecx
        and     eax,edx
        test    al,1
        jz      .buttons
        mov     rax,[irq_tick_count]
        cmp     rax,[input_mouse_last_left]
        jb      .first
        sub     rax,[input_mouse_last_left]
        cmp     rax,[input_pointer_settings+POINTER_DOUBLE_CLICK*8]
        ja      .first
        mov     dword [input_mouse_report_flags],POINTER_DOUBLE_LEFT
.first:
        mov     rax,[irq_tick_count]
        mov     [input_mouse_last_left],rax
.buttons:
        test    ecx,not 7
        jz      .primary
        ; Publish the side record before advancing the shared sequence.
        mov     eax,[input_mouse_edge_write]
        and     eax,INPUT_MOUSE_EDGE_CAP-1
        mov     [input_mouse_extended+rax*8],edx
        mov     [input_mouse_extended+rax*8+4],ecx
        and     dword [input_mouse_extended+rax*8+4],not 7
        mov     eax,1 shl 17           ; becomes bit 57 of the packed edge
        jmp     .pack
.primary:
        xor     eax,eax
.pack:
        and     edx,7
        and     ecx,7
        or      eax,edx
        shl     eax,8
        and     edx,ecx
        or      edx,eax
        shl     ecx,3
        or      edx,ecx
        jmp     input_mouse_publish_edge

; AL is the signed wheel displacement, positive towards the bottom.
input_mouse_publish_wheel:
        or      dword [input_mouse_report_flags],POINTER_VERTICAL_WHEEL
        movzx   edx,al
        shl     edx,16
        jmp     input_mouse_wheel_edge

; AL is the signed horizontal displacement, positive towards the right.
input_mouse_publish_hwheel:
        or      dword [input_mouse_report_flags],POINTER_HORIZONTAL_WHEEL
        movzx   edx,al
        shl     edx,16
        or      edx,1 shl 24
input_mouse_wheel_edge:
        ; Original hid/mousedrv.inc records wheel deltas before hit
        ; testing. Keep the words independent on wrap. Suppress menu
        ; input so it cannot leak to the application underneath.
        cmp     qword [desktop_menu_flag],0
        jne     .publish
        cmp     qword [app_task_menu_tid],0
        jne     .publish
        mov     eax,edx
        shr     eax,16
        movsx   eax,al
        bt      edx,24
        jc      .horizontal
        add     [input_mouse_scroll_v],ax
        jmp     .publish
.horizontal:
        add     [input_mouse_scroll_h],ax
.publish:
        inc     qword [input_activity_sequence]
input_mouse_publish_edge:
        mov     rax, [input_mouse_y]
        shl     rax, 16
        or      rax, [input_mouse_x]
        shl     rdx, 32
        or      rax, rdx
        mov     rcx, [input_mouse_edge_write]
        and     ecx, INPUT_MOUSE_EDGE_CAP - 1
        shl     ecx, 4
        lea     rdx, [input_mouse_edges]
        mov     [rdx + rcx], rax
        mov     rax, [irq_tick_count]
        mov     [rdx + rcx + 8], rax
        inc     qword [input_mouse_edge_write]
        ret
