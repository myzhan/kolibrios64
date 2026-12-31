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
        ; Only the AVX2 panel guest runs this fixture. Force the
        ; original SSE2 implementation first, between joined scans.
        mov     al,[video_avx2]
        mov     [rsp+34],al
        mov     byte [video_avx2],0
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
        cmp     dword [video_gop_pitch],1040
        jne     @f
        call    .tint
@@:
        mov     r8,r12
        call    .reference
        call    video_gop_seed
        mov     byte [video_gpu_dirty],0
        cmp     dword [video_gop_pitch],1040
        je      .native
        mov     al,[video_shuffle_ready]
        mov     [rsp+33],al
        ; No plan is needed for unscaled BGRX or >2:1 reduction.
        mov     edx,[video_gop_width]
        cmp     edx,1023
        jne     .ratio
        cmp     dword [video_gop_format],VIDEO_FMT_BGRX
        je      .no_plan
.ratio:
        cmp     edx,511
        je      .no_plan
        cmp     al,1
        jne     .bad
        call    .check_loads
        jc      .bad
        jmp     .passes
.no_plan:
        test    al,al
        jnz     .bad
.passes:
        mov     r15d,4
        cmp     byte [rsp+33],0
        je      .again
        inc     r15d                     ; dense AVX2 pass for every shuffle plan
.again:
        mov     byte [video_avx2],0
        cmp     r15d,5
        je      .enable_wide
        cmp     r15d,2
        jne     .selected
.enable_wide:
        mov     byte [video_avx2],1
.selected:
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
        test    r15d,r15d
        jz      .next_stripe
        xor     r11d,r11d
        mov     r8d,160
        mov     r9d,768
        call    video_damage_rect
.next_stripe:
        inc     ebp
        cmp     ebp,3
        jb      .stripe
        test    r15d,r15d
        jz      .next_mode
        mov     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        cmp     r15d,4
        jae     .update
.full:
        mov     byte [video_gop_present_kind],1
.update:
        ; The same three dense rectangles run with and without the plan.
        mov     al,[rsp+33]
        cmp     r15d,3
        jne     @f
        xor     eax,eax
@@:
        mov     [video_shuffle_ready],al
        mov     dword [fixture_shuffle_pixels],0
        mov     dword [fixture_double_columns],0
        mov     dword [fixture_wide_columns],0
        mov     dword [fixture_reduce_columns],0
        mov     dword [fixture_direct_pixels],0
        vpcmpeqd ymm10,ymm10,ymm10
        vpslld  ymm10,ymm10,24
        vpcmpeqd ymm9,ymm9,ymm9
        pcmpeqd xmm0,xmm0
        pxor    xmm1,xmm1
        call    video_gop_update
        sfence
        vpmovmskb eax,ymm10
        cmp     eax,0x88888888
        jne     .bad
        vpmovmskb eax,ymm9
        cmp     eax,-1
        jne     .bad
        pmovmskb eax,xmm0
        cmp     eax,0xffff
        jne     .bad
        pmovmskb eax,xmm1
        test    eax,eax
        jnz     .bad
        cmp     r15d,5
        jne     .ordinary
        cmp     dword [video_gop_width],2048
        je      .double
        cmp     dword [fixture_shuffle_pixels],0
        jne     .bad
        cmp     dword [fixture_double_columns],0
        jne     .bad
        mov     eax,[video_logical_width]
        cmp     eax,[video_gop_width]
        jbe     .expand
        cmp     dword [fixture_wide_columns],0
        jne     .bad
        cmp     dword [fixture_reduce_columns],0
        je      .bad
        cmp     dword [fixture_direct_pixels],0
        je      .bad
        cmp     dword [video_gop_width],512
        jne     .count_bytes
        cmp     dword [fixture_reduce_columns],80*3*384
        jne     .bad
        cmp     dword [fixture_direct_pixels],80*3*384
        jne     .bad
        jmp     .count_bytes
.expand:
        cmp     dword [fixture_reduce_columns],0
        jne     .bad
        mov     eax,[fixture_wide_columns]
        test    eax,eax
        jz      .bad
        cmp     dword [video_gop_width],3840
        jne     .aspect
        cmp     eax,600*3*768
        jne     .bad
        jmp     .count_bytes
.aspect:
        cmp     dword [video_gop_width],2880
        jne     .count_bytes
        cmp     eax,448*3*768
        jne     .bad
        jmp     .count_bytes
.double:
        cmp     dword [fixture_direct_pixels],0
        jne     .bad
        cmp     dword [fixture_wide_columns],0
        jne     .bad
        cmp     dword [fixture_double_columns],160*3*2*768
        jne     .bad
        cmp     dword [fixture_shuffle_pixels],0
        jne     .bad
        jmp     .count_bytes
