; Original gui/background.inc 39.2 and 39.3. The desktop stores BGRX
; and expands small images in place. For a stretched image the first
; copy of source pixel i is at ceil(i*cache_size/source_size). A wider
; strip is stored intact behind the cache. No second full image is needed.
; R12 is the calling frame. The BSP serializes reads with publication.
assert SCREEN_READ_MAX_PIXELS >= BACKGROUND_STRIP_WIDTH
app_background_read:
        app_enter
        sub     rsp,32
        cld
        mov     ebp,DESKTOP_SCREEN_W    ; source width
        mov     r13d,DESKTOP_SCREEN_H   ; source height
        mov     ebx,DESKTOP_SCREEN_W    ; cache pitch in pixels
        lea     r14,[desktop_wallpaper]
        xor     r15d,r15d               ; nonzero for expanded stretch
        movzx   eax,byte [desktop_background_active]
        test    eax,eax
        jz      .dispatch
        mov     r14,[desktop_background_buffer]
        cmp     eax,BACKGROUND_GRADIENT
        je      .dispatch
        mov     ebp,[desktop_tile_width]
        mov     r13d,[desktop_tile_height]
        cmp     ebp,DESKTOP_SCREEN_W
        jbe     .ordinary
        mov     ebx,ebp
        add     r14,BACKGROUND_FRAME_BYTES
        jmp     .dispatch
.ordinary:
        cmp     eax,BACKGROUND_STRETCH
        sete    r15b
.dispatch:
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_BACKGROUND_SET_PIXEL
        je      .write
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_BACKGROUND_WRITE
        je      .write
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_BACKGROUND_MODE
        je      .mode
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_BACKGROUND_PIXEL
        je      .pixel

        ; Validate the entire rectangle and the user destination before
        ; writing. Allow requests ending exactly at the image boundary.
        mov     rax,[r12+CPU_FRAME_RDX]
        mov     rcx,[r12+CPU_FRAME_R10]
        mov     rdx,rcx
        or      rdx,rax
        shr     rdx,32
        jnz     .invalid
        movzx   edx,ax
        mov     [rsp+36],edx            ; current source y
        shr     eax,16
        mov     [rsp+32],eax            ; first source x
        movzx   r8d,cx
        test    r8d,r8d
        jz      .invalid
        mov     [rsp+40],r8d            ; rows remaining
        add     edx,r8d
        cmp     edx,r13d
        ja      .invalid
        shr     ecx,16
        jz      .invalid
        mov     [rsp+44],ecx            ; width
        add     eax,ecx
        cmp     eax,ebp
        ja      .invalid
        imul    ecx,r8d
        lea     edx,[rcx*4]
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     [rsp+48],rcx            ; destination
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .out
.row:
        mov     eax,[rsp+36]
        call    .source_row
        lea     rdi,[app_screen_readback]
        mov     r9d,[rsp+32]
        mov     r10d,[rsp+44]
.copy:
        mov     eax,r9d
        call    .color
        stosd
        inc     r9d
        dec     r10d
        jnz     .copy
        mov     rcx,[rsp+48]
        lea     rdx,[app_screen_readback]
        mov     r8d,[rsp+44]
        shl     r8d,2
        add     [rsp+48],r8
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .out
        inc     dword [rsp+36]
        dec     dword [rsp+40]
        jnz     .row
        jmp     .out

; Original 15.5. Only the raster itself is writable, never page padding.
; Validate the complete source before collapsing the live display cache.
.write:
        movzx   eax,byte [desktop_background_active]
        cmp     eax,BACKGROUND_TILE
        je      .raster
        cmp     eax,BACKGROUND_STRETCH
        jne     .invalid
.raster:
        mov     [rsp+32],eax
        mov     eax,ebp
        imul    eax,r13d
        lea     eax,[rax*3]
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_BACKGROUND_SET_PIXEL
        je      .set_pixel
        sub     rax,[r12+CPU_FRAME_RDX]
        jc      .invalid
        mov     rdx,[r12+CPU_FRAME_R10]
        test    rdx,rdx
        jz      .invalid
        cmp     rdx,rax
        ja      .invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     .out
        mov     rdx,[desktop_background_buffer]
        jmp     .repack

