; Per-window cursor images and the background saved under the drawn pointer.
; The BSP owns both, like the window order and the framebuffer.

app_h_window_cursor:
        app_enter
        mov     r12,rcx                 ; syscall frame
        mov     rbp,[app_task_running]
        cmp     qword [rbp+task_console_owner],0
        jne     .invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        test    rcx,rcx
        jz      .clear

        mov     r13,[r12+CPU_FRAME_RDX]
        movzx   eax,r13w               ; width
        lea     edx,[rax-1]
        cmp     edx,WINDOW_CURSOR_MAX-1
        ja      .invalid
        mov     rdx,r13
        shr     rdx,16
        movzx   ebx,dx                 ; height
        lea     r8d,[rbx-1]
        cmp     r8d,WINDOW_CURSOR_MAX-1
        ja      .invalid
        shr     rdx,16
        cmp     dx,ax                  ; hotspot x
        jae     .invalid
        shr     edx,16
        cmp     edx,ebx                ; hotspot y
        jae     .invalid
        imul    ebx,eax
        shl     ebx,2                  ; image bytes

        mov     r14,[r12+CPU_FRAME_R10] ; optional client region
        test    r14,r14
        jz      .copy
        mov     rdx,r14
        shr     rdx,32
        movzx   eax,dx
        test    eax,eax
        jz      .invalid
        movzx   r8d,r14w
        add     eax,r8d
        cmp     eax,[rbp+window_width]
        ja      .invalid
        shr     edx,16
        test    edx,edx
        jz      .invalid
        mov     rax,r14
        shr     eax,16
        add     eax,edx
        cmp     eax,[rbp+window_height]
        ja      .invalid
.copy:
        mov     edx,ebx
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,[r12+CPU_FRAME_RSI]
        lea     rdx,[app_cursor_staging]
        mov     r8d,ebx
        call    app_copy_from_user
        test    eax,eax
        jnz     .out

        cld
        lea     rsi,[app_cursor_staging]
        lea     rdi,[rbp+window_cursor_pixels]
        mov     ecx,ebx
        shr     ecx,2
        rep     movsd
        mov     [rbp+window_cursor_shape],r13
        mov     [rbp+window_cursor_region],r14
        jmp     .changed
.clear:
        cmp     qword [rbp+window_cursor_shape],0
        je      .ok
        mov     qword [rbp+window_cursor_shape],0
.changed:
        mov     byte [app_cursor_dirty],1
.ok:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        cdqe
        app_leave
        ret

app_window_sync_pointer:
        app_enter
        mov     r12d,[input_mouse_x]
        mov     r13d,[input_mouse_y]
        cmp     r12d,[app_cursor_input_x]
        jne     .move
        cmp     r13d,[app_cursor_input_y]
        jne     .move
        cmp     byte [app_cursor_dirty],0
        je      .out
.move:
        mov     byte [app_cursor_dirty],0
        mov     [app_cursor_input_x],r12d
        mov     [app_cursor_input_y],r13d
        mov     eax,DESKTOP_CURSOR_XMAX
        cmp     r12d,eax
        cmova   r12d,eax
        mov     eax,DESKTOP_CURSOR_YMAX
        cmp     r13d,eax
        cmova   r13d,eax
        mov     [desktop_cursor_x],r12
        mov     [desktop_cursor_y],r13
        mov     [desktop_test_cursor_x],r12
        mov     [desktop_test_cursor_y],r13
        cmp     byte [app_fullscreen_hidden],0
        jne     .out
        call    app_window_erase_pointer
        call    app_window_place_pointer
        mov     byte [video_gpu_dirty],1
.out:
        xor     eax,eax
        app_leave
        ret

app_window_erase_pointer:
        app_enter
        xor     ecx,ecx
        xchg    rcx,[app_cursor_saved]
        test    rcx,rcx
        jz      .out
        mov     edx,[app_cursor_saved_x]
        mov     r8d,[app_cursor_saved_y]
        mov     r9d,[app_cursor_saved_w]
        mov     eax,[app_cursor_saved_h]
        mov     [rsp+32],eax
        call    video_blit_rect
.out:
        app_leave
        ret

