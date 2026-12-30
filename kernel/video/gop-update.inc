; A GOP mode is fixed after ExitBootServices. Seed the snapshot and save
; the fitted geometry and sampling map from the first full render. Keep a
; private map because the VirtIO renderer can reuse its own scratch map.
video_gop_seed:
        video_enter
        mov     r12d, [video_gop_width]
        mov     r13d, [video_gop_height]
        movzx   ecx, byte [video_gop_viewport]
        call    video_scale_viewport
        mov     [video_gop_fit_width], r14d
        mov     [video_gop_fit_height], r15d
        mov     ecx,[video_gop_pitch]
        imul    rdx,rcx
        add     rax,rdx
        mov     rdx, [video_gop_va]
        lea     rax, [rdx+rax*4]
        mov     [video_gop_origin], rax

        cld
        lea     rsi, [video_scanout_columns]
        lea     rdi, [video_gop_columns]
        mov     ecx, r14d
        rep     movsd
        mov     rsi, [video_canvas_ptr]
        mov     rdi, [video_shadow_ptr]
        mov     ecx, [video_canvas_stride]
        imul    ecx, [video_logical_height]
        shr     ecx, 3
        rep     movsq
        mov     byte [video_gop_seeded], 1
        video_leave
        ret

; Compare the BGRX canvas to the last frame in normal RAM, not in MMIO.
; Emit only the changed portions of each row; the fixed black margins and
; pitch padding never need another store. The ceil projection is the
; inverse of the full renderer's floor sampling, including downscaling.
VIDEO_SCAN_NATIVE = 0
VIDEO_SCAN_SCALED = 1
VIDEO_SCAN_PUBLISH = 2
VIDEO_SCAN_TILES = 3
VIDEO_SCAN_UPLOAD = 4

video_gop_update:
        video_enter
        cld
        cmp     dword [video_gop_format], VIDEO_FMT_BGRX
        jne     .scaled
        mov     eax,[video_logical_width]
        test    eax,7
        jnz     .scaled
        cmp     eax,[video_gop_fit_width]
        jne     .scaled
        cmp     eax,[video_gop_pitch]
        jne     .scaled
        shl     eax,2
        cmp     eax,[video_canvas_stride]
        jne     .scaled
        mov     eax,[video_logical_height]
        cmp     eax,[video_gop_fit_height]
        jne     .scaled
        cmp     byte [app_tasks_ready],0    ; OSFXSR and CR0.TS are set up
        je      .scaled
        test    byte [video_gop_origin],15
        jz      video_gop_native
.scaled:
        mov     byte [video_scan_task],VIDEO_SCAN_SCALED
        call    video_submit_ranges
        video_leave
        ret

; The inverse of floor sampling maps each logical row to a disjoint
; physical interval. A worker owns both that interval and its shadow.
; R15 = AP state page or zero for the BSP. R14D accumulates input bytes.
video_scan_range:
        cmp     byte [video_scan_task],VIDEO_SCAN_NATIVE
        je      video_native_range
        cmp     byte [video_scan_task],VIDEO_SCAN_PUBLISH
        je      bcs_publish_range
        cmp     byte [video_scan_task],VIDEO_SCAN_TILES
        je      app_tile_range
        cmp     byte [video_scan_task],VIDEO_SCAN_UPLOAD
        je      app_upload_range
        video_enter
        cld
        lea     rax,[video_gop_row]
        test    r15,r15
        jz      .scratch
        mov     edx,[r15+APP_SMP_VIDEO_ROW]
        add     rax,rdx
.scratch:
        mov     [rsp+24],rax
        mov     [rsp+16],r14d
        mov     [rsp+8],r13d
        mov     ebx,r12d
        mov     r12, [video_canvas_ptr]
        mov     r13, [video_shadow_ptr]
        mov     r14d, [video_gop_fit_width]
        mov     r15d, [video_gop_fit_height]
        mov     rbp, [video_gop_origin]
        mov     eax,[video_canvas_stride]
        imul    eax,ebx
        add     r12,rax
        add     r13,rax
.row:
        mov     dword [rsp+12],VIDEO_ROW_BYTES
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        jne     .whole
        mov     dword [rsp+12],0
