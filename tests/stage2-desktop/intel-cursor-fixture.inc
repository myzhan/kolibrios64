; A firmware aperture tail is separate from the live primary surface.
; Model its four mappings and the asynchronously latched cursor base.
fixture_cursor_map:
        cmp     ebx,[fixture_cursor_fail]
        je      .fail
        inc     dword [fixture_cursor_pages]
        xor     eax,eax
        ret
.fail:
        mov     eax,-1
        ret

fixture_cursor:
        video_enter
        mov     ebp,181
        mov     r15,[video_gop_bytes]
        mov     dword [r14+0x7017c],(71 shl 16) or 40
        mov     dword [r14+0x70140],0x80000008
        mov     qword [video_gop_bytes],3840*2160*4+16383
        call    cfl_cursor_init
        cmp     dword [fixture_cursor_pages],0
        jne     .bad
        inc     qword [video_gop_bytes]
        mov     dword [fixture_cursor_fail],8192
        call    cfl_cursor_init
        cmp     dword [fixture_cursor_pages],0
        jne     .bad
        mov     dword [fixture_cursor_fail],-1
        mov     dword [r14+0x70080],2
        call    cfl_cursor_init
        cmp     dword [fixture_cursor_pages],0
        jne     .bad
        mov     dword [r14+0x70080],0
        call    cfl_cursor_init
        cmp     dword [fixture_cursor_pages],4
        jne     .bad
        mov     ebp,182
        mov     r12d,[video_logical_width]
        mov     r13d,[video_logical_height]
        mov     dword [video_logical_width],3840
        mov     dword [video_logical_height],2160
        mov     eax,[video_pointer_height]
        mov     [rsp+32],eax
        mov     dword [video_pointer_height],2160
        mov     eax,[cfl_surface]
        add     eax,3840*2160*4
        cmp     eax,[cfl_cursor_offset]
        jne     .bad
        mov     ebx,[input_mouse_x]
        inc     dword [input_mouse_x]
        call    cfl_cursor_place
        test    eax,eax
        jz      .bad
        cmp     dword [r14+0x70080],0x27
        jne     .bad
        mov     eax,[r14+0x70084]
        cmp     eax,[cfl_cursor_offset]
        jne     .bad
        mov     [r14+0x700ac],eax
        mov     qword [cfl_cursor_check],0
        call    cfl_cursor_poll
        cmp     byte [cfl_cursor_latched],1
        jne     .bad
        mov     [input_mouse_x],ebx
        call    cfl_cursor_place
        cmp     [r14+0x70088],bx
        jne     .bad
        mov     ebp,183
        mov     byte [video_gop_viewport],GOP_VIEW_SAFE
        call    cfl_cursor_place
        test    eax,eax
        jnz     .bad
        cmp     dword [r14+0x70080],0
        jne     .bad
        mov     byte [video_gop_viewport],GOP_VIEW_FIT
        call    cfl_cursor_place
        ; Power drops between polls while cfl_active is still cached.
        mov     dword [r14+0x45404],0
        mov     qword [cfl_cursor_check],0
        call    cfl_cursor_poll
        cmp     byte [cfl_cursor_latched],0
        jne     .bad
        mov     byte [app_cursor_dirty],0
        mov     qword [cfl_cursor_check],0
        call    cfl_cursor_poll
        cmp     byte [app_cursor_dirty],0
        jne     .bad
        cmp     dword [r14+0x70080],0x27
        jne     .bad
        mov     dword [r14+0x45404],0x50000010
        mov     byte [cfl_active],1
        mov     qword [cfl_cursor_check],0
        call    cfl_cursor_poll
        cmp     dword [r14+0x70080],0
        jne     .bad
        mov     byte [cfl_cursor_ready],1
        call    cfl_cursor_place
        mov     dword [r14+0x700ac],0
        mov     qword [cfl_cursor_check],0
        call    cfl_cursor_poll
        cmp     byte [cfl_cursor_ready],0
        jne     .bad
        cmp     dword [r14+0x70080],0
        jne     .bad
        mov     ebp,185
        call    fixture_private_cursor
        jc      .bad
        mov     [video_logical_width],r12d
        mov     [video_logical_height],r13d
        mov     eax,[rsp+32]
        mov     [video_pointer_height],eax
        mov     [video_gop_bytes],r15
        mov     dword [r14+0x7017c],0
        mov     dword [r14+0x70140],0
        video_leave
        clc
        ret
.bad:
        mov     eax,ebp
        video_leave
        mov     ebp,eax
        stc
        ret

; Model a second boot with no unused GOP bytes. Exercise the real page
; allocator, GGTT readback, and cursor plane without any user program.
fixture_private_cursor:
        video_enter
        sub     rsp,96
        mov     rax,[input_mouse_x]
        mov     [rsp+96],rax
        mov     rax,[input_mouse_y]
        mov     [rsp+104],rax
        mov     rax,[app_cursor_saved]
        mov     [rsp+112],rax
        mov     qword [app_cursor_saved],0
        mov     byte [cfl_cursor_retired],0
        mov     qword [video_gop_bytes],3840*2160*4
        mov     qword [fixture_pointer_gtt+16],0x12345001
        call    cfl_cursor_private
        cmp     byte [cfl_cursor_ready],0
        jne     .failed
        cmp     qword [fixture_pointer_gtt+16],0x12345001
        jne     .failed
        mov     qword [fixture_pointer_gtt+16],0
        mov     byte [fixture_flip_bad_leaf],1
        call    cfl_cursor_private
        cmp     dword [cfl_pointer_bytes],0
        jne     .failed
        cmp     dword [fixture_flip_maps],0
        jne     .failed
        xor     eax,eax
        lea     rdi,[fixture_pointer_gtt]
        mov     ecx,4
        cld
        repe    scasq
        jne     .failed
        mov     byte [fixture_flip_bad_leaf],0
        call    cfl_cursor_private
        cmp     byte [cfl_cursor_ready],1
        jne     .failed
        cmp     dword [cfl_cursor_offset],0x13000000
        jne     .failed
        cmp     dword [cfl_pointer_bytes],16384
        jne     .failed
        cmp     dword [fixture_flip_maps],0
        jne     .failed
        mov     r12,CFL_CURSOR_VA
        xor     ebx,ebx
