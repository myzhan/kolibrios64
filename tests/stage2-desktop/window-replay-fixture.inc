; Render the same changing stack twice. The reference always starts at
; the wallpaper. No driver presentation takes place during this test.
fixture_replay:
        app_enter
        mov     byte [app_fullscreen_hidden],1
        mov     byte [video_gop_seeded],1
        lea     rdi,[fixture_replay_windows]
        mov     ecx,2*REPLAY_BYTES
        xor     eax,eax
        cld
        rep     stosb
        lea     r12,[fixture_replay_windows-task_status]
        lea     r13,[r12+REPLAY_BYTES]
        mov     [app_window_order],r12
        mov     [app_window_front],r12
        mov     [r12+window_behind],r13
        mov     rbp,r12
        lea     rdi,[fixture_tile_pixels]
        call    .window
        mov     rbp,r13
        call    .window
        mov     dword [r13+window_left],131
        mov     dword [r13+window_top],126
        mov     byte [app_window_dirty],1
        call    app_window_flush
        xor     ebx,ebx
        call    .overlays
        mov     rbp,r13
        call    app_window_raise
        call    .compare
        ; Change one hidden and one exposed pixel while minimizing.
        mov     dword [fixture_tile_pixels],0x33a5ff
        mov     dword [fixture_tile_pixels+200*70*4+600],0x3bafb2
        mov     byte [r12+window_dirty],1
        call    app_window_hide
        call    .compare
        call    app_window_raise
        call    .compare
        call    app_window_toggle_shade
        call    .compare
        call    app_window_toggle_shade
        mov     dword [rbp+window_left],717
        mov     dword [rbp+window_top],344
        call    .compare
        ; Rebuild the complete fitted area with horizontal margins.
        call    app_window_toggle_maximize
        call    .large
        mov     rbp,r12
        call    app_window_raise
        call    .compare
        ; A client click in the front window must queue the event
        ; without invalidating the stack or capturing a drag.
        mov     r14d,8
        call    app_window_raise
        mov     ecx,60
        mov     edx,126
        xor     r8d,r8d
        call    app_window_press
        cmp     byte [rbp+window_pressed],8
        jne     .fail
        cmp     byte [app_window_dirty],0
        jne     .fail
        mov     byte [rbp+window_pressed],0
        ; Move the lower title through a maximized client. Also change
        ; one distant source pixel during this very same restack.
        mov     rax,[r13+window_pixels]
        xor     dword [rax+(80*200+150)*4],0x33bb88
        mov     byte [r13+window_dirty],2
        mov     dword [r13+window_damage_x],150
        mov     dword [r13+window_damage_x2],151
        mov     dword [r13+window_damage_y],80
        mov     dword [r13+window_damage_y2],81
        mov     byte [rbp+window_layer],WINDOW_LAYER_DESKTOP
        mov     byte [app_window_dirty],APP_RESTACK
        call    .compare
        ; Same list order, reversed layer order. The earlier title
        ; overdraws the maximized client even with no producer damage.
        mov     byte [app_window_dirty],APP_RESTACK
        call    .compare
        mov     byte [rbp+window_layer],WINDOW_LAYER_NORMAL
        mov     byte [app_window_dirty],APP_RESTACK
        call    .compare
        ; A title press still captures the foreground. Change a background
        ; source pixel whose entire projection is hidden under the grab.
        call    app_window_raise
        mov     ecx,60
        mov     edx,90
        xor     r8d,r8d
        call    app_window_press
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        cmp     [app_drag_saved],rbp
        jne     .fail
        mov     rax,[r13+window_pixels]
        xor     dword [rax+(8*200+16)*4],0xffffff
        mov     byte [r13+window_dirty],2
        mov     dword [r13+window_damage_x],16
        mov     dword [r13+window_damage_x2],17
        mov     dword [r13+window_damage_y],8
        mov     dword [r13+window_damage_y2],9
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        cmp     byte [video_gpu_dirty],0
        jne     .fail
        mov     dword [rbp+window_left],402
        mov     dword [app_drag_moved],APP_DRAG_FINAL
        mov     qword [app_window_drag_owner],0
        call    .compare
        ; Chain multiple presentations with no intervening reference
        ; paint. The last comparison must also catch stale A/B positions.
        mov     dword [rbp+window_left],672
        call    .step
        mov     dword [rbp+window_left],280
        mov     dword [rbp+window_top],400
        call    .step
        mov     dword [rbp+window_top],80
        mov     byte [app_window_dirty],APP_RESTACK
        call    .compare
        ; Same slot and geometry, new thread and backing contents.
        inc     qword [rbp+window_tid]
        xor     dword [fixture_tile_pixels+128],0xff00
        mov     byte [app_window_dirty],APP_RESTACK
        call    .compare
        mov     rbp,r13
        call    app_window_toggle_maximize
        call    .large
        ; Keep geometry by value even after the slot is unlinked.
        call    app_window_unlink
        call    app_window_unfocus
        mov     dword [rbp+window_left],9
        call    .compare
        mov     rbp,r12
        call    app_window_hide
        call    .compare
        ; A pending base refresh takes precedence over raising a window.
        mov     byte [app_window_dirty],1
        call    app_window_raise
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        cmp     byte [video_gpu_dirty],1
        jne     .fail
        mov     byte [rbp+window_composite],WINDOW_COMPOSITE_OR
        mov     byte [app_window_dirty],APP_RESTACK
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        cmp     byte [video_gpu_dirty],1
        jne     .fail
        cmp     dword [app_base_stride],0
        jne     .fail
        lea     rsi,[.ok]
        call    com1_puts
        mov     qword [app_window_front],0
        mov     qword [app_window_order],0
        mov     byte [app_fullscreen_hidden],0
        mov     byte [video_gop_seeded],0
        mov     byte [app_window_dirty],1
        app_leave
        ret
