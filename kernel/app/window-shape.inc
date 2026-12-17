; Shape masks are immutable snapshots. A slot's packed buffer survives
; process exits, so changing or removing masks cannot grow the heap.
; The same temporary buffer holds either the byte mask being validated
; or a packed copy of the title underneath the window.
APP_SHAPE_PIXELS = 1024 * 768
assert DISPLAY_MAX_WIDTH * APP_WINDOW_TITLE_H * 4 <= APP_SHAPE_PIXELS
APP_SHAPE_MASK_BYTES = (APP_SHAPE_PIXELS+31)/32*4

app_h_window_shape:
        app_enter
        mov     rbp,[app_window_running]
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
        mov     ecx,APP_SHAPE_PIXELS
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

        call    app_window_slot_index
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
        cmp     ecx,[app_work_width]
        jae     .outside
        mov     r8d,[app_work_height]
        cmp     edx,r8d
        jae     .outside
        mov     r10d,edx
        mov     eax,ecx
        imul    eax,[rbp+window_shape_cols]
        xor     edx,edx
        mov     ecx,[app_work_width]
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

; Pack only the visible title. Client pixels are composed directly
; through the mask, independent of the backing surface size.
app_window_shape_title:
        sub     rsp,40
        call    app_window_geometry
        add     rsp,40
        mov     ecx,r10d
        mov     edx,r11d
        mov     r8d,r9d
        mov     r9d,APP_WINDOW_TITLE_H
        jmp     video_clip_rect

app_window_shape_save:
        sub     rsp,40
        cmp     dword [video_fb_state+VIDEO_FB_STATE.ready],0
        je      .out
        call    app_window_shape_title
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
        call    app_window_shape_title
        test    eax,eax
        jz      .done
        mov     eax,[app_work_height]
        mov     [rsp+36],eax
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
        div     dword [app_work_width]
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

; The title pass mapped visible columns to mask cells. A clipped normal
; window still advances by the complete backing row, while the destination
; advances by the active framebuffer stride.
app_window_shape_client:
        app_enter
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        je      .maximized
        call    app_window_normal_client
        test    r9d,r9d
        jz      .done
        mov     r12d,r8d
        mov     r13d,r9d
        mov     r14d,[video_fb_state+VIDEO_FB_STATE.stride]
        imul    r11d,r14d
        mov     rdi,[video_fb_state+VIDEO_FB_STATE.fb_va]
        add     rdi,r11
        lea     rdi,[rdi+r10*4]
        mov     rsi,[rbp+window_pixels]
        mov     r15d,[rbp+window_width]
        mov     rbx,[rbp+window_shape_mask]
        lea     r10,[app_window_shape_xmap]
        mov     r11d,APP_WINDOW_TITLE_H
        mov     cl,[rbp+window_shape_scale]
.normal_row:
        mov     eax,r11d
        shr     eax,cl
        imul    eax,[rbp+window_shape_cols]
        xor     edx,edx
.normal_pixel:
        mov     r8d,[r10+rdx*4]
        add     r8d,eax
        bt      dword [rbx],r8d
        jnc     .normal_next
        mov     r9d,[rsi+rdx*4]
        cmp     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        je      .normal_store
        and     r9d,0xffffff
        or      r9d,[rdi+rdx*4]
.normal_store:
        mov     [rdi+rdx*4],r9d
.normal_next:
        inc     edx
        cmp     edx,r12d
        jb      .normal_pixel
        lea     rsi,[rsi+r15*4]
        add     rdi,r14
        inc     r11d
        dec     r13d
        jnz     .normal_row
.done:
        app_leave
        ret

; Scale the client independently of the mask, which includes both title
; and letterbox margins.
.maximized:
        call    app_window_max_client
        mov     r12d,r8d                ; fitted client width
        mov     r13d,r9d                ; fitted client height
        mov     r14d,r10d               ; client X relative to the frame
        sub     r14d,[app_work_left]
        mov     r15d,r11d               ; client Y
        lea     r10,[app_window_row]
        xor     ecx,ecx
.column:
        mov     eax,ecx
        imul    eax,[rbp+window_width]
        xor     edx,edx
        div     r12d
        mov     [r10+rcx*4],eax
        inc     ecx
        cmp     ecx,r12d
        jb      .column
        mov     rbx,[rbp+window_shape_mask]
        lea     r11,[app_window_shape_xmap]
        mov     r8d,[app_work_top]
        add     r8d,APP_WINDOW_TITLE_H
        mov     r9d,[app_work_height]
.row:
        mov     eax,r8d
        imul    eax,[video_fb_state+VIDEO_FB_STATE.stride]
        mov     rdi,[video_fb_state+VIDEO_FB_STATE.fb_va]
        add     rdi,rax
        mov     eax,[app_work_left]
        lea     rdi,[rdi+rax*4]
        mov     eax,r8d
        sub     eax,[app_work_top]
        imul    eax,[rbp+window_shape_rows]
        xor     edx,edx
        div     r9d
        imul    eax,[rbp+window_shape_cols]
        mov     [rsp+32],eax
        xor     esi,esi                 ; null denotes top/bottom margin
        mov     eax,r8d
        sub     eax,r15d
        cmp     eax,r13d
        jae     .begin
        imul    eax,[rbp+window_height]
        xor     edx,edx
        div     r13d
        imul    eax,[rbp+window_width]
        mov     rsi,[rbp+window_pixels]
        lea     rsi,[rsi+rax*4]
.begin:
        xor     ecx,ecx
.pixel:
        mov     eax,[r11+rcx*4]
        add     eax,[rsp+32]
        bt      dword [rbx],eax
        jnc     .next
        xor     eax,eax                 ; black margins, no-op for OR
        test    rsi,rsi
        jz      .compose
        mov     edx,ecx
        sub     edx,r14d
        cmp     edx,r12d
        jae     .compose
        mov     edx,[r10+rdx*4]
        mov     eax,[rsi+rdx*4]
.compose:
        cmp     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        je      .store
        and     eax,0xffffff
        or      eax,[rdi+rcx*4]
.store:
        mov     [rdi+rcx*4],eax
.next:
        inc     ecx
        cmp     ecx,[app_work_width]
        jb      .pixel
        inc     r8d
        mov     eax,r8d
        sub     eax,[app_work_top]
        cmp     eax,r9d
        jb      .row
        app_leave
        ret
