; Original kernel.asm sys_gs. Return all three values in a BSP snapshot.
; Canvas padding, GOP pixels per scanline and virtio resource width are
; different quantities even when the visible dimensions coincide.
assert VIDEO_FMT_RGBX = GRAPHICS_RGBX
assert VIDEO_FMT_BGRX = GRAPHICS_BGRX
video_graphics_info:
        mov     rax,[r12+CPU_FRAME_RSI]
        test    rax,rax
        jz      .desktop
        cmp     rax,GRAPHICS_OUTPUT
        jne     .invalid
        cmp     byte [video_gpu_online],0
        je      .gop
        mov     eax,[gpu_width]
        mov     edx,[gpu_height]
        imul    r8d,eax,VIDEO_BPP
        mov     r9d,GRAPHICS_BGRX
        jmp     .result
.gop:
        mov     eax,[video_gop_width]
        mov     edx,[video_gop_height]
        mov     r8d,[video_gop_pitch]
        imul    r8,r8,VIDEO_BPP
        mov     r9d,[video_gop_format]
        jmp     .result
.desktop:
        mov     eax,[video_logical_width]
        mov     edx,[video_logical_height]
        mov     r8d,[video_canvas_stride]
        mov     r9d,GRAPHICS_BGRX
.result:
        test    eax,eax
        jz      .missing
        shl     eax,16
        or      eax,edx
        mov     qword [r12+CPU_FRAME_RDX],VIDEO_BPP*8
        mov     [r12+CPU_FRAME_R8],r8
        mov     [r12+CPU_FRAME_R9],r9
        ret
.invalid:
        mov     rax,VIDEO_EINVAL
        ret
.missing:
        mov     rax,VIDEO_ENOTREADY
        ret

; R12 = saved syscall frame. The desktop and native syscalls use the same
; BSP, so a mode command cannot race normal resource transfer or composition.
video_display_mode:
        video_enter
        mov     rax,[r12+CPU_FRAME_RSI]
        test    rax,rax
        jz      .query
        cmp     rax,DISPLAY_FRAME_STATS
        je      .frame_stats
        cmp     rax,DISPLAY_DRAG_STATS
        je      .drag_stats
        cmp     rax,DISPLAY_VECTOR_STATS
        je      .vector_stats
        cmp     rax,DISPLAY_UPLOAD_STATS
        je      .upload_stats
        cmp     rax,DISPLAY_DP_LINK
        je      .link
        cmp     rax,DISPLAY_LIMIT_GET
        je      .limits
        cmp     rax,DISPLAY_LIMIT_SET
        je      .limits
        cmp     rax,DISPLAY_BOTTOM
        je      .viewport
        cmp     rax,DISPLAY_BLT_SET
        je      .viewport
        cmp     rax,DISPLAY_FLIP_SET
        je      .viewport
        cmp     rax,DISPLAY_VIEWPORT_SET
        je      .viewport
        cmp     rax,DISPLAY_DRAW_LIMITS
        je      .limits
        cmp     rax,DISPLAY_LOGICAL_SET
        je      .limits
        cmp     rax,DISPLAY_LOGICAL_FOLLOW
        je      .limits
        cmp     byte [video_gpu_online],0
        je      .unsupported
        mov     rbx,[app_task_running]
        mov     r15,[rbx+task_pid]
        cmp     rax,DISPLAY_PREVIEW
        je      .preview
        cmp     rax,DISPLAY_REVERT
        ja      .invalid
        cmp     qword [gpu_preview_owner],0
        je      .missing
        cmp     [gpu_preview_owner],r15
        jne     .denied
        cmp     rax,DISPLAY_REVERT
        je      .revert
        mov     qword [gpu_preview_owner],0
        xor     eax,eax
        jmp     .out
