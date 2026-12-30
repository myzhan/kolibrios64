; Diff an opaque client against the already composed canvas. This is
; upstream of the two-frame flip history and of the GOP shadow. An equal
; tile needs no canvas store or new damage, even if the window moved.
; Compare complete dwords, including X. Never read beyond a clipped span.
APP_TILE_W = 16
APP_TILE_H = 8

; RBP client, R10D:R11D origin, R8D:R9D visible size. Enter only for
; packed, unscaled surfaces. Offscreen columns retain the backing stride.
app_client_surface:
        test    r8d,r8d
        jz      .out
        test    r9d,r9d
        jz      .out
        app_enter
        cld
        mov     r14d,r11d
        mov     rsi,[rbp+window_pixels]
        mov     eax,r10d
        shl     eax,2
        sub     rsi,rax
        add     r8d,r10d
        call    app_client_span
        app_leave
.out:
        ret

; Same entry as the packed loop in app_client_span. Compare 64 bytes
; per tile row with AVX2 or SSE2. Stop on the first differing row. Batch adjacent
; changed tiles as one copy and one damage request per horizontal run.
assert VIDEO_STRIPE_ROWS mod APP_TILE_H = 0
assert DISPLAY_MAX_WIDTH <= VIDEO_SCANOUT_COLUMNS

; Scale into one private row per worker. A zero source pitch repeats
; that row until the next source sample or stripe boundary.
app_scaled_tiles:
        app_enter
        sub     r8d,r10d
        mov     eax,[video_canvas_stride]
        imul    eax,r14d
        add     rax,[video_canvas_ptr]
        lea     rdi,[rax+r10*4]
        xor     eax,eax
        jmp     app_client_tiles.submit

app_client_tiles:
        app_enter
        mov     [video_tile_source],rsi
        mov     eax,[rbp+window_width]
        shl     eax,2
.submit:
        mov     [video_tile_target],rdi
        mov     [video_tile_pitch],eax
        mov     [video_tile_left],r10d
        mov     [video_tile_top],r14d
        mov     [video_tile_width],r8d
        mov     r13d,r9d
        mov     r11d,r14d
        add     r9d,r14d
        call    video_damage_reserve
        mov     byte [video_scan_task],VIDEO_SCAN_TILES
        xor     r12d,r12d
        xor     r15d,r15d
        mov     eax,[video_tile_width]
        imul    eax,r13d
        shl     eax,2
        ; A previously learned translation can turn a multi-megabyte
        ; client into a few edge strips. Budget lanes for uncached work.
        ; Account once on the BSP, including cold and invalidated paints.
        ; Never count a stationary write or another layer under the grab.
        cmp     byte [app_motion_active],0
        je      .dispatch
        inc     qword [video_drag_paints]
        add     [video_drag_candidates],rax
        mov     edx,[app_motion_omitted]
        test    edx,edx
        jz      .dispatch
        inc     qword [video_drag_reused]
        add     [video_drag_skipped],rdx
        sub     eax,edx
.dispatch:
        call    video_dispatch
        mov     ebx,eax
        xor     r14d,r14d
        test    ebx,ebx
        jnz     .parallel
        ; A single range avoids locked queue operations on small jobs.
        call    app_tile_range
        mov     eax,[video_tile_gain]
        mov     edx,[app_motion_gain]
        jmp     .finish
.parallel:
        mov     [rsp+32],r13d
        call    video_take_stripes
        call    video_join
        ; Each stripe returns only the newly covered bytes. No worker
        ; contends for the global damage total or touches another layer.
        mov     ecx,[rsp+32]
        add     ecx,VIDEO_STRIPE_ROWS-1
        shr     ecx,VIDEO_STRIPE_SHIFT
        xor     eax,eax
        xor     edx,edx
.sum:
        add     eax,[video_tile_gain+rcx*4-4]
        add     edx,[app_motion_gain+rcx*4-4]
        dec     ecx
        jnz     .sum
.finish:
        cmp     qword [app_motion_record],0
        je      @f
        ; New or repaired equalities add to the existing skip credit.
        add     edx,[app_motion_omitted]
        mov     ecx,[app_motion_slot]
        mov     [app_motion_credit+rcx*4],edx
@@:
        add     [video_damage_bytes],eax
        call    video_damage_trim
        app_leave
        ret

