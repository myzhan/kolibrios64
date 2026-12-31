;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; GUI-G1 video: framebuffer handover and MMIO mapping.
;;
;; video_init consumes the GOP block of BootInfo and maps the linear
;; framebuffer into the FB window through vmm_map_mmio, one 4 KiB page
;; at a time. The MM side guarantees the per page rollback semantics;
;; this module records how many pages were mapped before a failure so
;; the integration stage can diagnose a partial handover.
;;
;; Nothing here calls the console or panics: every refusal is an EAX
;; status. The BootInfo signature and version are validated by MM at
;; boot, this entry point only reads the framebuffer feature.
;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; validate the GOP handover and map the framebuffer
; in
; rcx = BootInfo virtual address
; out
; eax = VIDEO_OK, VIDEO_EINVAL for a broken geometry, VIDEO_ENOTSUP for
;       a format or size G1 does not support, VIDEO_EALREADY on a second
;       init, VIDEO_EIO when a vmm_map_mmio call fails. ENOTSUP is
;       reserved for the geometry gates: a mapping fault must never
;       reach foundation as a skip-able status
; note
; mapped_pages holds the number of successfully mapped pages on every
; exit path, including a failure in the middle of the loop
video_init:
        video_enter
        cld
        mov     r12, rcx
        test    r12, r12
        jz      .invalid
        cmp     dword [video_fb_state + VIDEO_FB_STATE.ready], 0
        jne     .already

        ; the framebuffer feature must be present
        mov     rax, qword [r12 + VIDEO_BOOTINFO.flags]
        test    rax, VIDEO_FLAG_FRAMEBUFFER
        jz      .invalid

        ; geometry: width, height and pitch are nonzero, pitch >= width
        mov     r8d, dword [r12 + VIDEO_BOOTINFO.gop_width]
        mov     r9d, dword [r12 + VIDEO_BOOTINFO.gop_height]
        mov     r10d, dword [r12 + VIDEO_BOOTINFO.gop_pixels_per_line]
        mov     r11d, dword [r12 + VIDEO_BOOTINFO.gop_pixel_format]
        test    r8d, r8d
        jz      .invalid
        test    r9d, r9d
        jz      .invalid
        test    r10d, r10d
        jz      .invalid
        cmp     r11d, VIDEO_FMT_BGRX
if defined K64_RUNTIME
        ja      .notsup
        cmp     r8d, GOP_MIN_WIDTH
        jb      .notsup
        cmp     r9d, GOP_MIN_HEIGHT
        jb      .notsup
else
        jne     .notsup
end if
        cmp     r10d, r8d
        jb      .invalid                ; pitch must cover the width
if ~ defined K64_RUNTIME
        cmp     r8d, VIDEO_MAX_WIDTH
        ja      .notsup
        cmp     r9d, VIDEO_MAX_HEIGHT
        ja      .notsup
end if

        ; vmm_map_mmio requires aligned pages. Runtime includes the
        ; leading page offset when the framebuffer starts within a page.
        mov     r13, qword [r12 + VIDEO_BOOTINFO.gop_framebuffer_addr]
        mov     r14, qword [r12 + VIDEO_BOOTINFO.gop_framebuffer_size]
        test    r13, r13
        jz      .invalid
        test    r14, r14
        jz      .invalid
if ~ defined K64_RUNTIME
        test    r13, VIDEO_PAGE_SIZE-1
        jnz     .invalid
end if

        ; Check pitch * height against the mapping budget before converting
        ; the pixel count to bytes.
        mov     eax, r10d
        imul    rax, r9
if defined K64_RUNTIME
        cmp     rax, GOP_MAX_SURFACE_BYTES / VIDEO_BPP
        ja      .notsup
end if
        shl     rax, 2
        cmp     r14, rax
        jb      .invalid
if defined K64_RUNTIME
        mov     r14, rax                ; map the active surface, not the aperture
        add     rax, r13
        jc      .invalid
        mov     rcx, 1 shl 52
        cmp     rax, rcx
        ja      .invalid
        mov     eax, r13d
        and     eax, VIDEO_PAGE_SIZE-1
        add     r14, rax                ; include the leading partial page
        sub     r13, rax
