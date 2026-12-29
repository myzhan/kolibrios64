; Replace the canvas for the duration of this test. Give every background
; pixel a unique value. Paint over each window so a missed restore is visible.
fixture_drag_cache:
        app_enter
        push    qword [app_window_front]
        push    qword [desktop_work_top]
        push    qword [video_canvas_ptr]
        mov     eax,[video_canvas_stride]
        push    rax
        sub     rsp,32
        mov     dword [desktop_work_top],0
        mov     dword [desktop_work_bottom],80
        lea     rdi,[fixture_drag_target]
        mov     [video_canvas_ptr],rdi
        mov     dword [video_canvas_stride],64*4
        mov     ecx,64*80
        cld
.fill:
        mov     eax,ecx
        stosd
        loop    .fill
        lea     rdi,[fixture_layers]
        xor     eax,eax
        mov     ecx,FIXTURE_BYTES
        rep     stosb
        lea     rbp,[fixture_layers-task_status]
        mov     [app_window_front],rbp
        mov     dword [rbp+window_width],12
        mov     dword [rbp+window_height],29-APP_WINDOW_TITLE_H
        mov     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        lea     r12,[.positions]
.move:
        mov     eax,[r12]
        mov     [rbp+window_left],eax
        mov     eax,[r12+4]
        mov     [rbp+window_top],eax
        lea     rax,[.positions]
        cmp     r12,rax
        jne     .scroll
        call    app_drag_save
        cmp     [app_drag_saved],rbp
        jne     .fail
        jmp     .verify
.scroll:
        call    app_drag_scroll
        jc      .fail
.verify:
        lea     rdi,[fixture_drag_target]
        mov     ecx,64*80
        xor     edx,edx
.row:
        xor     eax,eax
.pixel:
        mov     r8d,eax
        sub     r8d,[r12]
        cmp     r8d,12
        jae     .check
        mov     r9d,edx
        sub     r9d,[r12+4]
        cmp     r9d,29
        jae     .check
        mov     dword [rdi],-1
        jmp     .next
.check:
        cmp     ecx,[rdi]
        jne     .fail
.next:
        add     rdi,4
        dec     ecx
        inc     eax
        cmp     eax,64
        jb      .pixel
        inc     edx
        cmp     edx,80
        jb      .row
        add     r12,8
        lea     rax,[.end]
        cmp     r12,rax
        jb      .move
        inc     dword [rbp+window_width]
        call    app_drag_scroll
        jnc     .fail
        lea     rsi,[.ok]
        call    com1_puts
.fail:
        call    app_drag_release
        add     rsp,32
        pop     rax
        mov     [video_canvas_stride],eax
        pop     qword [video_canvas_ptr]
        pop     qword [desktop_work_top]
        pop     qword [app_window_front]
        app_leave
        ret
.ok db 'DRAG-CACHE-OK',13,10,0
.positions:
        dd 19,18, 20,18, 20,19, 17,14, 15,16, 23,12, 32,24, 38,35
        dd 45,48, 52,51, 0,0, 0,0, 12,0, 12,29, 14,0, 52,4, 19,18
.end:
