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
        call    .motion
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
; Use a live grab and a stationary dock. Leave the desktop between
; steps untouched so the reference cannot silently repair old damage.
.motion:
        sub     rsp,40
        movzx   eax,byte [app_tasks_ready]
        mov     [rsp+32],eax
        mov     byte [app_tasks_ready],1
        mov     dword [desktop_dock+DOCK_EDGE],DOCK_BOTTOM
        call    desktop_dock_layout
        mov     byte [dock_visible],1
        mov     dword [dock_hover_index],-1
        mov     rdi,[r12+window_pixels]
        mov     ecx,200*108
        mov     eax,0x7fe12b34
        cld
        rep     stosd
        mov     [app_window_drag_owner],r12
        mov     byte [app_window_dirty],1
        call    app_window_flush
        cmp     [app_drag_saved],r12
        jne     .fail
        cmp     dword [app_overlay_count],1
        jne     .fail
        mov     dword [fixture_overlay_paints],0
        ; Save the original finished title independently of the cache.
        mov     dword [fixture_title_hits],0
        mov     dword [fixture_title_draws],0
        lea     rcx,[fixture_title_pixels]
        mov     edx,[r12+window_left]
        mov     r8d,[r12+window_top]
        mov     r9d,200
        sub     rsp,48
        mov     dword [rsp+32],APP_WINDOW_TITLE_H
        call    video_readback_rect
        add     rsp,48
        test    eax,eax
        jnz     .fail
        mov     byte [app_motion_pending],1
        mov     qword [video_drag_paints],99
        mov     rbp,r12
        mov     dword [rbp+window_grab_x],0
        mov     dword [rbp+window_grab_y],0
        mov     ecx,[rbp+window_left]
        mov     edx,[rbp+window_top]
        call    app_window_drag
        cmp     qword [video_drag_paints],99
        jne     .fail
        mov     ecx,[rbp+window_left]
        mov     edx,[rbp+window_top]
        add     ecx,4
        add     edx,2
        call    app_window_drag
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        cmp     qword [video_drag_paints],1
        jne     .fail
        cmp     dword [app_motion_count],1
        jne     .fail
        cmp     dword [app_motion_credit],12*13*16*8*4
        jne     .fail
        ; A background client writes under the grab in the same pass.
        mov     rax,[r13+window_pixels]
        xor     dword [rax+4],0x3377
        mov     byte [r13+window_dirty],1
        call    .move
        cmp     dword [app_motion_count],1
        jne     .fail
        ; A stationary owner update must invalidate both the original
        ; pixel and its translated position before the next move.
        mov     rax,[r12+window_pixels]
        xor     dword [rax+(40*200+48)*4],0xff
        mov     byte [r12+window_dirty],2
        mov     dword [r12+window_damage_x],48
        mov     dword [r12+window_damage_y],40
        mov     dword [r12+window_damage_x2],49
        mov     dword [r12+window_damage_y2],41
        call    app_window_flush
        cmp     dword [app_motion_count],1
        jne     .fail
        cmp     dword [app_motion_credit],154*512
        jne     .fail
        call    .move
        ; Two disjoint writes accompany the next move. The second is
        ; in the clipped tail, but its translated tile is complete.
        mov     rax,[r12+window_pixels]
        xor     dword [rax+(80*200+128)*4],0x77000000
        xor     dword [rax+(104*200+193)*4],0x37
        mov     byte [r12+window_dirty],3
        mov     dword [r12+window_damage_x],128
        mov     dword [r12+window_damage_y],80
        mov     dword [r12+window_damage_x2],129
        mov     dword [r12+window_damage_y2],81
        mov     dword [r12+window_damage_more],193
        mov     dword [r12+window_damage_more+4],104
        mov     dword [r12+window_damage_more+8],194
        mov     dword [r12+window_damage_more+12],105
        call    .move
        cmp     dword [app_motion_credit],151*512
        jne     .fail
        ; Repeat the same motion while the foreground changes again.
        mov     rax,[r12+window_pixels]
        xor     dword [rax+(90*200+142)*4],0x77
        mov     byte [r12+window_dirty],1
        call    .move
        cmp     dword [app_motion_count],0
        jne     .fail
        ; Ignore stationary updates and background writes even when the
        ; owner is moving. Count cold, reused and invalidated paints.
        cmp     qword [video_drag_paints],5
        jne     .fail
        cmp     qword [video_drag_reused],3
        jne     .fail
        cmp     qword [video_drag_candidates],5*200*108*4
        jne     .fail
        cmp     qword [video_drag_skipped],(156+154+151)*512
        jne     .fail
        ; Fill and wrap the four-entry ring with distinct displacements.
        mov     r14d,1
