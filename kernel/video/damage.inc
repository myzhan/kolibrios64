; A dirty flag of 1 always takes precedence over partial updates. Keep
; accumulating on the BSP until GOP actually presents, including frames
; deferred while the hardware frame counter has not advanced yet.
VIDEO_DIRTY_BANDS = 2

; RCX -> four dwords (left, top, width, height) saved by the compositor.
video_damage_saved:
        mov     r10d,[rcx]
        mov     r11d,[rcx+4]
        mov     r8d,[rcx+8]
        mov     r9d,[rcx+12]

; R10D:R11D = origin, R8D:R9D = dimensions. Store [left,right) byte
; offsets relative to each row, aligned outwards to the eight-pixel loop.
; The scaled path clips the aligned right edge back to its own pitch.
video_damage_rect:
        cmp     byte [video_gpu_dirty],1
        je      .done
        cmp     byte [video_gpu_online],0
        jne     .full
        cmp     byte [video_gop_seeded],0
        je      .full
        add     r8d,r10d
        jc      .full
        cmp     r8d,[video_logical_width]
        ja      .full
        add     r9d,r11d
        jc      .full
        cmp     r9d,[video_logical_height]
        ja      .full
        cmp     r11d,r9d
        jae     .done
        cmp     r10d,r8d
        jae     .done
        cmp     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
        je      .merge
        push    rdi
        lea     rdi,[video_damage_rows]
        mov     ecx,[video_logical_height]
        mov     eax,0xffffffff          ; left = infinity, right = zero
        cld
        rep     stosq
        pop     rdi
        mov     byte [video_gpu_dirty],VIDEO_DIRTY_BANDS
.merge:
        shl     r10d,2
        and     r10d,-32
        lea     r8d,[r8*4+31]
        and     r8d,-32
        lea     rcx,[video_damage_rows+r11*8]
        sub     r9d,r11d
.row:
        mov     eax,[rcx]
        cmp     eax,r10d
        cmova   eax,r10d
        mov     [rcx],eax
        mov     eax,[rcx+4]
        cmp     eax,r8d
        cmovb   eax,r8d
        mov     [rcx+4],eax
        add     rcx,8
        dec     r9d
        jnz     .row
.done:
        ret
.full:
        mov     byte [video_gpu_dirty],1
        ret
