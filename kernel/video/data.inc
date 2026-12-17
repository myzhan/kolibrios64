;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; GUI-G1 video: all mutable state.
;;
;; The data block is emitted as real zero bytes in the flat image: the
;; framebuffer state must exist before video_init fills it, and the
;; module must not depend on a BSS loader. The block is 4 KiB aligned at
;; both ends and nothing may follow it, so video.asm includes this file
;; last. Explicit zeros at the end of the canvas and at the page
;; boundary keep the whole region in the flat binary.
;;

        align 4096
video_data_start:

; the frozen 64 byte framebuffer state: geometry, stride = pitch * 4,
; the mapping progress counter and the ready flag
video_fb_state:         db VIDEO_FB_STATE_size dup 0

; the failing layer of the last video_selftest run, 0 = success
video_selftest_mask:    dq 0
if defined K64_RUNTIME
video_gop_va:           dq 0
video_gop_width:        dd 0
video_gop_height:       dd 0
video_gop_pitch:        dd 0
video_gop_format:       dd 0
video_gop_next_frame:   dq 0
VIDEO_SCANOUT_COLUMNS = 12288
; The fitted rectangle has the canvas aspect ratio and cannot have more
; pixels than its output surface. Bound its width using the GOP byte budget.
assert GOP_MAX_SURFACE_BYTES / VIDEO_BPP * DISPLAY_MAX_WIDTH < (VIDEO_SCANOUT_COLUMNS - 1) * (VIDEO_SCANOUT_COLUMNS - 1) * DISPLAY_LOGICAL_MIN_HEIGHT
assert GPU_MAX_WIDTH <= VIDEO_SCANOUT_COLUMNS
video_scanout_columns:  dd VIDEO_SCANOUT_COLUMNS dup 0
; Visible source rectangle, independent of backing-store pitch.
video_shadow_ptr:       dq video_gop_shadow
video_capture_ptr:      dq 0
video_follow_output:    dd 0
video_canvas_mapped:    dd 0
video_capture_mapped:   dd 0
video_logical_width:    dd VIDEO_ST_WIDTH
video_logical_height:   dd VIDEO_ST_HEIGHT
video_desktop_width:    dd VIDEO_ST_WIDTH
video_desktop_height:   dd VIDEO_ST_HEIGHT
video_limit_width:      dd 0
video_limit_height:     dd 0
video_gop_origin:       dq 0
video_gop_fit_width:    dd 0
video_gop_fit_height:   dd 0
video_gop_seeded:       db 0
video_gop_viewport:     db GOP_VIEW_FIT
        align 8
video_gop_columns:      dd VIDEO_SCANOUT_COLUMNS dup 0
video_gop_row:          dd VIDEO_SCANOUT_COLUMNS dup 0
assert VIDEO_GOP_LIMIT <= GPU_PIXELS_VA
assert GOP_DESKTOP_WIDTH = VIDEO_ST_WIDTH & GOP_DESKTOP_HEIGHT = VIDEO_ST_HEIGHT
        align 4096
video_canvas:           rb VIDEO_ST_WIDTH * VIDEO_ST_HEIGHT * VIDEO_BPP - 1
                        db 0
video_gop_shadow:       rb VIDEO_ST_WIDTH * VIDEO_ST_HEIGHT * VIDEO_BPP - 1
                        db 0
include '../drivers/video/virtio-gpu-data.inc'
end if

; tail padding, emitted as data so the file keeps every zero byte
        db (VIDEO_PAGE_SIZE - (($ - video_data_start) and (VIDEO_PAGE_SIZE-1))) and (VIDEO_PAGE_SIZE-1) dup 0
video_data_end:

if (video_data_end - video_data_start) mod VIDEO_PAGE_SIZE
        display "data block is not page aligned", 13, 10
        err
end if
