; Render the shared BGRX desktop into a physical surface.
; ECX/EDX = visible width/height, R8 = base, R9D = pitch in pixels,
; fifth argument = physical pixel format, sixth = GOP_VIEW_*.
; Callers validate the geometry and column-map capacity.
video_render_scanout:
        mov     eax, [rsp+40]
        mov     r11d, [rsp+48]
        video_enter
        cld
        mov     [rsp+4], eax
        shl     r9d, 2                  ; physical row stride in bytes
        mov     r10, r8                 ; current physical row
        mov     r12d, ecx                ; output dimensions
        mov     r13d, edx
        mov     ecx, r11d
        call    video_scale_viewport
        lea     rbp, [video_scanout_columns]
        xor     ebx, ebx
.map_x:
        imul    eax, ebx, VIDEO_ST_WIDTH
        xor     edx, edx
        div     r14d
        mov     [rbp + rbx*4], eax
        inc     ebx
        cmp     ebx, r14d
        jb      .map_x

        ; Fill only the margins to avoid writing the fitted rectangle twice
        ; or touching pitch padding.
        mov     eax, r12d
        sub     eax, r14d
        mov     ecx, eax
        shr     ecx, 1
        mov     [rsp+8], ecx            ; left margin
        sub     eax, ecx
        mov     [rsp+12], eax           ; right margin
        mov     eax, r13d
        sub     eax, r15d
        mov     ebx, eax
        shr     ebx, 1
        sub     eax, ebx
        mov     [rsp+16], eax           ; bottom margin
        call    .black_rows
        xor     ebx, ebx
.row:
        mov     rdi, r10
        mov     ecx, [rsp+8]
        xor     eax, eax
        rep     stosd
        imul    eax, ebx, VIDEO_ST_HEIGHT
        xor     edx, edx
        div     r15d
        imul    eax, eax, VIDEO_ST_WIDTH * 4
        lea     rsi, [video_canvas]
        add     rsi, rax
        xor     ecx, ecx
        cmp     dword [rsp+4], VIDEO_FMT_RGBX
        je      .rgb_pixel
.bgr_pixel:
        mov     eax, [rbp + rcx*4]
        mov     eax, [rsi + rax*4]
        mov     [rdi + rcx*4], eax
        inc     ecx
        cmp     ecx, r14d
        jb      .bgr_pixel
        jmp     .next
.rgb_pixel:
        mov     eax, [rbp + rcx*4]
        mov     eax, [rsi + rax*4]
        bswap   eax
        ror     eax, 8
        mov     [rdi + rcx*4], eax
        inc     ecx
        cmp     ecx, r14d
        jb      .rgb_pixel
.next:
        lea     rdi, [rdi + r14*4]
        mov     ecx, [rsp+12]
        xor     eax, eax
        rep     stosd
        add     r10, r9
        inc     ebx
        cmp     ebx, r15d
        jb      .row
        mov     ebx, [rsp+16]
        call    .black_rows
        video_leave
        ret

.black_rows:
        test    ebx, ebx
        jz      .done
        xor     eax, eax
.black_row:
        mov     rdi, r10
        mov     ecx, r12d
        rep     stosd
        add     r10, r9
        dec     ebx
        jnz     .black_row
.done:
        ret


; R12D/R13D = active physical dimensions. Return fitted dimensions in
; R14D/R15D. ECX selects the viewport policy. Callers center the result.
video_scale_viewport:
        cmp     ecx, GOP_VIEW_FIT
        je      video_fit_scanout
        mov     r14d, r12d
        mov     r15d, r13d
        cmp     ecx, GOP_VIEW_SAFE
        jne     .done
        mov     ecx, GOP_SAFE_INSET_DIVISOR
        mov     eax, r12d
        xor     edx, edx
        div     ecx
        add     eax, eax
        sub     r14d, eax
        mov     eax, r13d
        xor     edx, edx
        div     ecx
        add     eax, eax
        sub     r15d, eax
.done:
        ret

video_fit_scanout:
        mov     r14d,r12d
        mov     r15d,r13d
        imul    eax,r12d,VIDEO_ST_HEIGHT
        imul    ebx,r13d,VIDEO_ST_WIDTH
        xor     edx,edx
        cmp     eax,ebx
        ja      .fit_width
        mov     ecx,VIDEO_ST_WIDTH
        div     ecx
        mov     r15d,eax
        ret
.fit_width:
        mov     eax,ebx
        mov     ecx,VIDEO_ST_HEIGHT
        div     ecx
        mov     r14d,eax
        ret
