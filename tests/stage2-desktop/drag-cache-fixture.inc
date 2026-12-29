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
        call    fixture_drag_motion
        jc      .fail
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
        call    fixture_drag_clients
        jc      .fail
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
        dd 45,48, 52,51, 0,0, 0,0, 12,0, 12,29, 14,0, 52,4, 19,18, 15,26
.end:

; A changing client crosses both circular seams of the grab, with an
; opaque window sandwiched in between. Compare every pixel before and
; after exposing the cached background, including the blocker's title.
fixture_drag_clients:
        app_enter
        push    qword [app_window_order]
        movzx   eax,byte [video_gpu_dirty]
        push    rax
        sub     rsp,32
        cld
        lea     rdi,[fixture_layers+FIXTURE_BYTES]
        mov     ecx,2*FIXTURE_BYTES
        xor     eax,eax
        rep     stosb
        mov     [app_window_order],rbp
        lea     rbx,[rbp+FIXTURE_BYTES]
        lea     rsi,[rbx+FIXTURE_BYTES]
        mov     [rbp+window_behind],rbx
        mov     [rbx+window_behind],rsi
        mov     byte [rbp+task_status],APP_TASK_WINDOW
        mov     byte [rbx+task_status],APP_TASK_WINDOW
        mov     byte [rsi+task_status],APP_TASK_WINDOW
        mov     byte [rbp+window_layer],WINDOW_LAYER_NORMAL
        mov     byte [rbx+window_layer],WINDOW_LAYER_NORMAL
        mov     byte [rsi+window_layer],WINDOW_LAYER_NORMAL
        mov     dword [rbx+window_left],21
        mov     dword [rbx+window_top],18
        mov     dword [rbx+window_width],3
        mov     dword [rbx+window_height],5
        mov     dword [rsi+window_left],6
        mov     dword [rsi+window_width],50
        mov     dword [rsi+window_height],40
        lea     rax,[.source]
        mov     [rsi+window_pixels],rax
        mov     byte [rsi+window_dirty],3
        mov     dword [rsi+window_damage_x],10
        mov     dword [rsi+window_damage_x2],15
        mov     dword [rsi+window_damage_y],4
        mov     dword [rsi+window_damage_y2],12
        mov     dword [rsi+window_damage_more],19
        mov     dword [rsi+window_damage_more+4],25
        mov     dword [rsi+window_damage_more+8],21
        mov     dword [rsi+window_damage_more+12],29
        mov     byte [video_gpu_dirty],0
        mov     r15d,WINDOW_LAYER_DESKTOP
        call    app_stack_update
        jc      .fail
        cmp     byte [video_gpu_dirty],0
        jne     .fail
        ; Expose both disjoint updates before a full client paint could
        ; conceal a failed cache write. The gap must retain its old value.
        mov     dword [rbp+window_left],52
        mov     dword [rbp+window_top],51
        call    app_drag_scroll
        jc      .fail
        cmp     dword [fixture_drag_target+4*(28*64+16)],55000001h+4*50+10
        jne     .fail
        cmp     dword [fixture_drag_target+4*(52*64+26)],55000001h+28*50+20
        jne     .fail
        cmp     dword [fixture_drag_target+4*(42*64+19)],64*80-42*64-19
        jne     .fail
        mov     dword [rbp+window_left],15
        mov     dword [rbp+window_top],26
        call    app_drag_scroll
        jc      .fail
        ; Restore the synthetic foreground after moving the cache back.
        lea     rdi,[fixture_drag_target+4*(26*64+15)]
        mov     edx,29
        mov     eax,-1
.paint:
        mov     ecx,12
        rep     stosd
        add     rdi,4*(64-12)
        dec     edx
        jnz     .paint
        mov     byte [video_gpu_dirty],1
        mov     byte [rsi+window_dirty],1
        call    app_stack_update
        jc      .fail
        mov     r12d,1
        call    .check
        jc      .fail
        mov     dword [rbp+window_left],52
        mov     dword [rbp+window_top],51
        call    app_drag_scroll
        jc      .fail
        xor     r12d,r12d
        call    .check
        jc      .fail
        mov     byte [rbx+window_layer],WINDOW_LAYER_TOP
        call    app_stack_update
        jnc     .fail
        xor     ecx,ecx
        jmp     .out
