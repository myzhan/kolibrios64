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
video_gop_pa:           dq 0
video_gop_bytes:        dq 0
video_gop_wc:           db 0
align 4096
cfl_wc_edges:           db 8192 dup 0

cfl_cursor_pipe:        dq 0
cfl_cursor_check:       dq 0
cfl_cursor_offset:      dd 0
cfl_cursor_old_base:    dd 0
cfl_cursor_old_pos:     dd 0
cfl_cursor_ready:       db 0
cfl_cursor_active:      db 0
cfl_cursor_latched:     db 0
cfl_cursor_retired:     db 0
align 8
cfl_bar_pa              dq 0
cfl_flip_pipe           dq 0
cfl_flip_start          dq 0
cfl_flip_target         dd 0
; Private GGTT allocation records: committed bytes then binding state.
cfl_pointer_bytes       dd 0
cfl_pointer_bound       db 0
align 4
cfl_pair_bytes          dd 0
cfl_pair_ready          db 0
cfl_pair_active         db 0
assert cfl_pair_ready-cfl_pair_bytes = 4
align 4
cfl_back_bytes          dd 0
cfl_back_ready          db 0
assert cfl_pointer_bound-cfl_pointer_bytes = 4
assert cfl_back_ready-cfl_back_bytes = 4
cfl_flip_wanted         db 0
cfl_flip_confirmed      db 0
cfl_flip_pending        db 0
cfl_flip_copy           db 0
cfl_flip_owned          db 0
cfl_flip_fault          db 0
align 8
bcs_regs                dq 0
bcs_phys                rq BCS_PAGES
bcs_start               dq 0
bcs_allocated           dd 0
bcs_pinned              dd 0
bcs_seq                 dd 0
bcs_id                  dd 0
bcs_csb                 dd 0
bcs_work                dd 0
bcs_quarantine          dd 0
bcs_tested              db 0
bcs_pair_built          db 0
bcs_flushopt            db 0
bcs_bound               db 0
bcs_owned               db 0
bcs_wanted              db 0
bcs_pending             db 0
bcs_verified            db 0
bcs_fault               db 0
bcs_wedged              db 0
align 8
cfl_old_top             dd 0
cfl_old_end             dd 0
align 32
cfl_old_rows:           rq DISPLAY_MAX_HEIGHT*VIDEO_SPANS
cfl_pipe_base:          dq 0
cfl_regs:               dq 0
cfl_next_poll:          dq 0
cfl_next_check:         dq 0
cfl_audio_hold_until:   dq 0            ; only for an already playing, HPD-high stream
cfl_retry_after:        dq 0            ; slow training retries, independent of DPCD sampling
cfl_saved_tp:           dd 0
cfl_saved_buf:          dd 0
cfl_saved_boost:        dd 0
cfl_boost_mask:         dd 0
cfl_link_config:       dw 0
cfl_sink_config:       dw 0            ; locked DPCD sample, never permits retraining
cfl_probe_reframe:     db 0            ; framing change or locked source/sink conflict
cfl_audio_hpd:         db 0            ; HPD also observed between display polls
cfl_spread:             db 0
cfl_caps:               db 0
cfl_phase:              db 0
cfl_frame_fault:        db 0           ; sampled when cfl_frame drops the route
cfl_boot_attempt:       db 0           ; delayed first adoption, independent of training
cfl_attempts:           db 0
cfl_level:              db 0
cfl_steps:              db 0
cfl_unchanged:          db 0
cfl_wait_ticks:         db 0
cfl_recovered:          db 0
cfl_has_hpd:            db 0
cfl_resample:           db 0            ; one deferred DPCD retry per normal interval
align 4
cfl_last_frame:         dd 0
cfl_refresh:            dd 0
cfl_surface:            dd 0
cfl_clock:              dd 0
cfl_sink:               dd 0
cfl_port:               db 0
cfl_lanes:              db 0
cfl_depth:              db 0
cfl_pipe:               db 0
cfl_active:             db 0
cfl_aux_ports:          db 0,1,2,3
; DISPLAY_DP_LINK, high dword of RDX. Only updated by sink probes.
cfl_probe_aux:          db 0
cfl_probe_fault:        db 0
cfl_probe_retry:        db 0
cfl_probe_version:      db 0
align 8
video_gop_width:        dd 0
video_gop_height:       dd 0
video_gop_pitch:        dd 0
video_gop_format:       dd 0
video_gop_next_frame:   dq 0
video_frame_deadline    dq 0
video_frame_begin       dq 0
video_compose_cycles    dq 0
video_motion_start      dq 0
video_frame_bytes       dq 0
video_frame_source      dd 0
video_frame_helpers     dd 0
video_scan_workers      dq VIDEO_MAX_HELPERS dup 0
video_smp_end           dd 0
align 64
video_smp_cursor        dd 0
align 64
align 8
video_frame_stats:
video_frame_count       dq 0
video_frame_budget      dq 0
video_frame_deferred    dq 0
video_frame_frequency   dq 0
video_frame_samples     dq FRAME_SAMPLE_COUNT*(FRAME_SAMPLE_BYTES/8) dup 0
assert $-video_frame_stats = FRAME_STATS_BYTES
video_drag_paints       dq 0
video_drag_reused       dq 0
video_drag_candidates   dq 0
video_drag_skipped      dq 0
assert $-video_frame_stats = DRAG_STATS_BYTES
video_upload_count      dq 0
video_upload_samples    dq FRAME_SAMPLE_COUNT*(UPLOAD_SAMPLE_BYTES/8) dup 0
assert $-video_frame_stats = UPLOAD_STATS_BYTES
video_frame_avx2_mask   dq 0
assert $-video_frame_stats = VECTOR_STATS_BYTES
video_frame_avx2_used   db 0
align 8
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
video_pointer_height:   dd VIDEO_ST_HEIGHT
video_gop_bottom:       dd 0
video_desktop_width:    dd VIDEO_ST_WIDTH
video_desktop_height:   dd VIDEO_ST_HEIGHT
video_limit_width:      dd 0
video_limit_height:     dd 0
video_gop_origin:       dq 0
video_gop_fit_width:    dd 0
video_gop_fit_height:   dd 0
        align 8
