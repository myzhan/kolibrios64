; During a title drag, keep the pixels directly below the front window.
; The scratch mapping lives only for the grab. Never cache the pointer.
; Any base repaint invalidates the snapshot before painting the stack.
APP_DRAG_VA = VIDEO_CANVAS_VA + 2*VIDEO_MAX_FRAME
APP_DRAG_BYTES = VIDEO_CAPTURE_VA - APP_DRAG_VA
assert APP_DRAG_BYTES >= 3840*2160*4

app_drag_save:
        mov     byte [app_drag_title_valid],0
        app_enter
        mov     qword [app_drag_saved],0
        call    app_drag_bounds
        jc      .out
        mov     [app_drag_anchor_x],r10d
        mov     [app_drag_anchor_y],r11d
        mov     [app_drag_x],r10d
        mov     [app_drag_y],r11d
        mov     [app_drag_w],r8d
        mov     [app_drag_h],r9d
        imul    r9d,r8d
        lea     edx,[r9*4]
        cmp     edx,APP_DRAG_BYTES
        ja      .out
        cmp     edx,[app_drag_mapped]
        jbe     .snapshot
        mov     rcx,APP_DRAG_VA
        lea     r8,[app_drag_mapped]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .out
.snapshot:
        call    app_motion_reserve
        call    app_drag_rect
        mov     [rsp+32],eax
        call    video_readback_rect
        test    eax,eax
        jnz     .out
        mov     [app_drag_saved],rbp
.out:
        app_leave
        ret

app_drag_rect:
        mov     rcx,APP_DRAG_VA
        mov     edx,[app_drag_x]
        mov     r8d,[app_drag_y]
        mov     r9d,[app_drag_w]
        mov     eax,[app_drag_h]
        ret

app_drag_release:
        mov     byte [app_drag_title_valid],0
        mov     qword [app_motion_colors],0
        mov     qword [app_motion_maps],0
        mov     dword [app_motion_count],0
        mov     qword [app_drag_saved],0
        mov     rcx,APP_DRAG_VA
        xor     edx,edx
        lea     r8,[app_drag_mapped]
        jmp     mm_resize_mapping

; The skin painter owns a packed scratch row set for one full title.
; After adding the caption and controls, keep the finished pixels there
; until another title or skin overwrites it. No extra surface allocation.
; This runs before any higher layer, overlay or pointer is drawn.
app_drag_title_save:
        cmp     rbp,[app_drag_saved]
        jne     .out
        cmp     rbp,[app_window_front]
        jne     .out
        cmp     byte [rbp+window_mode],APP_WINDOW_NORMAL
        jne     .out
        mov     r9d,[app_drag_w]
        cmp     r9d,[rbp+window_width]  ; packed stride must match the client
        jne     .out
        sub     rsp,40
        lea     rcx,[app_skin_title]
        mov     edx,r12d
        mov     r8d,r13d
        mov     dword [rsp+32],APP_WINDOW_TITLE_H
        call    video_readback_rect
        add     rsp,40
        test    eax,eax
        jnz     .out
        mov     eax,[app_colors+SC_GRAB_TEXT]
        mov     [app_drag_title_ink],eax
        mov     al,[desktop_font_height]
        mov     ah,[desktop_font_smoothing]
        mov     [app_drag_title_font],ax
        mov     byte [app_drag_title_valid],1
.out:
        ret

; Called only after app_drag_scroll rechecked the same opaque top-level
; owner and geometry. A title is a separate layer: run its comparisons
; before the client starts using the displacement maps and statistics.
app_drag_title_paint:
        cmp     byte [app_drag_title_valid],1
        jne     .miss
        test    byte [rbp+task_status],APP_WINDOW_LIVE_BIT
        jz      .miss
        cmp     byte [rbp+window_close],0
        jne     .miss
        cmp     byte [app_scale_active],0
        jne     .miss
        mov     eax,[app_colors+SC_GRAB_TEXT]
        cmp     eax,[app_drag_title_ink]
        jne     .miss
        mov     al,[desktop_font_height]
        mov     ah,[desktop_font_smoothing]
        cmp     ax,[app_drag_title_font]
        jne     .miss
        mov     r8d,[app_drag_w]
        cmp     r8d,[rbp+window_width]
        jne     .miss
        app_enter
        mov     r10d,[app_drag_x]
        mov     r14d,[app_drag_y]
        mov     r9d,APP_WINDOW_TITLE_H
        lea     rsi,[app_skin_title]
        mov     eax,r10d
        shl     eax,2
        sub     rsi,rax
        add     r8d,r10d
        call    app_client_span
        app_leave
        clc
        ret
.miss:
        stc
        ret

; Recheck eligibility before each incremental update, including overlays.
app_drag_bounds:
        sub     rsp,40
        cmp     rbp,[app_window_front]
        jne     .invalid
        test    dword [rbp+window_grab_x],80000000h
        jnz     .invalid
        cmp     byte [rbp+window_mode],APP_WINDOW_NORMAL
        jne     .invalid
        cmp     qword [rbp+window_shape_mask],0
        jne     .invalid
        cmp     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        jne     .invalid
        cmp     qword [app_input_panel],0
        jne     .invalid
        cmp     qword [desktop_menu_flag],0
        jne     .invalid
        cmp     qword [app_task_menu_tid],0
        jne     .invalid
        call    app_window_normal_client
        sub     r11d,APP_WINDOW_TITLE_H
        add     r9d,APP_WINDOW_TITLE_H
        test    r8d,r8d
        jz      .invalid
        add     rsp,40
        clc
        ret