.fail:
        mov     ecx,1
.out:
        add     rsp,32
        pop     rax
        mov     [video_gpu_dirty],al
        pop     qword [app_window_order]
        app_leave
        bt      ecx,0
        ret

.check:
        lea     rdi,[fixture_drag_target]
        mov     ecx,64*80
        xor     edx,edx
.row:
        xor     eax,eax
.pixel:
        mov     r8d,-1
        test    r12d,r12d
        jz      .lower
        lea     r9d,[rax-15]
        cmp     r9d,12
        jae     .lower
        lea     r9d,[rdx-26]
        cmp     r9d,29
        jb      .compare
.lower:
        mov     r8d,ecx
        lea     r9d,[rax-6]
        cmp     r9d,50
        jae     .compare
        lea     r9d,[rdx-24]
        cmp     r9d,40
        jae     .compare
        lea     r10d,[rax-21]
        cmp     r10d,3
        jae     .client
        cmp     edx,47
        jb      .compare
.client:
        imul    r9d,50
        lea     r8d,[rax+r9+55000001h-6]
.compare:
        cmp     r8d,[rdi]
        jne     .bad
        add     rdi,4
        dec     ecx
        inc     eax
        cmp     eax,64
        jb      .pixel
        inc     edx
        cmp     edx,80
        jb      .row
        clc
        ret
.bad:
        stc
        ret
.source:
        repeat 50*40
                dd 55000000h+%
        end repeat

; A synthetic burst goes out and back to the last displayed pointer
; without a presentation slot. Geometry follows each accepted sample,
; while the saved pixels and software pointer remain untouched.
fixture_drag_motion:
        app_enter
        push    qword [app_cursor_input_x]
        push    qword [input_mouse_x]
        push    qword [input_mouse_y]
        push    qword [video_gop_next_frame]
        push    qword [app_window_drag_owner]
        push    qword [video_motion_start]
        sub     rsp,32
        mov     r12,[app_cursor_saved]
        mov     r13,[video_frame_count]
        mov     r14d,[fixture_drag_target]
        mov     [app_window_drag_owner],rbp
        mov     qword [video_gop_next_frame],-1
        mov     dword [app_cursor_input_x],19
        mov     dword [app_cursor_input_y],18
        mov     qword [input_mouse_y],18
        mov     ebx,1
        mov     r15d,64
.next:
        mov     eax,r15d
        and     eax,1
        xor     eax,1
        add     eax,19
        mov     [input_mouse_x],rax
        call    desktop_frame_input
        jc      .out
        mov     eax,[input_mouse_x]
        cmp     [rbp+window_left],eax
        jne     .out
        cmp     dword [app_cursor_input_x],19
        jne     .out
        cmp     byte [desktop_frame_pending],1
        jne     .out
        cmp     [app_cursor_saved],r12
        jne     .out
        cmp     [video_frame_count],r13
        jne     .out
        cmp     [fixture_drag_target],r14d
        jne     .out
        dec     r15d
        jnz     .next
        cmp     dword [rbp+window_left],19
        jne     .out
        mov     ecx,19
        mov     edx,18
        call    app_window_drag_finish
        cmp     dword [app_drag_moved],APP_DRAG_FINAL
        jne     .out
        cmp     qword [app_window_drag_owner],0
        jne     .out
        xor     ebx,ebx
.out:
        mov     dword [app_drag_moved],0
        mov     byte [desktop_frame_pending],0
        mov     byte [desktop_burst],0
        add     rsp,32
        pop     qword [video_motion_start]
        pop     qword [app_window_drag_owner]
        pop     qword [video_gop_next_frame]
        pop     qword [input_mouse_y]
        pop     qword [input_mouse_x]
        pop     qword [app_cursor_input_x]
        mov     eax,ebx
        app_leave
        bt      eax,0
        ret
