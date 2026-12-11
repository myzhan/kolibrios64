app_h_fullscreen:
        app_enter
        mov     r12, rcx
        mov     rbp, [app_task_running]
        mov     rax, [r12 + CPU_FRAME_RSI]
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
        cmp     rbp, [app_fullscreen_owner]
        je      .ok
        cmp     qword [app_fullscreen_owner], 0
        jne     .busy
        cmp     dword [video_fb_state + VIDEO_FB_STATE.width], APP_SCREEN_W
        jb      .notready
        cmp     dword [video_fb_state + VIDEO_FB_STATE.height], APP_SCREEN_H
        jb      .notready
        mov     [app_fullscreen_owner], rbp
        mov     dword [app_fullscreen_rows], 0
        jmp     .ok

.upload:
        mov     r13, [r12 + CPU_FRAME_R10]
        mov     r14, [r12 + CPU_FRAME_R8]
        cmp     r13, APP_SCREEN_H
        jae     .invalid
        test    r14, r14
        jz      .invalid
        cmp     r14, APP_SCREEN_H
        ja      .invalid
        lea     r15, [r13 + r14]
        cmp     r15, APP_SCREEN_H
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
        cmp     r15d, APP_SCREEN_H
        je      .reverse_progress
        neg     r15d
        cmp     r15d, [app_fullscreen_rows]
        jne     .invalid
.reverse_progress:
        mov     r15d, APP_SCREEN_H
        test    r13d, r13d
        jz      .copy
        mov     r15d, r13d
        neg     r15d
.copy:
        imul    r13d, APP_SCREEN_W * 4
        imul    r14d, APP_SCREEN_W * 4
        mov     rcx, [r12 + CPU_FRAME_RDX]
        mov     rdx, r14
        xor     r8d, r8d
        call    app_check_range
        test    eax, eax
        jnz     .out
        mov     rcx, [r12 + CPU_FRAME_RDX]
        lea     rdx, [app_fullscreen_pixels]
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
        cmp     dword [app_fullscreen_rows], APP_SCREEN_H
        jne     .invalid
        lea     rcx, [app_fullscreen_pixels]
        xor     edx, edx
        xor     r8d, r8d
        mov     r9d, APP_SCREEN_W
        mov     dword [rsp + 32], APP_SCREEN_H
        call    video_blit_rect
        test    eax, eax
        jnz     .notready
        mov     qword [app_cursor_saved],0
        mov     dword [app_fullscreen_rows], 0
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
.out:
        ret
