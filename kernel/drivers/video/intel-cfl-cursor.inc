; Gen9 display cursor. At boot use only the firmware aperture tail.
; F12 can provide private backing if the firmware omitted that tail.
; Never resize DDB, change watermarks or take an occupied plane.
CFL_CURSOR_VA = CFL_MMIO + 0x100000
CFL_CURSOR_BYTES = 64*64*4
assert CFL_CURSOR_VA + CFL_CURSOR_BYTES <= GPU_PIXELS_VA
CFL_CUR_CTL = 0x80
CFL_CUR_BASE = 0x84
CFL_CUR_POS = 0x88
CFL_CUR_LIVE = 0xac
CFL_CUR_MODE = 0x27                ; 64x64 ARGB, no rotation

; RDI = mapped pipe registers. CF set when the firmware has not
; reserved enough display buffer for a cursor on this pipe.
cfl_cursor_resources:
        mov     eax,[rdi+0x17c]
        test    eax,0xfc00fc00
        jnz     .bad
        movzx   ecx,ax
        shr     eax,16
        sub     eax,ecx
        jc      .bad
        inc     eax
        cmp     eax,8
        jb      .bad
        mov     ecx,[rdi+0x140]
        test    ecx,ecx
        jns     .bad
        and     ecx,0xfff
        jz      .bad
        cmp     eax,ecx
        jbe     .bad
        test    dword [rdi+0xa0],0x80000000
        jnz     .bad
        clc
        ret
.bad:
        stc
        ret

cfl_cursor_init:
        video_enter
        cmp     byte [cfl_cursor_ready],0
        jne     .out
        mov     rdi,[cfl_pipe_base]
        call    cfl_cursor_resources
        jc      .out
        cmp     dword [rdi+CFL_CUR_CTL],0
        jne     .out
        test    dword [video_gop_pa],4095
        jnz     .out
        mov     eax,[video_gop_pitch]
        imul    eax,[video_gop_height]
        lea     r12d,[rax*4+4095]
        and     r12d,-4096
        lea     eax,[r12+CFL_CURSOR_BYTES]
        cmp     rax,[video_gop_bytes]
        ja      .out
        add     eax,[cfl_surface]
        cmp     eax,0x10000000
        ja      .out
        sub     eax,CFL_CURSOR_BYTES
        mov     [cfl_cursor_offset],eax
        add     r12,[video_gop_pa]
        mov     r13,CFL_CURSOR_VA
        xor     ebx,ebx
.map:
        lea     rcx,[r13+rbx]
        lea     rdx,[r12+rbx]
        call    vmm_map_mmio
        test    eax,eax
        jnz     .rollback
        add     ebx,4096
        cmp     ebx,CFL_CURSOR_BYTES
        jb      .map
        jmp     .draw
.private:
        ; Called by cfl_cursor_private with the same video_enter frame.
        mov     dword [cfl_cursor_offset],CFL_POINTER_SURF
.draw:
        mov     rdi,r13
        xor     eax,eax
        mov     ecx,CFL_CURSOR_BYTES/8
        cld
        rep     stosq
        lea     rsi,[desktop_cursor_sprite]
        lea     rdx,[desktop_cursor_palette]
        mov     rdi,r13
        mov     ecx,DESKTOP_SPRITE_H
.row:
        mov     ebx,DESKTOP_SPRITE_W
.pixel:
        movzx   eax,byte [rsi]
        inc     rsi
        test    eax,eax
        jz      .transparent
        mov     eax,[rdx+rax*4-4]
        or      eax,0xff000000
        mov     [rdi],eax
.transparent:
        add     rdi,4
        dec     ebx
        jnz     .pixel
        add     rdi,(64-DESKTOP_SPRITE_W)*4
        loop    .row
        cmp     byte [cfl_pointer_bound],0
        je      .publish
        ; PMM pages are WB, unlike the firmware aperture's UC mapping.
        mov     ecx,CFL_CURSOR_BYTES
.flush:
        sub     ecx,64
        clflush [r13+rcx]
        jnz     .flush
.publish:
        mfence
        mov     rdi,[cfl_pipe_base]
        mov     [cfl_cursor_pipe],rdi
        mov     eax,[rdi+CFL_CUR_BASE]
        mov     [cfl_cursor_old_base],eax
        mov     eax,[rdi+CFL_CUR_POS]
        mov     [cfl_cursor_old_pos],eax
        mov     byte [cfl_cursor_ready],1
        jmp     .out
