; Change the runtime desktop backdrop while retaining its shortcuts and bar.
BACKGROUND_FRAME_BYTES = DESKTOP_SCREEN_W * DESKTOP_SCREEN_H * 4
BACKGROUND_HEADER_BYTES = 12
; Aligned pixel array, with room for an on-disk header and an EOF probe.
; Preserve Pic4 strips separately from the 1024x768 logical readback.
BACKGROUND_STRIP_BYTES = BACKGROUND_STRIP_WIDTH * BACKGROUND_STRIP_HEIGHT * 4
BACKGROUND_BUFFER_BYTES = 16 + BACKGROUND_FRAME_BYTES + BACKGROUND_STRIP_BYTES + 1
assert BACKGROUND_MAX_WIDTH = DESKTOP_SCREEN_W
assert BACKGROUND_MAX_HEIGHT = DESKTOP_SCREEN_H
BACKGROUND_MAGIC = 'KBG1'

; Paint the complete stock source on a near-16:9 GOP Fill/Safe viewport.
; EAX = 1 on success. Otherwise the caller paints the original crop.
desktop_wide_wallpaper:
        xor     eax, eax
        ; Fit uses the logical aspect. Fill and Safe use the physical one.
        mov     edx,[video_logical_width]
        mov     ecx,[video_logical_height]
        cmp     byte [video_gpu_online], 0
        jne     .aspect
        cmp     byte [video_gop_viewport], GOP_VIEW_FIT
        je      .aspect
        mov     edx,[video_gop_width]
        mov     ecx,[video_gop_height]
.aspect:
        imul    edx,9
        imul    ecx,16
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
        test    rbx, BACKGROUND_BGR24
        jz      .format
        mov     rax,rbx
        and     rax,not (BACKGROUND_BGR24 or BACKGROUND_PERSIST)
        cmp     rax,BACKGROUND_TILE
        je      .format
        cmp     rax,BACKGROUND_STRETCH
        mov     eax,APP_EINVAL
        jne     .out
.format:
        and     rbx, not (BACKGROUND_PERSIST or BACKGROUND_BGR24)
        test    rbx, rbx
        jz      .default
        mov     rax, [r14 + CPU_FRAME_RDX]
        call    desktop_background_dimensions
        test    eax, eax
        jnz     .out
        mov     rcx, [r14 + CPU_FRAME_RSI]
        mov     ebp,r15d
        test    qword [r14 + CPU_FRAME_R10],BACKGROUND_BGR24
        jz      .input
        shr     ebp,2
        lea     ebp,[rbp*3]
.input:
        mov     edx, ebp
        xor     r8d, r8d
        call    app_check_range
        test    eax, eax
        jnz     .out
        call    desktop_background_ensure_buffer
        test    eax, eax
        jnz     .out
        mov     rcx, [r14 + CPU_FRAME_RSI]
        mov     r8d, ebp
        call    app_copy_from_user
        test    eax, eax
        jnz     .out
        cmp     ebp,r15d
        je      .ready
        call    desktop_background_unpack
.ready:
        mov     r10d, [r14 + CPU_FRAME_RDX]
        mov     rdx, [desktop_background_buffer]
        sub     rdx, BACKGROUND_HEADER_BYTES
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
        jz      .publish
        mov     dword [rdx], BACKGROUND_MAGIC
        mov     [rdx + 4], r10d
        mov     [rdx + 8], ebx
        lea     rcx, [desktop_background_path]
        lea     r8d, [r15 + BACKGROUND_HEADER_BYTES]
        xor     r9d, r9d
        call    fs_write_file
.publish:
        ; A failed disk write still changes the live desktop and returns
        ; the filesystem status. Notify after the cache is ready.
        mov     [rsp+32],eax
        test    ebx,ebx
        jz      .changed
        call    desktop_background_publish
.changed:
        call    app_background_changed
        mov     eax,[rsp+32]
.out:
        cdqe
        desktop_leave
        ret

; R15D = size of the unpacked image in bytes. Walk backwards so no
; source byte is overwritten before use. Load exactly three bytes even
; for the final pixel. Disk records always keep the original BGRX ABI.
desktop_background_unpack:
        mov     rdi,[desktop_background_buffer]
        mov     ecx,r15d
        shr     ecx,2
        lea     rsi,[rcx*3]
        add     rsi,rdi
        add     rdi,r15
