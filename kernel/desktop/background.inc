; Change the runtime desktop backdrop while retaining its shortcuts and bar.
BACKGROUND_FRAME_BYTES = DESKTOP_SCREEN_W * DESKTOP_SCREEN_H * 4
BACKGROUND_HEADER_BYTES = 12
BACKGROUND_TILE_OFFSET = BACKGROUND_FRAME_BYTES + BACKGROUND_HEADER_BYTES
BACKGROUND_BUFFER_BYTES = BACKGROUND_TILE_OFFSET + BACKGROUND_MAX_WIDTH * BACKGROUND_MAX_HEIGHT * 4 + 1
BACKGROUND_MAGIC = 'KBG1'

; Paint the complete stock source on a near-16:9 GOP Fill/Safe viewport.
; EAX = 1 on success. Otherwise the caller paints the original crop.
desktop_wide_wallpaper:
        xor     eax, eax
        cmp     byte [video_gpu_online], 0
        jne     .skip
        cmp     byte [video_gop_viewport], GOP_VIEW_FIT
        je      .skip
        imul    edx, [video_gop_width], 9
        imul    ecx, [video_gop_height], 16
        sub     edx, ecx
        add     edx, 16                 ; include 1366x768 and rounding
        cmp     edx, 32
        ja      .skip
        desktop_enter
        cld
        lea     rdi, [video_canvas]
        lea     r9, [desktop_wide_palette]
        lea     rsi, [r9+16]
        lea     r10, [desktop_wide_end]
        mov     r8d, DESKTOP_SCREEN_W * DESKTOP_SCREEN_H
.run:
        cmp     rsi, r10
        jae     .done
        lodsd
        mov     ecx, eax
        shr     eax, 24
        cmp     eax, 3
        ja      .invalid
        and     ecx, 0xffffff
        jz      .invalid
        sub     r8d, ecx
        jb      .invalid
        mov     eax, [r9+rax*4]
        rep     stosd
        jmp     .run
.done:
        xor     eax, eax
        test    r8d, r8d
        setz    al
        jmp     .out
.invalid:
        xor     eax, eax
.out:
        desktop_leave
.skip:
        ret

align 4
desktop_wide_palette:
        file 'assets/wallpaper-wide.rle'
desktop_wide_end:
assert desktop_wide_end - desktop_wide_palette > 16
assert (desktop_wide_end - desktop_wide_palette) mod 4 = 0

desktop_background_set:
        desktop_enter
        mov     r14, rcx
        mov     rbx, [r14 + CPU_FRAME_R10]
        and     rbx, not BACKGROUND_PERSIST
        test    rbx, rbx
        jz      .default
        mov     rax, [r14 + CPU_FRAME_RDX]
        call    desktop_background_dimensions
        test    eax, eax
        jnz     .out
        mov     rcx, [r14 + CPU_FRAME_RSI]
        mov     edx, r15d
        xor     r8d, r8d
        call    app_check_range
        test    eax, eax
        jnz     .out
        call    desktop_background_ensure_buffer
        test    eax, eax
        jnz     .out
        add     rdx, BACKGROUND_TILE_OFFSET
        mov     rcx, [r14 + CPU_FRAME_RSI]
        mov     r8d, r15d
        call    app_copy_from_user
        test    eax, eax
        jnz     .out
        call    desktop_background_publish
        mov     r10d, [r14 + CPU_FRAME_RDX]
        mov     rdx, [desktop_background_buffer]
        add     rdx, BACKGROUND_FRAME_BYTES
        jmp     .save
.default:
        mov     byte [desktop_background_active], 0
        mov     byte [app_window_dirty], 1
        xor     r15d, r15d
        xor     r10d, r10d
        lea     rdx, [desktop_background_header]
.save:
        xor     eax, eax
        test    qword [r14 + CPU_FRAME_R10], BACKGROUND_PERSIST
        jz      .out
        mov     dword [rdx], BACKGROUND_MAGIC
        mov     [rdx + 4], r10d
        mov     [rdx + 8], ebx
        lea     rcx, [desktop_background_path]
        lea     r8d, [r15 + BACKGROUND_HEADER_BYTES]
        xor     r9d, r9d
        call    fs_write_file
.out:
        cdqe
        desktop_leave
        ret

