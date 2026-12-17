APP_FULLSCREEN_VA = 0xffffc0004c000000
assert VIDEO_CAPTURE_VA + VIDEO_MAX_FRAME <= APP_FULLSCREEN_VA
assert APP_FULLSCREEN_VA + VIDEO_MAX_FRAME <= APP_SURFACES_VA

app_h_fullscreen:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_window_running]
        mov     rax, [r12 + CPU_FRAME_RSI]
        cmp     rax, FULLSCREEN_ACQUIRE_NATIVE
        je      .acquire
        cmp     rax, FULLSCREEN_ACQUIRE
        je      .acquire
        cmp     rax, FULLSCREEN_UPLOAD_REVERSE
        ja      .invalid
        cmp     rbp, [app_fullscreen_owner]
        jne     .busy
        cmp     eax, FULLSCREEN_UPLOAD
        je      .upload
        cmp     eax, FULLSCREEN_UPLOAD_REVERSE
        je      .upload
        cmp     eax, FULLSCREEN_PRESENT
        je      .present
        cmp     eax, FULLSCREEN_RELEASE
        je      .release
        jmp     .cursor

.acquire:
        cmp     rbp, [app_window_front]
        jne     .busy
        cmp     qword [desktop_menu_flag], 0
        jne     .busy
        mov     r13d,APP_SCREEN_W
        mov     r14d,APP_SCREEN_H
        cmp     rax,FULLSCREEN_ACQUIRE_NATIVE
        jne     .size
        mov     r13d,[video_desktop_width]
        mov     r14d,[video_desktop_height]
.size:
        cmp     rbp,[app_fullscreen_owner]
        jne     .reserve
        ; A repeated request cannot silently reinterpret an in-flight upload.
        cmp     r13d,[app_fullscreen_width]
        jne     .busy
        cmp     r14d,[app_fullscreen_height]
        jne     .busy
        jmp     .acquired
.reserve:
        cmp     qword [app_fullscreen_owner],0
        jne     .busy
        cmp     [video_fb_state+VIDEO_FB_STATE.width],r13d
        jb      .notready
        cmp     [video_fb_state+VIDEO_FB_STATE.height],r14d
        jb      .notready
        lea     rbx,[app_fullscreen_pixels]
        imul    edx,r13d,4
        imul    edx,r14d
        cmp     edx,APP_SCREEN_W*APP_SCREEN_H*4
        jbe     .publish
        mov     rbx,APP_FULLSCREEN_VA
        mov     rcx,rbx
        lea     r8,[app_fullscreen_mapped]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .out
.publish:
        mov     [app_fullscreen_buffer],rbx
        mov     [app_fullscreen_width],r13d
        mov     [app_fullscreen_height],r14d
        mov     [app_fullscreen_owner],rbp
        mov     dword [app_fullscreen_rows],0
.acquired:
        cmp     qword [r12+CPU_FRAME_RSI],FULLSCREEN_ACQUIRE_NATIVE
        jne     .ok
        shl     r14d,16
        or      r14d,r13d
        mov     [r12+CPU_FRAME_RDX],r14
        jmp     .ok

.upload:
        mov     r13, [r12 + CPU_FRAME_R10]
        mov     r14, [r12 + CPU_FRAME_R8]
        mov     ebx,[app_fullscreen_height]
        cmp     r13, rbx
        jae     .invalid
        test    r14, r14
        jz      .invalid
        cmp     r14, rbx
        ja      .invalid
        lea     r15, [r13 + r14]
        cmp     r15, rbx
        ja      .invalid
        cmp     qword [r12 + CPU_FRAME_RSI], FULLSCREEN_UPLOAD_REVERSE
        je      .reverse
        ; Starting at row zero abandons any previous incomplete upload.
        test    r13d, r13d
        jz      .copy
        cmp     r13d, [app_fullscreen_rows]
        jne     .invalid
        jmp     .copy
.reverse:
        ; Negative progress tracks the upper edge of a bottom-up upload.
        cmp     r15d, ebx
        je      .reverse_progress
        neg     r15d
        cmp     r15d, [app_fullscreen_rows]
        jne     .invalid