.preview:
        cmp     rbx,[app_window_front]
        jne     .denied
        cmp     qword [desktop_menu_flag],0
        jne     .denied
        cmp     qword [gpu_preview_owner],0
        jne     .busy
        cmp     byte [video_gpu_inflight],0
        jne     .busy
        mov     r13,[r12+CPU_FRAME_RDX]
        mov     eax,r13d
        cmp     rax,r13
        jne     .invalid
        test    eax,eax
        jz      .automatic
        movzx   ecx,ax
        mov     edx,eax
        shr     edx,16
        cmp     ecx,DISPLAY_MIN_WIDTH
        jb      .invalid
        cmp     ecx,DISPLAY_MAX_WIDTH
        ja      .invalid
        cmp     edx,DISPLAY_MIN_HEIGHT
        jb      .invalid
        cmp     edx,DISPLAY_MAX_HEIGHT
        ja      .invalid
        jmp     .apply
.automatic:
        mov     eax,[gpu_host_size]
        mov     ecx,GPU_DEFAULT_SIZE
        test    eax,eax
        cmovz   eax,ecx
        movzx   ecx,ax
        mov     edx,eax
        shr     edx,16
.apply:
        mov     r14d,[gpu_width]
        mov     eax,[gpu_height]
        shl     eax,16
        or      r14d,eax
        call    gpu_set_mode
        test    eax,eax
        jnz     .status
        mov     eax,[gpu_manual_size]
        mov     [gpu_preview_manual],eax
        mov     [gpu_preview_fallback],r14d
        mov     [gpu_manual_size],r13d
        mov     rax,[irq_tick_count]
        add     rax,1200              ; 12 seconds at the desktop's 100 Hz
        mov     [gpu_preview_deadline],rax
        mov     [gpu_preview_owner],r15
        xor     eax,eax
        jmp     .out
.revert:
        call    video_display_revert
        jmp     .status
.viewport:
        cmp     byte [video_gpu_online],0
        jne     .unsupported
        cmp     dword [video_gop_width],0
        je      .notready
        mov     rbx,[app_task_running]
        cmp     rbx,[app_window_front]
        jne     .denied
        cmp     qword [desktop_menu_flag],0
        jne     .denied
        cmp     qword [app_fullscreen_owner],0
        jne     .busy
        mov     rax,[r12+CPU_FRAME_RDX]
        cmp     qword [r12+CPU_FRAME_RSI],DISPLAY_BOTTOM
        je      .bottom
        cmp     qword [r12+CPU_FRAME_RSI],DISPLAY_BLT_SET
        jne     .flip_arg
        cmp     rax,1
        ja      .invalid
        call    bcs_set
        jmp     .status
.flip_arg:
        cmp     qword [r12+CPU_FRAME_RSI],DISPLAY_FLIP_SET
        jne     .viewport_arg
        cmp     rax,1
        ja      .invalid
        call    cfl_flip_set
        jmp     .status
.bottom:
        cmp     rax,0xffff
        jne     .set_bottom
        mov     eax,[video_pointer_height]
        jmp     .out
.set_bottom:
        test    rax,rax
        jz      .apply_bottom
        mov     edx,[video_gop_height]
        cmp     edx,[video_logical_height]
        jne     .unsupported
        mov     ecx,[video_gop_width]
        cmp     ecx,[video_logical_width]
        jne     .unsupported
        cmp     byte [video_gop_viewport],GOP_VIEW_FIT
        jne     .unsupported
        cmp     rax,rdx
        ja      .invalid
        ; Reject a stray key near the middle of the screen.
        mov     ecx,edx
        shr     ecx,2
        sub     edx,ecx
        cmp     eax,edx
        jb      .invalid
        cmp     eax,DISPLAY_LOGICAL_MIN_HEIGHT
        jb      .invalid
.apply_bottom:
        mov     [video_gop_bottom],eax
        inc     dword [app_redraw_generation]
        call    desktop_taskbar_publish.geometry
        call    video_request_full_redraw
        jmp     .unchanged
