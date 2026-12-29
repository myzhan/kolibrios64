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
        ; Capture the foreground, then change a background source pixel
        ; whose complete projected footprint is hidden under the grab.
        mov     [app_window_drag_owner],rbp
        call    app_window_raise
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
        call    app_window_raise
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
