; Run before reseeding the physical GOP on the F6 return to 1024x768.
; Use two non-overlapping regions of the test VGA's 4K surface. Compare
; real worker stores (including untouched padding) to a fresh full render.
fixture_scaled:
        cmp     dword [video_logical_width],1024
        jne     .skip
        cmp     dword [video_logical_height],768
        jne     .skip
        cmp     dword [video_gop_width],3840
        jne     .skip
        cmp     byte [app_smp_enabled],1
        jne     .skip
        video_enter
        push    qword [video_gop_width]
        push    qword [video_gop_pitch]
        movzx   eax,byte [video_gpu_dirty]
        push    rax
        movzx   eax,byte [video_gop_present_kind]
        push    rax
        sub     rsp,48
        mov     al,[video_gop_viewport]
        mov     [rsp+32],al
        mov     byte [video_gop_viewport],GOP_VIEW_FILL
        mov     dword [video_frame_helpers],0
        lea     rbx,[.modes]
.mode:
        mov     eax,[rbx+16]
        mov     [video_logical_width],eax
        mov     rax,[rbx]
        mov     [video_gop_width],rax
        mov     rax,[rbx+8]
        mov     [video_gop_pitch],rax
        mov     r12,[video_gop_va]
        lea     r13,[r12+16*1024*1024]
        mov     r14d,[video_gop_pitch]
        imul    r14d,[video_gop_height]
        mov     ecx,r14d
        mov     rdi,r12
        mov     eax,0xdebada55
        cld
        rep     stosd
        mov     ecx,r14d
        mov     rdi,r13
        rep     stosd
        mov     r8,r12
        call    .reference
        call    video_gop_seed
        mov     byte [video_gpu_dirty],0
        mov     r15d,4
.again:
        cmp     r15d,2
        ja      .dense
        ; Both changes are in one full-width candidate interval. Also
        ; change the last padding pixel when the logical width is odd.
        mov     rdi,[video_canvas_ptr]
        mov     ecx,768
.edges:
        xor     dword [rdi],0x5b3701a3
        xor     qword [rdi+1022*4],-1
        add     rdi,1024*4
        loop    .edges
        mov     dword [fixture_scaled_pixels],0
        jmp     .full
.dense:
        xor     ebp,ebp
.stripe:
        mov     r10d,[.starts+rbp*4]
        mov     rdi,[video_canvas_ptr]
        lea     rdi,[rdi+r10*4]
        mov     edx,768
.y:
        mov     ecx,160
.x:
        mov     eax,edx
        imul    eax,0x1001
        add     eax,ecx
        xor     [rdi+rcx*4-4],eax
        loop    .x
        add     rdi,1024*4
        dec     edx
        jnz     .y
        xor     r11d,r11d
        mov     r8d,160
        mov     r9d,768
        call    video_damage_rect
        inc     ebp
        cmp     ebp,3
        jb      .stripe
        mov     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        cmp     r15d,4
        je      .update
.full:
        mov     byte [video_gop_present_kind],1
.update:
        call    video_gop_update
        sfence
        mov     eax,160*3*768*4
        cmp     r15d,4
        je      .count
        mov     eax,1024*768*4
.count:
        cmp     rax,[video_frame_bytes]
        jne     .bad
        cmp     r15d,2
        ja      .parity
        ; Use the forward floor sampling formula as an independent
        ; oracle for which output columns lie in either changed pair.
        mov     ecx,[video_gop_width]
        cmp     ecx,[video_gop_fit_width]
        jne     .bad
        mov     esi,[video_gop_height]
        cmp     esi,[video_gop_fit_height]
        jne     .bad
        xor     ebp,ebp
        xor     edi,edi
.column:
        mov     eax,edi
        imul    eax,[video_logical_width]
        xor     edx,edx
        div     ecx
        cmp     eax,2
        jb      .hit
        cmp     eax,1022
        jb      .skip_column
.hit:
        inc     ebp
.skip_column:
        inc     edi
        cmp     edi,ecx
        jb      .column
        imul    ebp,esi
        cmp     [fixture_scaled_pixels],ebp
        jne     .bad
        mov     dword [fixture_scaled_pixels],0
        call    video_gop_update
        cmp     dword [fixture_scaled_pixels],0
        jne     .bad
.parity:
        mov     r8,r13
        call    .reference
        mfence
        mov     ecx,r14d
        mov     rsi,r12
        mov     rdi,r13
        repe    cmpsd
        jne     .bad
        mov     rsi,[video_canvas_ptr]
        mov     rdi,[video_shadow_ptr]
        mov     ecx,1024*768/2
        repe    cmpsq
        jne     .bad
        dec     r15d
        jnz     .again
        add     rbx,20
        lea     rax,[.starts]
        cmp     rbx,rax
        jb      .mode
        cmp     dword [video_frame_helpers],0
        je      .bad
        lea     rsi,[.ok]
        jmp     .report
.bad:
        lea     rsi,[.fail]
.report:
        call    com1_puts
        mov     dword [video_frame_helpers],0
        mov     qword [video_frame_bytes],0
        mov     dword [video_logical_width],1024
        mov     al,[rsp+32]
        mov     [video_gop_viewport],al
        add     rsp,48
        pop     rax
        mov     [video_gop_present_kind],al
        pop     rax
        mov     [video_gpu_dirty],al
        pop     qword [video_gop_pitch]
        pop     qword [video_gop_width]
        video_leave
.skip:
        ret
.reference:
        sub     rsp,56
        mov     ecx,[video_gop_width]
        mov     edx,[video_gop_height]
        mov     r9d,[video_gop_pitch]
        mov     eax,[video_gop_format]
        mov     [rsp+32],eax
        movzx   eax,byte [video_gop_viewport]
        mov     [rsp+40],eax
        call    video_render_scanout
        add     rsp,56
        ret
.modes:
        ; Surface width, height, pitch, format, logical width.
        dd 1501,1003,1536,VIDEO_FMT_BGRX,1024
        dd 607,357,624,VIDEO_FMT_RGBX,1024
        dd 1023,768,1041,VIDEO_FMT_BGRX,1023
        dd 2048,1536,2064,VIDEO_FMT_BGRX,1024
.starts dd 864,0,416
.ok db 'SCALED-STRIPES-OK',13,10,0
.fail db 'SCALED-STRIPES-FAIL',13,10,0