.rollback:
        test    ebx,ebx
        jz      .out
        sub     ebx,4096
        lea     rcx,[r13+rbx]
        call    vmm_unmap_page
        jmp     .rollback
.out:
        video_leave
        ret

; F12 is the only entry point allowed to allocate GGTT space.
; Retain the four pages even after disabling the plane. Never retry
; a failed hardware latch or reuse an aperture VA already mapped.
cfl_cursor_private:
        video_enter
        cmp     byte [cfl_cursor_retired],0
        jne     .out
        cmp     byte [cfl_cursor_ready],0
        jne     .out
        cmp     byte [cfl_cursor_active],0
        jne     .out
        call    cfl_frame
        test    eax,eax
        jz      .out
        mov     rdi,[cfl_pipe_base]
        call    cfl_cursor_resources
        jc      .out
        cmp     dword [rdi+CFL_CUR_CTL],0
        jne     .out
        mov     eax,1
        cpuid
        test    edx,1 shl 19
        jz      .out
        cmp     bh,8
        jne     .out
        mov     ecx,CFL_CURSOR_BYTES
        mov     edx,CFL_POINTER_SURF
        mov     r8,CFL_CURSOR_VA
        mov     r13,r8
        lea     r9,[cfl_pointer_bytes]
        call    cfl_ggtt_bind
        jc      .out
        mov     byte [app_cursor_dirty],1
        jmp     cfl_cursor_init.private
.out:
        video_leave
        ret

; Return to software at the next composition. Do not touch firmware
; cursor backing when page flipping is disabled.
cfl_cursor_release_private:
        cmp     byte [cfl_pointer_bound],0
        je      .out
        mov     byte [cfl_cursor_ready],0
        mov     byte [app_cursor_dirty],1
        jmp     cfl_cursor_hide
.out:
        ret

; During a pending GPU copy only the already visible default arrow may
; move. Do not consume the input coordinates: the next composition must
; still hit-test custom shapes, update the pointer save and move the grab.
cfl_cursor_motion:
        cmp     byte [cfl_cursor_active],0
        je      .out
        cmp     qword [app_cursor_saved],0
        jne     .out
        mov     rax,[input_mouse_edge_write]
        cmp     rax,[app_window_edge_read]
        jne     .out
        sub     rsp,40
        call    cfl_cursor_native
        lea     rsp,[rsp+40]
        jc      .out
        cmp     dword [rdi+CFL_CUR_CTL],CFL_CUR_MODE
        jne     .out
        cmp     [rdi+CFL_CUR_BASE],eax
        jne     .out
        cmp     edx,[rdi+CFL_CUR_POS]
        je      .out
        mov     [rdi+CFL_CUR_POS],edx
        mov     [rdi+CFL_CUR_BASE],eax
        ; A later report can return to the last composed position
        ; before the engine retires. Reconcile even if coordinates match.
        mov     byte [app_cursor_dirty],1
        mov     byte [desktop_frame_pending],1
.out:
        ret

; A cached pipe can lose its power well between two display polls.
; CF clear, RDI = powered pipe, or defer cleanup without touching CUR_*.
cfl_cursor_live:
        sub     rsp,40
        call    cfl_frame
        add     rsp,40
        test    eax,eax
        jz      .bad
        mov     rdi,[cfl_cursor_pipe]
        cmp     rdi,[cfl_pipe_base]
        jne     .bad
        clc
        ret
.bad:
        stc
        ret

; Shared eligibility and hotspot packing for compositor and short wakes.
; CF clear: EAX = surface, EDX = physical position, RDI = powered pipe.
cfl_cursor_native:
        cmp     byte [cfl_cursor_ready],0
        je      .bad
        cmp     byte [app_fullscreen_hidden],0
        jne     .bad
        cmp     byte [app_fullscreen_visible],0
        jne     .bad
        cmp     byte [video_gop_viewport],GOP_VIEW_SAFE
        je      .bad
        cmp     dword [video_limit_width],0
        jne     .bad
        cmp     dword [video_limit_height],0
        jne     .bad
        mov     eax,[video_logical_width]
        cmp     eax,[video_gop_width]
        jne     .bad
        mov     eax,[video_logical_height]
        cmp     eax,[video_gop_height]
        jne     .bad
        sub     rsp,40
        call    cfl_cursor_live
        lea     rsp,[rsp+40]
        jc      .bad
        ; The plane contains only the upright arrow. At an edge let
        ; the compositor draw its reflected counterpart, without
        ; modifying live cursor memory or moving the click target.
        mov     ecx,[input_mouse_x]
        mov     edx,[input_mouse_y]
        sub     rsp,40
        call    desktop_cursor_edges
        add     rsp,40
        test    eax,eax
        jnz     .bad
        shl     edx,16
        or      edx,ecx
        mov     eax,[cfl_cursor_offset]
        clc
        ret
