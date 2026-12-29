; Run before the first desktop frame, when neither history contains bands.
fixture_sparse:
        app_enter
        push    qword [video_logical_width]
        push    qword [video_gpu_dirty]     ; includes online
        movzx   eax,byte [video_gop_seeded]
        push    rax
        movzx   eax,byte [video_gop_present_kind]
        push    rax
        sub     rsp,32
        mov     dword [video_logical_width],3840
        mov     dword [video_logical_height],2160
        mov     byte [video_gpu_online],0
        mov     byte [video_gop_seeded],1
        mov     byte [video_gpu_dirty],0
        call    fixture_wide_viewport
        jc      .fail
        mov     r10d,3824
        mov     r11d,300
        call    .add
        xor     r10d,r10d
        mov     r11d,300
        call    .add
        cmp     dword [video_damage_bytes],128*600
        jne     .fail
        mov     dword [cfl_old_end],0
        mov     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        call    cfl_flip_merge
        cmp     byte [video_gop_present_kind],1
        jne     .fail
        mov     r10d,1024
        call    .flip
        cmp     dword [video_damage_bytes],192*600
        jne     .fail
        mov     r10d,2048
        call    .flip
        cmp     dword [video_damage_bytes],128*600
        jne     .fail
        cmp     dword [video_damage_top],500
        jne     .fail
        lea     rdi,[video_damage_rows]
        xor     eax,eax
        mov     ecx,VIDEO_SPANS
        cld
        rep     stosq
        lea     rdi,[video_damage_rows]
        lea     rsi,[.cases]
.loop:
        mov     r10d,[rsi]
        mov     r8d,[rsi+4]
        call    video_span_insert
        cmp     eax,[rsi+8]
        jne     .fail
        add     rsi,12
        lea     rax,[.end]
        cmp     rsi,rax
        jb      .loop
        cmp     dword [rdi],0
        jne     .fail
        cmp     dword [rdi+4],15360
        jne     .fail
        cmp     qword [rdi+8],0
        jne     .fail
        lea     rsi,[.ok]
        call    com1_puts
.fail:
        mov     dword [cfl_old_end],0
        add     rsp,32
        pop     rax
        mov     [video_gop_present_kind],al
        pop     rax
        mov     [video_gop_seeded],al
        pop     qword [video_gpu_dirty]
        pop     qword [video_logical_width]
        app_leave
        ret
.flip:
        sub     rsp,40
        mov     byte [video_gpu_dirty],0
        mov     r11d,500
        call    .add
        mov     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        call    cfl_flip_merge
        add     rsp,40
        ret
.add:
        mov     r8d,16
        mov     r9d,600
        jmp     video_damage_rect
.cases:
        dd 4096,4128,32, 1024,1056,32, 1088,1120,32, 2048,2080,32
        dd 1088,1120,0, 15328,15360,64  ; join 1056..1088
        dd 0,32,960                    ; join 1120..2048
        dd 32,4096,992+2016            ; bridge both gaps
        dd 0,15360,15328-4128
.end:
.ok db 'SPARSE-DAMAGE-OK',13,10,0

; 16384 x 1024 is within the 64 MiB GOP byte budget but wider than
; an individual worker's row. Only aspect-fit is safe in this mode.
fixture_wide_viewport:
        app_enter
        push    qword [video_gop_width]
        push    qword [app_task_running]
        sub     rsp,32+((CPU_FRAME_SIZE+15) and -16)
        mov     rax,[app_window_front]
        mov     [app_task_running],rax
        mov     dword [video_gop_width],16384
        mov     dword [video_gop_height],1024
        lea     r12,[rsp+32]
        mov     qword [r12+CPU_FRAME_RSI],0
        call    video_display_mode
        test    dword [r12+CPU_FRAME_RDX],DISPLAY_VIEWPORT or DISPLAY_INSET_PANEL
        jnz     .fail
        mov     qword [r12+CPU_FRAME_RSI],DISPLAY_VIEWPORT_SET
        mov     qword [r12+CPU_FRAME_RDX],GOP_VIEW_INSET
        call    video_display_mode
        cmp     eax,VIDEO_ENOTSUP
        jne     .fail
        mov     r12d,16384
        mov     r13d,1024
        mov     ecx,GOP_VIEW_INSET
        call    video_fit_policy
        cmp     r14d,1024*3840/2160
        jne     .fail
        cmp     r15d,1024
        jne     .fail
        mov     dword [video_gop_width],VIDEO_SCANOUT_COLUMNS
        lea     r12,[rsp+32]
        mov     qword [r12+CPU_FRAME_RSI],0
        call    video_display_mode
        test    dword [r12+CPU_FRAME_RDX],DISPLAY_VIEWPORT
        jz      .fail
        xor     ecx,ecx
        jmp     .out
.fail:
        mov     ecx,1
.out:
        add     rsp,32+((CPU_FRAME_SIZE+15) and -16)
        pop     qword [app_task_running]
        pop     qword [video_gop_width]
        app_leave
        bt      ecx,0
        ret
