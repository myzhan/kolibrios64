; BLIT, BLITTER and drawing primitives report clipped client coordinates
; after writing their backing store. Accumulate until the BSP compositor
; consumes them. A full client update supersedes every partial update.
; R10D:R11D origin, R8D:R9D size. Width zero requests the entire client.
app_window_present:
        mov     byte [desktop_scene_changed],1
        mov     rax,[app_window_running]
        test    r8d,r8d
        jz      .full
        add     r8d,r10d
        add     r9d,r11d
        cmp     byte [rax+window_dirty],1
        je      .out
        ja      app_damage_accumulate
        mov     [rax+window_damage_x],r10d
        mov     [rax+window_damage_y],r11d
        mov     [rax+window_damage_x2],r8d
        mov     [rax+window_damage_y2],r9d
        mov     byte [rax+window_dirty],2
.out:
        ret
.full:
        mov     byte [rax+window_dirty],1
        ret

; Keep distant updates separate, including independent rows of text.
; Each pair costs area(box) - area(union). Merge immediately when
; the box costs no extra sampling. At capacity consider all pairs, so an
; isolated new update need not bridge the entire window. At most 36 pairs
; for nine rectangles. The staging slot is never published to the reader.
assert DISPLAY_MAX_WIDTH * DISPLAY_MAX_HEIGHT < 40000000h
app_damage_accumulate:
        app_enter
        mov     rbp,rax
        lea     rbx,[rbp+window_damage_x]
        movzx   eax,byte [rbp+window_dirty]
        dec     eax
        shl     eax,4
        lea     r12,[rbx+rax]
        mov     [r12],r10d
        mov     [r12+4],r11d
        mov     [r12+8],r8d
        mov     [r12+12],r9d
        mov     r13d,7fffffffh
        mov     rdi,r12
.row:
        mov     rsi,rdi
.pair:
        sub     rsi,16
        call    .cost
        cmp     eax,r13d
        jge     .next
        mov     r13d,eax
        mov     r14,rsi
        mov     r15,rdi
        test    eax,eax
        jle     .merge
.next:
        cmp     rsi,rbx
        ja      .pair
        cmp     byte [rbp+window_dirty],APP_DAMAGE_LIMIT+1
        jb      .append
        sub     rdi,16
        cmp     rdi,rbx
        ja      .row
        mov     rsi,r14
        mov     rdi,r15
        call    .cost
.merge:
        mov     [rsi],r10d
        mov     [rsi+4],r11d
        mov     [rsi+8],r8d
        mov     [rsi+12],r9d
        cmp     rdi,r12
        je      .done
        mov     rax,[r12]
        mov     [rdi],rax
        mov     rax,[r12+8]
        mov     [rdi+8],rax
        jmp     .done
.append:
        inc     byte [rbp+window_dirty]
.done:
        app_leave
        ret

; RSI, RDI point to two rectangles. Return the box in R10D:R11D,
; R8D:R9D and signed excess pixels in EAX.
.cost:
        mov     r10d,[rsi]
        mov     r11d,[rsi+4]
        mov     r8d,[rsi+8]
        mov     r9d,[rsi+12]
        mov     ecx,r8d
        mov     edx,r9d
        sub     ecx,r10d
        sub     edx,r11d
        imul    ecx,edx
        cmp     r10d,[rdi]
        cmova   r10d,[rdi]
        cmp     r11d,[rdi+4]
        cmova   r11d,[rdi+4]
        cmp     r8d,[rdi+8]
        cmovb   r8d,[rdi+8]
        cmp     r9d,[rdi+12]
        cmovb   r9d,[rdi+12]
        mov     eax,r8d
        mov     edx,r9d
        sub     eax,r10d
        sub     edx,r11d
        imul    eax,edx
        sub     eax,ecx
        mov     ecx,[rdi+8]
        mov     edx,[rdi+12]
        sub     ecx,[rdi]
        sub     edx,[rdi+4]
        imul    ecx,edx
        sub     eax,ecx
        ; The band clipper already skips pixels inside both rectangles.
        ; Add back the intersection before comparing merge costs. For
        ; each axis the overlap is len(A) + len(B) - len(box).
        mov     ecx,[rsi+8]
        sub     ecx,[rsi]
        add     ecx,[rdi+8]
        sub     ecx,[rdi]
        sub     ecx,r8d
        add     ecx,r10d
        jle     .disjoint
        mov     edx,[rsi+12]
        sub     edx,[rsi+4]
        add     edx,[rdi+12]
        sub     edx,[rdi+4]
        sub     edx,r9d
        add     edx,r11d
        jle     .disjoint
        imul    ecx,edx
        add     eax,ecx