.bad:
        stc
        ret

; Only the default arrow on an unscaled desktop uses the display plane.
; Return EAX=1 when the compositor may leave the cursor out of the canvas.
cfl_cursor_place:
        sub     rsp,40
        call    cfl_cursor_native
        lea     rsp,[rsp+40]
        jc      .soft
        cmp     byte [cfl_cursor_active],0
        je      .enable
        cmp     dword [rdi+CFL_CUR_CTL],CFL_CUR_MODE
        jne     .retire
        cmp     [rdi+CFL_CUR_BASE],eax
        jne     .retire
        jmp     .move
.enable:
        cmp     dword [rdi+CFL_CUR_CTL],0
        jne     .soft
        sub     rsp,40
        call    cfl_cursor_resources
        lea     rsp,[rsp+40]
        jc      .soft
        mov     eax,[cfl_cursor_offset]
        mov     [rdi+CFL_CUR_BASE],eax
        mov     dword [rdi+CFL_CUR_CTL],CFL_CUR_MODE
        mov     byte [cfl_cursor_active],1
        mov     rcx,[irq_tick_count]
        add     rcx,IRQ_TICK_HZ/10
        mov     [cfl_cursor_check],rcx
.move:
        mov     [rdi+CFL_CUR_POS],edx
        mov     [rdi+CFL_CUR_BASE],eax
        mov     eax,1
        ret
.retire:
        mov     byte [cfl_cursor_retired],1
        mov     byte [cfl_cursor_ready],0
.soft:
        jmp     cfl_cursor_hide

cfl_cursor_hide:
        xor     eax,eax
        cmp     byte [cfl_cursor_active],0
        je      .out
        mov     byte [cfl_cursor_latched],0
        sub     rsp,40
        call    cfl_cursor_live
        lea     rsp,[rsp+40]
        mov     eax,0
        jc      .out
        mov     byte [cfl_cursor_active],0
        cmp     dword [rdi+CFL_CUR_CTL],CFL_CUR_MODE
        jne     .out
        mov     edx,[cfl_cursor_offset]
        cmp     [rdi+CFL_CUR_BASE],edx
        jne     .out
        mov     [rdi+CFL_CUR_CTL],eax
        mov     edx,[cfl_cursor_old_pos]
        mov     [rdi+CFL_CUR_POS],edx
        mov     edx,[cfl_cursor_old_base]
        mov     [rdi+CFL_CUR_BASE],edx
.out:
        ret

; Check independent of mouse activity. An unlatched base must not leave
; the user without a pointer. Retire this plane for the rest of the boot.
cfl_cursor_poll:
        cmp     byte [cfl_cursor_active],0
        je      .out
        mov     rax,[irq_tick_count]
        cmp     rax,[cfl_cursor_check]
        jb      .out
        add     rax,IRQ_TICK_HZ/10
        mov     [cfl_cursor_check],rax
        sub     rsp,40
        call    cfl_cursor_live
        lea     rsp,[rsp+40]
        jc      .lost
        cmp     byte [cfl_cursor_ready],0
        je      .lost
        cmp     dword [rdi+CFL_CUR_CTL],CFL_CUR_MODE
        jne     .lost
        mov     eax,[rdi+CFL_CUR_LIVE]
        and     eax,-4096
        cmp     eax,[cfl_cursor_offset]
        jne     .lost
        mov     byte [cfl_cursor_latched],1
        ret
.lost:
        ; Retain ownership for a deferred disable after pipe power returns,
        ; but request a software redraw only on the first failed check.
        cmp     byte [cfl_cursor_ready],0
        je      cfl_cursor_hide
        mov     byte [cfl_cursor_retired],1
        mov     byte [cfl_cursor_ready],0
        mov     byte [app_cursor_dirty],1
        jmp     cfl_cursor_hide
.out:
        ret