.shift:
        add     [r12+window_left],r14d
        mov     dword [app_drag_moved],1
        mov     byte [video_gpu_dirty],0
        call    app_window_flush
        call    .check_title
        inc     r14d
        cmp     r14d,7
        jb      .shift
        cmp     dword [app_motion_count],APP_MOTION_SLOTS
        jne     .fail
        ; Five previously unseen deltas after the first comparison.
        ; A slot eviction must not discard the full color table.
        cmp     qword [video_drag_reused],3+5
        jne     .fail
        cmp     dword [fixture_overlay_paints],0
        jne     .fail
        cmp     dword [fixture_title_hits],11
        jne     .fail
        cmp     dword [fixture_title_draws],0
        jne     .fail
        ; Color setters can update grab text without changing geometry.
        ; A stale title must miss, render afresh, and be reusable again.
        xor     dword [app_colors+SC_GRAB_TEXT],0x00ffffff
        call    .move
        cmp     dword [fixture_title_draws],1
        jne     .fail
        lea     rsi,[fixture_title_pixels]
        lea     rdi,[app_skin_title]
        mov     ecx,200*APP_WINDOW_TITLE_H
        cld
        repe    cmpsd
        je      .fail
        call    .move
        cmp     dword [fixture_title_hits],12
        jne     .fail
        xor     dword [app_colors+SC_GRAB_TEXT],0x00ffffff
        call    .move
        cmp     dword [fixture_title_draws],2
        jne     .fail
        call    .check_title
        ; Enter and leave the dock. Each endpoint must unpeel it before
        ; capturing newly covered pixels or restoring the cached ones.
        mov     dword [r12+window_left],374
        mov     dword [r12+window_top],594
        call    .move
        cmp     dword [fixture_overlay_paints],1
        jne     .fail
        mov     dword [r12+window_left],44
        mov     dword [r12+window_top],78
        call    .move
        cmp     dword [fixture_overlay_paints],2
        jne     .fail
        mov     dword [desktop_dock+DOCK_EDGE],DOCK_DISABLED
        call    desktop_dock_update
        mov     qword [app_window_drag_owner],0
        call    .compare
        cmp     byte [app_drag_title_valid],0
        jne     .fail
        cmp     qword [app_motion_maps],0
        jne     .fail
        mov     rbp,r12
        lea     rdi,[fixture_tile_pixels]
        call    .window
        mov     byte [app_window_dirty],1
        call    app_window_flush
        mov     eax,[rsp+32]
        mov     [app_tasks_ready],al
        lea     rsi,[.motion_ok]
        call    com1_puts
        add     rsp,40
        ret
.move:
        add     dword [r12+window_left],4
        add     dword [r12+window_top],2
        mov     dword [app_drag_moved],1
        mov     byte [video_gpu_dirty],0
        sub     rsp,40
        call    app_window_flush
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     .fail
        cmp     [app_drag_saved],r12
        jne     .fail
        ; No old highlight or stale source pixel inside the moving client.
        mov     rsi,[r12+window_pixels]
        mov     eax,[r12+window_top]
        add     eax,APP_WINDOW_TITLE_H
        imul    eax,[video_canvas_stride]
        add     rax,[video_canvas_ptr]
        mov     edi,[r12+window_left]
        lea     rdi,[rax+rdi*4]
        mov     edx,108
        cmp     dword [r12+window_left],378
        jne     @f
        mov     edx,740-DOCK_CELL-596-APP_WINDOW_TITLE_H
@@:
        cld
.verify_move:
        mov     ecx,200
        repe    cmpsd
        jne     .fail
        add     rdi,4*(1024-200)
        dec     edx
        jnz     .verify_move
        add     rsp,40
        ret
.check_title:
        mov     eax,[r12+window_top]
        imul    eax,[video_canvas_stride]
        add     rax,[video_canvas_ptr]
        mov     edi,[r12+window_left]
        lea     rdi,[rax+rdi*4]
        lea     rsi,[fixture_title_pixels]
        mov     edx,APP_WINDOW_TITLE_H
        cld
.title_row:
        mov     ecx,200
        repe    cmpsd
        jne     .fail
        add     rdi,(1024-200)*4
        dec     edx
        jnz     .title_row
        ret
.motion_ok db 'MOTION-CACHE-OK',13,10,0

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
        mov     eax,[fixture_title_hits]
        call    com1_puthex
        mov     eax,[fixture_title_draws]
        call    com1_puthex
        mov     rax,[video_drag_paints]
        call    com1_puthex
        mov     rax,[video_drag_reused]
        call    com1_puthex
        mov     rax,[video_drag_candidates]
        call    com1_puthex
        mov     rax,[video_drag_skipped]
        call    com1_puthex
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
