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
        call    video_prepare_shuffle
        ; The viewport is fixed until the next seed. Share inverse maps
        ; across all spans and workers, including empty downscaled cells.
        mov     ecx,[video_logical_width]
        mov     r8d,r14d
        lea     rdi,[video_gop_edge_x]
        call    .edges
        mov     ecx,[video_logical_height]
        mov     r8d,r15d
        lea     rdi,[video_gop_edge_y]
        call    .edges
        mov     rsi, [video_canvas_ptr]
        mov     rdi, [video_shadow_ptr]
        mov     ecx, [video_canvas_stride]
        imul    ecx, [video_logical_height]
        shr     ecx, 3
        rep     movsq
        mov     byte [video_gop_seeded], 1
        video_leave
        ret

; edge[i] = ceil(i * physical / logical). The canvas and fitted
; viewport limits bound both the numerator and the final endpoint.
.edges:
        lea     r9d,[rcx-1]
        xor     r10d,r10d
.edge:
        mov     eax,r9d
        xor     edx,edx
        div     ecx
        mov     [rdi+r10*4],eax
        add     r9d,r8d
        inc     r10d
        cmp     r10d,ecx
        jbe     .edge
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
VIDEO_SCAN_SHUFFLE = 5

include 'gop-shuffle.inc'

video_gop_update:
        video_enter
        cld
        cmp     dword [video_gop_format], VIDEO_FMT_BGRX
        ja      .scaled
        mov     eax,[video_logical_width]
        test    eax,7
        jnz     .scaled
        cmp     eax,[video_gop_fit_width]
        jne     .scaled
        ; Physical rows can have padding or a horizontal viewport offset.
        ; The inner loop only needs a complete, aligned destination row.
        cmp     eax,[video_gop_pitch]
        ja      .scaled
        test    byte [video_gop_pitch],3
        jnz     .scaled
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
        cmp     byte [video_shuffle_ready],1
        jne     .scalar
        cmp     byte [app_tasks_ready],0
        je      .scalar
        mov     byte [video_scan_task],VIDEO_SCAN_SHUFFLE
        jmp     video_submit_simd
.scalar:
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
        ; This path also runs before OSXSAVE and without a shuffle plan.
        ; Keep the full YMM register private to the stripe, including APs.
        sub     rsp,80
        mov     dword [rsp+32],0         ; available, used, AVX2 sampling mode
        mov     qword [rsp+40],0         ; optional exact 2x shuffle mask
        cmp     byte [app_tasks_ready],0
        je      .narrow
        cmp     byte [video_avx2],0
        je      .narrow
        mov     byte [rsp+32],1
        vmovdqu [rsp+48],ymm9
        vmovdqu [rsp+80],ymm10
        mov     eax,[video_logical_width]
        cmp     eax,[video_gop_fit_width]
        seta    byte [rsp+34]
        inc     byte [rsp+34]            ; 1 = expand/equal, 2 = reduce
        add     eax,eax
        cmp     eax,[video_gop_fit_width]
        jne     .narrow
        lea     rax,[video_double_bgrx]
        lea     rdx,[video_double_rgbx]
        cmp     dword [video_gop_format],VIDEO_FMT_RGBX
        cmove   rax,rdx
        mov     [rsp+40],rax
.narrow:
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
        mov     r9d,[video_fb_state+VIDEO_FB_STATE.pitch]
        mov     eax,ebx
        shl     eax,VIDEO_ROW_SHIFT
        add     eax,[rsp+12]
        add     dword [rsp+12],8
        mov     r8d,[video_damage_rows+rax]
        mov     eax,[video_damage_rows+rax+4]
        cmp     r8d,eax
        jae     .advance
        shr     r8d,2
        shr     eax,2
        cmp     r9d,eax
        cmova   r9d,eax
        jmp     .compare
.whole:
        mov     r9d,[video_fb_state+VIDEO_FB_STATE.pitch]
        xor     r8d,r8d
.compare:
        mov     ecx,r9d
        sub     ecx,r8d
        lea     eax,[rcx*4]
        add     [rsp+16],eax
        mov     r14d,r9d                ; logical span end, including padding
.find:
        ; Skip four equal qwords at once. Stop at the first mismatched
        ; pair so the gaps, run extension and edge projection stay exact.
        cmp     ecx,8
        jb      .pairs
        cmp     byte [rsp+32],0
        je      .pairs
        mov     byte [rsp+33],1