; Original 15.2 writes three BGR bytes without touching the following
; byte. Update the first cached occurrence of each channel. The same
; inverse mapping used by 39.2 recovers these when rebuilding repeats.
.set_pixel:
        sub     eax,3
        mov     r9,[r12+CPU_FRAME_RSI]
        cmp     r9,rax
        ja      .invalid
        mov     r10d,[r12+CPU_FRAME_RDX]
        mov     r11d,3
.channel:
        mov     eax,r9d
        xor     edx,edx
        mov     ecx,3
        div     ecx
        mov     edi,edx
        call    .linear
        mov     [rcx+rdi],r10b
        shr     r10d,8
        inc     r9d
        dec     r11d
        jnz     .channel
        ; A full-size source is already the complete display cache.
        cmp     ebp,DESKTOP_SCREEN_W
        jne     .refresh
        cmp     r13d,DESKTOP_SCREEN_H
        jne     .refresh
        mov     byte [app_window_dirty],1
        call    app_background_changed
        jmp     .unchanged
.refresh:
        mov     rdx,[desktop_background_buffer]
        jmp     .repack

; Original 15.4. Repack top-down before publishing bottom-up.
; Each sampled cache address is >= the corresponding compact address,
; so the read and write cursors cannot destroy unread pixels. For strips
; the original raster sits entirely past the compact destination.
.mode:
        mov     rcx,[r12+CPU_FRAME_RSI]
        cmp     rcx,BACKGROUND_TILE
        je      .valid_mode
        cmp     rcx,BACKGROUND_STRETCH
        jne     .invalid
.valid_mode:
        cmp     cl,[desktop_background_active]
        je      .unchanged
        mov     [rsp+32],ecx
        call    desktop_background_ensure_buffer
        test    eax,eax
        jnz     .out
.repack:
        mov     rdi,rdx
        xor     r10d,r10d
.mode_row:
        mov     eax,r10d
        call    .source_row
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_BACKGROUND_WRITE
        je      .sample
        test    r15d,r15d
        jnz     .sample
        mov     ecx,ebp
        rep     movsd
        jmp     .next_row
.sample:
        xor     r9d,r9d
.mode_x:
        mov     eax,r9d
        call    .color
        stosd
        ; For 15.5 let the next pixel overwrite the unused X byte.
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_BACKGROUND_WRITE
        jne     .advance
        dec     rdi
.advance:
        inc     r9d
        cmp     r9d,ebp
        jb      .mode_x
.next_row:
        inc     r10d
        cmp     r10d,r13d
        jb      .mode_row
        mov     ebx,[rsp+32]
        mov     r15d,ebp
        imul    r15d,r13d
        shl     r15d,2
        xor     eax,eax
        cmp     qword [r12+CPU_FRAME_RDI],SYSTEM_BACKGROUND_WRITE
        jne     .publish
        mov     rdx,[desktop_background_buffer]
        add     rdx,[r12+CPU_FRAME_RDX]
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     r8,[r12+CPU_FRAME_R10]
        call    app_copy_from_user
        ; Always return the cache to display layout, even on a copy fault.
        mov     [rsp+36],eax
        call    desktop_background_unpack
        mov     eax,[rsp+36]
.publish:
        mov     r12d,ebp
        mov     [rsp+36],eax
        call    desktop_background_publish
        call    app_background_changed
        mov     eax,[rsp+36]
        jmp     .out
.unchanged:
        xor     eax,eax
        jmp     .out

