; A stack change can reuse desktop pixels. Bit 0 always wins, including
; if a menu, input device or display change arrives in the same pass.
APP_RESTACK = 2
APP_BASE_RESERVE = 128*1024*1024 / MM_PAGE_SIZE
APP_BASE_VA = APP_LIBRARY_STAGE_BASE - VIDEO_MAX_FRAME
assert APP_BASE_VA >= APP_SURFACES_VA + APP_WINDOW_LIMIT * VIDEO_MAX_FRAME
assert APP_BASE_VA mod MM_PAGE_SIZE = 0

; Remember geometry by value. Tasks can be unlinked, freed or reused
; several times before the next composition. The list describes pixels
; actually on the canvas, never intermediate positions from input events.
app_replay_track:
        cmp     dword [app_base_stride],0
        je      .out
        app_enter
        xor     ebx,ebx
        mov     rbp,[app_window_order]
.next:
        test    rbp,rbp
        jz      .done
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        je      .skip
        cmp     byte [rbp+window_close],0
        jne     .skip
        test    byte [rbp+task_status],APP_WINDOW_LIVE_BIT
        jz      .skip
        call    app_replay_bounds
        mov     rax,[rbp+window_tid]
        mov     [app_old_owners+rbx],rax
        mov     al,[rbp+window_mode]
        mov     [app_old_owners+rbx+8],al
        mov     al,[rbp+window_layer]
        mov     [app_old_owners+rbx+9],al
        mov     [app_old_rects+rbx],r10d
        mov     [app_old_rects+rbx+4],r11d
        mov     [app_old_rects+rbx+8],r8d
        mov     [app_old_rects+rbx+12],r9d
        add     ebx,16
.skip:
        mov     rbp,[rbp+window_behind]
        jmp     .next
.done:
        mov     [app_old_bytes],ebx
        app_leave
.out:
        ret

; Cache the base before buttons, windows, overlays or cursor. Use only
; spare RAM. Retire it on pressure and fall back on any mapping failure.
app_base_snapshot:
        app_enter
        mov     dword [app_base_stride],0
        cmp     byte [video_gpu_online],0
        jne     .release
        mov     ebx,[video_canvas_stride]
        imul    ebx,[video_logical_height]
        cmp     ebx,VIDEO_MAX_FRAME
        ja      .release
        mov     rax,[mm_pmm_state+MM_PMM_STATE.free_pages]
        add     rax,[mm_high_free]
        mov     edx,ebx
        sub     edx,[app_base_mapped]
        jbe     .headroom
        add     edx,MM_PAGE_SIZE-1
        shr     edx,12
        sub     rax,rdx
        jc      .release
.headroom:
        cmp     rax,APP_BASE_RESERVE
        jb      .release
        cmp     qword [desktop_menu_flag],0
        jne     .out
        cmp     qword [app_task_menu_tid],0
        jne     .out
        cmp     qword [app_input_panel],0
        jne     .out
        ; Do not copy a whole extra frame on every animation of a
        ; composite or masked client that requires the full renderer.
        mov     rcx,[app_window_order]
        test    rcx,rcx
        jz      .out
.check:
        cmp     byte [rcx+window_mode],APP_WINDOW_MIN
        je      .skip
        cmp     byte [rcx+window_composite],WINDOW_COMPOSITE_OPAQUE
        jne     .out
        cmp     qword [rcx+window_shape_mask],0
        jne     .out
.skip:
        mov     rcx,[rcx+window_behind]
        test    rcx,rcx
        jnz     .check
        mov     edx,ebx
        mov     rcx,APP_BASE_VA
        lea     r8,[app_base_mapped]
        call    mm_resize_mapping
        test    eax,eax
        jnz     .out
        mov     rsi,[video_canvas_ptr]
        mov     rdi,APP_BASE_VA
        mov     ecx,ebx
        shr     ecx,3                   ; canvas pitch is even in pixels
        cld
        rep     movsq
        mov     eax,[video_canvas_stride]
        mov     [app_base_stride],eax
        mov     eax,[video_logical_width]
        mov     [app_base_width],eax
        mov     eax,[video_logical_height]
        mov     [app_base_height],eax
        jmp     .out
.release:
        xor     edx,edx
        mov     rcx,APP_BASE_VA
        lea     r8,[app_base_mapped]
        call    mm_resize_mapping
.out:
        app_leave
        ret