.reverse_progress:
        mov     r15d, ebx
        test    r13d, r13d
        jz      .copy
        mov     r15d, r13d
        neg     r15d
.copy:
        mov     eax,[app_fullscreen_width]
        shl     eax,2
        imul    r13d,eax
        imul    r14d,eax
        mov     rcx, [r12 + CPU_FRAME_RDX]
        mov     rdx, r14
        xor     r8d, r8d
        call    app_check_range
        test    eax, eax
        jnz     .out
        mov     rcx, [r12 + CPU_FRAME_RDX]
        mov     rdx, [app_fullscreen_buffer]
        add     rdx, r13
        mov     r8, r14
        call    app_copy_from_user
        test    eax, eax
        jnz     .copy_failed
        mov     [app_fullscreen_rows], r15d
        jmp     .ok
.copy_failed:
        mov     dword [app_fullscreen_rows], 0
        jmp     .out

.present:
        mov     rbx, [r12 + CPU_FRAME_RDX]
        cmp     rbx, 1
        ja      .invalid
        mov     eax,[app_fullscreen_height]
        cmp     [app_fullscreen_rows],eax
        jne     .invalid
        mov     rcx, [app_fullscreen_buffer]
        xor     edx, edx
        xor     r8d, r8d
        mov     r9d, [app_fullscreen_width]
        mov     [rsp + 32],eax
        call    video_blit_rect
        test    eax, eax
        jnz     .notready
        mov     qword [app_cursor_saved],0
        mov     dword [app_fullscreen_rows], 0
        mov     ecx, [app_fullscreen_width]
        mov     edx, [app_fullscreen_height]
        call    video_publish_geometry
        mov     byte [app_fullscreen_visible], 1
        xor     bl, 1
        mov     [app_fullscreen_hidden], bl
        test    bl, bl
        jnz     .refresh
        call    app_window_place_pointer
        jmp     .refresh

.cursor:
        mov     rax, [r12 + CPU_FRAME_RDX]
        cmp     rax, 1
        ja      .invalid
        cmp     byte [app_fullscreen_visible], 0
        je      .notready
        xor     al, 1
        cmp     al, [app_fullscreen_hidden]
        je      .ok
        mov     [app_fullscreen_hidden], al
        test    al, al
        jz      .show
        call    app_window_erase_pointer
        jmp     .refresh
.show:
        call    app_window_place_pointer
.refresh:
        mov     byte [video_gpu_dirty], 1
        jmp     .ok
.release:
        call    app_fullscreen_release
        call    app_window_raise
.ok:
        xor     eax, eax
        jmp     .out
.busy:
        mov     eax, FS_EBUSY
        jmp     .out
.invalid:
        mov     eax, APP_EINVAL
        jmp     .out
.notready:
        mov     eax, APP_ENOTREADY
.out:
        cdqe
        app_leave
        ret

; RBP = task being hidden or removed. Repaint the ordinary desktop on release.
app_fullscreen_release:
        cmp     rbp, [app_fullscreen_owner]
        jne     .out
        mov     qword [app_fullscreen_owner], 0
        mov     byte [app_fullscreen_visible], 0
        mov     byte [app_fullscreen_hidden], 0
        mov     byte [app_window_dirty], 1
        push    r8
        push    r9
        push    r10
        push    r11
        push    rax
        push    rcx
        push    rdx
        sub     rsp,32
        cmp     dword [app_fullscreen_mapped],0
        je      .restore
        mov     rcx,APP_FULLSCREEN_VA
        xor     edx,edx
        lea     r8,[app_fullscreen_mapped]
        call    mm_resize_mapping
.restore:
        mov     ecx,[video_desktop_width]
        mov     edx,[video_desktop_height]
        call    video_publish_geometry
        add     rsp,32
        pop     rdx
        pop     rcx
        pop     rax
        pop     r11
        pop     r10
        pop     r9
        pop     r8
.out:
        ret
