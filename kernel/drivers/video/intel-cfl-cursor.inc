; Gen9 display cursor. Use only the firmware-provided aperture tail.
; Never allocate GGTT slots, resize the DDB, change watermarks or touch
; an already enabled plane. No GT command submission is required.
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

; Only the default arrow on an unscaled desktop uses the display plane.
; Return EAX=1 when the compositor may leave the cursor out of the canvas.
cfl_cursor_place:
        cmp     byte [cfl_cursor_ready],0
        je      .soft
        cmp     byte [app_fullscreen_visible],0
        jne     .soft
        cmp     byte [video_gop_viewport],GOP_VIEW_SAFE
        je      .soft
        cmp     dword [video_limit_width],0
        jne     .soft
        cmp     dword [video_limit_height],0
        jne     .soft
        mov     eax,[video_logical_width]
        cmp     eax,[video_gop_width]
        jne     .soft
        mov     eax,[video_logical_height]
        cmp     eax,[video_gop_height]
        jne     .soft
        sub     rsp,40
        call    cfl_frame
        add     rsp,40
        test    eax,eax
        jz      .soft
        mov     rdi,[cfl_cursor_pipe]
        cmp     rdi,[cfl_pipe_base]
        jne     .soft
        mov     edx,[desktop_cursor_y]
        shl     edx,16
        or      edx,[desktop_cursor_x]
        mov     eax,[cfl_cursor_offset]
        cmp     byte [cfl_cursor_active],0
        jne     .move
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
.soft:
        jmp     cfl_cursor_hide

cfl_cursor_hide:
        xor     eax,eax
        cmp     byte [cfl_cursor_active],0
        je      .out
        mov     byte [cfl_cursor_latched],0
        cmp     byte [cfl_active],0
        je      .out
        mov     rdi,[cfl_cursor_pipe]
        cmp     rdi,[cfl_pipe_base]
        jne     .out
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
        cmp     byte [cfl_active],0
        je      .lost
        mov     rdi,[cfl_cursor_pipe]
        cmp     rdi,[cfl_pipe_base]
        jne     .lost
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
        mov     byte [cfl_cursor_ready],0
        mov     byte [app_cursor_dirty],1
        jmp     cfl_cursor_hide
.out:
        ret
