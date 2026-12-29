; Before the first desktop frame, render into a private 32x40 canvas.
; The generated references include all margins, title space and padding.
fixture_maximized:
        app_enter
        push    qword [app_work_left]
        push    qword [app_work_width]
        push    qword [video_canvas_ptr]
        mov     eax,[video_canvas_stride]
        push    rax
        sub     rsp,32
        mov     dword [app_work_left],4
        mov     dword [app_work_top],3
        mov     dword [app_work_width],19
        mov     dword [app_work_height],11+APP_WINDOW_TITLE_H
        lea     rax,[fixture_client_target]
        mov     [video_canvas_ptr],rax
        mov     dword [video_canvas_stride],32*4
        lea     rbp,[fixture_client-window_mode]
        mov     byte [rbp+window_mode],APP_WINDOW_MAX
        lea     rax,[.source]
        mov     [rbp+window_pixels],rax
        lea     r12,[.cases]
.next:
        mov     eax,[r12]
        mov     [rbp+window_width],eax
        mov     eax,[r12+4]
        mov     [rbp+window_height],eax
        mov     al,[r12+8]
        mov     [rbp+window_composite],al
        mov     dword [fixture_resampled],0
        lea     rdi,[fixture_client_target]
        mov     eax,0xaa004000
        mov     ecx,32*40
        cld
        rep     stosd
        call    app_window_draw_client
        mov     eax,[fixture_resampled]
        cmp     eax,[r12+12]
        jne     .fail
        lea     rsi,[r12+16]
        lea     rdi,[fixture_client_target]
        mov     ecx,32*40
        repe    cmpsd
        jne     .fail
        mov     r12,rsi
        lea     rax,[.end]
        cmp     r12,rax
        jb      .next
        call    fixture_damage
        lea     rsi,[.pass]
        call    com1_puts
.fail:
        add     rsp,32
        pop     rax
        mov     [video_canvas_stride],eax
        pop     qword [video_canvas_ptr]
        pop     qword [app_work_width]
        pop     qword [app_work_left]
        app_leave
        ret
.pass db 'MAXIMIZED-CLIENT-OK',13,10,0
.source:
        repeat 33*20
                dd 0x55000000 + %
        end repeat
.cases:
; GENERATED_CASES
.end:
