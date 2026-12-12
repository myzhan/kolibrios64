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
        mov     eax, r13d
        sub     eax, r15d
        shr     eax, 1
        mov     ecx, [video_gop_pitch]
        imul    rax, rcx
        sub     r12d, r14d
        shr     r12d, 1
        add     rax, r12
        mov     rdx, [video_gop_va]
        lea     rax, [rdx+rax*4]
        mov     [video_gop_origin], rax

        cld
        lea     rsi, [video_scanout_columns]
        lea     rdi, [video_gop_columns]
        mov     ecx, r14d
        rep     movsd
        lea     rsi, [video_canvas]
        lea     rdi, [video_gop_shadow]
        mov     ecx, VIDEO_ST_WIDTH * VIDEO_ST_HEIGHT / 2
        rep     movsq
        mov     byte [video_gop_seeded], 1
        video_leave
        ret

; Compare the BGRX canvas to the last frame in normal RAM, not in MMIO.
; Emit only the changed span of each row; the fixed black margins and
; pitch padding never need another store. The ceil projection is the
; inverse of the full renderer's floor sampling, including downscaling.
GOP_UPDATE_X_SHIFT = 10
assert VIDEO_ST_WIDTH = 1 shl GOP_UPDATE_X_SHIFT
video_gop_update:
        video_enter
        cld
        lea     r12, [video_canvas]
        lea     r13, [video_gop_shadow]
        mov     r14d, [video_gop_fit_width]
        mov     r15d, [video_gop_fit_height]
        mov     rbp, [video_gop_origin]
        xor     ebx, ebx
.row:
        mov     rsi, r12
        mov     rdi, r13
        mov     ecx, VIDEO_ST_WIDTH / 2
        repe    cmpsq
        je      .next
        ; Keep both pixels of each differing qword; find the last one.
        neg     ecx
        lea     r8d, [rcx*2+VIDEO_ST_WIDTH-2]
        mov     r9d, VIDEO_ST_WIDTH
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

        imul    r8d, r14d
        add     r8d, VIDEO_ST_WIDTH-1
        shr     r8d, GOP_UPDATE_X_SHIFT
        imul    r9d, r14d
        add     r9d, VIDEO_ST_WIDTH-1
        shr     r9d, GOP_UPDATE_X_SHIFT
        sub     r9d, r8d
        jz      .next
        mov     [rsp], r9d             ; physical pixels in the span

        mov     eax, ebx
        imul    eax, r15d
        add     eax, VIDEO_ST_HEIGHT-1
        xor     edx, edx
        mov     ecx, VIDEO_ST_HEIGHT
        div     ecx
        mov     r11d, eax              ; physical first row
        lea     eax, [rbx+1]
        imul    eax, r15d
        add     eax, VIDEO_ST_HEIGHT-1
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
        lea     rdi, [video_gop_row]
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
        lea     rsi, [video_gop_row]
        mov     rdi, r11
        mov     ecx, [rsp]
        rep     movsd
        add     r11, r10
        dec     dword [rsp+4]
        jnz     .copy
.next:
        add     r12, VIDEO_ST_WIDTH * VIDEO_BPP
        add     r13, VIDEO_ST_WIDTH * VIDEO_BPP
        inc     ebx
        cmp     ebx, VIDEO_ST_HEIGHT
        jb      .row
        video_leave
        ret