; R12D:R13D = half-open local row bounds. Count assigned pixels
; in R14D so even helpers that only checked a reuse mask are counted.
app_tile_range:
        mov     eax,r13d
        sub     eax,r12d
        imul    eax,[video_tile_width]
        lea     r14d,[r14+rax*4]
        app_enter
        sub     rsp,304
        ; Snapshot the same common CPU capability used for scanout.
        ; Preserve the upper halves even when the caller owns live YMMs.
        mov     al,[video_avx2]
        mov     [rsp+168],al
        test    al,al
        jz      .save_sse
        repeat 5,n:0
                vmovdqu [rsp+176+n*32],ymm#n
        end repeat
        jmp     .saved
.save_sse:
        movdqu  [rsp+128],xmm3
        movdqu  [rsp+144],xmm4
        movdqu  [rsp+48],xmm0
        movdqu  [rsp+64],xmm1
        movdqu  [rsp+80],xmm2
.saved:
        mov     dword [rsp+40],0
        mov     dword [rsp+112],0
        mov     eax,r12d
        shr     eax,VIDEO_STRIPE_SHIFT
        mov     [rsp+44],eax
        mov     ebp,[video_tile_pitch]
        test    ebp,ebp
        jnz     .packed
        lea     rsi,[video_gop_row]
        test    r15,r15
        jz      .target
        mov     eax,[r15+APP_SMP_VIDEO_ROW]
        add     rsi,rax
        jmp     .target
.packed:
        mov     eax,r12d
        imul    eax,ebp
        add     rax,[video_tile_source]
        mov     rsi,rax
.target:
        mov     eax,r12d
        imul    eax,[video_canvas_stride]
        add     rax,[video_tile_target]
        mov     rdi,rax
        mov     r15d,r13d
        sub     r15d,r12d
        mov     r14d,r12d
        add     r14d,[video_tile_top]
        mov     r12d,[video_tile_width]
        mov     r13d,[video_tile_left]
        cld
.band:
        mov     eax,APP_TILE_H
        cmp     eax,r15d
        cmova   eax,r15d
        test    ebp,ebp
        jnz     .source
        call    app_scale_row
.source:
        mov     [rsp+32],eax
        mov     dword [rsp+36],-1
        xor     ebx,ebx
        mov     r10,[app_motion_capture]
        mov     r8,[app_motion_lookup]
        mov     r9,[app_motion_record]
        mov     rcx,r8
        or      rcx,r9
        jz      .plain
        mov     eax,r14d
        sub     eax,[video_tile_top]
        mov     ecx,eax
        shr     ecx,3
        test    r10,r10
        jz      .offset
        cmp     dword [rsp+32],APP_TILE_H
        jne     .partial
        mov     edx,ecx
        imul    edx,[app_motion_stride]
        add     r10,rdx
        jmp     .offset
.partial:
        xor     r10d,r10d
.offset:
        imul    ecx,[app_motion_pitch]
        test    r8,r8
        jz      .record
        add     r8,rcx
        ; A new displacement may have a partial proof and still learn.
        test    r9,r9
        jz      .plain
.record:
        cmp     eax,[app_motion_top]
        jb      .outside
        cmp     eax,[app_motion_bottom]
        ja      .outside
        add     r9,rcx
        jmp     .plain
.outside:
        xor     r9d,r9d
.plain:
        mov     [rsp+120],r10
        mov     [rsp+96],r8
        mov     [rsp+104],r9
        ; A recording row is wholly within both clients vertically.
        ; The optional sample reads only packed, immutable backing data.
        xor     eax,eax
        test    r9,r9
        jz      .probe_ready
        test    ebp,ebp
        jz      .probe_ready
        cmp     qword [app_motion_probe],0
        je      .probe_ready
        mov     eax,r14d
        sub     eax,[video_tile_top]
        shr     eax,3
        imul    eax,[app_motion_stride]
        add     rax,[app_motion_colors]
.probe_ready:
        mov     [rsp+160],rax
.tile:
        mov     r8,[rsp+96]
        test    r8,r8
        jz      .compare
        ; Skip a run of known tiles in one operation. The last dword's
        ; tail bits are zero, so clipped columns still reach .compare.
        mov     ecx,ebx
        shr     ecx,4
        mov     eax,ecx
        shr     eax,5
        mov     edx,[r8+rax*4]
        shr     edx,cl
        test    dl,1
        jz      .copy_mask
        not     edx
        mov     eax,32
        bsf     ecx,edx
        cmovnz  eax,ecx
        shl     eax,4
        lea     eax,[rbx+rax-APP_TILE_W]
        mov     [rsp+116],eax
        ; Flush a changed run up to the first retained tile only.
        cmp     dword [rsp+36],-1
        je      .skip
        call    .run
        mov     dword [rsp+36],-1