.wide_find:
        vmovdqu ymm9,[r12+r8*4]
        vpcmpeqq ymm9,ymm9,[r13+r8*4]
        vmovmskpd edx,ymm9
        xor     edx,15
        jnz     .wide_found
        add     r8d,8
        sub     ecx,8
        jz      .next
        cmp     ecx,8
        jae     .wide_find
.pairs:
        lea     rsi,[r12+r8*4]
        lea     rdi,[r13+r8*4]
        shr     ecx,1
        repe    cmpsq
        je      .next
        neg     ecx
        lea     r9d,[r14+rcx*2]         ; past first different pair
        lea     r8d,[r9-2]
        jmp     .extend
.wide_found:
        bsf     edx,edx
        lea     r8d,[r8+rdx*2]
        lea     r9d,[r8+2]
        ; Grow a run by looking backward within the next cache line.
        ; Dense rows take one probe per 64 bytes. A full clean gap
        ; splits the run, and its already compared pairs are skipped.
.extend:
        lea     r15d,[r9+16]
        cmp     r15d,r14d
        cmova   r15d,r14d
        mov     edx,r15d
.probe:
        cmp     edx,r9d
        je      .snapshot
        mov     rax,[r12+rdx*4-8]
        cmp     rax,[r13+rdx*4-8]
        jne     .include
        sub     edx,2
        jmp     .probe
.include:
        mov     r9d,edx
        jmp     .extend
.snapshot:
        lea     rsi,[r12+r8*4]
        lea     rdi,[r13+r8*4]
        mov     ecx,r9d
        sub     ecx,r8d
        shr     ecx,1
        rep     movsq

        ; Keep the shadow current even for invisible padding and rows
        ; or columns omitted by nearest-neighbour reduction.
        mov     ecx,[video_logical_width]
        cmp     r8d,ecx
        jae     .resume
        cmp     r9d,ecx
        cmova   r9d,ecx
        mov     r8d,[video_gop_edge_x+r8*4]
        mov     r9d,[video_gop_edge_x+r9*4]
        sub     r9d,r8d
        jz      .resume
        mov     [rsp],r9d
        mov     r11d,[video_gop_edge_y+rbx*4]
        mov     eax,[video_gop_edge_y+rbx*4+4]
        sub     eax,r11d
        jz      .resume
        mov     [rsp+4],eax
        mov     r10d,[video_gop_pitch]
        shl     r10d,2
        imul    r11,r10
        add     r11,rbp
        lea     r11,[r11+r8*4]
        mov     rdi,[rsp+24]
        cmp     byte [video_scan_task],VIDEO_SCAN_SHUFFLE
        jne     .scalar
        ; A projected row with a single consumer needs no staging.
        ; Keep scratch for repeated rows: never read back from MMIO.
        cmp     eax,1
        cmove   rdi,r11
        mov     rsi,[rsp+40]
        test    rsi,rsi
        jz      .shuffle
        ; Each projected boundary is even at 2x. A load takes exactly
        ; four source pixels and fills eight columns of private scratch.
        cmp     r9d,8
        jb      .shuffle
        mov     byte [rsp+33],1
.wide_double:
        vpmovzxdq ymm9,dqword [r12+r8*2]
        vpshufb ymm9,ymm9,[rsi]
        vmovdqu [rdi],ymm9
        add     rdi,32
        add     r8d,8
        sub     r9d,8
        jz      .shuffled
        cmp     r9d,8
        jae     .wide_double
.shuffle:
        movzx   eax,byte [rsp+34]
        call    video_shuffle_row
        or      [rsp+33],r8b
.shuffled:
        cmp     dword [rsp+4],1
        je      .resume
        mov     r8,[rsp+24]
        jmp     .copy
.scalar:
        cmp     dword [video_gop_format],VIDEO_FMT_RGBX
        je      .convert
        cmp     ecx,[video_gop_fit_width]
        jne     .scale
        ; 1:1 BGRX also covers padded and horizontally inset surfaces.
        lea     r8,[r12+r8*4]
        jmp     .copy
.scale:
        add     ecx,ecx
        cmp     ecx,[video_gop_fit_width]
        jne     .gather
        ; At exactly 2x every projected edge is even. Load each source
        ; pixel once, duplicating it before reusing the row vertically.
        shr     r8d,1
        lea     rsi,[r12+r8*4]
        xor     ecx,ecx
.double:
        mov     eax,[rsi+rcx*2]
        mov     edx,eax
        shl     rax,32
        or      rax,rdx
        mov     [rdi+rcx*4],rax
        add     ecx,2
        cmp     ecx,r9d
        jb      .double
        jmp     .sampled
.gather:
        lea     rsi,[video_gop_columns+r8*4]
        xor     ecx,ecx