.ordinary:
        cmp     r15d,2
        je      @f
        cmp     dword [fixture_wide_columns],0
        jne     .bad
@@:
        cmp     dword [fixture_double_columns],0
        jne     .bad
        cmp     byte [video_shuffle_ready],0
        je      .scalar
        cmp     byte [video_scan_task],VIDEO_SCAN_SHUFFLE
        jne     .bad
        cmp     r15d,4
        jne     .count_bytes
        cmp     dword [fixture_shuffle_pixels],0
        je      .bad
        cmp     dword [video_gop_width],2048
        jne     .count_bytes
        cmp     dword [fixture_shuffle_pixels],160*3*2*768
        jne     .bad
        jmp     .count_bytes
.scalar:
        cmp     byte [video_scan_task],VIDEO_SCAN_SCALED
        jne     .bad
        cmp     dword [fixture_shuffle_pixels],0
        jne     .bad
.count_bytes:
        mov     eax,160*3*768*4
        cmp     r15d,4
        jae     .count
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
        mov     dword [fixture_scaled_vectors],0
        mov     byte [video_frame_avx2_used],0
        call    video_gop_update
        cmp     dword [fixture_scaled_pixels],0
        jne     .bad
        movzx   eax,byte [video_avx2]
        cmp     al,[video_frame_avx2_used]
        jne     .bad
        imul    eax,1024*768/8
        cmp     [fixture_scaled_vectors],eax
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
        ; Three dense XOR passes leave one pattern in the live VMODE
        ; canvas. Undo it before the next seed without submitting damage.
        cmp     byte [rsp+33],0
        jne     .dense
.next_mode:
        lea     rax,[.scaled_modes-20]
        cmp     rbx,rax
        jne     .advance_mode
        cmp     byte [video_avx2],0
        jne     .both
        cmp     byte [rsp+34],1
        jne     .bad
        mov     byte [video_avx2],1
        lea     rbx,[.modes]
        jmp     .mode
.both:
        lea     rsi,[.both_ok]
        call    com1_puts
.advance_mode:
        add     rbx,20
        lea     rax,[.starts]
        cmp     rbx,rax
        jb      .mode
        cmp     dword [video_frame_helpers],0
        je      .bad
        lea     rsi,[.ok]
        jmp     .report
.bad:
        mov     eax,[video_gop_width]
        call    com1_puthex
        mov     eax,r15d
        call    com1_puthex
        mov     eax,[fixture_shuffle_pixels]
        call    com1_puthex
        lea     rsi,[.fail]
.report:
        call    com1_puts
        mov     dword [video_frame_helpers],0
        mov     qword [video_frame_bytes],0
        mov     dword [video_logical_width],1024
        mov     al,[rsp+34]
        mov     [video_avx2],al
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
; Check all groups including the last (which can be missed by a
; sparsely damaged frame). A masked-out byte must not cause a load
; outside the visible row even if allocation padding would hide it.
.check_loads:
        mov     ecx,[video_gop_fit_width]
        and     ecx,not 3
        mov     edi,[video_logical_width]
        shl     edi,2
.group:
        sub     ecx,4
        mov     edx,[video_logical_width]
        cmp     edx,[video_gop_fit_width]
        jbe     .check_quad
        mov     edx,[video_reduce_base+rcx]
        add     edx,32
        cmp     edx,edi
        ja      .invalid
.check_quad:
        mov     edx,[video_shuffle_offset+rcx]
        shr     edx,1
        sbb     eax,eax
        and     eax,16
        lea     eax,[rdx+rax+16]
        cmp     edi,eax
        jb      .invalid
        test    ecx,ecx
        jnz     .group
        clc
        ret
.invalid:
        stc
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
; 512 rows of 64 groups. One full and one partial update cover all
; 65,536 possible 16-pixel difference masks. Poison unchanged pairs in
; the destination so an unnecessary store also fails the comparison.
; The third pass starts 32 bytes into each row and ends in a half block.
.native:
        ; The top and bottom margins are never touched by the mask loop.
        mov     r8,r13
        call    .reference
        xor     r15d,r15d
.pass:
        mov     byte [video_gpu_dirty],0
        mov     dword [video_frame_helpers],0
        lea     rsi,[r12+128*1040*4]
        lea     rdi,[r13+128*1040*4]
        mov     r8,[video_canvas_ptr]
        mov     r9,[video_shadow_ptr]
        add     r8,128*1024*4
        add     r9,128*1024*4
        xor     r10d,r10d
        mov     ebp,512
.y_mask:
        xor     ecx,ecx