.viewport_arg:
        cmp     rax,GOP_VIEW_INSET
        ja      .invalid
        ; Mirror the hotkey guard. A later limit reset must not let
        ; Fill, Inset or Safe Area outgrow a worker's row or column map.
        cmp     eax,GOP_VIEW_FIT
        je      .viewport_ok
        cmp     dword [video_gop_width],VIDEO_SCANOUT_COLUMNS
        ja      .unsupported
.viewport_ok:
        cmp     al,[video_gop_viewport]
        je      .unchanged
        call    video_gop_set_viewport
.unchanged:
        xor     eax,eax
        jmp     .out
.limits:
        mov     r13d,[video_gop_width]
        mov     r14d,[video_gop_height]
        cmp     byte [video_gpu_online],0
        je      .have_surface
        mov     r13d,[gpu_width]
        mov     r14d,[gpu_height]
.have_surface:
        test    r13d,r13d
        jz      .notready
        cmp     eax,DISPLAY_LIMIT_GET
        je      .read_limits
        mov     rbx,[app_task_running]
        cmp     rbx,[app_window_front]
        jne     .denied
        cmp     qword [gpu_preview_owner],0
        jne     .busy
        mov     rax,[r12+CPU_FRAME_RDX]
        mov     edx,eax
        cmp     rax,rdx
        jne     .invalid
        cmp     qword [r12+CPU_FRAME_RSI],DISPLAY_LOGICAL_FOLLOW
        je      .follow
        movzx   ecx,ax
        shr     edx,16
        cmp     qword [r12+CPU_FRAME_RSI],DISPLAY_DRAW_LIMITS
        je      .draw_limits
        cmp     qword [r12+CPU_FRAME_RSI],DISPLAY_LOGICAL_SET
        je      .logical
        cmp     ecx,0xffff
        jne     .check_x
        mov     ecx,[video_limit_width]
        jmp     .height
.check_x:
        test    ecx,ecx
        jz      .height
        cmp     ecx,GOP_MIN_WIDTH
        jb      .invalid
        cmp     ecx,r13d
        ja      .invalid
.height:
        cmp     edx,0xffff
        jne     .check_y
        mov     edx,[video_limit_height]
        jmp     .save_limits
.check_y:
        test    edx,edx
        jz      .save_limits
        cmp     edx,GOP_MIN_HEIGHT
        jb      .invalid
        cmp     edx,r14d
        ja      .invalid
.save_limits:
        mov     [video_limit_width],ecx
        mov     [video_limit_height],edx
        call    video_request_full_redraw
        xor     eax,eax
        jmp     .out
; Original 18.24 changes both visible bounds and the size reported
; to applications. Publish neither if validation or allocation fails.
.draw_limits:
        cmp     ecx,r13d
        ja      .invalid
        cmp     edx,r14d
        ja      .invalid
        cmp     qword [app_fullscreen_owner],0
        jne     .busy
        jmp     .desktop_bounds
.logical:
        cmp     qword [app_fullscreen_owner],0
        jne     .busy
        mov     eax,VIDEO_ST_WIDTH
        test    ecx,ecx
        cmovz   ecx,eax
        cmp     ecx,0xffff
        cmove   ecx,[video_desktop_width]
        mov     eax,VIDEO_ST_HEIGHT
        test    edx,edx
        cmovz   edx,eax
        cmp     edx,0xffff
        cmove   edx,[video_desktop_height]
.desktop_bounds:
        cmp     ecx,DISPLAY_LOGICAL_MIN_WIDTH
        jb      .invalid
        cmp     ecx,DISPLAY_MAX_WIDTH
        ja      .invalid
        cmp     edx,DISPLAY_LOGICAL_MIN_HEIGHT
        jb      .invalid
        cmp     edx,DISPLAY_MAX_HEIGHT
        ja      .invalid
        call    video_set_desktop
        test    eax,eax
        jnz     .status
        mov     dword [video_follow_output],0
        cmp     qword [r12+CPU_FRAME_RSI],DISPLAY_DRAW_LIMITS
        jne     .out
        mov     ecx,[video_desktop_width]
        mov     edx,[video_desktop_height]
        jmp     .save_limits
