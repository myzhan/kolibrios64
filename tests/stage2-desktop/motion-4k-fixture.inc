; Split the unused 4K shadow at row 1120. Use a large packed source with
; a clipped pitch and a short last band. Verify both the number of real
; comparisons and every destination pixel after each translation.
fixture_motion_4k:
        app_enter
        cmp     dword [app_drag_mapped],0
        jne     .bad
        mov     dword [app_drag_w],3817
        mov     dword [app_drag_h],997+APP_WINDOW_TITLE_H
        call    app_motion_reserve
        cmp     qword [app_motion_maps],0
        je      .bad
        mov     dword [rbp+window_width],3821
        mov     dword [rbp+window_height],997
        mov     byte [rbp+window_dirty],0
        mov     rdi,[video_canvas_ptr]
        lea     rax,[rdi+3840*1120*4]
        mov     [rbp+window_pixels],rax
        mov     ecx,3840*2160
        mov     eax,0xac880099
        cld
        rep     stosd
        ; Only one byte in the reserved channel varies. Both copies of
        ; that pixel stay in one tile on positive motion, two on reversal.
        mov     rdi,[rbp+window_pixels]
        xor     byte [rdi+(423*3821+987)*4+3],1
        mov     r12d,2
        mov     r13d,40
        call    .paint
        mov     dword [app_motion_dx],4
        mov     dword [app_motion_dy],2
        mov     r12d,6
        mov     r13d,42
        call    .cold
        ; The first arriving strips happened to match. Force a real
        ; change outside the preceding client on the same displacement.
        mov     rax,[video_canvas_ptr]
        xor     dword [rax+(45*3840+3826)*4],0x334455
        xor     dword [rax+(1040*3840+50)*4],0xabcdef
        mov     r12d,10
        mov     r13d,44
        mov     r15d,238*124-1
        call    .warm
        mov     dword [app_motion_dx],-4
        mov     dword [app_motion_dy],-2
        mov     r12d,6
        mov     r13d,42
        call    .cold
        mov     r12d,2
        mov     r13d,40
        mov     r15d,237*123-2
        call    .warm
        ; A nonadjacent reuse must survive the direction change.
        mov     dword [app_motion_dx],4
        mov     dword [app_motion_dy],2
        mov     r12d,6
        mov     r13d,42
        mov     r15d,238*124-1
        call    .warm
        call    app_drag_release
        cmp     qword [video_drag_paints],5
        jne     .bad
        cmp     qword [video_drag_reused],3
        jne     .bad
        cmp     qword [video_drag_candidates],5*3817*997*4
        jne     .bad
        cmp     qword [video_drag_skipped],(2*(238*124-1)+237*123-2)*512
        jne     .bad
        lea     rsi,[.ok]
        call    com1_puts
        app_leave
        ret
.cold:
        xor     r15d,r15d
.warm:
        sub     rsp,40
        mov     dword [fixture_compared],0
        mov     dword [video_tile_helpers],0
        call    app_motion_begin
        imul    eax,r15d,16*8*4
        cmp     eax,[app_motion_omitted]
        jne     .bad
        call    .paint
        call    app_motion_end
        mov     eax,239*125
        sub     eax,r15d
        cmp     eax,[fixture_compared]
        jne     .bad
        test    r15d,r15d
        jnz     .limited
        cmp     dword [video_tile_helpers],0
        je      .bad
        jmp     .ok_paint
.limited:
        ; Less than 512 KiB of comparisons remain, so no helper IPIs.
        cmp     dword [video_tile_helpers],0
        jne     .bad
.ok_paint:
        add     rsp,40
        ret
.paint:
        sub     rsp,40
        mov     byte [video_gpu_dirty],0
        mov     r10d,r12d
        mov     r11d,r13d
        mov     r8d,3817
        mov     r9d,997
        call    app_client_surface
        imul    edi,r13d,3840*4
        add     rdi,[video_canvas_ptr]
        lea     rdi,[rdi+r12*4]
        mov     rsi,[rbp+window_pixels]
        mov     edx,997
        cld
.row:
        mov     ecx,3817
        repe    cmpsd
        jne     .bad
        add     rsi,4*4
        add     rdi,23*4
        dec     edx
        jnz     .row
        add     rsp,40
        ret
.bad:
        lea     rsi,[.fail]
        call    com1_puts
        mov     eax,[fixture_compared]
        call    com1_puthex
        mov     eax,[app_motion_omitted]
        call    com1_puthex
        mov     eax,r15d
        call    com1_puthex
        jmp     $
.ok db 'MOTION-4K-OK',13,10,0
.fail db 'MOTION-4K-FAIL ',0
