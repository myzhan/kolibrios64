; Select a centered fit or a panned 1:1 view without decoding off-screen pixels.
setup_view:
        mov     dword [render_stride], STRIDE
        mov     r12d, [view_width]
        mov     r13d, [view_height]
        mov     dword [source_x], 0
        mov     dword [source_y], 0
if defined ZSEA_VIEWER
        cmp     dword [zoom_percent], 0
        jne     .zoom
else
        cmp     byte [native_size], 0
        jne     .native
end if
        mov     r8d, VIEW_W
        mov     r9d, VIEW_H
        call    fit_image
        jmp     .center
if defined ZSEA_VIEWER
.zoom:
        mov     eax, [pan_x]
        mov     edx, r12d
        mov     ecx, VIEW_W
        call    zoom_axis
        mov     [source_x], eax
        mov     [pan_x], eax
        mov     [source_width], edx
        mov     r12d, ecx
        mov     eax, [pan_y]
        mov     edx, r13d
        mov     ecx, VIEW_H
        call    zoom_axis
        mov     [source_y], eax
        mov     [pan_y], eax
        mov     [source_height], edx
        mov     r13d, ecx
else
.native:
        mov     eax, [pan_x]
        mov     edx, r12d
        mov     ecx, VIEW_W
        call    clip_axis
        mov     [source_x], eax
        mov     [pan_x], eax
        mov     [source_width], edx
        mov     r12d, edx
        mov     eax, [pan_y]
        mov     edx, r13d
        mov     ecx, VIEW_H
        call    clip_axis
        mov     [source_y], eax
        mov     [pan_y], eax
        mov     [source_height], edx
        mov     r13d, edx
end if
.center:
        mov     [render_width], r12d
        mov     [render_height], r13d
        mov     eax, VIEW_W
        sub     eax, r12d
        shr     eax, 1
        mov     edx, VIEW_H
        sub     edx, r13d
        shr     edx, 1
        lea     ecx, [rax + VIEW_X]
        mov     [viewport_x], ecx
        lea     ecx, [rdx + VIEW_Y]
        mov     [viewport_y], ecx
        imul    edx, STRIDE
        lea     rdi, [frame + VIEW_Y * STRIDE + VIEW_X * 4]
        lea     rdi, [rdi + rax*4]
        add     rdi, rdx
        mov     [render_dst], rdi
        ret

if defined ZSEA_VIEWER
; EAX pan, EDX image size, ECX viewport size. Preserve at least one
; source pixel and return clipped pan (EAX), source (EDX), output (ECX).
zoom_axis:
        mov     r10d, eax
        mov     r11d, edx
        mov     r9d, ecx
        imul    eax, ecx, 100
        mov     ecx, [zoom_percent]
        lea     eax, [rax+rcx-1]
        xor     edx, edx
        div     ecx
        mov     ecx, eax
        mov     eax, r10d
        mov     edx, r11d
        call    clip_axis
        mov     r10d, eax
        mov     r11d, edx
        mov     eax, edx
        imul    eax, [zoom_percent]
        add     eax, 99
        xor     edx, edx
        mov     ecx, 100
        div     ecx
        cmp     eax, r9d
        cmova   eax, r9d
        mov     ecx, eax
        mov     eax, r10d
        mov     edx, r11d
        ret
end if

; R12D/R13D image dimensions, R8D/R9D viewport. Return a nonempty fit size.
fit_image:
        mov     [source_width], r12d
        mov     [source_height], r13d
        mov     eax, r13d
        imul    eax, r8d
        mov     ecx, r12d
        imul    ecx, r9d
        xor     edx, edx
        cmp     eax, ecx
        ja      .fit_height
        div     r12d
        mov     r12d, r8d
        mov     r13d, eax
        jmp     .nonzero
.fit_height:
        mov     eax, ecx
        div     r13d
        mov     r12d, eax
        mov     r13d, r9d
.nonzero:
        mov     eax, 1
        cmp     r12d, eax
        cmovb   r12d, eax
        cmp     r13d, eax
        cmovb   r13d, eax
        ret

; EAX pan, EDX source size, ECX viewport. Return clamped pan and visible size.
clip_axis:
        cmp     edx, ecx
        cmovb   ecx, edx
        sub     edx, ecx
        xor     r8d, r8d
        cmp     eax, r8d
        cmovl   eax, r8d
        cmp     eax, edx
        cmova   eax, edx
        mov     edx, ecx
        ret

render_image:
if defined ZSEA_VIEWER
        call    zsea_reset_filter
end if
        mov     r12, [render_dst]
        xor     r13d, r13d
        cmp     byte [rbp + image_png], 0
        je      .row
        cmp     byte [flip_y], 0
        jne     .reverse
.row:
        call    render_image_row
        test    eax, eax
        jnz     .out
        mov     eax, [render_stride]
        add     r12, rax
        inc     r13d
        cmp     r13d, [render_height]
        jb      .row
        xor     eax, eax