.follow:
        test    edx,edx
        jnz     .invalid
        cmp     qword [app_fullscreen_owner],0
        jne     .busy
        call    video_match_output
        test    eax,eax
        jnz     .status
        mov     dword [video_follow_output],1
        jmp     .out
.read_limits:
        mov     edx,r14d
        shl     edx,16
        or      edx,r13d
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     r12d,r13d
        mov     r13d,r14d
        call    video_limit_dimensions
        mov     eax,r13d
        shl     eax,16
        or      eax,r12d
        jmp     .out
.query:
        xor     r8d,r8d
        xor     r9d,r9d
        cmp     byte [video_gpu_online],0
        je      .gop
        mov     eax,[gpu_width]
        mov     ecx,[gpu_height]
        mov     edx,DISPLAY_VIRTIO
        mov     r8d,[gpu_host_size]
        cmp     dword [gpu_manual_size],0
        je      .pending
        or      edx,DISPLAY_MANUAL
.pending:
        cmp     qword [gpu_preview_owner],0
        je      .result
        or      edx,DISPLAY_PENDING
        mov     r11,[app_task_running]
        mov     r11,[r11+task_pid]
        cmp     r11,[gpu_preview_owner]
        jne     .deadline
        or      edx,DISPLAY_OWN_PREVIEW
.deadline:
        mov     r9,[gpu_preview_deadline]
        sub     r9,[irq_tick_count]
        jae     .result
        xor     r9d,r9d
        jmp     .result
.gop:
        mov     eax,[video_gop_width]
        test    eax,eax
        jz      .notready
        mov     ecx,[video_gop_height]
        movzx   edx,byte [video_gop_viewport]
        shl     edx,14
        or      edx,DISPLAY_GOP
        cmp     eax,VIDEO_SCANOUT_COLUMNS
        ja      @f
        or      edx,DISPLAY_VIEWPORT or DISPLAY_INSET_PANEL
@@:
        cmp     byte [video_gop_wc],0
        je      @f
        or      edx,DISPLAY_GOP_WC
@@:
        cmp     byte [cfl_active],0
        je      .result
        or      edx,DISPLAY_INTEL_DP
        cmp     dword [video_gop_format],VIDEO_FMT_BGRX
        jne     .cpu_only
        cmp     dword [video_gop_pitch],BCS_MAX_PITCH
        jbe     .blt
.cpu_only:
        or      edx,DISPLAY_CPU_FLIP_ONLY
.blt:
        cmp     byte [bcs_fault],0
        je      @f
        or      edx,DISPLAY_BLT_FAULT
@@:
        cmp     byte [bcs_wanted],0
        je      .flip_flags
        or      edx,DISPLAY_BLT_WANTED
        cmp     byte [bcs_verified],0
        je      .flip_flags
        or      edx,DISPLAY_BLT_LIVE
        cmp     byte [cfl_pair_active],0
        je      .flip_flags
        or      edx,DISPLAY_BLT_PAIR
.flip_flags:
        cmp     byte [cfl_flip_fault],0
        je      @f
        or      edx,DISPLAY_FLIP_FAULT
@@:
        cmp     byte [cfl_flip_wanted],0
        je      .cursor
        or      edx,DISPLAY_FLIP_WANTED
        cmp     byte [cfl_flip_confirmed],0
        je      .cursor
        or      edx,DISPLAY_FLIP_LIVE
.cursor:
        cmp     byte [cfl_cursor_latched],0
        je      .result
        or      edx,DISPLAY_INTEL_CURSOR
.result:
        cmp     dword [video_follow_output],0
        je      .packed
        or      edx,DISPLAY_FOLLOWING
.packed:
        shl     ecx,16
        or      eax,ecx
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     [r12+CPU_FRAME_R8],r8
        mov     [r12+CPU_FRAME_R9],r9
        jmp     .out
