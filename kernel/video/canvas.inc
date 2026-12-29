; BSP-owned kernel mappings. The desktop and snapshot have independent
; lifetimes. Only GOP needs a second, equally sized shadow frame.
VIDEO_CANVAS_VA = 0xffffc00040000000
VIDEO_CAPTURE_VA = 0xffffc00048000000
VIDEO_MAX_FRAME = DISPLAY_MAX_WIDTH * DISPLAY_MAX_HEIGHT * VIDEO_BPP
assert VIDEO_CANVAS_VA + 2 * VIDEO_MAX_FRAME <= VIDEO_CAPTURE_VA
assert VIDEO_CAPTURE_VA + VIDEO_MAX_FRAME <= MM_WINDOW_LIMIT
assert VIDEO_CANVAS_VA >= MM_WINDOW_BASE

assert VIDEO_ENOMEM = MM_ENOMEM

; ECX/EDX = requested desktop size. Keep enough space for stock assets
; and the fixed-size fullscreen upload. Compare GOP rows in pixel pairs.
video_resize_canvas:
        cmp     byte [bcs_pending],0
        je      .ready
        mov     eax,VIDEO_EBUSY
        ret
.ready:
        video_enter
        mov     ebx,VIDEO_ST_WIDTH
        cmp     ecx,ebx
        cmova   ebx,ecx
        inc     ebx
        and     ebx,-2
        mov     ebp,VIDEO_ST_HEIGHT
        cmp     edx,ebp
        cmova   ebp,edx
        imul    r14d,ebx,VIDEO_BPP
        imul    r14d,ebp
        lea     r12,[video_canvas]
        lea     r13,[video_gop_shadow]
        xor     edx,edx
        cmp     r14d,VIDEO_ST_WIDTH*VIDEO_ST_HEIGHT*VIDEO_BPP
        je      .resize
        mov     r12,VIDEO_CANVAS_VA
        mov     edx,r14d
        cmp     byte [video_gpu_online],0
        jne     .resize
        lea     r13,[r12+r14]
        add     edx,r14d
.resize:
        ; The private copy context may retain read translations even
        ; after a watchdog timeout. Never recycle these physical pages.
        cmp     edx,[bcs_pinned]
        cmovb   edx,[bcs_pinned]
        mov     rcx,VIDEO_CANVAS_VA
        lea     r8,[video_canvas_mapped]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .out
        mov     [video_canvas_ptr],r12
        mov     [video_shadow_ptr],r13
        mov     [video_fb_state+VIDEO_FB_STATE.width],ebx
        mov     [video_fb_state+VIDEO_FB_STATE.pitch],ebx
        mov     [video_fb_state+VIDEO_FB_STATE.height],ebp
        mov     [video_fb_state+VIDEO_FB_STATE.fb_size],r14
        shl     ebx,2
        mov     [video_canvas_stride],ebx
.out:
        video_leave
        ret

; ECX/EDX = snapshot size. Zero releases the dynamic mapping.
video_resize_capture:
        video_enter
        imul    edx,ecx
        shl     edx,2
        ; Even a 1024x768 snapshot is 3 MiB. Map only while captured.
        mov     r12,VIDEO_CAPTURE_VA
        mov     rcx,VIDEO_CAPTURE_VA
        lea     r8,[video_capture_mapped]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .out
        mov     [video_capture_ptr],r12
.out:
        video_leave
        ret