end if

        ; The size must fit its FB window BEFORE the round up:
        ; add 4095 wraps for a size near 2^64 (0 pages, ready published
        ; over unmapped VAs), and the bound also keeps pitch * 4 below
        ; the 32 bit stride wrap. The task-85 review pinned this guard
if defined K64_RUNTIME
        cmp     r14, GOP_MAX_SURFACE_BYTES
else
        cmp     r14, VIDEO_FB_MAX_SIZE
end if
        ja      .notsup

        ; pages = ceil(size / 4096), the mapping must fit the FB window
        mov     r15, r14
        add     r15, VIDEO_PAGE_SIZE-1
        shr     r15, VIDEO_PAGE_SHIFT
if defined K64_RUNTIME
        cmp     r15, GOP_MAX_SURFACE_BYTES / VIDEO_PAGE_SIZE
else
        cmp     r15, VIDEO_FB_MAX_PAGES
end if
        ja      .notsup

        ; map every page, the count of finished pages is published before
        ; each call so a failure leaves the exact progress behind
        xor     ebx, ebx
.map_loop:
        cmp     rbx, r15
        jae     .mapped
if defined K64_RUNTIME
        mov     rcx, VIDEO_GOP_VA
else
        mov     rcx, VIDEO_FB_VA
end if
        mov     rax, rbx
        shl     rax, VIDEO_PAGE_SHIFT
        add     rcx, rax
        mov     rdx, r13
        add     rdx, rax
        mov     dword [video_fb_state + VIDEO_FB_STATE.mapped_pages], ebx
        call    vmm_map_mmio
        test    eax, eax
        jnz     .map_fail               ; a mapping fault is EIO, never the
                                        ; raw MM status: foundation would
                                        ; read MM_ENOTSUP as a geometry skip
        inc     rbx
        jmp     .map_loop

.mapped:
        mov     dword [video_fb_state + VIDEO_FB_STATE.mapped_pages], ebx

        ; r8..r11 are caller-saved: the vmm_map_mmio calls clobbered them,
        ; so the validated geometry is reloaded from the BootInfo that
        ; r12 still holds before anything is published
        mov     r8d, dword [r12 + VIDEO_BOOTINFO.gop_width]
        mov     r9d, dword [r12 + VIDEO_BOOTINFO.gop_height]
        mov     r10d, dword [r12 + VIDEO_BOOTINFO.gop_pixels_per_line]
        mov     r11d, dword [r12 + VIDEO_BOOTINFO.gop_pixel_format]

if defined K64_RUNTIME
        mov     rax, [r12 + VIDEO_BOOTINFO.gop_framebuffer_addr]
        mov     [video_gop_pa], rax
        mov     rcx,[r12 + VIDEO_BOOTINFO.gop_framebuffer_size]
        mov     [video_gop_bytes],rcx
        and     eax, VIDEO_PAGE_SIZE-1
        mov     rcx, VIDEO_GOP_VA
        add     rax, rcx
        mov     [video_gop_va], rax
        mov     [video_gop_width], r8d
        mov     [video_gop_height], r9d
        mov     [video_gop_pitch], r10d
        mov     [video_gop_format], r11d
        mov     r8d, VIDEO_ST_WIDTH
        mov     r9d, VIDEO_ST_HEIGHT
        mov     r10d, VIDEO_ST_WIDTH
        mov     r11d, VIDEO_FMT_BGRX
        mov     r14d, VIDEO_ST_WIDTH * VIDEO_ST_HEIGHT * 4
        lea     r13, [video_canvas]
        mov     rax, MM_KERNEL_BASE
        sub     r13, rax
        add     r13, [r12 + MM_BOOTINFO.kernel_phys_start]
end if
        ; publish the logical geometry and physical pitch/stride.
        ; Every draw row uses the physical stride.
        mov     dword [video_fb_state + VIDEO_FB_STATE.width], r8d
        mov     dword [video_fb_state + VIDEO_FB_STATE.height], r9d
        mov     dword [video_fb_state + VIDEO_FB_STATE.pitch], r10d
        mov     dword [video_fb_state + VIDEO_FB_STATE.format], r11d
        mov     eax, r10d
        shl     eax, 2
        mov     dword [video_fb_state + VIDEO_FB_STATE.stride], eax
        mov     qword [video_fb_state + VIDEO_FB_STATE.fb_pa], r13
        mov     qword [video_fb_state + VIDEO_FB_STATE.fb_size], r14
