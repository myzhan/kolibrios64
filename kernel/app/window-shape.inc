; Shape masks are immutable snapshots. A slot's packed buffer survives
; process exits, so changing or removing masks cannot grow the heap.
APP_SHAPE_PIXELS = APP_SCREEN_W * APP_SCREEN_H
APP_SHAPE_MASK_BYTES = (APP_SHAPE_PIXELS+31)/32*4

app_h_window_shape:
        app_enter
        mov     rbp,[app_task_running]
        cmp     qword [rbp+task_console_owner],0
        jne     .invalid
        mov     r12,[rcx+CPU_FRAME_RSI]
        test    r12,r12
        jz      .clear
        mov     r15,[rcx+CPU_FRAME_RDX]
        cmp     r15,WINDOW_SHAPE_MAX_SCALE
        ja      .invalid
        mov     ecx,r15d
        mov     eax,1
        shl     eax,cl
        dec     eax
        mov     r13d,[rbp+window_width]
        mov     r14d,[rbp+window_height]
        add     r14d,APP_WINDOW_TITLE_H
        mov     edx,r13d
        or      edx,r14d
        test    edx,eax
        jnz     .invalid
        shr     r13d,cl
        shr     r14d,cl
        mov     ebx,r13d
        imul    ebx,r14d
        test    ebx,ebx
        jz      .invalid
        cmp     ebx,APP_SHAPE_PIXELS
        ja      .invalid
        mov     rcx,r12
        mov     edx,ebx
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     .out
        cmp     qword [app_window_shape_scratch],0
        jne     .copy
        mov     ecx,APP_SHAPE_PIXELS*4
        xor     edx,edx
        call    heap_alloc
        test    eax,eax
        jnz     .nomem
        mov     [app_window_shape_scratch],rdx
.copy:
        mov     rcx,r12
        mov     rdx,[app_window_shape_scratch]
        mov     r8d,ebx
        call    app_copy_from_user
        test    eax,eax
        jnz     .out
        mov     rsi,[app_window_shape_scratch]
        mov     ecx,ebx
        cld
.validate:
        lodsb
        cmp     al,1
        ja      .invalid
        loop    .validate

        mov     rax,rbp
        lea     rdx,[app_task_slots]
        sub     rax,rdx
        xor     edx,edx
        mov     ecx,APP_TASK_SIZE
        div     ecx
        lea     r12,[app_window_shape_slots+rax*8]
        cmp     qword [r12],0
        jne     .pack
        mov     ecx,APP_SHAPE_MASK_BYTES
        xor     edx,edx
        call    heap_alloc
        test    eax,eax
        jnz     .nomem
        mov     [r12],rdx
.pack:
        mov     rdx,[r12]
        mov     rdi,rdx
        lea     ecx,[rbx+31]
        shr     ecx,5
        xor     eax,eax
        rep     stosd
        mov     rsi,[app_window_shape_scratch]
        xor     ecx,ecx
.cell:
        lodsb
        test    al,al
        jz      .next
        bts     dword [rdx],ecx
.next:
        inc     ecx
        cmp     ecx,ebx
        jb      .cell
        mov     [rbp+window_shape_cols],r13d
        mov     [rbp+window_shape_rows],r14d
        mov     [rbp+window_shape_scale],r15b
        mov     [rbp+window_shape_mask],rdx
        jmp     .changed
.clear:
        mov     qword [rbp+window_shape_mask],0
.changed:
        mov     byte [app_window_dirty],1
        mov     byte [app_cursor_dirty],1
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .out
.nomem:
        mov     eax,APP_ENOMEM
.out:
        cdqe
        app_leave
        ret

; ECX, EDX are a point relative to the displayed frame. Return CF clear
; for an opaque tile, using the same mapping as the compositor.
app_window_shape_point:
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        je      .maximized
        mov     r9d,ecx
        mov     eax,edx
        mov     cl,[rbp+window_shape_scale]
        shr     r9d,cl
        shr     eax,cl
        jmp     .cell