.pixel:
        movzx   eax,byte [rsi-1]
        shl     eax,16
        mov     ax,[rsi-3]
        sub     rsi,3
        sub     rdi,4
        mov     [rdi],eax
        dec     ecx
        jnz     .pixel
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
        jbe     .normal
        cmp     r12d, BACKGROUND_STRIP_WIDTH
        ja      .invalid
        cmp     r13d, BACKGROUND_STRIP_HEIGHT
        ja      .invalid
.normal:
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

; Keep the compact input at the beginning of the cached frame.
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
        test    eax,eax
        jnz     .out
        add     rdx,16
        mov     [desktop_background_buffer], rdx
.out:
        ret

desktop_background_publish:
        desktop_enter
        mov     rdi, [desktop_background_buffer]
        mov     dword [desktop_tile_width],0
        cmp     ebx, BACKGROUND_GRADIENT
        jne     .raster
        ; The first output row would overwrite all four source colors.
        mov     rax,[rdi]
        mov     rdx,[rdi+8]
        mov     [rdi-16],rax
        mov     [rdi-8],rdx
        call    desktop_background_gradient
        jmp     .compose
.raster:
        mov     [desktop_tile_width],r12d
        mov     [desktop_tile_height],r13d
        cmp     r12d,DESKTOP_SCREEN_W
        jbe     .ordinary
        cld
        mov     rsi,rdi
        add     rdi,BACKGROUND_FRAME_BYTES
        mov     ecx,r15d
        shr     ecx,2
        rep     movsd
        mov     byte [desktop_background_active],bl
        mov     byte [app_window_dirty],1
        mov     r13,[desktop_background_buffer]
        mov     r12,r13
        mov     r14d,DESKTOP_SCREEN_W*4
        mov     r8d,DESKTOP_SCREEN_W
        mov     r9d,DESKTOP_SCREEN_H
        jmp     desktop_background_fit.strip
.ordinary:
        cmp     r15d,BACKGROUND_FRAME_BYTES
        je      .compose
        call    desktop_background_expand
.compose:
        mov     [desktop_background_active],bl
        mov     byte [app_window_dirty], 1
        desktop_leave
        ret

desktop_background_path db '/K64BG.BIN', 0

; The source fits the logical desktop on both axes. For either mapping,
; source(x,y) <= destination(x,y) in linear memory. Expand bottom-up and
; right-to-left so no write destroys a pixel still needed by another row.
desktop_background_expand:
        lea     r11,[rdi+BACKGROUND_FRAME_BYTES]
        mov     r14d,DESKTOP_SCREEN_H
.row:
        dec     r14d
        mov     eax,r14d
        xor     edx,edx
        cmp     ebx,BACKGROUND_TILE
        je      .repeat
        imul    eax,r13d
        mov     ecx,DESKTOP_SCREEN_H
        div     ecx
        imul    eax,r12d
        lea     rsi,[rdi+rax*4]
        mov     ecx,DESKTOP_SCREEN_W
        mov     edx,r12d
        xor     r8d,r8d
.stretch:
        sub     r8d,r12d
        jns     .pixel
        add     r8d,DESKTOP_SCREEN_W
        dec     edx
.pixel:
        mov     eax,[rsi+rdx*4]
        sub     r11,4
        mov     [r11],eax
        dec     ecx
        jnz     .stretch
        jmp     .next
.repeat:
        div     r13d
        imul    edx,r12d
        lea     rsi,[rdi+rdx*4]
        mov     eax,DESKTOP_SCREEN_W
        xor     edx,edx
        div     r12d
        mov     ecx,DESKTOP_SCREEN_W
.tile:
        test    edx,edx
        cmovz   edx,r12d
        dec     edx
        mov     eax,[rsi+rdx*4]
        sub     r11,4
        mov     [r11],eax
        dec     ecx
        jnz     .tile
.next:
        test    r14d,r14d
        jnz     .row
        ret

; Stretch the four colors over the full logical screen using bilinear weights.
desktop_background_gradient:
        cld
        lea     r14, [rdi - 16]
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

; RCX = cached 1024x768 source. The wide wallpaper decoder uses the
; static canvas as scratch. That source may alias the destination only
; when shrinking in place, where every read precedes the matching write.
desktop_background_fit:
        desktop_enter
        cld
        mov     r12,rcx
        mov     r13,[video_canvas_ptr]
        mov     r14d,[video_canvas_stride]
        mov     r8d,[video_logical_width]
        mov     r9d,[video_logical_height]
        mov     r10d,DESKTOP_SCREEN_W
        mov     r11d,DESKTOP_SCREEN_H
        cmp     byte [desktop_background_active],0
        je      .mapped
        cmp     dword [desktop_tile_width],DESKTOP_SCREEN_W
        jbe     .mapped
