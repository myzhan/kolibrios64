; 4K pitch, a clipped backing with a different pitch, unaligned left edge
; and incomplete last band and column. No changes may escape the client.
fixture_client_tiles:
        app_enter
        push    qword [video_logical_width]
        push    qword [video_gpu_dirty]
        push    qword [video_canvas_ptr]
        mov     eax,[video_canvas_stride]
        push    rax
        movzx   eax,byte [video_gop_seeded]
        push    rax
        sub     rsp,40
        lea     rbp,[fixture_layers-task_status]
        lea     rdi,[fixture_tile_pixels]
        mov     [rbp+window_pixels],rdi
        mov     dword [rbp+window_width],3835
        mov     dword [video_logical_width],3840
        mov     dword [video_logical_height],2160
        mov     dword [video_canvas_stride],3840*4
        mov     byte [video_gpu_online],0
        mov     byte [video_gpu_dirty],0
        mov     byte [video_gop_seeded],1
        mov     dword [fixture_tile_copied],0
        cld
        mov     ecx,3835*19
        mov     eax,0x7f352052
        rep     stosd
        lea     rdi,[fixture_tile_canvas]
        mov     [video_canvas_ptr],rdi
        mov     ecx,3840*24
        rep     stosd
        call    .render
        cmp     byte [video_gpu_dirty],0
        jne     .fail
        cmp     dword [fixture_tile_copied],0
        jne     .fail
        ; Include a change only in the reserved high byte, two adjacent
        ; tiles changing on different rows and the bottom right corner.
        xor     byte [fixture_tile_pixels+3],1
        xor     byte [fixture_tile_pixels+(120*16+7)*4+1],1
        xor     byte [fixture_tile_pixels+(7*3835+121*16+9)*4+2],1
        xor     byte [fixture_tile_pixels+(18*3835+3816)*4],1
        call    .render
        call    .parity
        jc      .fail
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     .fail
        cmp     dword [video_damage_bytes],(24+40)*4*8+16*4*3
        jne     .fail
        cmp     dword [video_damage_top],3
        jne     .fail
        cmp     dword [video_damage_end],22
        jne     .fail
        cmp     dword [video_damage_rows+3*VIDEO_ROW_BYTES+8],1920*4
        jne     .fail
        cmp     dword [video_damage_rows+21*VIDEO_ROW_BYTES],3808*4
        jne     .fail
        ; A redundant repaint before presentation must preserve all damage.
        call    .render
        cmp     dword [fixture_tile_copied],48*8*4+9*3*4
        jne     .fail
        cmp     dword [video_damage_bytes],2240
        jne     .fail
        mov     byte [video_gpu_dirty],0
        mov     dword [fixture_tile_copied],0
        lea     rdi,[fixture_tile_pixels]
        mov     ecx,3835*19
        mov     eax,0x99999999
        rep     stosd
        call    .render
        call    .parity
        jc      .fail
        cmp     dword [video_damage_bytes],3824*19*4
        jne     .fail
        cmp     dword [fixture_tile_copied],3817*19*4
        jne     .fail
        lea     rsi,[.ok]
        call    com1_puts
.fail:
        add     rsp,40
        pop     rax
        mov     [video_gop_seeded],al
        pop     rax
        mov     [video_canvas_stride],eax
        pop     qword [video_canvas_ptr]
        pop     qword [video_gpu_dirty]
        pop     qword [video_logical_width]
        app_leave
        ret
.render:
        mov     r10d,5
        mov     r11d,3
        mov     r8d,3817
        mov     r9d,19
        jmp     app_client_surface
.parity:
        lea     rdi,[fixture_tile_canvas]
        lea     rsi,[fixture_tile_pixels]
        mov     eax,0x7f352052
        mov     ecx,3840*3+5
        repe    scasd
        jne     .bad
        mov     edx,19
.row:
        mov     ecx,3817
        repe    cmpsd
        jne     .bad
        add     rsi,18*4
        mov     ecx,23
        repe    scasd
        jne     .bad
        dec     edx
        jnz     .row
        mov     ecx,3840*2-5
        repe    scasd
        jne     .bad
        clc
        ret
.bad:
        stc
        ret
.ok db 'CLIENT-TILES-OK',13,10,0