.x_mask:
        mov     rax,[r8+rcx*4]
        mov     rdx,rax
        not     rdx
        mov     [rsi+rcx*4],rdx
        mov     [rdi+rcx*4],rdx
        cmp     r15d,2
        jne     .mask
        cmp     ecx,8
        jb      .pair_next
.mask:
        mov     r11d,r15d
        shl     r11d,15
        or      r11d,r10d
        ; Repeat the mask in the high word for odd 16-pixel groups.
        movzx   r11d,r11w
        imul    r11d,r11d,0x10001
        shr     r11d,cl
        test    r11b,3
        jz      .pair_next
        cmp     dword [video_gop_format],VIDEO_FMT_RGBX
        jne     .expected
        ; Independent scalar conversion for each pixel in the pair.
        mov     rdx,rax
        shr     rdx,32
        bswap   eax
        ror     eax,8
        bswap   edx
        ror     edx,8
        shl     rdx,32
        or      rax,rdx
.expected:
        mov     [rdi+rcx*4],rax
        test    r11b,1
        jz      .high
        xor     dword [r9+rcx*4],0x80000000
.high:
        test    r11b,2
        jz      .pair_next
        xor     dword [r9+rcx*4+4],1
.pair_next:
        add     ecx,2
        test    ecx,15
        jnz     .x_mask
        inc     r10d
        cmp     ecx,1024
        jb      .x_mask
        add     rsi,1040*4
        add     rdi,1040*4
        add     r8,1024*4
        add     r9,1024*4
        dec     ebp
        jnz     .y_mask
        mov     byte [video_gop_present_kind],1
        mov     ebp,1024*768*4
        test    r15d,r15d
        jz      .submit
        mov     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        lea     r10d,[r15*8-8]
        mov     r11d,128
        mov     r8d,1024
        sub     r8d,r10d
        mov     r9d,512
        imul    ebp,r8d,512*4
        call    video_damage_rect
.submit:
        mov     byte [video_frame_avx2_used],0
        call    video_gop_update
        mfence
        mov     al,[video_frame_avx2_used]
        cmp     al,[video_avx2]
        jne     .native_bad
        cmp     byte [video_scan_task],VIDEO_SCAN_NATIVE
        jne     .native_bad
        cmp     [video_frame_bytes],rbp
        jne     .native_bad
        cmp     [fixture_compare_bytes],rbp
        jne     .native_bad
        mov     ecx,r14d
        mov     rsi,r12
        mov     rdi,r13
        repe    cmpsd
        jne     .native_bad
        mov     rsi,[video_canvas_ptr]
        mov     rdi,[video_shadow_ptr]
        mov     ecx,1024*768/2
        repe    cmpsq
        jne     .native_bad
        inc     r15d
        cmp     r15d,3
        jb      .pass
        ; CPU flip stream must also convert without disturbing the
        ; canonical shadow. Compare to an independent full render.
        mov     r8,r13
        call    .reference
        video_enter
        mov     byte [video_gop_present_kind],1
        mov     byte [cfl_flip_copy],1
        call    video_submit_ranges
        mov     byte [cfl_flip_copy],0
        sfence
        video_leave
        mov     rsi,r12
        mov     rdi,r13
        mov     ecx,r14d
        repe    cmpsd
        jne     .native_bad
        mov     rsi,[video_canvas_ptr]
        mov     rdi,[video_shadow_ptr]
        mov     ecx,1024*768/2
        repe    cmpsq
        jne     .native_bad
        call    .tint
        lea     rsi,[.native_ok]
        cmp     dword [video_gop_format],VIDEO_FMT_RGBX
        jne     @f
        lea     rsi,[.rgb_ok]
@@:
        call    com1_puts
        jmp     .next_mode
.tint:
        ; Reversible, distinct colors and X bytes in opposite lanes.
        mov     rax,0x67d5039a8321f045
        mov     rdi,[video_canvas_ptr]
        mov     ecx,1024*768/2
.tint_pair:
        xor     [rdi],rax
        add     rdi,8
        dec     ecx
        jnz     .tint_pair
        ret
.native_bad:
        mov     eax,r15d
        call    com1_puthex
        mov     eax,ecx
        call    com1_puthex
        jmp     .bad
.rgb_ok db 'RGBX-MASKS-OK',13,10,0
.native_ok db 'NATIVE-MASKS-OK',13,10,0
.both_ok db 'SSE2-AVX2-MASKS-OK',13,10,0
.modes:
        dd 1024,768,1040,VIDEO_FMT_BGRX,1024
        dd 1024,768,1040,VIDEO_FMT_RGBX,1024