; Called before any ordinary painting. Complex stacks take the existing
; renderer, which also reseeds the base after a desktop invalidation.
app_replay_begin:
        app_enter
        cmp     byte [video_gpu_online],0
        jne     .fail
        cmp     byte [video_gop_seeded],1
        jne     .fail
        mov     rax,[mm_pmm_state+MM_PMM_STATE.free_pages]
        add     rax,[mm_high_free]
        cmp     rax,APP_BASE_RESERVE
        jb      .fail
        mov     eax,[video_canvas_stride]
        cmp     eax,[app_base_stride]
        jne     .fail
        mov     eax,[video_logical_width]
        cmp     eax,[app_base_width]
        jne     .fail
        mov     eax,[video_logical_height]
        cmp     eax,[app_base_height]
        jne     .fail
        cmp     qword [app_input_panel],0
        jne     .fail
        cmp     qword [desktop_menu_flag],0
        jne     .fail
        cmp     qword [app_task_menu_tid],0
        jne     .fail
        mov     rbp,[app_window_order]
.next:
        test    rbp,rbp
        jz      .grab
        cmp     byte [rbp+window_mode],APP_WINDOW_MIN
        je      .skip
        cmp     byte [rbp+window_composite],WINDOW_COMPOSITE_OPAQUE
        jne     .fail
        cmp     qword [rbp+window_shape_mask],0
        jne     .fail
.skip:
        mov     rbp,[rbp+window_behind]
        jmp     .next
.grab:
        mov     rbp,[app_window_drag_owner]
        test    rbp,rbp
        jz      .ready
        ; A new underlay must contain no stale dock or notice pixels.
        cmp     byte [dock_visible],0
        jne     .fail
        lea     rcx,[desktop_notices]
.notice:
        cmp     qword [rcx+NOTICE_ID],0
        jne     .fail
        add     rcx,NOTICE_BYTES
        cmp     rcx,desktop_notices+NOTICE_SLOTS*NOTICE_BYTES
        jb      .notice
        call    app_drag_bounds
        jc      .fail
.ready:
        mov     dword [app_title_bytes],0
        mov     [app_replay_grab],rbp
        mov     byte [app_replaying],1
        call    app_window_erase_pointer
        cmp     dword [desktop_bar_h],0
        je      .ok
        call    desktop_taskbar_draw
        xor     r10d,r10d
        mov     r11d,[desktop_bar_y]
        mov     r8d,[video_logical_width]
        mov     r9d,[desktop_bar_h]
        call    video_damage_rect
.ok:
        app_leave
        clc
        ret
.fail:
        app_leave
        stc
        ret

; Titles are already in painter's order. Fill only visible client
; pieces, then subtract ALL new blockers from each old window footprint.
; A covered window costs no client or background copies on this path.
app_replay_finish:
        app_enter
        call    app_stack_update
        jc      .failed
        mov     ebx,eax
        xor     esi,esi
        xor     ebp,ebp                 ; null source means desktop base
.restore:
        cmp     esi,[app_old_bytes]
        jae     .grab
        mov     ecx,ebx
        lea     rdx,[app_old_rects+rsi]
        call    app_base_update
        add     esi,16
        jmp     .restore
.grab:
        mov     rbp,[app_replay_grab]
        test    rbp,rbp
        jz      .ok
        call    app_drag_save
        cmp     rbp,[app_drag_saved]
        jne     .failed
        call    app_replay_title
        call    app_window_draw_client
.ok:
        mov     byte [app_replaying],0
        mov     qword [app_replay_grab],0
        app_leave
        clc
        ret
.failed:
        mov     byte [app_replaying],0
        mov     qword [app_replay_grab],0
        app_leave
        stc
        ret

app_replay_title:
        sub     rsp,40
        call    app_window_geometry
        mov     r8d,r9d
        mov     r9d,APP_WINDOW_TITLE_H
        ; A lower title can temporarily overwrite an unchanged client.
        ; The grab is the last title drawn, after all client clipping.
        mov     eax,[app_title_bytes]
        mov     [app_title_rects+rax],r10d
        mov     [app_title_rects+rax+4],r11d
        lea     edx,[r10+r8]
        mov     [app_title_rects+rax+8],edx
        lea     edx,[r11+r9]
        mov     [app_title_rects+rax+12],edx
        add     dword [app_title_bytes],16
        call    video_damage_rect
        call    app_window_draw
        add     rsp,40
        ret

