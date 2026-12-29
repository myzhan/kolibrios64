; Run on fixture_maximized's private canvas. The linked list order differs
; from layer order and the two leftmost blockers partially overlap.
fixture_damage:
        app_enter
        push    qword [app_window_order]
        push    qword [app_window_running]
        push    qword [desktop_work_top]
        movzx   eax,byte [video_gpu_dirty]
        push    rax
        sub     rsp,32
        mov     byte [video_gpu_dirty],1
        mov     dword [desktop_work_top],0
        mov     dword [desktop_work_bottom],40
        cld
        lea     rdi,[fixture_layers]
        mov     ecx,4*FIXTURE_BYTES
        xor     eax,eax
        rep     stosb
        lea     rbp,[fixture_layers-task_status]
        mov     [app_window_order],rbp
        lea     rsi,[.windows]
        mov     ecx,4
.link:
        mov     byte [rbp+task_status],APP_TASK_WINDOW
        lodsd
        mov     [rbp+window_left],eax
        lodsd
        mov     [rbp+window_top],eax
        lodsd
        mov     [rbp+window_width],eax
        lodsd
        mov     [rbp+window_height],eax
        lodsd
        mov     [rbp+window_mode],al
        lodsd
        mov     [rbp+window_layer],al
        dec     ecx
        jz      .ready
        lea     rax,[rbp+FIXTURE_BYTES]
        mov     [rbp+window_behind],rax
        mov     rbp,rax
        jmp     .link
.ready:
        sub     rbp,FIXTURE_BYTES
        mov     [app_window_running],rbp
        lea     rax,[.source]
        mov     [rbp+window_pixels],rax
        lea     rdi,[fixture_client_target]
        mov     eax,0xaa004000
        mov     ecx,32*40
        rep     stosd
        mov     r10d,2
        mov     r11d,1
        mov     r8d,5
        mov     r9d,3
        call    app_window_present
        mov     r10d,21
        mov     r11d,9
        mov     r8d,6
        mov     r9d,5
        call    app_window_present
        ; Two crossing strips must not fill the corners of their box.
        mov     r10d,7
        mov     r11d,4
        mov     r8d,18
        mov     r9d,2
        call    app_window_present
        mov     r10d,14
        mov     r11d,1
        mov     r8d,2
        mov     r9d,13
        call    app_window_present
        cmp     byte [rbp+window_dirty],5
        jne     .fail
        mov     r15d,WINDOW_LAYER_DESKTOP
        call    app_stack_update
        jc      .fail
        lea     rdi,[fixture_client_target]
        lea     rsi,[.expected]
        mov     ecx,32*40
        repe    cmpsd
        jne     .fail
        mov     byte [rbp+FIXTURE_BYTES+window_composite],WINDOW_COMPOSITE_OR
        call    app_stack_update
        jnc     .fail
        xor     r8d,r8d
        call    app_window_present
        mov     r8d,1
        mov     r9d,1
        xor     r10d,r10d
        xor     r11d,r11d
        call    app_window_present
        cmp     byte [rbp+window_dirty],1
        jne     .fail
        lea     rsi,[.pass]
        call    com1_puts
.fail:
        add     rsp,32
        pop     rax
        mov     [video_gpu_dirty],al
        pop     qword [desktop_work_top]
        pop     qword [app_window_running]
        pop     qword [app_window_order]
        app_leave
        ret
.pass db 'CLIENT-DAMAGE-OK',13,10,0
.windows:
        dd 18,1,6,5,APP_WINDOW_NORMAL,WINDOW_LAYER_NORMAL
        dd 6,5,6,5,APP_WINDOW_SHADED,WINDOW_LAYER_NORMAL
        dd 1,0,28,15,APP_WINDOW_NORMAL,WINDOW_LAYER_NORMAL
        dd 9,3,6,7,APP_WINDOW_NORMAL,WINDOW_LAYER_TOP
.source:
        repeat 28*15
                dd 0x55000000 + %
        end repeat
.expected:
; GENERATED_DAMAGE
