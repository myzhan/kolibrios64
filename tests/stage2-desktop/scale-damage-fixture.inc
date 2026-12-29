; Sample partial source rectangles into the same tiny viewport as the
; full-render tests. The independent Python oracle checks every pixel.
fixture_scale_damage:
        app_enter
        push    qword [app_work_left]
        push    qword [app_work_width]
        push    qword [video_canvas_ptr]
        mov     eax,[video_canvas_stride]
        push    rax
        movzx   eax,byte [video_gpu_dirty]
        push    rax
        movzx   eax,byte [video_gop_seeded]
        push    rax
        sub     rsp,32
        mov     dword [app_work_left],4
        mov     dword [app_work_top],3
        mov     dword [app_work_width],19
        mov     dword [app_work_height],11+APP_WINDOW_TITLE_H
        lea     rax,[fixture_client_target]
        mov     [video_canvas_ptr],rax
        mov     dword [video_canvas_stride],32*4
        mov     byte [video_gop_seeded],1
        lea     rbp,[fixture_layers-task_status]
        mov     byte [rbp+window_mode],APP_WINDOW_MAX
        mov     byte [rbp+window_dirty],2
        lea     rax,[fixture_maximized.source]
        mov     [rbp+window_pixels],rax
        lea     r12,[.cases]
.next:
        cld
        mov     rsi,r12
        lodsd
        mov     [rbp+window_width],eax
        lodsd
        mov     [rbp+window_height],eax
        lea     rdi,[rbp+window_damage_x]
        mov     ecx,4
        rep     movsd
        lodsd
        mov     r13d,eax
        mov     r12,rsi
        lea     rdi,[fixture_client_target]
        mov     eax,0xaa004000
        mov     ecx,32*40
        rep     stosd
        mov     byte [video_gpu_dirty],0
        mov     dword [fixture_tile_copied],0
        xor     ecx,ecx
        call    app_client_update
        cmp     [fixture_tile_copied],r13d
        jne     .fail
        test    r13d,r13d
        jnz     .compare
        cmp     byte [video_gpu_dirty],0
        jne     .fail
.compare:
        mov     rsi,r12
        lea     rdi,[fixture_client_target]
        mov     ecx,32*40
        repe    cmpsd
        jne     .fail
        mov     r12,rsi
        mov     byte [video_gpu_dirty],0
        xor     ecx,ecx
        call    app_client_update
        cmp     byte [video_gpu_dirty],0
        jne     .fail
        cmp     [fixture_tile_copied],r13d
        jne     .fail
        lea     rax,[.end]
        cmp     r12,rax
        jb      .next
        lea     rsi,[.ok]
        call    com1_puts
.fail:
        add     rsp,32
        pop     rax
        mov     [video_gop_seeded],al
        pop     rax
        mov     [video_gpu_dirty],al
        pop     rax
        mov     [video_canvas_stride],eax
        pop     qword [video_canvas_ptr]
        pop     qword [app_work_width]
        pop     qword [app_work_left]
        app_leave
        ret
.ok db 'SCALE-DAMAGE-OK',13,10,0
.cases:
; GENERATED_SCALE
.end:
