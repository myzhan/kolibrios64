; Just before reseeding GOP, borrow the unused 1024x768 shadow for the
; destination and treat the real canvas as a read-only client at 1013
; pixels per row. Use a clipped, unaligned width and a short last stripe.
fixture_compose:
        cmp     dword [video_logical_width],1024
        jne     .skip
        cmp     dword [video_logical_height],768
        jne     .skip
        cmp     dword [video_canvas_stride],4096
        jne     .skip
        cmp     byte [app_smp_enabled],1
        jne     .skip
        cmp     qword [app_smp_pending_cpu],0
        jne     .skip
        video_enter
        sub     rsp,48
        mov     r12,[video_canvas_ptr]
        mov     r13,[video_shadow_ptr]
        mov     [video_canvas_ptr],r13
        mov     al,[video_gpu_dirty]
        mov     [rsp+32],al
        mov     al,[video_gop_seeded]
        mov     [rsp+33],al
        mov     al,[video_gop_wc]
        mov     [rsp+34],al
        mov     eax,[video_tile_helpers]
        mov     [rsp+36],eax
        mov     byte [video_gop_wc],0
        mov     byte [video_gop_seeded],1
        mov     dword [video_tile_helpers],0
        lea     rbp,[fixture_compose_width-window_width]
        mov     dword [fixture_compose_width],1013
        cld
        mov     rdi,r13
        mov     eax,0xc73bf069
        mov     ecx,1024*768
        rep     stosd
        mov     rsi,r12
        lea     rdi,[r13+(3*1024+5)*4]
        mov     edx,733
.row:
        mov     ecx,1001
.invert:
        lodsd
        not     eax
        stosd
        loop    .invert
        add     rsi,12*4
        add     rdi,23*4
        dec     edx
        jnz     .row
        mov     byte [video_gpu_dirty],0
        call    .render
        call    .verify
        jc      .bad
        cmp     dword [video_damage_bytes],1008*4*733
        jne     .bad
        mov     byte [video_gpu_dirty],0
        call    .render
        cmp     byte [video_gpu_dirty],0
        jne     .bad
        ; Earlier damage overlaps two rows of a single changed tile.
        ; Reserve must trim the unused prefix and suffix after the join.
        mov     r10d,8
        mov     r11d,482
        mov     r8d,8
        mov     r9d,3
        call    video_damage_rect
        xor     byte [r13+(485*1024+5)*4],1
        call    .render
        cmp     dword [video_damage_top],482
        jne     .bad
        cmp     dword [video_damage_end],491
        jne     .bad
        cmp     dword [video_damage_bytes],800
        jne     .bad
        ; Exercise six separate tiles per changed band, across every
        ; stripe boundary. The first pass is serial. Compare all damage
        ; rows, including unused slots and holes, against the parallel run.
        mov     byte [app_smp_enabled],0
        call    .sparse
        call    .verify
        jc      .bad
        mov     r14d,[video_damage_bytes]
        lea     rsi,[video_damage_rows+3*VIDEO_ROW_BYTES]
        lea     rdi,[fixture_compose_rows]
        mov     ecx,733*VIDEO_SPANS
        rep     movsq
        mov     byte [app_smp_enabled],1
        call    .sparse
        call    .verify
        jc      .bad
        cmp     r14d,[video_damage_bytes]
        jne     .bad
        cmp     dword [video_damage_top],11
        jne     .bad
        cmp     dword [video_damage_end],736
        jne     .bad
        lea     rsi,[video_damage_rows+3*VIDEO_ROW_BYTES]
        lea     rdi,[fixture_compose_rows]
        mov     ecx,733*VIDEO_SPANS
        repe    cmpsq
        jne     .bad
        cmp     dword [video_tile_helpers],0
        je      .bad
        cmp     dword [video_tile_helpers],3
        ja      .bad
        lea     rsi,[.ok]
        jmp     .report
.bad:
        lea     rsi,[.fail]
.report:
        call    com1_puts
        mov     byte [app_smp_enabled],1
        mov     [video_canvas_ptr],r12
        mov     al,[rsp+32]
        mov     [video_gpu_dirty],al
        mov     al,[rsp+33]
        mov     [video_gop_seeded],al
        mov     al,[rsp+34]
        mov     [video_gop_wc],al
        mov     eax,[rsp+36]
        mov     [video_tile_helpers],eax
        add     rsp,48
        video_leave
.skip:
        ret
.sparse:
        lea     rdi,[r13+((3+15)*1024+5)*4]
        mov     ecx,45
.stripe:
        iterate x,0,160,320,480,640,1000
                xor     byte [rdi+x*4+3],1
        end iterate
        add     rdi,16*4096
        loop    .stripe
        xor     byte [r13+(735*1024+1005)*4],1
        mov     byte [video_gpu_dirty],0
.render:
        lea     rsi,[r12-5*4]
        mov     r10d,5
        mov     r8d,1006
        mov     r9d,733
        push    r14
        mov     r14d,3
        ; app_client_span takes RSI and R14 as input. Preserve the caller's
        ; running total outside the clipped blit.
        sub     rsp,32
        call    app_client_span
        add     rsp,32
        pop     r14
        ret
.verify:
        mov     rdi,r13
        mov     rsi,r12
        mov     eax,0xc73bf069
        mov     ecx,3*1024+5
        repe    scasd
        jne     .wrong
        mov     edx,733
.compare:
        mov     ecx,1001
        repe    cmpsd
        jne     .wrong
        add     rsi,12*4
        mov     ecx,23
        repe    scasd
        jne     .wrong
        dec     edx
        jnz     .compare
        mov     ecx,32*1024-5
        repe    scasd
        jne     .wrong
        clc
        ret
.wrong:
        stc
        ret
.ok db 'COMPOSE-STRIPES-OK',13,10,0
.fail db 'COMPOSE-STRIPES-FAIL',13,10,0