.disjoint:
        ret

; Walk the same layers as app_window_paint_order, front to back. Keep a
; list of opaque blockers sorted by left edge. Only the visible pieces
; of a changed client may overwrite the canvas. CF requests a full paint
; when a complex window needs ordinary composition.
; R15D = lowest visible layer. The pointer is already erased.
app_stack_update:
        app_enter
        mov     r12,[app_drag_saved]    ; if present it must be topmost
        cmp     byte [app_replaying],0
        je      .setup
        mov     r12,[app_replay_grab]   ; capture after all lower pixels
.setup:
        xor     ebx,ebx                 ; blocker list length in bytes
        xor     r13d,r13d               ; complex upper window
        mov     r14d,WINDOW_LAYER_TOP
        ; Full painting draws the input panel last regardless of its
        ; assigned layer or focus order. Clip against it first here.
        mov     rbp,[app_input_panel]
        test    rbp,rbp
        jnz     .visible
.layer:
        mov     rbp,[app_window_order]
.window:
        test    rbp,rbp
        jz      .lower
        cmp     rbp,[app_input_panel]
        je      .advance
        cmp     [rbp+window_layer],r14b
        jne     .advance
.visible:
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        je      .next
        test    byte [rbp+task_status],APP_WINDOW_LIVE_BIT
        jz      .next
        cmp     byte [rbp+window_close],0
        jne     .next
        test    r12,r12
        jz      .background
        cmp     rbp,r12
        jne     .full
        ; Omit the grabbed owner from the blocker list. The visible
        ; stack below it is routed to the canvas or the saved underlay.
        xor     r12d,r12d
        jmp     .next
.background:
        cmp     qword [rbp+window_shape_mask],0
        jne     .complex
        cmp     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        je      .ordinary
.complex:
        mov     r13d,1
.ordinary:
        cmp     byte [app_replaying],0
        jne     .client
        cmp     byte [rbp+window_dirty],0
        je      .cover
.client:
        cmp     byte [rbp+window_mode],APP_WINDOW_SHADED
        je      .cover
        test    r13d,r13d
        jnz     .full
        cmp     byte [rbp+window_mode],APP_WINDOW_NORMAL
        je      .update
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        jne     .full
        call    app_scale_ready
        jc      .full
.update:
        mov     ecx,ebx
        cmp     byte [app_replaying],0
        je      .direct
        call    app_replay_client
        jmp     .cover
.direct:
        call    app_client_update
.cover:
        cmp     ebx,16*APP_WINDOW_LIMIT
        jae     .full
        call    app_replay_bounds
        call    app_cover_insert
.next:
        cmp     rbp,[app_input_panel]
        je      .layer
.advance:
        mov     rbp,[rbp+window_behind]
        jmp     .window
.lower:
        dec     r14d
        cmp     r14d,r15d
        jge     .layer
        test    r12,r12
        jnz     .full
        mov     eax,ebx                 ; bytes of sorted opaque blockers
        app_leave
        clc
        ret
.full:
        app_leave
        stc
        ret

; Insert half-open edges into the left-sorted blocker list. EBX is
; its size in bytes on entry and return. Preserve the caller's index.
app_cover_insert:
        push    rdi
        lea     rdi,[app_window_covers+rbx]
        mov     ecx,ebx
