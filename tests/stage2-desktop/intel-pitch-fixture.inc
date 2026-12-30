; Before publishing the first root, reuse the test's 3840-wide allocation
; as a padded 3824-pixel plane. No command is submitted or surface latched.
fixture_padded_tables:
        video_enter
        mov     r12,[cfl_pipe_base]
        mov     r13d,[r12+0x180]
        mov     r14,[video_gop_origin]
        mov     r15d,[cfl_back_bytes]
        mov     ebp,1
        mov     dword [video_gop_format],VIDEO_FMT_RGBX
        call    cfl_flip_plane
        jnc     .bad
        or      dword [r12+0x180],0x100000
        call    cfl_flip_plane
        jc      .bad
        mov     [r12+0x180],r13d
        mov     dword [video_gop_format],VIDEO_FMT_BGRX
        mov     dword [video_gop_width],3824
        mov     dword [video_logical_width],3824
        mov     dword [video_canvas_stride],3824*4
        inc     ebp
        call    cfl_flip_native
        jc      .bad
        call    bcs_tables
        jc      .bad
        ; Last source page is partial. The rest of the plane has no
        ; corresponding source PTEs even though the CPU owns more RAM.
        inc     ebp
        mov     rsi,BCS_VA+13*4096
        mov     ecx,(3824*2160*4+4095) shr 12
        test    byte [rsi+rcx*8-8],1
        jz      .bad
.extra:
        cmp     qword [rsi+rcx*8],0
        jne     .bad
        test    byte [rsi+BCS_PTS*4096+rcx*8],1
        jz      .bad
        inc     ecx
        cmp     ecx,3840*2160*4/4096
        jb      .extra
        inc     ebp
        call    bcs_commands
        jc      .bad
        mov     rsi,BCS_VA+5*4096
        cmp     dword [rsi+4],BCS_ROP+3840*4
        jne     .bad
        cmp     dword [rsi+28],3824*4
        jne     .bad
        cmp     dword [rsi+12],(2160 shl 16)+3824
        jne     .bad
        cmp     dword [bcs_work],3824*2160*4
        jne     .bad
        ; An independently padded miniature trial checks the two
        ; canaries, padding exclusion and last visible pixel rejection.
        inc     ebp
        mov     dword [video_gop_pitch],80
        mov     dword [video_logical_width],64
        mov     dword [video_logical_height],32
        mov     dword [video_canvas_stride],64*4
        mov     dword [cfl_back_bytes],80*32*4
        lea     rdi,[fixture_trial]
        mov     [video_gop_origin],rdi
        mov     rsi,VIDEO_CANVAS_VA
        mov     edx,32
        cld
.copy:
        mov     ecx,64
        rep     movsd
        mov     eax,0x55a724ff
        mov     ecx,16
        rep     stosd
        dec     edx
        jnz     .copy
        call    bcs_verify_pixels
        jne     .bad
        call    bcs_mark_trial
        call    bcs_verify_pixels
        je      .bad
        not     dword [fixture_trial]
        call    bcs_verify_pixels
        je      .bad
        not     dword [fixture_trial+(80*31+63)*4]
        call    bcs_verify_pixels
        jne     .bad
        cmp     dword [fixture_trial+80*32*4-4],0x55a724ff
        jne     .bad
        lea     rsi,[.ok]
        call    com1_puts
        jmp     .restore
.bad:
        lea     rsi,[.failure]
        call    com1_puts
        mov     eax,ebp
        call    com1_puthex
.restore:
        mov     [r12+0x180],r13d
        mov     [video_gop_origin],r14
        mov     [cfl_back_bytes],r15d
        mov     dword [video_gop_format],VIDEO_FMT_BGRX
        mov     dword [video_gop_pitch],3840
        mov     dword [video_gop_width],3840
        mov     dword [video_logical_width],3840
        mov     dword [video_logical_height],2160
        mov     dword [video_canvas_stride],3840*4
        video_leave
        jmp     bcs_tables
.ok db 'BCS-PITCH-OK',13,10,0
.failure db 'BCS-FAIL-PITCH',13,10,0
