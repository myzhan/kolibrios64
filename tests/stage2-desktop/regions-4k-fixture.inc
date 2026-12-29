; Exercise producer -> sparse client regions -> 4K projection with real
; drawing syscalls. RBP points to fixture_scale_4k's 257x153 client.
fixture_regions_4k:
        app_enter
        push    qword [app_window_running]
        push    qword [app_blit_count]
        push    qword [app_stage]
        movzx   eax,byte [desktop_scene_changed]
        push    rax
        sub     rsp,32
        mov     [app_window_running],rbp
        mov     byte [rbp+window_dirty],0
        mov     qword [app_blit_count],0
        lea     r12,[fixture_draw_frame]
        ; Opposite corners of the fitted area. Old bounding box processing
        ; inspected the whole image including the static space between them.
        mov     qword [r12+CPU_FRAME_RDI],SYSTEM_PUT_PIXEL
        mov     qword [r12+CPU_FRAME_R10],DRAW_INVERT
        mov     rcx,r12
        call    app_h_system
        mov     qword [r12+CPU_FRAME_RSI],256
        mov     qword [r12+CPU_FRAME_RDX],152
        mov     rcx,r12
        call    app_h_system
        cmp     byte [rbp+window_dirty],3
        jne     .bad
        call    .render
        cmp     eax,14*14+13*13
        jne     .bad
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     .bad
        call    .reference
        cmp     eax,3540*2108
        jne     .bad
        cmp     byte [video_gpu_dirty],0
        jne     .bad

        ; A decimal label clipped at top and left. Its four 6x9 cells
        ; cover [0,21) x [0,7), separate from the short line at bottom.
        mov     byte [rbp+window_dirty],0
        mov     qword [r12+CPU_FRAME_RDI],SYSTEM_DRAW_NUMBER
        mov     qword [r12+CPU_FRAME_RSI],-3*65536+65534
        mov     qword [r12+CPU_FRAME_RDX],DRAW_TEXT_BACKGROUND+0xaabbcc
        mov     qword [r12+CPU_FRAME_R10],1234
        mov     qword [r12+CPU_FRAME_R8],4 shl 16
        mov     rcx,r12
        call    app_h_system
        cmp     byte [rbp+window_dirty],2
        jne     .bad
        cmp     qword [rbp+window_damage_x],0
        jne     .bad
        cmp     dword [rbp+window_damage_x2],21
        jne     .bad
        cmp     dword [rbp+window_damage_y2],7
        jne     .bad
        mov     qword [r12+CPU_FRAME_RDI],SYSTEM_DRAW_LINE
        mov     qword [r12+CPU_FRAME_RSI],250*65536+300
        mov     qword [r12+CPU_FRAME_RDX],152*65536+152
        mov     qword [r12+CPU_FRAME_R10],DRAW_INVERT
        mov     rcx,r12
        call    app_h_system
        cmp     byte [rbp+window_dirty],3
        jne     .bad
        call    .render
        cmp     eax,((21*3540+256)/257)*((7*2108+152)/153)+(7*3540/257)*13
        jne     .bad
        call    .reference
        cmp     byte [video_gpu_dirty],0
        jne     .bad

        ; Reversed steep segments, crossed by a shallow diagonal. Keep
        ; their continuous 16.16 steps when splitting damage into groups.
        mov     byte [rbp+window_dirty],0
        mov     qword [r12+CPU_FRAME_RSI],120*65536+20
        mov     qword [r12+CPU_FRAME_RDX],152*65536+1
        mov     rcx,r12
        call    app_h_system
        mov     qword [r12+CPU_FRAME_RSI],10*65536+252
        mov     qword [r12+CPU_FRAME_RDX],145*65536+2
        mov     rcx,r12
        call    app_h_system
        cmp     qword [app_blit_count],6
        jne     .bad
        call    .render
        test    eax,eax
        jz      .bad
        cmp     eax,3540*2108/2
        ja      .bad
        call    .reference
        cmp     byte [video_gpu_dirty],0
        jne     .bad

        ; Two 10x10 writes offset by four on each axis cover 164
        ; unique source pixels, not their enclosing 14x14 rectangle.
        mov     byte [rbp+window_dirty],0
        xor     r10d,r10d
        xor     r11d,r11d
        mov     r8d,10
        mov     r9d,10
        call    app_window_present
        mov     r10d,4
        mov     r11d,4
        mov     r8d,10
        mov     r9d,10
        call    app_window_present
        cmp     byte [rbp+window_dirty],3
        jne     .bad
        call    .render
        ; ceil(4,10,14 times the fit ratios) gives (56,138,193)
        ; along both axes. The overlapping square is sampled once.
        cmp     eax,138*138+(193-56)*(193-56)-(138-56)*(138-56)
        jne     .bad
        cmp     byte [video_gpu_dirty],0
        jne     .bad

        ; The ninth point is isolated. Merge the first two old points
        ; separated by one pixel, not the newcomer with its nearest peer.
        mov     byte [rbp+window_dirty],0
        lea     rsi,[.points]
        mov     edi,9
.point:
        mov     r10d,[rsi]
        mov     r11d,[rsi+4]
        imul    eax,r11d,257
        add     eax,r10d
        xor     dword [fixture_scale_source+rax*4],0xabcdef
        mov     r8d,1
        mov     r9d,1
        call    app_window_present
        add     rsi,8
        dec     edi
        jnz     .point
        cmp     byte [rbp+window_dirty],APP_DAMAGE_LIMIT+1
        jne     .bad
        cmp     dword [rbp+window_damage_x2],3
        jne     .bad
        call    .render
        cmp     eax,10*14*14
        ja      .bad
        call    .reference
        cmp     byte [video_gpu_dirty],0
        jne     .bad
        lea     rsi,[.ok]
        jmp     .report
.bad:
        lea     rsi,[.fail]
.report:
        call    com1_puts
        add     rsp,32
        pop     rax
        mov     [desktop_scene_changed],al
        pop     qword [app_stage]
        pop     qword [app_blit_count]
        pop     qword [app_window_running]
        app_leave
        ret
.reference:
        mov     byte [rbp+window_dirty],1
.render:
        sub     rsp,40
        mov     byte [video_gpu_dirty],0
        mov     dword [fixture_replay_pixels],0
        xor     ecx,ecx
        call    app_client_update
        mov     eax,[fixture_replay_pixels]
        add     rsp,40
        ret
.points dd 0,0, 2,0, 50,10, 100,50, 150,50, 100,100, 200,90, 0,80, 256,152
.ok db 'REGIONS-4K-OK',13,10,0
.fail db 'REGIONS-4K-FAIL',13,10,0