app_window_place_pointer:
        app_enter
        xor     eax,eax
        mov     qword [app_cursor_saved],0
        cmp     byte [app_fullscreen_hidden],0
        jne     .out
        cmp     byte [app_fullscreen_visible],0
        jne     .standard
        cmp     qword [desktop_menu_flag],0
        jne     .standard
        cmp     qword [app_window_drag_owner],0
        jne     .standard
        mov     r12d,[input_mouse_x]
        mov     r13d,[input_mouse_y]
        mov     ecx,r12d
        mov     edx,r13d
        call    app_window_at_point
        test    rax,rax
        jz      .standard
        mov     rbp,rax
        cmp     qword [rbp+window_cursor_shape],0
        je      .standard
        mov     ecx,r12d
        mov     edx,r13d
        call    app_window_client_point
        cmp     rax,-1
        je      .standard

        mov     rdx,[rbp+window_cursor_region]
        test    rdx,rdx
        jz      .custom
        sub     ax,dx                 ; x relative to custom region
        jc      .standard
        mov     rcx,rdx
        shr     rcx,32
        cmp     ax,cx
        jae     .standard
        shr     eax,16
        shr     edx,16
        sub     ax,dx                 ; y relative to custom region
        jc      .standard
        shr     ecx,16
        cmp     ax,cx
        jae     .standard
.custom:
        call    app_window_draw_cursor
        jmp     .out
.standard:
        mov     rcx,[desktop_cursor_x]
        mov     rdx,[desktop_cursor_y]
        call    desktop_cursor_place
        test    eax,eax
        jnz     .out
        lea     rax,[desktop_cursor_save]
        mov     [app_cursor_saved],rax
        mov     eax,[desktop_cursor_x]
        mov     [app_cursor_saved_x],eax
        mov     eax,[desktop_cursor_y]
        mov     [app_cursor_saved_y],eax
        mov     dword [app_cursor_saved_w],DESKTOP_SPRITE_W
        mov     dword [app_cursor_saved_h],DESKTOP_SPRITE_H
        xor     eax,eax
.out:
        app_leave
        ret

; R12D:R13D = pointer coordinates, RBP = cursor owner.
; Clip the hotspot-adjusted rectangle, retaining the source image pitch.
app_window_draw_cursor:
        app_enter
        mov     rax,[rbp+window_cursor_shape]
        movzx   ebx,ax
        shr     rax,16
        movzx   r14d,ax
        shr     rax,16
        movzx   ecx,ax
        shr     eax,16
        sub     r12d,ecx
        sub     r13d,eax

        xor     ecx,ecx
        xor     edx,edx
        test    r12d,r12d
        cmovs   ecx,r12d
        cmovs   r12d,edx
        test    r13d,r13d
        cmovs   edx,r13d
        mov     eax,0
        cmovs   r13d,eax
        lea     r15d,[rbx+rcx]
        add     r14d,edx
        imul    edx,ebx
        add     edx,ecx
        neg     edx
        lea     rsi,[rbp+window_cursor_pixels+rdx*4]

        mov     eax,APP_SCREEN_W
        sub     eax,r12d
        cmp     r15d,eax
        cmova   r15d,eax
        mov     eax,APP_SCREEN_H
        sub     eax,r13d
        cmp     r14d,eax
        cmova   r14d,eax

        lea     rcx,[app_cursor_background]
        mov     edx,r12d
        mov     r8d,r13d
        mov     r9d,r15d
        mov     [rsp+32],r14d
        call    video_readback_rect
        test    eax,eax
        jnz     .out

        lea     rdx,[app_cursor_background]
        mov     [app_cursor_saved],rdx
        mov     [app_cursor_saved_x],r12d
        mov     [app_cursor_saved_y],r13d
        mov     [app_cursor_saved_w],r15d
        mov     [app_cursor_saved_h],r14d
        lea     rdi,[app_cursor_composite]
        mov     r8d,r14d
.row:
        xor     ecx,ecx
.pixel:
        mov     eax,[rsi+rcx*4]
        test    eax,0xff000000
        cmovz   eax,[rdx+rcx*4]
        mov     [rdi+rcx*4],eax
        inc     ecx
        cmp     ecx,r15d
        jb      .pixel
        lea     rsi,[rsi+rbx*4]
        lea     rdx,[rdx+r15*4]
        lea     rdi,[rdi+r15*4]
        dec     r8d
        jnz     .row

        lea     rcx,[app_cursor_composite]
        mov     edx,r12d
        mov     r8d,r13d
        mov     r9d,r15d
        mov     [rsp+32],r14d
        call    video_blit_rect
.out:
        app_leave
        ret