.shift:
        test    ecx,ecx
        jz      .save
        cmp     r10d,[rdi-16]
        jae     .save
        mov     rax,[rdi-16]
        mov     [rdi],rax
        mov     rax,[rdi-8]
        mov     [rdi+8],rax
        sub     rdi,16
        sub     ecx,16
        jmp     .shift
.save:
        mov     [rdi],r10d
        mov     [rdi+4],r11d
        mov     [rdi+8],r8d
        mov     [rdi+12],r9d
        add     ebx,16
        pop     rdi
        ret

; Transient coverage is local to one client. Stack replay owns its
; backup across source updates, old exposures and title repairs. An
; ordinary multi-rectangle update owns it only for its own source list.
; ECX real blocker bytes. No nested use on the serialized compositor.
app_cover_save:
        lea     rdx,[app_window_covers]
        lea     r8,[app_saved_covers]
        jmp     app_cover_copy
app_cover_restore:
        lea     rdx,[app_saved_covers]
        lea     r8,[app_window_covers]
app_cover_copy:
        test    ecx,ecx
        jz      .done
.copy:
        sub     ecx,8
        mov     rax,[rdx+rcx]
        mov     [r8+rcx],rax
        jnz     .copy
.done:
        ret

; Overlapping source regions may have a prohibitively expensive bounding
; box. Project each independently and block already sampled intersections.
; The replay caller passes its own screen clip and retains the extra covers.
app_damage_regions:
        app_enter
        mov     ebx,ecx
        mov     r12d,ecx
        mov     r13,rdx
        mov     rsi,r8
        movzx   edi,byte [rbp+window_dirty]
        dec     edi
        test    r13,r13
        jnz     .next
        call    app_cover_save
.next:
        mov     ecx,ebx
        mov     rdx,r13
        test    rdx,rdx
        jnz     .project
        lea     rdx,[.screen]
.project:
        mov     r8,rsi
        call    app_client_update.single
        mov     ebx,eax
        add     rsi,16
        dec     edi
        jnz     .next
        test    r13,r13
        jnz     .keep
        mov     ecx,r12d
        call    app_cover_restore
        mov     ebx,r12d
.keep:
        mov     eax,ebx
        app_leave
        ret
.screen dd 0,0,DISPLAY_MAX_WIDTH,DISPLAY_MAX_HEIGHT

; RBP=0, RDX -> old screen bounds. Reuse the client band subtraction
; with all opaque windows as blockers, writing only exposed desktop.
app_base_update:
        app_enter
        sub     rsp,16
        mov     [rsp+32],ecx
        mov     qword [rsp+48],0
        mov     r12d,[rdx]
        mov     r14d,[rdx+4]
        mov     r13d,[rdx+8]
        mov     r15d,[rdx+12]
        jmp     app_client_update.clip

; RBP opaque window, ECX blocker bytes. Rectangles are half open.
; Split only at a blocker top or bottom, then subtract the sorted union
; of horizontal intervals. Scratch space stays linear in window count.
app_client_update:
        xor     edx,edx
; With a screen clip in RDX, return the extended blocker length in EAX.
; Each successfully clipped rectangle covers the next one, so even
; overlapping exposures and projected writes are sampled only once.
.exposed:
        lea     r8,[rbp+window_damage_x]
        cmp     byte [rbp+window_dirty],2
        ja      app_damage_regions
.single:
        app_enter
        sub     rsp,16
        mov     rsi,r8
        mov     [rsp+48],rdx
        mov     [rsp+32],ecx
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        je      .max
        call    app_window_normal_client
        jmp     .packed