.span:
        mov     rsi,r12
        mov     rdi,r13
        mov     r9d,[video_fb_state+VIDEO_FB_STATE.pitch]
        mov     eax,ebx
        shl     eax,VIDEO_ROW_SHIFT
        add     eax,[rsp+12]
        add     dword [rsp+12],8
        mov     r8d,[video_damage_rows+rax]
        mov     eax,[video_damage_rows+rax+4]
        cmp     r8d,eax
        jae     .advance
        add     rsi,r8
        add     rdi,r8
        shr     r8d,2
        shr     eax,2
        cmp     r9d,eax
        cmova   r9d,eax
        jmp     .compare
.whole:
        mov     rsi,r12
        mov     rdi,r13
        mov     r9d,[video_fb_state+VIDEO_FB_STATE.pitch]
        xor     r8d,r8d
.compare:
        mov     ecx,r9d
        sub     ecx,r8d
        lea     eax,[rcx*4]
        add     [rsp+16],eax
        shr     ecx,1
        repe    cmpsq
        je      .next
        ; Keep both pixels of each differing qword; find the last one.
        neg     ecx
        lea     r8d, [r9+rcx*2-2]
.suffix:
        mov     rax, [r12+r9*4-8]
        cmp     rax, [r13+r9*4-8]
        jne     .snapshot
        sub     r9d, 2
        jmp     .suffix
.snapshot:
        lea     rsi, [r12+r8*4]
        lea     rdi, [r13+r8*4]
        mov     ecx, r9d
        sub     ecx, r8d
        shr     ecx, 1
        rep     movsq

        ; Clip before projection, including the last odd-width pixel.
        mov     ecx, [video_logical_width]
        cmp     r8d, ecx
        jae     .next
        cmp     r9d, ecx
        cmova   r9d, ecx
        imul    r8d, r14d
        lea     eax, [r8+rcx-1]
        xor     edx, edx
        div     ecx
        mov     r8d, eax
        imul    r9d, r14d
        lea     eax, [r9+rcx-1]
        xor     edx, edx
        div     ecx
        mov     r9d, eax
        sub     r9d, r8d
        jz      .next
        mov     [rsp], r9d             ; physical pixels in the span

        mov     eax, ebx
        imul    eax, r15d
        mov     ecx, [video_logical_height]
        lea     eax, [rax+rcx-1]
        xor     edx, edx
        div     ecx
        mov     r11d, eax              ; physical first row
        lea     eax, [rbx+1]
        imul    eax, r15d
        mov     ecx, [video_logical_height]
        lea     eax, [rax+rcx-1]
        xor     edx, edx
        div     ecx
        sub     eax, r11d
        jz      .next
        mov     [rsp+4], eax           ; number of repeated physical rows

        mov     r10d, [video_gop_pitch]
        shl     r10d, 2
        imul    r11, r10
        lea     r11, [rbp+r11]
        lea     r11, [r11+r8*4]
        lea     rsi, [video_gop_columns+r8*4]
        mov     rdi, [rsp+24]
        xor     ecx, ecx
        cmp     dword [video_gop_format], VIDEO_FMT_RGBX
        je      .rgb
.bgr:
        mov     eax, [rsi+rcx*4]
        mov     eax, [r12+rax*4]
        mov     [rdi+rcx*4], eax
        inc     ecx
        cmp     ecx, r9d
        jb      .bgr
        jmp     .copy
.rgb:
        mov     eax, [rsi+rcx*4]
        mov     eax, [r12+rax*4]
        bswap   eax
        ror     eax, 8
        mov     [rdi+rcx*4], eax
        inc     ecx
        cmp     ecx, r9d
        jb      .rgb
.copy:
        mov     rsi, [rsp+24]
        mov     rdi, r11
        mov     ecx, [rsp]
        rep     movsd
        add     r11, r10
        dec     dword [rsp+4]
        jnz     .copy
.next:
        cmp     dword [rsp+12],VIDEO_ROW_BYTES
        jb      .span
.advance:
        mov     eax, [video_canvas_stride]
        add     r12, rax
        add     r13, rax
        inc     ebx
        cmp     ebx, [rsp+8]
        jb      .row
        mov     eax,[rsp+16]
        video_leave
        mov     r14d,eax
        ret

; Native aligned BGRX scanout. Compare in cached RAM and write only
; changed pixel pairs, even between distant edges of a moving window.
; No framebuffer reads, per-pixel resampling or MMIO stores to the gap.
; The generic path handles padding, odd widths, scaling and RGBX.
video_stream_frame:
        video_enter