; At boot restore only a well-formed native record with the exact payload size.
desktop_background_restore:
        desktop_enter
        lea     rcx, [desktop_background_path]
        xor     edx, edx
        call    fs_open
        test    eax, eax
        jnz     .out
        mov     ebp, edx
        mov     ecx, ebp
        lea     rdx, [desktop_background_header]
        mov     r8d, BACKGROUND_HEADER_BYTES
        call    fs_read
        test    eax, eax
        jnz     .close
        cmp     edx, BACKGROUND_HEADER_BYTES
        jne     .close
        cmp     dword [desktop_background_header], BACKGROUND_MAGIC
        jne     .close
        mov     ebx, [desktop_background_header + 8]
        test    ebx, ebx
        jz      .close
        mov     eax, [desktop_background_header + 4]
        call    desktop_background_dimensions
        test    eax, eax
        jnz     .close
        call    desktop_background_ensure_buffer
        test    eax, eax
        jnz     .close
        add     rdx, BACKGROUND_TILE_OFFSET
        mov     ecx, ebp
        lea     r8d, [r15 + 1]
        call    fs_read
        test    eax, eax
        jnz     .close
        cmp     edx, r15d
        jne     .close
        mov     ecx, ebp
        call    fs_close
        call    desktop_background_publish
        jmp     .out
.close:
        mov     ecx, ebp
        call    fs_close
.out:
        desktop_leave
        ret

; EBX mode, RAX packed dimensions. R12D/R13D dimensions, R15D byte count.
desktop_background_dimensions:
        cmp     rbx, BACKGROUND_STRETCH
        ja      .invalid
        mov     rdx, rax
        shr     rdx, 32
        jnz     .invalid
        movzx   r12d, ax
        shr     eax, 16
        mov     r13d, eax
        test    r12d, r12d
        jz      .invalid
        test    r13d, r13d
        jz      .invalid
        cmp     r12d, BACKGROUND_MAX_WIDTH
        ja      .invalid
        cmp     r13d, BACKGROUND_MAX_HEIGHT
        ja      .invalid
        cmp     ebx, BACKGROUND_GRADIENT
        jne     .size
        cmp     eax, 2
        jne     .invalid
        cmp     r12d, 2
        jne     .invalid
.size:
        mov     r15d, r12d
        imul    r15d, r13d
        shl     r15d, 2
        xor     eax, eax
        ret
.invalid:
        mov     eax, APP_EINVAL
        ret

; The cached frame and the input staging area live in one lazy heap block.
desktop_background_ensure_buffer:
        xor     eax, eax
        mov     rdx, [desktop_background_buffer]
        test    rdx, rdx
        jnz     .out
        sub     rsp, 40
        mov     ecx, BACKGROUND_BUFFER_BYTES
        xor     edx, edx
        call    heap_alloc
        add     rsp, 40
        mov     [desktop_background_buffer], rdx
.out:
        ret

desktop_background_publish:
        desktop_enter
        mov     rdi, [desktop_background_buffer]
        cmp     ebx, BACKGROUND_GRADIENT
        je      .gradient
        cmp     ebx, BACKGROUND_STRETCH
        je      .stretch
        call    desktop_background_repeat
        jmp     .compose
.stretch:
        call    desktop_background_stretch
        jmp     .compose
.gradient:
        call    desktop_background_gradient
.compose:
        mov     byte [desktop_background_active], 1
        mov     byte [app_window_dirty], 1
        desktop_leave
        ret

desktop_background_path db '/K64BG.BIN', 0

; Scale the tile to the full logical desktop; the taskbar is composited later.
desktop_background_stretch:
        cld
        lea     r11, [rdi + BACKGROUND_TILE_OFFSET]
        xor     r14d, r14d
.row:
        mov     eax, r14d
        imul    eax, r13d
        xor     edx, edx
        mov     ecx, DESKTOP_SCREEN_H
        div     ecx
        imul    eax, r12d
        lea     rsi, [r11 + rax*4]
        mov     ecx, DESKTOP_SCREEN_W
        xor     edx, edx
.pixel:
        mov     eax, [rsi]
        stosd
        add     edx, r12d
        cmp     edx, DESKTOP_SCREEN_W
        jb      .next
        sub     edx, DESKTOP_SCREEN_W
        add     rsi, 4