.max:
        call    app_window_max_client
        cmp     r8d,[rbp+window_width]
        jne     .scale
        cmp     r9d,[rbp+window_height]
        jne     .scale
        ; The regular tile path also accepts native maximized clients.
        cmp     byte [app_replaying],0
        je      .packed
        cmp     r8d,[app_work_width]
        jne     .scale
        lea     eax,[r9+APP_WINDOW_TITLE_H]
        cmp     eax,[app_work_height]
        je      .packed
.scale:
        call    app_scale_bounds
        jmp     .intersect
.packed:
        mov     [rsp+36],r10d
        mov     [rsp+40],r11d
        mov     r12d,r10d
        mov     r14d,r11d
        cmp     byte [rbp+window_dirty],2
        jb      .bounds
        add     r12d,[rsi]
        add     r14d,[rsi+4]
        cmp     r8d,[rsi+8]
        cmova   r8d,[rsi+8]
        cmp     r9d,[rsi+12]
        cmova   r9d,[rsi+12]
.bounds:
        lea     r13d,[r10+r8]
        lea     r15d,[r11+r9]
.intersect:
        mov     rdx,[rsp+48]
        test    rdx,rdx
        jz      .clip
        cmp     r12d,[rdx]
        cmovb   r12d,[rdx]
        cmp     r14d,[rdx+4]
        cmovb   r14d,[rdx+4]
        cmp     r13d,[rdx+8]
        cmova   r13d,[rdx+8]
        cmp     r15d,[rdx+12]
        cmova   r15d,[rdx+12]
        ; Save the initial band top plus one (zero means no insertion).
        lea     eax,[r14+1]
        mov     [rsp+48],rax
.clip:
        cmp     r12d,r13d
        jae     .done
        cmp     r14d,r15d
        jae     .done
        cmp     byte [app_overlay_kept],1
        jne     @f
        call    app_overlay_touch
@@:
        cld
.band:
        mov     edx,r15d
        xor     ebx,ebx
        cmp     qword [app_drag_saved],0
        je      .edge
        cmp     rbp,[app_drag_saved]
        je      .edge
        ; Never let a span straddle a top or bottom cache boundary.
        mov     eax,[app_drag_y]
        cmp     eax,r14d
        ja      .cut
        add     eax,[app_drag_h]
        cmp     eax,r14d
        jbe     .edge
.cut:
        cmp     eax,edx
        cmovb   edx,eax
.edge:
        cmp     ebx,[rsp+32]
        jae     .begin
        mov     eax,[app_window_covers+rbx+4]
        cmp     eax,r14d
        ja      .limit
        mov     eax,[app_window_covers+rbx+12]
        cmp     eax,r14d
        jbe     .advance
.limit:
        cmp     eax,edx
        cmovb   edx,eax
.advance:
        add     ebx,16
        jmp     .edge
.begin:
        mov     [rsp+44],edx
        mov     r10d,r12d
        xor     ebx,ebx
.scan:
        cmp     ebx,[rsp+32]
        jae     .tail
        cmp     r14d,[app_window_covers+rbx+4]
        jb      .skip
        cmp     r14d,[app_window_covers+rbx+12]
        jae     .skip
        mov     r8d,[app_window_covers+rbx]
        cmp     r8d,r13d
        jae     .tail
        cmp     r8d,r10d
        jbe     .covered
        call    .span
        mov     r10d,[app_window_covers+rbx+8]
        jmp     .check
.covered:
        cmp     r10d,[app_window_covers+rbx+8]
        cmovb   r10d,[app_window_covers+rbx+8]
.check:
        cmp     r10d,r13d
        jae     .next
.skip:
        add     ebx,16
        jmp     .scan
.tail:
        mov     r8d,r13d
        call    .span
.next:
        mov     r14d,[rsp+44]
        cmp     r14d,r15d
        jb      .band
        mov     r11d,[rsp+48]
        test    r11d,r11d
        jz      .done
        dec     r11d
        mov     r10d,r12d
        mov     r8d,r13d
        mov     r9d,r15d
        mov     ebx,[rsp+32]
        call    app_cover_insert
        mov     [rsp+32],ebx