.out:
        ret
.reverse:
        mov     r13d, [render_height]
        dec     r13d
        mov     eax, r13d
        imul    eax, [render_stride]
        add     r12, rax
.back:
        call    render_image_row
        test    eax, eax
        jnz     .out
        mov     eax, [render_stride]
        sub     r12, rax
        dec     r13d
        jns     .back
        xor     eax, eax
        ret

; R12 destination row, R13D row within the fitted image.
render_image_row:
if defined ZSEA_VIEWER
        test    dword [zsea_options + ZSEA_FLAGS], ZSEA_BILINEAR
        jnz     zsea_bilinear_row
end if
        mov     eax, r13d
        imul    eax, [source_height]
        xor     edx, edx
        div     dword [render_height]
        add     eax, [source_y]
        cmp     byte [flip_y], 0
        je      .scanline
        not     eax
        add     eax, [view_height]
.scanline:
        add     eax, [crop_y]
        call    load_view_scanline
        test    eax, eax
        jnz     .out
        lea     rsi, [scanline]
        xor     r15d, r15d
.pixel:
        mov     eax, r15d
        imul    eax, [source_width]
        xor     edx, edx
        div     dword [render_width]
        add     eax, [source_x]
        cmp     byte [flip_x], 0
        je      .color
        not     eax
        add     eax, [view_width]
.color:
        add     eax, [crop_x]
        call    read_view_pixel
        mov     [r12 + r15*4], eax
        inc     r15d
        cmp     r15d, [render_width]
        jb      .pixel
        xor     eax, eax
.out:
        ret

paint_fullscreen:
if defined ZSEA_VIEWER
        call    zsea_reset_filter
end if
        mov     r12d, [view_width]
        mov     r13d, [view_height]
        mov     r8d, [full_width]
        mov     r9d, [full_height]
        call    fit_image
        mov     [render_width], r12d
        mov     [render_height], r13d
        mov     eax, [full_width]
        sub     eax, r12d
        shr     eax, 1
        mov     [full_left], eax
        mov     eax, [full_height]
        sub     eax, r13d
        shr     eax, 1
        mov     [full_top], eax
        mov     dword [source_x], 0
        mov     dword [source_y], 0
        mov     al, [rbp + image_png]
        and     al, [flip_y]
        mov     [full_reverse], al
        mov     dword [full_first], 0
        test    al, al
        jz      .batch
        mov     eax, [full_height]
        mov     [full_first], eax
.batch:
        ; Flipped PNG decoding moves from bottom to top. Keep each upload
        ; in top-to-bottom memory order even for the final partial band.
        mov     eax, [full_height]
        sub     eax, [full_first]
        cmp     byte [full_reverse], 0
        cmovne  eax, [full_first]
        cmp     eax, [full_capacity]
        cmova   eax, [full_capacity]
        mov     [full_count], eax
        cmp     byte [full_reverse], 0
        je      .clear
        sub     [full_first], eax
.clear:
        lea     rdi, [full_pixels]
        mov     ecx, [full_width]
        imul    ecx, eax
        xor     eax, eax
        rep stosd
        mov     eax, [full_first]
        cmp     byte [full_reverse], 0
        je      .row_start
        add     eax, [full_count]
        dec     eax
.row_start:
        mov     [full_row], eax
.row:
        mov     r13d, [full_row]
        sub     r13d, [full_top]
        cmp     r13d, [render_height]
        jae     .next
        mov     eax, [full_row]
        sub     eax, [full_first]
        imul    eax, [full_width]
        add     eax, [full_left]
        lea     r12, [full_pixels]
        lea     r12, [r12 + rax*4]
        call    render_image_row
        test    eax, eax
        jnz     .out
.next:
        cmp     byte [full_reverse], 0
        jne     .back_row
        inc     dword [full_row]
        mov     eax, [full_first]
        add     eax, [full_count]
        cmp     eax, [full_row]
        ja      .row
        mov     esi, FULLSCREEN_UPLOAD
        jmp     .upload
.back_row:
        dec     dword [full_row]
        mov     eax, [full_first]
        cmp     [full_row], eax
        jge     .row
        mov     esi, FULLSCREEN_UPLOAD_REVERSE
.upload:
        lea     rdx, [full_pixels]
        mov     r10d, [full_first]
        mov     r8d, [full_count]
        call    fullscreen_call
        test    eax, eax
        jnz     .out
        cmp     byte [full_reverse], 0
        jne     .back_batch
        mov     eax, [full_count]
        add     [full_first], eax
        mov     eax, [full_height]
        cmp     [full_first], eax
        jb      .batch
        jmp     .present
.back_batch:
        cmp     dword [full_first], 0
        jne     .batch
.present:
        mov     esi, FULLSCREEN_PRESENT
        xor     edx, edx
        jmp     fullscreen_call
.out:
        ret

