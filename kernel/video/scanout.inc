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
        mov     [rsp+8],eax             ; left margin
        mov     [rsp+12],r12d
        sub     [rsp+12],eax
        sub     [rsp+12],r14d           ; right margin
        mov     [rsp+16],r13d
        sub     [rsp+16],edx
        sub     [rsp+16],r15d           ; bottom margin
        mov     ebx,edx
        call    .black_rows
        lea     rbp, [video_scanout_columns]
        xor     ebx, ebx
.map_x:
        mov     eax, ebx
        imul    eax, [video_logical_width]
        xor     edx, edx
        div     r14d
        mov     [rbp + rbx*4], eax
        inc     ebx
        cmp     ebx, r14d
        jb      .map_x

        xor     ebx, ebx
.row:
        mov     rdi, r10
        mov     ecx, [rsp+8]
        xor     eax, eax
        rep     stosd
        mov     eax, ebx
        imul    eax, [video_logical_height]
        xor     edx, edx
        div     r15d
        imul    eax, [video_canvas_stride]
        mov     rsi, [video_canvas_ptr]
        add     rsi, rax
        xor     ecx, ecx
        cmp     dword [rsp+4], VIDEO_FMT_RGBX
        je      .rgb_pixel
        cmp     r14d,[video_logical_width]
        jne     .bgr_pixel
        ; A 1:1 BGRX row needs neither column lookup nor conversion.
        ; Respect both horizontal borders and the destination pitch.
        test    edi,7
        jnz     .bgr_pixel
        mov     ecx,r14d
        shr     ecx,1
        rep     movsq
        test    r14d,1
        jz      .margin
        movsd
        jmp     .margin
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
.margin:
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
; R14D/R15D and origin in EAX/EDX. Preserve the full surface dimensions
; for pitch, black margins and absolute HID ranges. Limit each axis
; independently so a host resize never invalidates a saved limit.
video_scale_viewport:
        push    r12
        push    r13
        sub     rsp,40
        call    video_limit_dimensions
        call    video_fit_policy
        mov     eax,r12d
        sub     eax,r14d
        shr     eax,1
        mov     edx,r13d
        sub     edx,r15d
        shr     edx,1
        add     rsp,40
        pop     r13
        pop     r12
        ret

video_limit_dimensions:
        mov     eax,[video_limit_width]
        dec     eax
        cmp     eax,r12d
        jae     .height
        inc     eax
        mov     r12d,eax
.height:
        mov     eax,[video_limit_height]
        dec     eax
        cmp     eax,r13d
        jae     .done
        inc     eax
        mov     r13d,eax
.done:
        ret

video_fit_policy:
        ; Fit is bounded by GOP area and the logical aspect ratio.
        ; Apply the same guarantee to internal callers and input maps.
        cmp     r12d,VIDEO_SCANOUT_COLUMNS
        ja      video_fit_scanout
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
        mov     eax,r12d
        imul    eax,[video_logical_height]
        mov     ebx,r13d
        imul    ebx,[video_logical_width]
        xor     edx,edx
        cmp     eax,ebx
        ja      .fit_width
        mov     ecx,[video_logical_width]
        div     ecx
        mov     r15d,eax
        ret
.fit_width:
        mov     eax,ebx
        mov     ecx,[video_logical_height]
        div     ecx
        mov     r14d,eax
        ret
