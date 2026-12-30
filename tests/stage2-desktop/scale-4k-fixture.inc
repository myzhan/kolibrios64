; Before the first 4K seed, use the empty shadow as the destination.
; The full renderer is the independent oracle. A second full-client
; request must compare equal on every CPU, then a one-pixel mutation
; must repair exactly its 13x13 footprint (16 aligned pixels per row).
fixture_scale_4k:
        cmp     dword [video_logical_width],3840
        jne     .skip
        cmp     dword [video_logical_height],2160
        jne     .skip
        cmp     byte [app_smp_enabled],1
        jne     .skip
        cmp     qword [app_smp_pending_cpu],0
        jne     .skip
        cmp     byte [fixture_scale_checked],0
        jne     .skip
        mov     byte [fixture_scale_checked],1
        app_enter
        push    qword [app_work_left]
        push    qword [app_work_width]
        push    qword [video_canvas_ptr]
        mov     eax,[video_tile_helpers]
        push    rax
        movzx   eax,byte [video_gpu_dirty]
        push    rax
        sub     rsp,40
        mov     dword [app_work_left],0
        mov     dword [app_work_top],0
        mov     dword [app_work_width],3840
        mov     dword [app_work_height],2132
        mov     rax,[video_shadow_ptr]
        mov     [video_canvas_ptr],rax
        ; Initialize the margins of this scratch frame for the full
        ; replay reference. The ordinary fitted draw fills only its image.
        mov     rdi,rax
        mov     ecx,[video_canvas_stride]
        imul    ecx,2160
        shr     ecx,3
        xor     eax,eax
        cld
        rep     stosq
        lea     rbp,[fixture_scale_task-window_mode]
        mov     byte [rbp+window_mode],APP_WINDOW_MAX
        mov     byte [rbp+window_dirty],1
        mov     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        mov     dword [rbp+window_width],257
        mov     dword [rbp+window_height],153
        lea     rdi,[fixture_scale_source]
        mov     [rbp+window_pixels],rdi
        mov     ecx,257*153
        cld
.pattern:
        imul    eax,ecx,0x9e3779b1
        stosd
        loop    .pattern
        call    app_window_draw_client
        mov     byte [video_gop_seeded],1
        mov     dword [video_tile_helpers],0
        mov     byte [video_gpu_dirty],0
        xor     ecx,ecx
        call    app_client_update
        cmp     byte [video_gpu_dirty],0
        jne     .bad
        cmp     dword [video_tile_helpers],0
        je      .bad
        xor     dword [fixture_scale_source+(76*257+128)*4],0x80000000
        mov     byte [rbp+window_dirty],2
        mov     dword [rbp+window_damage_x],128
        mov     dword [rbp+window_damage_x2],129
        mov     dword [rbp+window_damage_y],76
        mov     dword [rbp+window_damage_y2],77
        xor     ecx,ecx
        call    app_client_update
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     .bad
        cmp     dword [video_damage_top],1072
        jne     .bad
        cmp     dword [video_damage_end],1085
        jne     .bad
        cmp     dword [video_damage_bytes],832
        jne     .bad
        mov     rdi,[video_canvas_ptr]
        add     rdi,(1072*3840+1914)*4
        mov     eax,[fixture_scale_source+(76*257+128)*4]
        mov     edx,13