.skip:
        mov     ebx,[rsp+116]
        jmp     .next
.copy_mask:
        ; A prior paint at the same displacement proved that these
        ; tiles differ. Read the source once when flushing the run,
        ; without loading the old canvas. Keep them in the SMP budget.
        mov     edx,[app_motion_plane]
        add     r8,rdx
        mov     edx,[r8+rax*4]
        shr     edx,cl
        test    dl,1
        jz      .compare
        not     edx
        mov     eax,32
        bsf     ecx,edx
        cmovnz  eax,ecx
        cmp     dword [rsp+36],-1
        jne     .extend_copy
        mov     [rsp+36],ebx
.extend_copy:
        shl     eax,4
        lea     ebx,[rbx+rax-APP_TILE_W]
        jmp     .next
.compare:
        mov     rax,[rsp+160]
        test    rax,rax
        jz      .canvas
        cmp     ebx,[app_motion_left]
        jb      .canvas
        cmp     ebx,[app_motion_right]
        ja      .canvas
        mov     ecx,ebx
        shr     ecx,4
        cmp     dword [rax+rcx*8+4],1   ; mixed, known and complete
        jne     .canvas
        mov     edx,[rax+rcx*8]
        mov     rax,[app_motion_probe]
        add     rax,rsi
        cmp     edx,[rax+rbx*4]         ; C(x,y) vs C(x+dx,y+dy)
        je      .canvas                 ; one match proves nothing
        jmp     .changed
.canvas:
        lea     r8,[rsi+rbx*4]
        lea     r9,[rdi+rbx*4]
        mov     edx,[rsp+32]
        lea     eax,[rbx+APP_TILE_W]
        cmp     eax,r12d
        ja      .short
        mov     rcx,[rsp+120]
        test    rcx,rcx
        jz      .ordinary
        mov     eax,ebx
        shr     eax,4
        cmp     qword [rcx+rax*8],APP_MOTION_UNKNOWN
        je      .classify
.ordinary:
        cmp     byte [rsp+168],0
        jne     .wide_row
.row:
        movdqu  xmm0,[r8]
        movdqu  xmm1,[r9]
        pxor    xmm0,xmm1
        repeat 3
                movdqu  xmm1,[r8+%*16]
                movdqu  xmm2,[r9+%*16]
                pxor    xmm1,xmm2
                por     xmm0,xmm1
        end repeat
        pxor    xmm1,xmm1
        pcmpeqd xmm0,xmm1
        movmskps eax,xmm0
        cmp     eax,15
        jne     .changed
        add     r8,rbp
        mov     ecx,[video_canvas_stride]
        add     r9,rcx
        dec     edx
        jnz     .row
        jmp     .equal
; On first capture or after damage also track differences against
; the first source pixel, retaining all 32 bits. A nonuniform match
; still qualifies for exact delta reuse.
.classify:
        cmp     byte [rsp+168],0
        jne     .wide_classify
        movd    xmm3,[r8]
        pshufd  xmm3,xmm3,0
        pxor    xmm4,xmm4
.class_row:
        pxor    xmm0,xmm0
        repeat 4
                movdqu  xmm1,[r8+(%-1)*16]
                movdqu  xmm2,[r9+(%-1)*16]
                pxor    xmm2,xmm1
                por     xmm0,xmm2
                pxor    xmm1,xmm3
                por     xmm4,xmm1
        end repeat
        pxor    xmm1,xmm1
        pcmpeqd xmm0,xmm1
        movmskps eax,xmm0
        cmp     eax,15
        jne     .mismatch
        add     r8,rbp
        mov     ecx,[video_canvas_stride]
        add     r9,rcx
        dec     edx
        jnz     .class_row
        jmp     .describe
.mismatch:
        ; The copy decision is final. Stop reading the old canvas.
        ; For a still-flat source inspect only the remaining source
        ; rows until a second color appears. Keep EDX nonzero.
        pxor    xmm2,xmm2
        movdqa  xmm0,xmm4
        pcmpeqd xmm0,xmm2
        movmskps eax,xmm0
        cmp     eax,15
        jne     .mixed
        cmp     edx,1
        je      .flat
        dec     edx
        add     r8,rbp
        repeat 4
                movdqu  xmm1,[r8+(%-1)*16]
                pxor    xmm1,xmm3
                por     xmm4,xmm1
        end repeat
        jmp     .mismatch