video_gop_native:
        ; Preserve the interrupted SSE state. No MXCSR changes or FP math.
        sub     rsp,32
        movdqu  [rsp+32],xmm0
        movdqu  [rsp+48],xmm1
        mov     byte [video_scan_task],VIDEO_SCAN_NATIVE
        call    video_submit_ranges
        movdqu  xmm0,[rsp+32]
        movdqu  xmm1,[rsp+48]
        add     rsp,32
.done:
        video_leave
        ret

video_submit_ranges:
        sub     rsp,40
        xor     r15d,r15d
        xor     r12d,r12d
        mov     r13d,[video_logical_height]
        mov     eax,[video_canvas_stride]
        imul    eax,r13d
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        jne     .dispatch
        mov     r12d,[video_damage_top]
        mov     r13d,[video_damage_end]
        mov     eax,[video_damage_bytes]
.dispatch:
        call    video_dispatch
        mov     ebx,eax
        xor     r14d,r14d
        test    ebx,ebx
        jnz     .shared
        call    video_scan_range
        jmp     .total
.shared:
        call    video_take_stripes
        call    video_join
.total:
        mov     [video_frame_bytes],r14
        add     rsp,40
        ret

; [R12D,R13D) rows, R14D is the private byte count across ranges.
; The canvas, damage table and mappings remain immutable until join.
video_native_range:
        mov     rsi,[video_canvas_ptr]
        mov     rdi,[video_shadow_ptr]
        mov     r8,[video_gop_origin]
        mov     r9d,[video_canvas_stride]
        mov     r10d,r13d
        sub     r10d,r12d
        mov     eax,r9d
        imul    eax,r12d
        add     rsi,rax
        add     rdi,rax
        add     r8,rax
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        je      .partial
        mov     eax,r9d
        imul    eax,r10d
        xor     ecx,ecx
        mov     r10d,1
        xor     r11d,r11d
        add     r14d,eax
        jmp     .operation
.partial:
        mov     r11d,r12d
        shl     r11d,VIDEO_ROW_SHIFT
        lea     r11,[video_damage_rows+r11]
.band:
        mov     ecx,[r11]
        mov     eax,[r11+4]
        cmp     ecx,eax
        jae     .end_row
        mov     edx,eax
        sub     edx,ecx
        add     r14d,edx
.operation:
        cmp     byte [cfl_flip_copy],0
        je      .next
        ; Both surfaces may be two frames apart. Stream the exact union
        ; of changed spans without comparing against a newer shadow.
.stream:
        movdqu  xmm0,[rsi+rcx]
        movdqu  xmm1,[rsi+rcx+16]
        movntdq [r8+rcx],xmm0
        movntdq [r8+rcx+16],xmm1
        add     ecx, 32
        cmp     ecx,eax
        jb      .stream
        jmp     .span_done
.next:
        ; Compare four pixels at once. A mixed group still writes only
        ; the changed 64-bit pairs. Adjacent dirty pairs share one store.
        repeat 2, n:0
                movdqu  xmm0,[rsi+rcx+(%-1)*16]
                movdqu  xmm1,[rdi+rcx+(%-1)*16]
                pcmpeqd xmm1,xmm0
                movmskps edx,xmm1
                cmp     edx,15
                je      .skip#n
                cmp     edx,12
                jae     .lo#n
                and     edx,3
                cmp     edx,3
                je      .hi#n
                movdqu  [rdi+rcx+(%-1)*16],xmm0
                movdqa  [r8+rcx+(%-1)*16],xmm0
                jmp     .skip#n
            .lo#n:
                movq    [rdi+rcx+(%-1)*16],xmm0
                movq    [r8+rcx+(%-1)*16],xmm0
                jmp     .skip#n
            .hi#n:
                movhps  [rdi+rcx+(%-1)*16+8],xmm0
                movhps  [r8+rcx+(%-1)*16+8],xmm0
            .skip#n:
        end repeat
        add     ecx,32
        cmp     ecx,eax
        jb      .next
.span_done:
        test    r11,r11
        jz      .restore
        add     r11,8
        test    r11b,VIDEO_ROW_BYTES-1
        jnz     .band
        jmp     .advance
.end_row:
        and     r11,-VIDEO_ROW_BYTES
        add     r11,VIDEO_ROW_BYTES
.advance:
        dec     r10d
        jz      .restore
        add     rsi,r9
        add     rdi,r9
        add     r8,r9
        jmp     .band
.restore:
        ret