; RBP -> half-open outer bounds, including a maximized client's matte.
app_replay_bounds:
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        je      .max
        sub     rsp,40
        call    app_window_normal_client
        add     rsp,40
        sub     r11d,APP_WINDOW_TITLE_H
        add     r9d,APP_WINDOW_TITLE_H
        jmp     .end
.max:
        mov     r10d,[app_work_left]
        mov     r11d,[app_work_top]
        mov     r8d,[app_work_width]
        mov     r9d,[app_work_height]
.end:
        add     r8d,r10d
        add     r9d,r11d
        ret

; RBP opaque client, ECX current blocker bytes. For an unchanged mapping,
; every visible pixel outside the previous upper windows, this pass's
; titles and the producer's damage is already correct on the canvas.
; Keep rectangles separate so distant exposures never span the desktop.
app_replay_client:
        app_enter
        mov     ebx,ecx
        cmp     byte [rbp+window_dirty],1
        je      .full
        call    app_replay_bounds
        mov     rax,[rbp+window_tid]
        xor     edi,edi
.find:
        cmp     edi,[app_old_bytes]
        jae     .full
        cmp     rax,[app_old_owners+rdi]
        je      .match
        add     edi,16
        jmp     .find
.match:
        mov     al,[rbp+window_mode]
        cmp     al,[app_old_owners+rdi+8]
        jne     .full
        cmp     r10d,[app_old_rects+rdi]
        jne     .full
        cmp     r11d,[app_old_rects+rdi+4]
        jne     .full
        cmp     r8d,[app_old_rects+rdi+8]
        jne     .full
        cmp     r9d,[app_old_rects+rdi+12]
        jne     .full
        ; Extra blockers last for this client alone. Keep the original
        ; stack for the next lower window and for desktop restoration.
        mov     r12d,ebx
        mov     r13,rdi
        lea     rsi,[app_window_covers]
        lea     rdi,[app_saved_covers]
        mov     ecx,ebx
        shr     ecx,3
        cld
        rep     movsq
        mov     rdi,r13
        cmp     byte [rbp+window_dirty],2
        jne     .exposures
        lea     rdx,[app_old_rects+rdi]
        mov     ecx,ebx
        call    app_client_update.exposed
        mov     ebx,eax
.exposures:
        ; Remaining clips use screen coordinates, independent of the
        ; source damage (and including any exposed black borders).
        mov     byte [rbp+window_dirty],0
        xor     esi,esi
.old:
        cmp     esi,[app_old_bytes]
        jae     .titles
        mov     al,[app_old_owners+rsi+9]
        cmp     al,[app_old_owners+rdi+9]
        jl      .next
        jg      .upper
        cmp     esi,edi                 ; same layer, old front first
        jae     .next
.upper:
        lea     rdx,[app_old_rects+rsi]
        mov     ecx,ebx
        call    app_client_update.exposed
        mov     ebx,eax
.next:
        add     esi,16
        jmp     .old
.titles:
        xor     esi,esi
.title:
        cmp     esi,[app_title_bytes]
        jae     .restore
        lea     rdx,[app_title_rects+rsi]
        mov     ecx,ebx
        call    app_client_update.exposed
        mov     ebx,eax
        add     esi,16
        jmp     .title
.restore:
        mov     ecx,r12d
        shr     ecx,3
        lea     rsi,[app_saved_covers]
        lea     rdi,[app_window_covers]
        cld
        rep     movsq
        jmp     .done
.full:
        mov     byte [rbp+window_dirty],1
        mov     ecx,ebx
        call    app_client_update
.done:
        app_leave
        ret

; The same half-open bands as client damage, with the desktop stride
; on both sides. No caller-owned task storage is needed for the base.
app_base_span:
        mov     eax,r14d
        imul    eax,[video_canvas_stride]
        lea     rsi,[rax+r10*4]
        mov     rdi,rsi
        add     rdi,[video_canvas_ptr]
        mov     rax,APP_BASE_VA
        add     rsi,rax
        sub     r8d,r10d
        mov     edx,[video_canvas_stride]
        lea     eax,[r8*4]
        sub     edx,eax
        mov     eax,r9d
.row:
        mov     ecx,r8d
        rep     movsd
        add     rsi,rdx
        add     rdi,rdx
        dec     eax
        jnz     .row
        mov     r11d,r14d
        jmp     video_damage_rect