.describe:
        pcmpeqd xmm4,xmm1
        movmskps eax,xmm4
        cmp     eax,15
        jne     .mixed
.flat:
        movd    eax,xmm3
        jmp     .store
.mixed:
        movd    eax,xmm3
        bts     rax,32
.store:
        mov     rcx,[rsp+120]
        mov     r8d,ebx
        shr     r8d,4
        mov     [rcx+r8*8],rax
        test    edx,edx
        jnz     .changed
        jmp     .equal
.short:
        mov     ecx,r12d
        sub     ecx,ebx
.tail:
        mov     eax,[r8+rcx*4-4]
        cmp     eax,[r9+rcx*4-4]
        jne     .changed
        dec     ecx
        jnz     .tail
        add     r8,rbp
        mov     ecx,[video_canvas_stride]
        add     r9,rcx
        dec     edx
        jnz     .short
.equal:
        mov     r8,[rsp+104]
        test    r8,r8
        jz      .retained
        cmp     ebx,[app_motion_left]
        jb      .retained
        cmp     ebx,[app_motion_right]
        ja      .retained
        mov     eax,ebx
        shr     eax,4
        bts     dword [r8],eax
        add     dword [rsp+112],APP_TILE_W*APP_TILE_H*4
.retained:
        cmp     dword [rsp+36],-1
        je      .next
        call    .run
        mov     dword [rsp+36],-1
        jmp     .next
.changed:
        mov     r8,[rsp+104]
        test    r8,r8
        jz      .queue
        cmp     ebx,[app_motion_left]
        jb      .queue
        cmp     ebx,[app_motion_right]
        ja      .queue
        mov     edx,[app_motion_plane]
        mov     eax,ebx
        shr     eax,4
        bts     dword [r8+rdx],eax
.queue:
        cmp     dword [rsp+36],-1
        jne     .next
        mov     [rsp+36],ebx
.next:
        add     ebx,APP_TILE_W
        cmp     ebx,r12d
        jb      .tile
        mov     ebx,r12d
        cmp     dword [rsp+36],-1
        je      .advance
        call    .run
.advance:
        mov     eax,[rsp+32]
        add     r14d,eax
        sub     r15d,eax
        jz      .done
        mov     edx,ebp
        imul    edx,eax
        add     rsi,rdx
        imul    eax,[video_canvas_stride]
        add     rdi,rax
        jmp     .band
.done:
        mov     eax,[rsp+40]
        mov     ecx,[rsp+44]
        mov     [video_tile_gain+rcx*4],eax
        mov     eax,[rsp+112]
        mov     [app_motion_gain+rcx*4],eax
        cmp     byte [rsp+168],0
        je      .restore_sse
        repeat 5,n:0
                vmovdqu ymm#n,[rsp+176+n*32]
        end repeat
        jmp     .restored
.restore_sse:
        movdqu  xmm0,[rsp+48]
        movdqu  xmm1,[rsp+64]
        movdqu  xmm2,[rsp+80]
        movdqu  xmm3,[rsp+128]
        movdqu  xmm4,[rsp+144]
.restored:
        add     rsp,304
        app_leave
        ret

include 'window-tiles-avx2.inc'

; Copy [run start, EBX) and merge it with the earlier damage in just
; these rows. RSP+48 is the parent stripe's private coverage counter.
.run:
        mov     r10d,[rsp+44]
        mov     r9d,[rsp+40]
        mov     r8d,ebx
        sub     r8d,r10d
        mov     edx,r9d
        push    rsi
        push    rdi
        lea     rsi,[rsi+r10*4]
        lea     rdi,[rdi+r10*4]
        lea     ecx,[r8*4]
        mov     eax,ebp
        sub     rax,rcx                 ; negative step for repeated rows
        mov     r11d,[video_canvas_stride]
        sub     r11d,ecx
.copy:
        mov     ecx,r8d
        rep     movsd
        add     rsi,rax
        add     rdi,r11
        dec     edx
        jnz     .copy
        pop     rdi
        pop     rsi
        add     r10d,r13d
        mov     r11d,r14d
        add     r8d,r10d
        add     r9d,r11d
        sub     rsp,40
        call    video_damage_insert
        add     rsp,40
        add     [rsp+48],eax
        ret