.strip:
        ; Both publish and fit have a desktop_enter frame. Use the raw
        ; strip for the cache and for each actual viewport, without cropping.
        add     r12,BACKGROUND_FRAME_BYTES
        mov     r10d,[desktop_tile_width]
        mov     r11d,[desktop_tile_height]
.mapped:
        xor     ebx,ebx
        cmp     byte [desktop_background_active],BACKGROUND_TILE
        je      .tile
        mov     ebp,-1
.row:
        mov     eax,ebx
        imul    eax,r11d
        xor     edx,edx
        div     r9d
        mov     rdi,r13
        mov     ecx,r8d
        cmp     eax,ebp
        je      .duplicate
        mov     ebp,eax
        imul    eax,r10d
        lea     rsi,[r12+rax*4]
        cmp     ecx,r10d
        je      .copy
        xor     edx,edx
.pixel:
        mov     eax,[rsi]
        stosd
        add     edx,r10d
.advance:
        cmp     edx,r8d
        jb      .next
        sub     edx,r8d
        add     rsi,4
        jmp     .advance
.next:
        dec     ecx
        jnz     .pixel
        jmp     .next_row
.duplicate:
        mov     rsi,r13
        sub     rsi,r14
.copy:
        rep     movsd
.next_row:
        add     r13,r14
        inc     ebx
        cmp     ebx,r9d
        jb      .row
        jmp     .done
.tile:
        ; Repeat only whole tiles from the cached row, so arbitrary tile
        ; sizes remain seamless beyond the right and bottom cache edges.
        mov     eax,r10d
        xor     edx,edx
        div     dword [desktop_tile_width]
        mov     ebp,r10d
        sub     ebp,edx
.tile_row:
        mov     eax,ebx
        xor     edx,edx
        div     dword [desktop_tile_height]
        imul    edx,r10d
        lea     r15,[r12+rdx*4]
        mov     rdi,r13
        mov     edx,r8d
.repeat:
        mov     rsi,r15
        mov     ecx,ebp
        cmp     ecx,edx
        cmova   ecx,edx
        sub     edx,ecx
        rep     movsd
        jnz     .repeat
        add     r13,r14
        inc     ebx
        cmp     ebx,r9d
        jb      .tile_row
.done:
        desktop_leave
        ret

desktop_shortcuts_draw:
        cmp     byte [icon_drop_valid],0
        jne     desktop_icons_draw
        cmp     dword [desktop_icons_custom],0
        jne     desktop_icons_draw
        desktop_enter
        cld
        xor     r14d,r14d
        lea     rsi, [desktop_overlay_spans]
        mov     r13d,[desktop_work_top]
        sub     rsp,32
        call    .overlay
        add     rsp,32
        mov     r14d,CLASSIC_BAR_Y
        lea     rsi, [desktop_overlay_bottom]
        mov     r13d,[desktop_work_bottom]
        sub     r13d,CLASSIC_BAR_Y
        sub     rsp,32
        call    .overlay
        add     rsp,32
        desktop_leave
        ret
.overlay:
        mov     r12,[video_canvas_ptr]
        mov     r15d,[video_canvas_stride]
.span:
        lodsd
        cmp     eax, -1
        je      .done
        ; Both shortcut banks are encoded in stock, full-stride coordinates.
        mov     edx,eax
        shr     eax,10
        and     edx,DESKTOP_SCREEN_W-1
        cmp     edx,DESKTOP_SCREEN_W/2
        jb      .left_bank
        sub     edx,DESKTOP_SCREEN_W
        add     edx,[video_logical_width]
.left_bank:
        lea     rdi,[r12+rdx*4]
        add     eax,r13d
        imul    eax,r15d
        add     rdi,rax
        cmp     dword [classic_shortcut_step],CLASSIC_CELL
        je      .length
        ; Tighten row spacing for a tall taskbar on a short screen.
        mov     eax,[rsi-4]
        shr     eax,10
        sub     eax,r14d
        cdq
        mov     ecx,CLASSIC_CELL
        idiv    ecx
        mov     ecx,[classic_shortcut_step]
        sub     ecx,CLASSIC_CELL
        imul    eax,ecx
        test    r14d,r14d
        jz      .adjust
        sub     eax,ecx
.adjust:
        cdqe
        imul    rax,r15
        add     rdi,rax
.length:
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