.check:
        mov     ecx,13
        repe    scasd
        jne     .bad
        add     rdi,(3840-13)*4
        dec     edx
        jnz     .check
        ; Any omitted or stray pixel inside the fit would be repaired.
        mov     byte [rbp+window_dirty],1
        mov     byte [video_gpu_dirty],0
        xor     ecx,ecx
        call    app_client_update
        cmp     byte [video_gpu_dirty],0
        jne     .bad
        ; Two former 200x132 upper windows overlap by 100 columns.
        ; A 100x132 blocker still covers their left edge. A lower title
        ; crosses their union and another is far away. The source's 13x13
        ; damage must get projected without filling the intervening gap.
        mov     qword [rbp+window_tid],3
        ; Another source change lands inside both an exposure and the
        ; first title. It must not increase the sampled union.
        mov     byte [rbp+window_dirty],3
        mov     dword [rbp+window_damage_more],6
        mov     dword [rbp+window_damage_more+4],8
        mov     dword [rbp+window_damage_more+8],7
        mov     dword [rbp+window_damage_more+12],9
        xor     dword [fixture_scale_source+(8*257+6)*4],0x00331122
        xor     dword [fixture_scale_source+(76*257+128)*4],0x00112233
        mov     rdi,[video_canvas_ptr]
        ; A hidden sentinel in the matte must survive. A second one
        ; in the exposed matte must be restored to pure black.
        mov     dword [rdi+(143*3840+80)*4],0xabcdef
        mov     dword [rdi+(143*3840+110)*4],0xffaa
        xor     dword [rdi+(143*3840+208)*4],0xffffffff
        xor     dword [rdi+(234*3840+276)*4],0xffffffff
        xor     dword [rdi+(915*3840+880)*4],0xffffffff
        lea     rsi,[.geometry]
        lea     rdi,[app_old_rects]
        mov     ecx,6
        rep     movsq
        lea     rdi,[app_old_owners]
        mov     ecx,6
        rep     movsq
        lea     rdi,[app_title_rects]
        mov     ecx,4
        rep     movsq
        lea     rdi,[app_window_covers]
        mov     ecx,2
        rep     movsq
        mov     dword [app_old_bytes],48
        mov     dword [app_title_bytes],32
        mov     dword [fixture_replay_pixels],0
        mov     byte [app_replaying],1
        mov     ecx,16
        call    app_replay_client
        mov     byte [app_replaying],0
        mov     dword [app_title_bytes],0
        mov     dword [app_old_bytes],0
        call    app_replay_track
        cmp     dword [fixture_replay_pixels],200*132+200*24+13*13
        jne     .bad
        mov     rdi,[video_canvas_ptr]
        cmp     dword [rdi+(143*3840+80)*4],0xabcdef
        jne     .bad
        cmp     dword [rdi+(143*3840+110)*4],0
        jne     .bad
        mov     dword [rdi+(143*3840+80)*4],0
        cmp     dword [app_window_covers],0
        jne     .bad
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     .bad
        ; Force the previous full-client path with the same current
        ; blocker. Compare the entire viewport, including both margins.
        mov     byte [rbp+window_dirty],1
        mov     byte [video_gpu_dirty],0
        mov     dword [fixture_replay_pixels],0
        mov     byte [app_replaying],1
        mov     ecx,16
        call    app_client_update
        mov     byte [app_replaying],0
        cmp     dword [fixture_replay_pixels],3840*2108-100*132
        jne     .bad
        cmp     byte [video_gpu_dirty],0
        jne     .bad
        ; Compare the retained image against an unconstrained full scan.
        mov     byte [rbp+window_dirty],1
        mov     byte [video_gpu_dirty],0
        xor     ecx,ecx
        call    app_client_update
        cmp     byte [video_gpu_dirty],0
        jne     .bad
        call    fixture_regions_4k
        call    fixture_motion_4k
        call    fixture_upload_4k
        lea     rsi,[.ok]
        jmp     .report
.bad:
        lea     rsi,[.fail]
.report:
        call    com1_puts
        mov     byte [video_gop_seeded],0
        add     rsp,40
        pop     rax
        mov     [video_gpu_dirty],al
        pop     rax
        mov     [video_tile_helpers],eax
        pop     qword [video_canvas_ptr]
        pop     qword [app_work_width]
        pop     qword [app_work_left]
        app_leave
.skip:
        ret
.geometry:
        dd 0,120,200,252, 100,120,300,252, 0,0,3840,2132
        dq 1,APP_WINDOW_NORMAL, 2,APP_WINDOW_NORMAL, 3,APP_WINDOW_MAX
        dd 100,120,300,144, 792,900,992,924
        dd 0,120,100,252
.ok db 'REPLAY-4K-OK',13,10,'SCALE-4K-OK',13,10,0
.fail db 'SCALE-4K-FAIL',13,10,0