.done:
        mov     eax,[rsp+32]
        mov     byte [app_scale_active],0
        add     rsp,16
        app_leave
        ret

; [R10D,R8D) x [R14D,band end). Use the source's original row stride
; even for a client wider than the current screen. The parent owns the
; four local dwords at rsp+40..52, above the return address and home.
.span:
        mov     r9d,[rsp+52]
        sub     r9d,r14d
        test    rbp,rbp
        jz      app_base_span
        cmp     byte [app_scale_active],0
        jne     .route
        mov     eax,r14d
        sub     eax,[rsp+48]
        imul    eax,[rbp+window_width]
        mov     rsi,[rbp+window_pixels]
        lea     rsi,[rsi+rax*4]
        mov     eax,[rsp+44]
        shl     eax,2
        sub     rsi,rax                ; client row relative to screen x=0
.route:
        cmp     qword [app_drag_saved],0
        je      app_client_span
        cmp     rbp,[app_drag_saved]
        je      app_client_span
        mov     eax,r14d
        sub     eax,[app_drag_y]
        cmp     eax,[app_drag_h]
        jae     app_client_span
        cmp     r8d,[app_drag_x]
        jbe     app_client_span
        mov     eax,[app_drag_x]
        add     eax,[app_drag_w]
        cmp     r10d,eax
        jb      app_drag_client_span

; [R10D,R8D), R14D top, R9D height, RSI first row at screen column zero.
app_client_span:
        cmp     byte [app_scale_active],0
        jne     app_scaled_tiles
        lea     rsi,[rsi+r10*4]
        sub     r8d,r10d
        mov     eax,[video_canvas_stride]
        imul    eax,r14d
        add     rax,[video_canvas_ptr]
        lea     rdi,[rax+r10*4]
        ; Small writes, initial paints and VirtIO use the packed loop.
        cmp     r8d,64
        jb      .packed
        cmp     byte [video_gpu_dirty],1
        je      .packed
        cmp     byte [video_gpu_online],0
        jne     .packed
        cmp     byte [video_gop_seeded],1
        jne     .packed
        cmp     byte [app_tasks_ready],1
        je      app_client_tiles
.packed:
        mov     edx,[rbp+window_width]
        sub     edx,r8d
        shl     edx,2
        mov     r11d,[video_canvas_stride]
        lea     eax,[r8*4]
        sub     r11d,eax
        mov     eax,r9d
.row:
        mov     ecx,r8d
        rep     movsd
        add     rsi,rdx
        add     rdi,r11
        dec     eax
        jnz     .row
        mov     r11d,r14d
        jmp     video_damage_rect

; The span intersects the grabbed window. Draw up to two exposed pieces
; and send the covered pixels directly to the circular cache. The canvas
; and its damage history must remain untouched for a fully hidden update.
app_drag_client_span:
        app_enter
        mov     r12d,r10d
        mov     r13d,r8d
        mov     r15d,r9d
        mov     rbx,rsi
        mov     edi,eax                ; right edge of grab
        cmp     r10d,[app_drag_x]
        jae     .cache
        mov     r8d,[app_drag_x]
        mov     r12d,r8d
        call    app_client_span
        mov     edi,[app_drag_x]
        add     edi,[app_drag_w]
.cache:
        mov     r10d,r12d
        mov     r11d,r14d
        mov     r8d,r13d
        cmp     r8d,edi
        cmova   r8d,edi
        sub     r8d,r10d
        mov     r9d,r15d
        cmp     byte [app_scale_active],0
        je      .packed
        call    app_scale_cache
        jmp     .right
.packed:
        lea     rsi,[rbx+r10*4]
        mov     r12d,2
        call    app_drag_strip
.right:
        cmp     edi,r13d
        jae     .out
        mov     r10d,edi
        mov     r8d,r13d
        mov     r9d,r15d
        mov     rsi,rbx
        call    app_client_span
.out:
        app_leave
        ret