.vector_stats:
        mov     edx,VECTOR_STATS_BYTES
        jmp     .copy_stats
.upload_stats:
        mov     edx,UPLOAD_STATS_BYTES
        jmp     .copy_stats
.drag_stats:
        mov     edx,DRAG_STATS_BYTES
        jmp     .copy_stats
.frame_stats:
        mov     edx,FRAME_STATS_BYTES
.copy_stats:
        cmp     byte [video_gpu_online],0
        jne     .unsupported
        cmp     [r12+CPU_FRAME_R10],rdx
        jne     .invalid
        mov     rcx,[r12+CPU_FRAME_RDX]
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .status
        mov     rax,[irq_tsc_hz]
        mov     [video_frame_frequency],rax
        mov     rcx,[r12+CPU_FRAME_RDX]
        lea     rdx,[video_frame_stats]
        mov     r8d,[r12+CPU_FRAME_R10]
        call    fsys_copy_to_user
        jmp     .status
.link:
        call    cfl_frame
        test    eax,eax
        jz      .unsupported
        shl     rdx,32
        movzx   eax,byte [cfl_recovered]
        shl     eax,3
        or      al,[cfl_phase]
        shl     eax,3
        or      eax,[cfl_sink]
        or      rdx,rax
        mov     [r12+CPU_FRAME_R9],rdx
        mov     eax,[cfl_probe_aux]
        shl     rax,32
        mov     edx,[cfl_port]
        or      rdx,rax
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     edx,[cfl_clock]
        mov     [r12+CPU_FRAME_R8],rdx
        mov     eax,[cfl_refresh]
        jmp     .out
.unsupported:
        mov     eax,VIDEO_ENOTSUP
        jmp     .status
.invalid:
        mov     eax,VIDEO_EINVAL
        jmp     .status
.missing:
        mov     eax,VIDEO_ENOENT
        jmp     .status
.denied:
        mov     eax,VIDEO_EPERM
        jmp     .status
.busy:
        mov     eax,VIDEO_EBUSY
        jmp     .status
.notready:
        mov     eax,VIDEO_ENOTREADY
.status:
        cdqe
.out:
        video_leave
        ret

video_boot_desktop:
        cmp     byte [cfl_active],0
        je      .done
        cmp     byte [video_gpu_online],0
        jne     .done
        mov     eax,[video_gop_width]
        cmp     eax,VIDEO_ST_WIDTH
        jb      .done
        cmp     eax,DISPLAY_MAX_WIDTH
        ja      .done
        mov     ecx,[video_gop_height]
        cmp     ecx,VIDEO_ST_HEIGHT
        jb      .done
        cmp     ecx,DISPLAY_MAX_HEIGHT
        ja      .done
        ; Two 32-bit surfaces, with a further 64 MiB left for startup.
        inc     eax
        and     eax,-2
        imul    eax,ecx
        lea     eax,[rax*8+64*1024*1024+MM_PAGE_SIZE-1]
        shr     eax,MM_PAGE_SHIFT
        mov     rdx,[mm_pmm_state+MM_PMM_STATE.free_pages]
        add     rdx,[mm_high_free]
        cmp     rdx,rax
        jb      .done
        sub     rsp,40
        call    cfl_visible_height
        mov     [video_gop_bottom],eax
        call    video_match_output
        add     rsp,40
        test    eax,eax
        jnz     .done
        mov     dword [video_follow_output],1
.done:
        ret

; Track only committed output changes, outside the GPU transfer path.
; Do not retry a failed allocation every frame under memory pressure.
video_follow_pump:
        cmp     dword [video_follow_output],0
        je      .done
        cmp     qword [gpu_preview_owner],0
        jne     .done
        cmp     qword [app_fullscreen_owner],0
        jne     .done
        sub     rsp,40
        call    video_match_output
        add     rsp,40
        test    eax,eax
        jz      .done
        mov     dword [video_follow_output],0
.done:
        ret