fullscreen_call:
        mov     edi, SYSTEM_FULLSCREEN
        mov     eax, SYS_SYSTEM
        syscall
        ret

apply_wallpaper:
        cmp     dword [rbp + image_fd], 0
        jl      .failure
        mov     eax, [view_width]
        mov     edx, [view_height]
        mov     [source_width], eax
        mov     [source_height], edx
if defined ZSEA_VIEWER
        cmp     dword [wall_mode],ZSEA_WALL_CROP
        jb      .regular
        mov     eax,BACKGROUND_MAX_WIDTH
        mov     edx,BACKGROUND_MAX_HEIGHT
        jmp     .dimensions
.regular:
end if
        ; The compositor needs at most one logical desktop. Stretch samples
        ; the whole view, while tiling retains the visible top-left pixels.
        mov     ecx,BACKGROUND_MAX_WIDTH
        cmp     eax,ecx
        cmova   eax,ecx
        mov     ecx,BACKGROUND_MAX_HEIGHT
        cmp     edx,ecx
        cmova   edx,ecx
        cmp     dword [wall_mode],BACKGROUND_TILE
        jne     .dimensions
        mov     [source_width],eax
        mov     [source_height],edx
.dimensions:
        mov     [render_width],eax
        mov     [render_height],edx
        shl     eax,2
        mov     [render_stride],eax
        mov     dword [source_x],0
        mov     dword [source_y],0
        imul    edx,eax
        lea     rax,[tile]
        cmp     edx,BACKGROUND_TILE_MAX * BACKGROUND_TILE_MAX * 4
        jbe     .render
        ; Leave the installed raster intact. ICO strips can lazily decode
        ; several Adam7 entries while the wallpaper destination is live.
        mov     rsi,[kiv_raster_bytes]
        cmp     dword [rbp+image_icon_count],0
        je      .allocate
        mov     esi,ICON_EDGE * ICON_EDGE * 4
.allocate:
        push    rsi
        add     rsi,rdx
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        pop     rsi
        test    rax,rax
        js      .failure
        mov     [kiv_raster_bytes],rsi
        cmp     dword [rbp+image_icon_count],0
        je      .offset
        mov     [icon_adam_pixels],rax
.offset:
        add     rax,rsi
.render:
        mov     [render_dst],rax
if defined ZSEA_VIEWER
        cmp     dword [wall_mode],ZSEA_WALL_CROP
        jb      .normal
        call    zsea_wall_render
        jmp     .rendered
.normal:
end if
        call    render_image
.rendered:
        test    eax,eax
        jnz     .release
        mov     edi,SYSTEM_BACKGROUND
        mov     rsi,[render_dst]
        mov     edx, [render_height]
        shl     edx, 16
        or      edx, [render_width]
        mov     r10d, [wall_mode]
if defined ZSEA_VIEWER
        cmp     r10d,ZSEA_WALL_CROP
        jb      .publish_mode
        mov     r10d,BACKGROUND_STRETCH
.publish_mode:
end if
        cmp     byte [wall_restore],0
        jne     .publish
        or      r10d, BACKGROUND_PERSIST
.publish:
        mov     eax, SYS_SYSTEM
        syscall
.release:
        lea     rcx,[tile]
        cmp     [render_dst],rcx
        je      .result
        push    rax
        mov     rsi,[kiv_raster_bytes]
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        pop     rax
.result:
        test    eax, eax
        jnz     .failure
        cmp     byte [wall_restore],0
        jne     .ok
        ; Only an unmodified absolute image can be faithfully reopened.
        xor     r8d,r8d
if defined ZSEA_VIEWER
        cmp     dword [wall_mode],ZSEA_WALL_CROP
        jae     .save                   ; S/T cannot describe a composed frame
end if
        cmp     byte [path],'/'
        jne     .save
        mov     al,[turn]
        or      al,[flip_x]
        or      al,[flip_y]
        jnz     .save
        mov     eax,[view_width]
        cmp     eax,[raster_width]
        jne     .save
        mov     eax,[view_height]
        cmp     eax,[raster_height]
        jne     .save
        lea     rdi,[path]
        mov     ecx,124                ; 127-byte INI value minus prefix + NUL
        xor     eax,eax
        repne   scasb
        jne     .save
        mov     eax,'\S__'
        cmp     dword [wall_mode],BACKGROUND_TILE
        jne     .prefix
        mov     eax,'\T__'
.prefix:
        lea     r8,[wall_param]
        mov     [r8],eax
        lea     rdi,[r8+4]
        lea     rsi,[path]
        mov     ecx,PATH_BYTES
        rep     movsb
.save:
        call    save_bg_settings
        test    eax,eax
        js      .failure
.ok:
        lea     rax, [wall_saved]
        mov     [status_text], rax
        xor     eax, eax
        ret
.failure:
        lea     rax, [wall_error]
        mov     [status_text], rax
        mov     eax, -1
        ret