.scaled_modes:
        ; Surface width, height, pitch, format, logical width.
        ; Exercise both 4K column maps with padded rows in each 16 MiB buffer.
        dd 3840,960,3856,VIDEO_FMT_BGRX,1024
        dd 2880,960,2896,VIDEO_FMT_RGBX,1024
        dd 1501,1003,1536,VIDEO_FMT_BGRX,1024
        dd 607,357,624,VIDEO_FMT_RGBX,1024
        dd 1023,768,1041,VIDEO_FMT_BGRX,1023
        dd 2048,1536,2064,VIDEO_FMT_BGRX,1024
        dd 2048,1536,2064,VIDEO_FMT_RGBX,1024
        dd 997,743,1013,VIDEO_FMT_BGRX,1024
        dd 512,384,525,VIDEO_FMT_RGBX,1024
        dd 511,311,520,VIDEO_FMT_RGBX,1024
        dd 1023,768,1041,VIDEO_FMT_RGBX,1023
.starts dd 864,0,416
.ok db 'FRACTIONAL-AVX2-OK',13,10,'SCALED-AVX2-OK',13,10,'SCALED-STRIPES-OK',13,10,'SHUFFLE-ROWS-OK',13,10,0
.fail db 'SCALED-STRIPES-FAIL',13,10,0

; Use the first 4K seed before the regular renderer installs the requested
; viewport. The scratch shadow is disposable. Leave the live desktop intact.
fixture_reduce_4k:
        cmp     byte [fixture_scale_checked],1
        jne     .skip
        cmp     byte [.checked],0
        jne     .skip
        cmp     dword [video_logical_width],3840
        jne     .skip
        cmp     dword [video_logical_height],2160
        jne     .skip
        cmp     dword [video_gop_pitch],3840
        jne     .skip
        cmp     byte [video_avx2],1
        jne     .skip
        mov     byte [.checked],1
        video_enter
        sub     rsp,64
        mov     al,[video_gop_viewport]
        mov     [rsp+48],al
        mov     al,[video_gop_present_kind]
        mov     [rsp+49],al
        mov     al,[video_frame_avx2_used]
        mov     [rsp+50],al
        mov     eax,[video_frame_helpers]
        mov     [rsp+52],eax
        mov     rax,[video_frame_bytes]
        mov     [rsp+56],rax
        mov     byte [video_gop_viewport],GOP_VIEW_SAFE
        mov     byte [video_gop_present_kind],1
        mov     dword [video_frame_helpers],0
        mov     r12,[video_gop_va]
        mov     r13,[video_shadow_ptr]
        mov     r8,r13
        call    fixture_scaled.reference
        call    video_gop_seed
        cmp     dword [video_gop_fit_width],3456
        jne     .bad
        cmp     dword [video_gop_fit_height],1944
        jne     .bad
        call    fixture_scaled.check_loads
        jc      .bad
        ; Make every source pair dirty, but start from black margins.
        cld
        mov     rdi,r12
        mov     ecx,3840*2160/2
        xor     eax,eax
        rep     stosq
        mov     rdi,r13
        mov     ecx,3840*2160/2
.invert:
        not     qword [rdi]
        add     rdi,8
        dec     ecx
        jnz     .invert
        mov     dword [fixture_scaled_pixels],0
        mov     dword [fixture_direct_pixels],0
        mov     dword [fixture_reduce_columns],0
        call    video_gop_update
        mfence
        cmp     dword [fixture_direct_pixels],3456*1944
        jne     .bad
        cmp     dword [fixture_scaled_pixels],3456*1944
        jne     .bad
        cmp     dword [fixture_reduce_columns],3456*1944
        jne     .bad
        cmp     dword [video_frame_helpers],0
        je      .bad
        mov     rsi,[video_canvas_ptr]
        mov     rdi,r13
        mov     ecx,3840*2160/2
        repe    cmpsq
        jne     .bad
        mov     r8,r13
        call    fixture_scaled.reference
        mov     rdi,r12
        mov     rsi,r13
        mov     ecx,3840*2160/2
        repe    cmpsq
        jne     .bad
        lea     rsi,[.ok]
        jmp     .report
.bad:
        lea     rsi,[.fail]
.report:
        call    com1_puts
        mov     al,[rsp+48]
        mov     [video_gop_viewport],al
        mov     al,[rsp+49]
        mov     [video_gop_present_kind],al
        mov     al,[rsp+50]
        mov     [video_frame_avx2_used],al
        mov     eax,[rsp+52]
        mov     [video_frame_helpers],eax
        mov     rax,[rsp+56]
        mov     [video_frame_bytes],rax
        mov     byte [video_gop_seeded],0
        add     rsp,64
        video_leave
.skip:
        ret
.checked db 0
.ok db 'REDUCE-4K-OK',13,10,0
.fail db 'REDUCE-4K-FAIL',13,10,0
