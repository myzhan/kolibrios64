; During a title drag, keep the pixels directly below the front window.
; The scratch mapping lives only for the grab. Never cache the pointer.
; Any base repaint invalidates the snapshot before painting the stack.
APP_DRAG_VA = VIDEO_CANVAS_VA + 2*VIDEO_MAX_FRAME
APP_DRAG_BYTES = VIDEO_CAPTURE_VA - APP_DRAG_VA
assert APP_DRAG_BYTES >= 3840*2160*4

app_drag_save:
        app_enter
        mov     qword [app_drag_saved],0
        cmp     rbp,[app_window_front]
        jne     .out
        test    dword [rbp+window_grab_x],80000000h
        jnz     .out
        cmp     byte [rbp+window_mode],APP_WINDOW_NORMAL
        jne     .out
        cmp     qword [rbp+window_shape_mask],0
        jne     .out
        cmp     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        jne     .out
        cmp     qword [app_input_panel],0
        jne     .out
        cmp     qword [desktop_menu_flag],0
        jne     .out
        cmp     qword [app_task_menu_tid],0
        jne     .out
        call    app_window_normal_client
        sub     r11d,APP_WINDOW_TITLE_H
        add     r9d,APP_WINDOW_TITLE_H
        mov     [app_drag_x],r10d
        mov     [app_drag_y],r11d
        mov     [app_drag_w],r8d
        mov     [app_drag_h],r9d
        imul    r9d,r8d
        lea     edx,[r9*4]
        cmp     edx,APP_DRAG_BYTES
        ja      .out
        cmp     edx,[app_drag_mapped]
        jbe     .snapshot
        mov     rcx,APP_DRAG_VA
        lea     r8,[app_drag_mapped]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .out
.snapshot:
        call    app_drag_rect
        mov     [rsp+32],eax
        call    video_readback_rect
        test    eax,eax
        jnz     .out
        mov     [app_drag_saved],rbp
.out:
        app_leave
        ret

app_drag_rect:
        mov     rcx,APP_DRAG_VA
        mov     edx,[app_drag_x]
        mov     r8d,[app_drag_y]
        mov     r9d,[app_drag_w]
        mov     eax,[app_drag_h]
        ret

app_drag_release:
        mov     qword [app_drag_saved],0
        mov     rcx,APP_DRAG_VA
        xor     edx,edx
        lea     r8,[app_drag_mapped]
        jmp     mm_resize_mapping