.bgr:
        mov     eax, [rsi+rcx*4]
        mov     eax, [r12+rax*4]
        mov     [rdi+rcx*4], eax
        inc     ecx
        cmp     ecx, r9d
        jb      .bgr
        jmp     .sampled
.convert:
        lea     rsi,[video_gop_columns+r8*4]
        xor     ecx,ecx
.rgb:
        mov     eax, [rsi+rcx*4]
        mov     eax, [r12+rax*4]
        bswap   eax
        ror     eax, 8
        mov     [rdi+rcx*4], eax
        inc     ecx
        cmp     ecx, r9d
        jb      .rgb
.sampled:
        mov     r8,rdi
.copy:
        mov     rsi,r8
        mov     rdi, r11
        mov     ecx, [rsp]
        rep     movsd
        add     r11, r10
        dec     dword [rsp+4]
        jnz     .copy
.resume:
        mov     r8d,r15d
        mov     ecx,r14d
        sub     ecx,r8d
        ja      .find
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
        cmp     byte [rsp+32],0
        je      .restore
        vmovdqu ymm9,[rsp+48]
        vmovdqu ymm10,[rsp+80]
        cmp     byte [rsp+33],0
        je      .restore
        mov     byte [video_frame_avx2_used],1
.restore:
        mov     eax,[rsp+16]
        add     rsp,80
        video_leave
        mov     r14d,eax
        ret

; Native aligned BGRX or RGBX scanout. Compare in cached RAM and write only
; changed pixel pairs, even between distant edges of a moving window.
; No framebuffer reads, per-pixel resampling or MMIO stores to the gap.
; The generic path handles unaligned surfaces, odd widths and scaling.
video_stream_frame:
        video_enter
video_gop_native:
        mov     byte [video_scan_task],VIDEO_SCAN_NATIVE
video_submit_simd:
        ; Preserve the interrupted SSE state. No MXCSR changes or FP math.
        sub     rsp,32
        movdqu  [rsp+32],xmm0
        movdqu  [rsp+48],xmm1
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
include 'gop-avx2.inc'

video_native_range:
        ; The caller already preserves XMM0/1 on both BSP and AP. Keep
        ; the additional vector registers private to this range.
        push    r12
        sub     rsp,224
        repeat 7, n:2
                movdqu  [rsp+(%-1)*16],xmm#n
        end repeat
        mov     al,[video_avx2]
        mov     [rsp+208],al
        mov     byte [rsp+209],0
        test    al,al
        jz      .format
        ; Preserve every lane, including when called from a syscall.
        ; VZEROUPPER would also clear unrelated caller registers.
        vmovdqu [rsp+112],ymm9
        vmovdqu [rsp+144],ymm10
        vmovdqu [rsp+176],ymm11
        vmovdqu ymm11,[video_avx2_shuffle]
.format:
        cmp     dword [video_gop_format],VIDEO_FMT_RGBX
        jne     video_native_loop0
        pcmpeqd xmm8,xmm8
        psrlw   xmm8,8                  ; 00ff00ff, red and blue only
        jmp     video_native_loop1

; SSE2 on every worker. Swap the two masked bytes in each dword while
; preserving both green and X. Never swizzle the cached BGRX shadow.
macro video_swap_rb pixel*
        movdqa  xmm4,pixel
        pand    xmm4,xmm8
        pxor    pixel,xmm4
        pshuflw xmm4,xmm4,0xb1
        pshufhw xmm4,xmm4,0xb1
        por     pixel,xmm4
end macro

; Specialize once per range. No format branch in the BGRX hot loop.
iterate rgb,0,1
video_native_loop#rgb:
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
        mov     eax,[video_gop_pitch]
        shl     eax,2
        mov     edx,eax
        imul    edx,r12d
        add     r8,rdx
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        je      .partial
        xor     r11d,r11d
        cmp     eax,r9d
        jne     .whole_row
        ; Identical strides allow all assigned rows to share one span.
        imul    eax,r10d
        mov     r10d,1
        jmp     .whole
.whole_row:
        mov     eax,r9d
.whole:
        xor     ecx,ecx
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
        cmp     byte [rsp+208],0
        je      .sse
        video_wide_span rgb
.sse:
        cmp     byte [cfl_flip_copy],0
        je      .blocks
        ; Both surfaces may be two frames apart. Stream the exact union
        ; of changed spans without comparing against a newer shadow.
