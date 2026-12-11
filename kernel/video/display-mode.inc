; R12 = saved syscall frame. The desktop and native syscalls use the same
; BSP, so a mode command cannot race normal resource transfer or composition.
video_display_mode:
        video_enter
        mov     rax,[r12+CPU_FRAME_RSI]
        test    rax,rax
        jz      .query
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
        mov     edx,DISPLAY_GOP
.result:
        shl     ecx,16
        or      eax,ecx
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     [r12+CPU_FRAME_R8],r8
        mov     [r12+CPU_FRAME_R9],r9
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