.pixel:
        ; The legacy ABI addresses a packed BGR byte stream, including
        ; offsets between pixels. Never expose cache padding or the X byte.
        mov     rax,[r12+CPU_FRAME_RSI]
        mov     ecx,ebp
        imul    ecx,r13d
        lea     ecx,[rcx*3-3]
        cmp     rax,rcx
        ja      .invalid
        xor     edx,edx
        mov     ecx,3
        div     ecx
        mov     r10d,edx
        mov     r9d,eax
        call    .linear
        test    r10d,r10d
        jz      .out
        mov     edi,eax
        lea     eax,[r9+1]
        call    .linear
        shl     rax,24
        or      rax,rdi
        lea     ecx,[r10*8]
        shr     rax,cl
        and     eax,0xffffff
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        add     rsp,32
        app_leave
        ret

.linear:
        xor     edx,edx
        div     ebp
        mov     r8d,edx
        call    .source_row
        mov     eax,r8d
.color:
        test    r15d,r15d
        jz      .load
        imul    eax,DESKTOP_SCREEN_W
        lea     eax,[rax+rbp-1]
        xor     edx,edx
        div     ebp
.load:
        lea     rcx,[rsi+rax*4]
        mov     eax,[rcx]
        and     eax,0xffffff
        ret
.source_row:
        test    r15d,r15d
        jz      .offset
        imul    eax,DESKTOP_SCREEN_H
        lea     eax,[rax+r13-1]
        xor     edx,edx
        div     r13d
.offset:
        imul    eax,ebx
        lea     rsi,[r14+rax*4]
        ret

; Original 15.9 validates both pairs before any compositor work. The
; native desktop recomposes the backing store as a unit, but clients
; only have to update the requested logical rectangle.
app_background_redraw:
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,[r12+CPU_FRAME_RDX]
        mov     rax,rcx
        or      rax,rdx
        shr     rax,32
        jnz     .invalid
        movzx   eax,cx
        cmp     eax,[video_logical_width]
        jae     .invalid
        mov     r8d,ecx
        shr     r8d,16
        cmp     r8d,eax
        ja      .invalid
        movzx   eax,dx
        cmp     eax,[video_logical_height]
        jae     .invalid
        mov     r9d,edx
        shr     r9d,16
        cmp     r9d,eax
        ja      .invalid
        mov     byte [app_window_dirty],1
        xor     r10d,r10d
        jmp     app_background_notify
.invalid:
        mov     eax,APP_EINVAL
        ret

; A new source or geometry supersedes older requests, including any
; coordinates outside a newly reduced display mode.
app_background_changed:
        mov     ecx,[video_logical_width]
        mov     edx,[video_logical_height]
        dec     ecx
        dec     edx
        mov     r10d,1

; Original kernel.asm set_bgr_event. Each live thread has an independent
; accumulator. State is separate from the two pairs so (0,0) is valid.
; All publishers, event delivery and 15.8 execute on the BSP.
app_background_notify:
        lea     r11,[app_task_slots]
        mov     r8d,APP_PROCESS_LIMIT
.task:
        cmp     byte [r11+task_status],APP_TASK_LIVE
        jne     .next_task
        lea     r9,[r11+task_threads]
        mov     eax,APP_THREAD_LIMIT
.thread:
        cmp     byte [r9+thread_live],0
        je      .next
        test    r10d,r10d
        jnz     .set
        cmp     byte [r9+thread_bgr_state],0
        je      .set
iterate <field,pair,low>,thread_bgr_x,ecx,cx,thread_bgr_y,edx,dx
        cmp     word [r9+field],low
        jae     @f
        mov     word [r9+field],low
@@:
        ror     pair,16
        cmp     word [r9+field+2],low
        jbe     @f
        mov     word [r9+field+2],low
@@:
        rol     pair,16
end iterate
        jmp     .post
.set:
        mov     [r9+thread_bgr_x],ecx
        mov     [r9+thread_bgr_y],edx
.post:
        mov     byte [r9+thread_bgr_state],2
.next:
        add     r9,THREAD_SIZE
        dec     eax
        jnz     .thread
.next_task:
        add     r11,APP_TASK_SIZE
        dec     r8d
        jnz     .task
        xor     eax,eax
        ret