; Exercise the real painters on a changing client. Each .compare checks
; every pixel against a fresh desktop and bounds the published damage.
.overlays:
        sub     rsp,40
        mov     dword [r12+window_top],400
        mov     byte [app_window_dirty],APP_RESTACK
        call    app_window_flush
        mov     ecx,32
        mov     edx,754
        call    desktop_classic_menu_click
        call    .compare
        cmp     dword [app_overlay_count],1
        jne     .fail
        ; A source change strictly to the right of the menu must leave
        ; it in place. A later region under a popup must peel it once.
        mov     dword [fixture_overlay_paints],0
        xor     dword [fixture_tile_pixels+190*4],0x334455
        mov     byte [r12+window_dirty],2
        mov     dword [r12+window_damage_x],190
        mov     dword [r12+window_damage_y],0
        mov     dword [r12+window_damage_x2],191
        mov     dword [r12+window_damage_y2],1
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        cmp     dword [fixture_overlay_paints],0
        jne     .fail
        cmp     dword [video_damage_bytes],32
        jne     .fail
        ; A second panel and a desktop popup overlap the first.
        mov     ecx,32
        mov     edx,360
        call    desktop_classic_menu_click
        call    .large
        cmp     dword [app_overlay_count],2
        jne     .fail
        push    rbx
        sub     rsp,40
        lea     rbx,[desktop_commands]
        mov     eax,DESKTOP_COMMANDS
        call    app_desktop_menu_bind
        add     rsp,40
        pop     rbx
        mov     qword [app_task_menu_tid],DESKTOP_MENU_TID
        mov     dword [app_popup_width],TASK_MENU_W
        mov     dword [app_task_menu_x],110
        mov     dword [app_task_menu_y],408
        call    .large
        cmp     dword [app_overlay_count],3
        jne     .fail
        ; Modify the client under both layers with no overlay event.
        mov     dword [fixture_overlay_paints],0
        xor     dword [fixture_tile_pixels+80*4],0xabcdef
        mov     byte [r12+window_dirty],1
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     .fail
        cmp     dword [fixture_overlay_paints],3
        jne     .fail
        cmp     dword [video_damage_bytes],4096
        ja      .fail
        call    app_task_menu_dismiss
        mov     qword [desktop_menu_flag],0
        call    .large
        cmp     dword [app_overlay_mapped],0
        jne     .fail
        ; A dock caption, notice and a stack change in one pass.
        mov     dword [desktop_dock+DOCK_EDGE],DOCK_BOTTOM
        call    desktop_dock_layout
        mov     byte [dock_visible],1
        mov     dword [dock_hover_index],3
        mov     dword [desktop_notice_request+NOTICE_REQ_LENGTH],2
        mov     word [desktop_notice_request+NOTICE_REQ_TEXT],'Hi'
        push    r12
        push    r13
        sub     rsp,32
        xor     r12d,r12d
        xor     r13d,r13d
        call    desktop_notice_commit
        add     rsp,32
        pop     r13
        pop     r12
        mov     dword [r12+window_top],80
        or      byte [app_window_dirty],APP_RESTACK
        call    .compare
        cmp     dword [app_overlay_count],3
        jne     .fail
        mov     qword [desktop_notices+NOTICE_DEADLINE],0
        call    desktop_notify_expire
        mov     dword [dock_hover_index],7
        call    .compare
        cmp     dword [app_overlay_count],2
        jne     .fail
        ; Invalid metadata must refuse restoration and reseed.
        inc     dword [app_overlay_width]
        mov     byte [app_window_dirty],APP_OVERLAY
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        cmp     byte [video_gpu_dirty],1
        jne     .fail
        mov     dword [desktop_dock+DOCK_EDGE],DOCK_DISABLED
        call    desktop_dock_update
        call    .compare
        mov     byte [app_window_dirty],APP_BAR
        call    .compare
        lea     rsi,[.overlay_ok]
        call    com1_puts
        add     rsp,40
        ret