.next:
        loop    .pixel
        inc     r14d
        cmp     r14d, DESKTOP_SCREEN_H
        jb      .row
        ret

; R12D/R13D = tile dimensions, RDI = output frame.
desktop_background_repeat:
        cld
        lea     r11, [rdi + BACKGROUND_TILE_OFFSET]
        xor     r14d, r14d
        mov     r15d, DESKTOP_SCREEN_H
.row:
        mov     eax, r14d
        imul    eax, r12d
        lea     rbx, [r11 + rax*4]
        mov     rsi, rbx
        mov     ecx, DESKTOP_SCREEN_W
        mov     edx, r12d
.pixel:
        movsd
        dec     edx
        jnz     .advance
        mov     rsi, rbx
        mov     edx, r12d
.advance:
        loop    .pixel
        inc     r14d
        cmp     r14d, r13d
        jb      .next
        xor     r14d, r14d
.next:
        dec     r15d
        jnz     .row
        ret

; Stretch the four colors over the full logical screen using bilinear weights.
desktop_background_gradient:
        cld
        lea     r14, [rdi + BACKGROUND_TILE_OFFSET]
        xor     r15d, r15d
.row:
        imul    eax, r15d, 256
        xor     edx, edx
        mov     ecx, DESKTOP_SCREEN_H - 1
        div     ecx
        mov     ecx, eax
        mov     eax, [r14]
        mov     edx, [r14 + 8]
        call    desktop_blend_bgr
        mov     r12d, eax
        mov     eax, [r14 + 4]
        mov     edx, [r14 + 12]
        call    desktop_blend_bgr
        mov     r13d, eax
        xor     esi, esi
.pixel:
        imul    eax, esi, 256
        xor     edx, edx
        mov     ecx, DESKTOP_SCREEN_W - 1
        div     ecx
        mov     ecx, eax
        mov     eax, r12d
        mov     edx, r13d
        call    desktop_blend_bgr
        stosd
        inc     esi
        cmp     esi, DESKTOP_SCREEN_W
        jb      .pixel
        inc     r15d
        cmp     r15d, DESKTOP_SCREEN_H
        jb      .row
        ret

desktop_shortcuts_draw:
        desktop_enter
        cld
        lea     rsi, [desktop_overlay_spans]
        mov     r13d,[desktop_work_top]
        sub     rsp,32
        call    .overlay
        add     rsp,32
        lea     rsi, [desktop_overlay_bottom]
        mov     r13d,[desktop_work_bottom]
        sub     r13d,CLASSIC_BAR_Y
        sub     rsp,32
        call    .overlay
        add     rsp,32
        desktop_leave
        ret
.overlay:
        movsxd  r13,r13d
        imul    r13,DESKTOP_SCREEN_W*4
        lea     r12,[video_canvas+r13]
.span:
        lodsd
        cmp     eax, -1
        je      .done
        lea     rdi, [r12 + rax*4]
        lodsd
        mov     ebp, eax
.pixel:
        lodsd
        mov     ecx, eax
        shr     ecx, 24
        mov     edx, eax
        and     edx, 0xffffff
        mov     eax, [rdi]
        inc     ecx                     ; 255 (opaque) maps to weight 256
        call    desktop_blend_bgr
        stosd
        dec     ebp
        jnz     .pixel
        jmp     .span
.done:
        ret

; EAX/EDX = BGR colors, ECX = weight of the second color (0..256).
; Return the interpolated BGR color in EAX. Preserve ECX, ESI, EDI.
desktop_blend_bgr:
        mov     r11d, 256
        sub     r11d, ecx
        mov     r8d, eax
        mov     r9d, edx
        and     eax, 0xff00ff
        and     edx, 0xff00ff
        imul    eax, r11d
        imul    edx, ecx
        add     eax, edx
        and     eax, 0xff00ff00
        and     r8d, 0xff00
        and     r9d, 0xff00
        imul    r8d, r11d
        imul    r9d, ecx
        add     r8d, r9d
        and     r8d, 0xff0000
        or      eax, r8d
        shr     eax, 8
        ret

desktop_overlay_spans:
        file 'assets/classic-overlay.runs'
desktop_overlay_bottom:
        file 'assets/classic-overlay-bottom.runs'
