; Test every hotspot in the bottom-right sprite-sized area. Read the
; union of all possible reflected rectangles, including untouched pixels.
EDGE_W = 2*DESKTOP_SPRITE_W-1
EDGE_H = 2*DESKTOP_SPRITE_H-1
fixture_cursor_edges:
        app_enter
        push    qword [video_gpu_dirty]
        push    qword [input_mouse_x]
        push    qword [input_mouse_y]
        movzx   eax,byte [video_gop_seeded]
        push    rax
        sub     rsp,32
        call    app_window_erase_pointer
        mov     byte [video_gpu_online],0
        mov     byte [video_gop_seeded],1
        lea     rcx,[fixture_tile_pixels]
        call    .read
        mov     r13d,DESKTOP_SPRITE_H
.height:
        mov     r12d,DESKTOP_SPRITE_W
.width:
        mov     byte [video_gpu_dirty],0
        mov     eax,[video_logical_width]
        sub     eax,r12d
        mov     [input_mouse_x],rax
        mov     eax,[video_logical_height]
        sub     eax,r13d
        mov     [input_mouse_y],rax
        mov     byte [app_cursor_dirty],1
        call    app_window_sync_pointer
        mov     eax,[input_mouse_x]
        cmp     [desktop_cursor_x],eax
        jne     .fail
        cmp     r12d,DESKTOP_SPRITE_W
        je      .left
        sub     eax,DESKTOP_SPRITE_W-1
.left:
        cmp     [app_cursor_saved_x],eax
        jne     .fail
        ; Damage spans round both ends out to eight-pixel boundaries.
        and     eax,7
        lea     ebp,[rax+DESKTOP_SPRITE_W+7]
        and     ebp,-8
        imul    ebp,DESKTOP_SPRITE_H*4
        mov     eax,[input_mouse_y]
        cmp     [desktop_cursor_y],eax
        jne     .fail
        cmp     r13d,DESKTOP_SPRITE_H
        je      .top
        sub     eax,DESKTOP_SPRITE_H-1
.top:
        cmp     [app_cursor_saved_y],eax
        jne     .fail
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     .fail
        cmp     ebp,[video_damage_bytes]
        jne     .fail
        lea     rcx,[fixture_tile_canvas]
        call    .read
        lea     rsi,[fixture_tile_pixels]
        lea     rdi,[fixture_tile_canvas]
        xor     r8d,r8d
.row:
        xor     r9d,r9d
.pixel:
        lodsd
        ; Recover source coordinates relative to the hotspot, using
        ; only the original, unreflected palette indices as the oracle.
        lea     edx,[r13+r8-EDGE_H]
        cmp     r13d,DESKTOP_SPRITE_H
        je      .sy
        neg     edx
.sy:
        cmp     edx,DESKTOP_SPRITE_H
        jae     .compare
        lea     ecx,[r12+r9-EDGE_W]
        cmp     r12d,DESKTOP_SPRITE_W
        je      .sx
        neg     ecx
.sx:
        cmp     ecx,DESKTOP_SPRITE_W
        jae     .compare
        imul    edx,DESKTOP_SPRITE_W
        add     edx,ecx
        movzx   edx,byte [desktop_cursor_sprite+rdx]
        test    edx,edx
        jz      .compare
        mov     eax,[desktop_cursor_palette+rdx*4-4]
.compare:
        scasd
        jne     .fail
        inc     r9d
        cmp     r9d,EDGE_W
        jb      .pixel
        inc     r8d
        cmp     r8d,EDGE_H
        jb      .row
        mov     byte [video_gpu_dirty],0
        call    app_window_erase_pointer
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        jne     .fail
        cmp     ebp,[video_damage_bytes]
        jne     .fail
        lea     rcx,[fixture_tile_canvas]
        call    .read
        lea     rsi,[fixture_tile_pixels]
        lea     rdi,[fixture_tile_canvas]
        mov     ecx,EDGE_W*EDGE_H
        repe    cmpsd
        jne     .fail
        dec     r12d
        jnz     .width
        dec     r13d
        jnz     .height
        lea     rsi,[.ok]
        jmp     .report
.fail:
        lea     rsi,[.bad]
.report:
        call    com1_puts
        add     rsp,32
        pop     rax
        mov     [video_gop_seeded],al
        pop     qword [input_mouse_y]
        pop     qword [input_mouse_x]
        pop     qword [video_gpu_dirty]
        mov     byte [app_cursor_dirty],1
        call    app_window_sync_pointer
        app_leave
        ret
.read:
        sub     rsp,40
        mov     edx,[video_logical_width]
        sub     edx,EDGE_W
        mov     r8d,[video_logical_height]
        sub     r8d,EDGE_H
        mov     r9d,EDGE_W
        mov     dword [rsp+32],EDGE_H
        call    video_readback_rect
        add     rsp,40
        ret
.ok db 'CURSOR-EDGE-OK',13,10,0
.bad db 'CURSOR-EDGE-FAIL',13,10,0
