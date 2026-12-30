; One real compositor stripe with distinct, unaligned backing and canvas
; pitches. Check cold classification, truncated edges, an unchanged
; repaint, all five YMMs, and both the copy and retain bit planes.
wide_tiles:
        app_enter
        mov     r15d,17
        lea     rax,[wide_src]
        mov     [video_tile_source],rax
        lea     rax,[wide_dst]
        mov     [video_tile_target],rax
        mov     dword [video_tile_pitch],89*4
        mov     dword [video_canvas_stride],93*4
        mov     dword [video_tile_width],83
        mov     dword [video_tile_left],0
        mov     dword [video_tile_top],0
        mov     dword [app_motion_stride],5*8
        mov     dword [app_motion_pitch],4
        mov     dword [app_motion_plane],8
        mov     dword [app_motion_right],64
        lea     rax,[wide_colors]
        mov     [app_motion_capture],rax
        lea     rax,[wide_maps]
        mov     [app_motion_record],rax
        lea     rdi,[video_damage_rows]
        xor     eax,eax
        mov     ecx,VIDEO_ROW_BYTES*11/8
        rep     stosq
        repeat 5,n:0
                vmovdqu ymm#n,[wide_cases+n*32]
        end repeat
        xor     r12d,r12d
        mov     r13d,11
        xor     r14d,r14d
        call    app_tile_range
        cmp     dword [wide_classes],5
        jne     wide_fail
        cmp     dword [wide_maps],3
        jne     wide_fail
        cmp     dword [wide_maps+8],28
        jne     wide_fail
        cmp     dword [app_motion_gain],1024
        jne     wide_fail
        lea     rsi,[wide_colors]
        lea     rdi,[wide_expected_colors]
        mov     ecx,5
        repe    cmpsq
        jne     wide_fail
        lea     rsi,[wide_dst]
        lea     rdi,[wide_expected_dst]
        mov     ecx,93*11
        repe    cmpsd
        jne     wide_fail
        mov     qword [app_motion_capture],0
        mov     qword [app_motion_record],0
        mov     dword [wide_rows],0
        call    app_tile_range
        cmp     dword [wide_rows],5*11
        jne     wide_fail
        cmp     dword [video_tile_gain],0
        jne     wide_fail
        repeat 5,n:0
                vmovdqu [wide_saved+n*32],ymm#n
        end repeat
        lea     rsi,[wide_saved]
        lea     rdi,[wide_cases]
        mov     ecx,160/8
        repe    cmpsq
        jne     wide_fail
        app_leave
        ret