video_damage_top        dd 0
video_damage_end        dd 0
video_damage_bytes      dd 0
align 32
video_damage_rows:      rq DISPLAY_MAX_HEIGHT*VIDEO_SPANS
video_gop_present_kind: db 0
video_gop_seeded:       db 0
video_gop_viewport:     db GOP_VIEW_FIT
        align 8
video_gop_columns:      dd VIDEO_SCANOUT_COLUMNS dup 0
video_avx2              db 0
video_shuffle_ready     db 0
align 16
assert VIDEO_SCANOUT_COLUMNS mod 4 = 0
video_shuffle_offset    rd VIDEO_SCANOUT_COLUMNS/4
video_shuffle_low       rd VIDEO_SCANOUT_COLUMNS
video_shuffle_high      rd VIDEO_SCANOUT_COLUMNS
; Shrinking never needs more output columns than the logical desktop.
video_reduce_base       rd DISPLAY_MAX_WIDTH/4
video_reduce_lane       rb DISPLAY_MAX_WIDTH
; Inverse projection of logical pixel boundaries, including the far edge.
video_gop_edge_x:       rd DISPLAY_MAX_WIDTH+1
video_gop_edge_y:       rd DISPLAY_MAX_HEIGHT+1
video_scan_task         db 0
align 8
video_tile_helpers      dd 0
; Immutable descriptor for the current clipped client. Offsets in the
; work queue are relative to this rectangle, never absolute screen rows.
video_tile_source       dq 0
video_tile_target       dq 0
video_tile_pitch        dd 0
video_tile_left         dd 0
video_tile_top          dd 0
video_tile_width        dd 0
align 64
video_tile_gain         rd (DISPLAY_MAX_HEIGHT+VIDEO_STRIPE_ROWS-1) shr VIDEO_STRIPE_SHIFT
align 64
video_gop_row:          rd VIDEO_SCANOUT_COLUMNS*(1+VIDEO_MAX_HELPERS)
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