.invalid:
        add     rsp,40
        stc
        ret

; The snapshot is a circular W x H surface indexed by screen coordinates
; relative to the first snapshot. Pixels in the intersection keep their
; slots. Retire ALL departing pixels before reusing any of their slots.
app_drag_scroll:
        app_enter
        call    app_drag_bounds
        jc      .invalid
        cmp     r8d,[app_drag_w]
        jne     .invalid
        cmp     r9d,[app_drag_h]
        jne     .invalid
        mov     r13d,[app_drag_x]
        mov     r14d,[app_drag_y]
        mov     r15d,r10d
        mov     ebx,r11d
        cmp     byte [app_overlay_kept],1
        jne     .scroll
        call    app_overlay_drag
        cmp     byte [app_overlay_kept],2
        je      .invalid
.scroll:
        xor     r12d,r12d
        call    app_drag_edges
        xchg    r13d,r15d
        xchg    r14d,ebx
        inc     r12d
        call    app_drag_edges
        mov     eax,r13d
        sub     eax,[app_drag_x]
        mov     [app_motion_dx],eax
        mov     eax,r14d
        sub     eax,[app_drag_y]
        mov     [app_motion_dy],eax
        mov     [app_drag_x],r13d
        mov     [app_drag_y],r14d
        app_leave
        clc
        ret
.invalid:
        app_leave
        stc
        ret

; Subtract the rectangle at (R15D, EBX) from the one at (R13D, R14D).
; One horizontal strip and one non-overlapping vertical strip suffice.
app_drag_edges:
        sub     rsp,40
        mov     r10d,r13d
        mov     r11d,r14d
        mov     r8d,[app_drag_w]
        mov     r9d,ebx
        sub     r9d,r14d
        jz      .vertical
        jg      .top
        neg     r9d
        cmp     r9d,[app_drag_h]
        jae     .all
        add     r11d,[app_drag_h]
        sub     r11d,r9d
.top:
        cmp     r9d,[app_drag_h]
        jae     .all
        mov     [rsp+32],r9d
        call    app_drag_edge_strip
        mov     r9d,[rsp+32]
.vertical:
        mov     eax,[app_drag_h]
        sub     eax,r9d
        mov     r9d,eax
        mov     r11d,r14d
        cmp     r11d,ebx
        cmovb   r11d,ebx
        mov     r10d,r13d
        mov     r8d,r15d
        sub     r8d,r13d
        jz      .out
        jg      .left
        neg     r8d
        cmp     r8d,[app_drag_w]
        jae     .left
        add     r10d,[app_drag_w]
        sub     r10d,r8d
.left:
        cmp     r8d,[app_drag_w]
        cmova   r8d,[app_drag_w]
        jmp     .copy
.all:
        mov     r9d,[app_drag_h]
.copy:
        call    app_drag_edge_strip
.out:
        add     rsp,40
        ret

; Restoring a departing strip changes visible pixels. Saving the incoming
; background only changes the private circular cache.
app_drag_edge_strip:
        test    r12d,r12d
        jnz     app_drag_strip
        sub     rsp,56
        mov     [rsp+32],r10d
        mov     [rsp+36],r11d
        mov     [rsp+40],r8d
        mov     [rsp+44],r9d
        call    app_drag_strip
        lea     rcx,[rsp+32]
        call    video_damage_saved
        add     rsp,56
        ret

; R10D/R11D = screen origin, R8D/R9D = extent, R12D = save (1) or
; restore (0), client (2) or repeated fitted row (3). Split at the seam.
app_drag_strip:
        app_enter
        cld
        cmp     r12d,2
        jb      .canvas
        je      .client
        mov     r13,rsi
        xor     ebp,ebp
        jmp     .cache
.client:
        ; An uncovered client below the grab supplies its own stride.
        mov     r13,rsi
        mov     ebp,[rbp+window_width]
        shl     ebp,2
        jmp     .cache
.canvas:
        mov     ebp,[video_canvas_stride]
        mov     eax,ebp
        imul    eax,r11d
        add     rax,[video_canvas_ptr]
        lea     r13,[rax+r10*4]
.cache:
        mov     ebx,[app_drag_w]
        mov     eax,r10d
        sub     eax,[app_drag_anchor_x]
        cdq
        idiv    ebx
        test    edx,edx
        jns     .x
        add     edx,ebx
.x:
        mov     r14d,edx
        mov     r15d,ebx
        sub     r15d,edx
        cmp     r15d,r8d
        cmova   r15d,r8d
        sub     r8d,r15d
        mov     eax,r11d
        sub     eax,[app_drag_anchor_y]
        cdq
        idiv    dword [app_drag_h]
        test    edx,edx
        jns     .row
        add     edx,[app_drag_h]
.row:
        mov     eax,edx
        imul    eax,ebx
        mov     r10,APP_DRAG_VA
        lea     r10,[r10+rax*4]
        lea     rsi,[r10+r14*4]
        mov     rdi,r13
        mov     ecx,r15d
        test    r12d,r12d
        jnz     .save
        rep movsd
        mov     rsi,r10
        jmp     .tail
.save:
        xchg    rsi,rdi
        rep movsd
        mov     rdi,r10
.tail:
        mov     ecx,r8d
        rep movsd
        add     r13,rbp
        inc     edx
        cmp     edx,[app_drag_h]
        jb      .next
        xor     edx,edx
.next:
        dec     r9d
        jnz     .row
        app_leave
        ret
