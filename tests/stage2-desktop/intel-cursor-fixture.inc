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
        mov     eax,[cfl_surface]
        add     eax,3840*2160*4
        cmp     eax,[cfl_cursor_offset]
        jne     .bad
        mov     ebx,[desktop_cursor_x]
        inc     dword [desktop_cursor_x]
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
        mov     [desktop_cursor_x],ebx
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
        mov     byte [cfl_active],0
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
        mov     [video_logical_width],r12d
        mov     [video_logical_height],r13d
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