video_match_output:
        video_enter
        mov     r12d,[video_gop_width]
        mov     r13d,[video_gop_height]
        cmp     byte [video_gpu_online],0
        je      .bounds
        mov     r12d,[gpu_width]
        mov     r13d,[gpu_height]
.bounds:
        call    video_limit_dimensions
        mov     ecx,DISPLAY_LOGICAL_MIN_WIDTH
        cmp     r12d,ecx
        cmova   ecx,r12d
        mov     eax,DISPLAY_MAX_WIDTH
        cmp     ecx,eax
        cmova   ecx,eax
        mov     edx,DISPLAY_LOGICAL_MIN_HEIGHT
        cmp     r13d,edx
        cmova   edx,r13d
        mov     eax,DISPLAY_MAX_HEIGHT
        cmp     edx,eax
        cmova   edx,eax
        call    video_set_desktop
        video_leave
        ret

video_set_desktop:
        xor     eax,eax
        cmp     ecx,[video_desktop_width]
        jne     .resize
        cmp     edx,[video_desktop_height]
        je      .unchanged
.resize:
        video_enter
        mov     r13d,ecx
        mov     r14d,edx
        call    video_resize_canvas
        test    eax,eax
        jnz     .out
        mov     ecx,r13d
        mov     edx,r14d
        mov     [video_desktop_width],ecx
        mov     [video_desktop_height],edx
        call    video_publish_geometry
        inc     dword [app_redraw_generation]
        xor     eax,eax
.out:
        video_leave
.unchanged:
        ret

; ECX/EDX = validated visible source dimensions. The fixed-size fullscreen
; ABI temporarily overrides these without changing the desktop preference.
video_publish_geometry:
        cmp     ecx,[video_logical_width]
        jne     .publish
        cmp     edx,[video_logical_height]
        je      .done
.publish:
        sub     rsp,40
        mov     qword [app_cursor_saved],0
        mov     byte [app_cursor_dirty],1
        mov     [video_logical_width],ecx
        mov     [video_logical_height],edx
        dec     ecx
        dec     edx
        cmp     rcx,[input_mouse_x]
        cmova   rcx,[input_mouse_x]
        cmp     rdx,[input_mouse_y]
        cmova   rdx,[input_mouse_y]
        mov     [input_mouse_x],rcx
        mov     [input_mouse_y],rdx
        mov     qword [desktop_menu_flag],0
        mov     qword [app_window_drag_owner],0
        call    desktop_taskbar_layout
        call    app_background_changed
        call    desktop_dock_layout
        call    desktop_dock_update
        call    video_request_full_redraw
        add     rsp,40
.done:
        ret

video_display_revert:
        video_enter
        mov     ebx,[gpu_preview_manual]
        mov     eax,ebx
        test    eax,eax
        jnz     .try
        mov     eax,[gpu_host_size]
        test    eax,eax
        cmovz   eax,[gpu_preview_fallback]
.try:
        mov     esi,eax
        movzx   ecx,ax
        mov     edx,eax
        shr     edx,16
        call    gpu_set_mode
        test    eax,eax
        jz      .restore
        test    ebx,ebx
        jnz     .out
        ; The host request can outgrow available backing during the preview.
        ; The previous scanout already has enough backing for its old size.
        mov     edx,[gpu_preview_fallback]
        cmp     edx,esi
        je      .out
        movzx   ecx,dx
        shr     edx,16
        call    gpu_set_mode
        test    eax,eax
        jnz     .out
.restore:
        mov     [gpu_manual_size],ebx
        mov     qword [gpu_preview_owner],0
.out:
        video_leave
        ret

; This continues even when the application exits during a preview.
video_display_expire:
        cmp     qword [gpu_preview_owner],0
        je      .done
        mov     rax,[irq_tick_count]
        cmp     rax,[gpu_preview_deadline]
        jb      .done
        add     rax,100               ; bound retry rate if the old mode cannot be restored yet
        mov     [gpu_preview_deadline],rax
        jmp     video_display_revert
.done:
        ret