.overlay_ok db 'OVERLAY-OK',13,10,0
.window:
        mov     byte [rbp+task_status],APP_TASK_LIVE
        mov     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        ; Zero would identify the absent task menu as our window.
        mov     [rbp+window_tid],rbp
        mov     qword [rbp+task_title],.name
        mov     [rbp+window_pixels],rdi
        mov     dword [rbp+window_width],200
        mov     dword [rbp+window_height],108
        mov     dword [rbp+window_left],48
        mov     dword [rbp+window_top],80
        mov     ecx,200*108
.fill:
        mov     eax,edi
        stosd
        loop    .fill
        ret
.step:
        sub     rsp,40
        mov     byte [app_window_dirty],APP_RESTACK
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     .fail
        add     rsp,40
        ret
.large:
        mov     r15d,1024*768*4
        jmp     .check
.compare:
        mov     r15d,512*1024
.check:
        sub     rsp,40
        inc     ebx
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     .fail
        cmp     [video_damage_bytes],r15d
        ja      .fail
        mov     rsi,[video_canvas_ptr]
        mov     rdi,[video_shadow_ptr]
        mov     ecx,1024*768/2
        cld
        rep     movsq
        mov     byte [app_window_dirty],1
        call    app_window_flush
        mov     rsi,[video_canvas_ptr]
        mov     rdi,[video_shadow_ptr]
        mov     ecx,1024*768/2
        cld
        repe    cmpsq
        jne     .fail
        add     rsp,40
        ret
.fail:
        lea     rsi,[.bad]
        call    com1_puts
        mov     eax,ebx
        call    com1_puthex
        movzx   eax,byte [video_gpu_dirty]
        call    com1_puthex
        mov     eax,[video_damage_bytes]
        call    com1_puthex
        mov     rax,rdi
        sub     rax,[video_shadow_ptr]
        call    com1_puthex
        jmp     $
.name db 'Test',0
.ok db 'STACK-REPLAY-OK',13,10,0
.bad db 'STACK-REPLAY-FAIL ',0