.leaf:
        mov     rcx,r12
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .failed
        mov     rax,[rsp+80]
        or      rax,1
        cmp     rax,[fixture_pointer_gtt+rbx*8]
        jne     .failed
        add     r12,4096
        inc     ebx
        cmp     ebx,4
        jb      .leaf
        cmp     qword [fixture_pointer_gtt+32],0
        jne     .failed
        lea     rsi,[fixture_cursor_store]
        mov     rdi,CFL_CURSOR_VA
        mov     ecx,16384/8
        repe    cmpsq
        jne     .failed
        mov     qword [input_mouse_x],2
        mov     qword [input_mouse_y],3
        call    cfl_cursor_place
        test    eax,eax
        jz      .failed
        cmp     dword [r14+0x70088],0x30002
        jne     .failed
        mov     dword [r14+0x700ac],0x13000000
        mov     qword [cfl_cursor_check],0
        call    cfl_cursor_poll
        cmp     byte [cfl_cursor_latched],1
        jne     .failed
        mov     byte [bcs_pending],1
        mov     r12,[video_frame_count]
        movzx   r13d,byte [video_gpu_dirty]
        mov     ebx,[app_cursor_input_x]
        mov     dword [input_mouse_x],3840-DESKTOP_SPRITE_W
        mov     dword [input_mouse_y],2160-DESKTOP_SPRITE_H
        inc     qword [input_mouse_edge_write]
        call    desktop_frame_input
        jnc     .failed
        dec     qword [input_mouse_edge_write]
        cmp     dword [r14+0x70088],0x30002
        jne     .failed
        call    desktop_frame_input
        jc      .failed
        cmp     dword [r14+0x70088],((2160-DESKTOP_SPRITE_H) shl 16) or (3840-DESKTOP_SPRITE_W)
        jne     .failed
        cmp     [app_cursor_input_x],ebx
        jne     .failed
        cmp     [video_frame_count],r12
        jne     .failed
        cmp     [video_gpu_dirty],r13b
        jne     .failed
        mov     dword [video_limit_width],1024
        mov     dword [input_mouse_x],25
        call    desktop_frame_input
        mov     dword [video_limit_width],0
        cmp     dword [r14+0x70088],((2160-DESKTOP_SPRITE_H) shl 16) or (3840-DESKTOP_SPRITE_W)
        jne     .failed
        ; Never rewrite the position or base of a replacement plane.
        mov     dword [r14+0x70084],0x02000000
        mov     dword [input_mouse_x],25
        call    desktop_frame_input
        cmp     dword [r14+0x70084],0x02000000
        jne     .failed
        cmp     dword [r14+0x70088],((2160-DESKTOP_SPRITE_H) shl 16) or (3840-DESKTOP_SPRITE_W)
        jne     .failed
        mov     dword [r14+0x70084],0x13000000
        mov     byte [bcs_pending],0
        ; The hardware plane must yield at a clipped edge, and resume
        ; when the arrow fits. Exercise a monitor-cropped height too.
        mov     dword [video_pointer_height],2072
        mov     dword [input_mouse_y],2071
        call    cfl_cursor_place
        test    eax,eax
        jnz     .failed
        cmp     dword [r14+0x70080],0
        jne     .failed
        mov     dword [video_pointer_height],2160
        mov     dword [input_mouse_x],3839
        call    cfl_cursor_place
        test    eax,eax
        jnz     .failed
        mov     dword [input_mouse_x],25
        call    cfl_cursor_place
        test    eax,eax
        jz      .failed
        call    cfl_cursor_release_private
        cmp     dword [r14+0x70080],0
        jne     .failed
        mov     r12,[fixture_pointer_gtt+8]
        mov     qword [fixture_pointer_gtt+8],0x12345001
        call    cfl_cursor_private
        cmp     byte [cfl_cursor_ready],0
        jne     .failed
        cmp     qword [fixture_pointer_gtt+8],0x12345001
        jne     .failed
        mov     [fixture_pointer_gtt+8],r12
        call    cfl_cursor_private
        cmp     byte [cfl_cursor_ready],1
        jne     .failed
        call    cfl_cursor_release_private
        mov     rax,[rsp+96]
        mov     [input_mouse_x],rax
        mov     rax,[rsp+104]
        mov     [input_mouse_y],rax
        mov     rax,[rsp+112]
        mov     [app_cursor_saved],rax
        mov     byte [desktop_frame_pending],0
        mov     byte [desktop_burst],0
        lea     rsi,[.ok]
        call    com1_puts
        add     rsp,96
        video_leave
        clc
        ret
.failed:
        add     rsp,96
        video_leave
        stc
        ret
.ok db 'CURSOR-PRIVATE-OK',13,10,0