if defined K64_RUNTIME
        lea     rax, [video_canvas]
else
        mov     rax, VIDEO_FB_VA
end if
        mov     qword [video_fb_state + VIDEO_FB_STATE.fb_va], rax
        mov     dword [video_fb_state + VIDEO_FB_STATE.ready], 1
        xor     eax, eax
        jmp     .done
.invalid:
        mov     eax, VIDEO_EINVAL
        jmp     .done
.notsup:
        mov     eax, VIDEO_ENOTSUP
        jmp     .done
.map_fail:
        ; mapped_pages keeps the exact progress; the structural fault
        ; takes the fatal foundation path, not the non-fatal GUI skip
        mov     eax, VIDEO_EIO
        jmp     .done
.already:
        mov     eax, VIDEO_EALREADY
.done:
        video_leave
        ret

if defined K64_RUNTIME
; Present the composed canvas through GOP while VirtIO owns no scanout.
video_gop_pump:
        cmp     byte [video_gpu_online], 0
        jne     .out
        cmp     byte [video_gpu_dirty], 0
        je      .out
        sub     rsp,40
        call    cfl_flip_poll
        jc      .wait
        call    video_frame_due
        jc      .wait
        call    video_frame_grant
        add     rsp,40
        ; Latch the accumulated bounds only when the frame is due.
        mov     al,[video_gpu_dirty]
        mov     [video_gop_present_kind],al
        mov     byte [video_gpu_dirty], 0
        jmp     video_gop_present
.out:
        ret

.wait:
        add     rsp,40
        ret

video_gop_present:
        cmp     dword [video_gop_width], 0
        je      .out
        cmp     byte [cfl_flip_wanted],0
        jne     .flip
        cmp     byte [cfl_flip_copy],0
        je      .direct
.flip:
        sub     rsp,40
        call    cfl_flip_begin
        lea     rsp,[rsp+40]
        jc      .direct
        sub     rsp,40
        call    bcs_submit
        jc      .stream
        add     rsp,40
        jmp     video_frame_record
.stream:
        call    video_stream_frame
        add     rsp,40
        jmp     .drain
.direct:
        cmp     byte [video_gop_seeded], 0
        je      .seed
        sub     rsp,40
        call    video_gop_update
        add     rsp,40
        jmp     .drain
.seed:
        sub     rsp, 56
        mov     ecx, [video_gop_width]
        mov     edx, [video_gop_height]
        mov     r8, [video_gop_va]
        mov     r9d, [video_gop_pitch]
        mov     eax, [video_gop_format]
        mov     [rsp+32], eax
        movzx   eax, byte [video_gop_viewport]
        mov     [rsp+40], eax
        call    video_render_scanout
        call    video_gop_seed
        add     rsp, 56
.drain:
        sfence                          ; drain WC stores once per frame
        cmp     byte [cfl_flip_copy],0
        jne     .commit
        cmp     byte [cfl_flip_owned],0
        je      video_frame_record
.commit:
        sub     rsp,40
        call    cfl_flip_commit
        add     rsp,40
        jmp     video_frame_record
.out:
        ret

; Desktop-loop action. A one-time full redraw clears the old margins
; and reseeds the damage map. The physical mode and canvas never change.
video_gop_cycle_viewport:
        movzx   eax, byte [video_gop_viewport]
        inc     eax
        cmp     eax, GOP_VIEW_SAFE
        jbe     .apply
        mov     eax, GOP_VIEW_FIT
.apply:
video_gop_set_viewport:
        mov     dl,[video_gop_viewport]
        mov     [video_gop_viewport], al
        cmp     dword [video_gop_bottom],0
        jne     .layout
        cmp     dl,GOP_VIEW_INSET
        je      .layout
        cmp     al,GOP_VIEW_INSET
        jne     video_request_full_redraw
.layout:
        video_enter
        inc     dword [app_redraw_generation]
        call    desktop_taskbar_publish.geometry
        video_leave
        jmp     video_request_full_redraw

; Force the next presentation to rewrite the complete output, even if
; the logical pixels match the previous canvas.
video_request_full_redraw:
        mov     byte [video_gop_seeded], 0
        mov     byte [app_window_dirty], 1
        mov     byte [video_gpu_dirty], 1
        mov     qword [video_gop_next_frame], 0
        ret
end if