.stream:
        movdqu  xmm0,[rsi+rcx]
        movdqu  xmm1,[rsi+rcx+16]
        if rgb
                video_swap_rb xmm0
                video_swap_rb xmm1
        end if
        movntdq [r8+rcx],xmm0
        movntdq [r8+rcx+16],xmm1
        add     ecx, 32
        cmp     ecx,eax
        jb      .stream
        jmp     .span_done
; The comparison mask has one equality bit per dword. Reduce to one
; bit per *unchanged pair* before deciding to write a complete block.
; Keep loaded pixels live until both the shadow and the GOP are updated.
.blocks:
        lea     edx,[rcx+64]
        cmp     edx,eax
        ja      .tail
        repeat 4, src:0, old:4
                movdqu  xmm#src,[rsi+rcx+(%-1)*16]
                movdqu  xmm#old,[rdi+rcx+(%-1)*16]
                pcmpeqd xmm#old,xmm#src
        end repeat
        packssdw xmm4,xmm5
        packssdw xmm6,xmm7
        packsswb xmm4,xmm6
        pmovmskb edx,xmm4
        cmp     edx,0ffffh
        je      .block_done
        mov     r12d,edx
        shr     r12d,1
        and     edx,r12d
        and     edx,05555h
        jnz     .mixed
        repeat 4, n:0
                movdqu  [rdi+rcx+(%-1)*16],xmm#n
        end repeat
        repeat 4, n:0
                if rgb
                        video_swap_rb xmm#n
                end if
                movdqa  [r8+rcx+(%-1)*16],xmm#n
        end repeat
.block_done:
        add     ecx,64
        cmp     ecx,eax
        jb      .blocks
        jmp     .span_done
.mixed:
        repeat 4, n:0
                test    edx,1 shl (n*4)
                jnz     .keep_low#n
                test    edx,4 shl (n*4)
                jnz     .write_low#n
                movdqu  [rdi+rcx+n*16],xmm#n
                if rgb
                        video_swap_rb xmm#n
                end if
                movdqa  [r8+rcx+n*16],xmm#n
                jmp     .pair_done#n
            .write_low#n:
                movq    [rdi+rcx+n*16],xmm#n
                if rgb
                        video_swap_rb xmm#n
                end if
                movq    [r8+rcx+n*16],xmm#n
                jmp     .pair_done#n
            .keep_low#n:
                test    edx,4 shl (n*4)
                jnz     .pair_done#n
                movhps  [rdi+rcx+n*16+8],xmm#n
                if rgb
                        video_swap_rb xmm#n
                end if
                movhps  [r8+rcx+n*16+8],xmm#n
            .pair_done#n:
        end repeat
        jmp     .block_done
.tail:
        ; At most one 32-byte group remains in the span.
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
                if rgb
                        video_swap_rb xmm0
                end if
                movdqa  [r8+rcx+(%-1)*16],xmm0
                jmp     .skip#n
            .lo#n:
                movq    [rdi+rcx+(%-1)*16],xmm0
                if rgb
                        video_swap_rb xmm0
                end if
                movq    [r8+rcx+(%-1)*16],xmm0
                jmp     .skip#n
            .hi#n:
                movhps  [rdi+rcx+(%-1)*16+8],xmm0
                if rgb
                        video_swap_rb xmm0
                end if
                movhps  [r8+rcx+(%-1)*16+8],xmm0
            .skip#n:
        end repeat
        add     ecx,32
.span_done:
        test    r11,r11
        jz      .advance
        add     r11,8
        test    r11b,VIDEO_ROW_BYTES-1
        jnz     .band
        jmp     .advance
.end_row:
        and     r11,-VIDEO_ROW_BYTES
        add     r11,VIDEO_ROW_BYTES
.advance:
        dec     r10d
        jz      video_native_restore
        add     rsi,r9
        add     rdi,r9
        mov     eax,[video_gop_pitch]
        lea     r8,[r8+rax*4]
        test    r11,r11
        jz      .whole_row
        jmp     .band
end iterate
purge video_swap_rb
purge video_wide_span
purge video_flip_edge
purge video_flip_vector
purge video_wide_lane
video_native_restore:
        ; One idempotent write per active stripe, never per vector.
        cmp     byte [rsp+209],0
        je      @f
        mov     byte [video_frame_avx2_used],1
@@:
        cmp     byte [rsp+208],0
        je      .legacy
        vmovdqu ymm9,[rsp+112]
        vmovdqu ymm10,[rsp+144]
        vmovdqu ymm11,[rsp+176]
.legacy:
        repeat 7, n:2
                movdqu  xmm#n,[rsp+(%-1)*16]
        end repeat
        add     rsp,224
        pop     r12
        ret