.maximized:
        cmp     ecx,APP_SCREEN_W
        jae     .outside
        mov     r8d,[desktop_work_bottom]
        sub     r8d,[desktop_work_top]
        cmp     edx,r8d
        jae     .outside
        mov     r10d,edx
        mov     eax,ecx
        imul    eax,[rbp+window_shape_cols]
        xor     edx,edx
        mov     ecx,APP_SCREEN_W
        div     ecx
        mov     r9d,eax
        mov     eax,r10d
        imul    eax,[rbp+window_shape_rows]
        xor     edx,edx
        div     r8d
.cell:
        imul    eax,[rbp+window_shape_cols]
        add     eax,r9d
        mov     rdx,[rbp+window_shape_mask]
        bt      dword [rdx],eax
        cmc
        ret
.outside:
        stc
        ret

; ECX/EDX origin, R8D/R9D dimensions. A normal window can be clipped at
; the work-area edge. A maximized window's mask scales to that work area.
app_window_shape_bounds:
        sub     rsp,40
        call    app_window_geometry
        add     rsp,40
        mov     ecx,r10d
        mov     edx,r11d
        mov     r8d,r9d
        mov     r9d,[desktop_work_bottom]
        sub     r9d,edx
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        je      .out
        mov     eax,[rbp+window_height]
        add     eax,APP_WINDOW_TITLE_H
        cmp     r9d,eax
        cmova   r9d,eax
.out:
        ret

; Save the base under the rectangle before drawing the existing chrome
; and client. The BSP then restores the holes from this packed image.
app_window_shape_save:
        sub     rsp,40
        cmp     dword [video_fb_state+VIDEO_FB_STATE.ready],0
        je      .out
        call    app_window_shape_bounds
        call    video_clip_rect
        test    eax,eax
        jz      .out
        mov     [rsp+32],r9d
        mov     r9d,r8d
        mov     r8d,edx
        mov     edx,ecx
        mov     rcx,[app_window_shape_scratch]
        call    video_readback_rect
        test    eax,eax
        setz    al
        movzx   eax,al
        jmp     .return
.out:
        xor     eax,eax
.return:
        add     rsp,40
        ret

app_window_shape_restore:
        app_enter
        call    app_window_shape_bounds
        mov     [rsp+32],r8d            ; unclipped mapping width
        mov     [rsp+36],r9d            ; unclipped mapping height
        call    video_clip_rect
        test    eax,eax
        jz      .done
        mov     r12d,r8d
        mov     r13d,r9d
        mov     r8d,[video_fb_state+VIDEO_FB_STATE.stride]
        imul    edx,r8d
        mov     rdi,[video_fb_state+VIDEO_FB_STATE.fb_va]
        add     rdi,rdx
        lea     rdi,[rdi+rcx*4]
        mov     rsi,[app_window_shape_scratch]
        mov     rbx,[rbp+window_shape_mask]
        mov     r14d,[rbp+window_shape_cols]
        lea     r10,[app_window_shape_xmap]
        xor     r11d,r11d
.column:
        mov     eax,r11d
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        jne     .tile_x
        imul    eax,r14d
        xor     edx,edx
        div     dword [rsp+32]
        jmp     .mapped_x
.tile_x:
        mov     cl,[rbp+window_shape_scale]
        shr     eax,cl
.mapped_x:
        mov     [r10+r11*4],eax
        inc     r11d
        cmp     r11d,r12d
        jb      .column
        xor     r15d,r15d
.row:
        mov     eax,r15d
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        jne     .tile_y
        imul    eax,[rbp+window_shape_rows]
        xor     edx,edx
        div     dword [rsp+36]
        jmp     .mapped_y
.tile_y:
        mov     cl,[rbp+window_shape_scale]
        shr     eax,cl
.mapped_y:
        imul    eax,r14d
        mov     r9d,eax
        xor     ecx,ecx
.pixel:
        mov     edx,[r10+rcx*4]
        add     edx,r9d
        bt      dword [rbx],edx
        jc      .advance
        mov     eax,[rsi+rcx*4]
        mov     [rdi+rcx*4],eax
.advance:
        inc     ecx
        cmp     ecx,r12d
        jb      .pixel
        lea     rsi,[rsi+r12*4]
        add     rdi,r8
        inc     r15d
        cmp     r15d,r13d
        jb      .row
.done:
        app_leave
        ret
