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
; per tile row with SSE2. Stop on the first differing row. Batch adjacent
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
        call    video_dispatch
        mov     ebx,eax
        xor     r14d,r14d
        test    ebx,ebx
        jnz     .parallel
        ; A single range avoids locked queue operations on small jobs.
        call    app_tile_range
        mov     eax,[video_tile_gain]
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
.sum:
        add     eax,[video_tile_gain+rcx*4-4]
        dec     ecx
        jnz     .sum
.finish:
        add     [video_damage_bytes],eax
        call    video_damage_trim
        app_leave
        ret

; R12D:R13D = half-open local row bounds. Charge all inspected pixels
; to R14D, including unchanged tiles, so helper participation is exact.
app_tile_range:
        mov     eax,r13d
        sub     eax,r12d
        imul    eax,[video_tile_width]
        lea     r14d,[r14+rax*4]
        app_enter
        sub     rsp,64
        movdqu  [rsp+48],xmm0
        movdqu  [rsp+64],xmm1
        movdqu  [rsp+80],xmm2
        mov     dword [rsp+40],0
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
.tile:
        lea     r8,[rsi+rbx*4]
        lea     r9,[rdi+rbx*4]
        mov     edx,[rsp+32]
        lea     eax,[rbx+APP_TILE_W]
        cmp     eax,r12d
        ja      .short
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
        cmp     dword [rsp+36],-1
        je      .next
        call    .run
        mov     dword [rsp+36],-1
        jmp     .next
.changed:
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
        movdqu  xmm0,[rsp+48]
        movdqu  xmm1,[rsp+64]
        movdqu  xmm2,[rsp+80]
        add     rsp,64
        app_leave
        ret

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
