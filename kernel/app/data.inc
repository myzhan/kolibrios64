;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2026. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; APP-v1 mutable data region. Every byte is a real zero byte in the
;; image (db dup, never rb). The region starts page aligned and ends
;; page aligned, 22 pages total (api.inc layout table):
;;   page 0      state, the resolve record, the stat buffer
;;   pages 1-2   the 516 entry leaf frame array
;;   page 3      the BLIT row bounce page
;;   pages 4-19  the echo first line save rectangle
;;   page 20     the fsprobe guest evidence snapshot (fsys_bounce copy)
;;   page 21     the private SYSCALL stack, its top is app_data_end
;; Nothing may follow it; the foundation maps the whole region RW/NX.
;;

align 4096
app_data_start:

; module, handshake and handler state, one qword each
app_ready:           dq 0         ; +0    1 after a successful app_init
app_stage:           dq 0         ; +8    host handshake, APP_STAGE_*
app_exit_code:       dq 0         ; +16   the program SYS_EXIT argument
app_fault_vector:    dq 0         ; +24   ring 3 fault vector + 1, 0 = none
app_blit_count:      dq 0         ; +32   successful BLIT calls
app_key_count:       dq 0         ; +40   real keys delivered by READ_KEY
app_poll_count:      dq 0         ; +48   POLL calls served
app_launch_rsp:      dq 0         ; +56   parked kernel stack pointer
app_launch_rip:      dq 0         ; +64   parked kernel resume address
app_saved_rsp0:      dq 0         ; +72   TSS.RSP0 before the launch
app_saved_fs_reads:  dq 0         ; +80   fs_test_reads snapshot
app_saved_blk_reads: dq 0         ; +88   blk_test_reads snapshot
app_table_base:      dq 0         ; +96   table_allocs before the maps
app_drops_base:      dq 0         ; +104  table_drops before the maps
app_table_delta:     dq 0         ; +112  published tables, must be 3
app_table_released:  dq 0         ; +120  tables reclaimed, budget on OK
app_pages_held:      dq 0         ; +128  frames held, 0 after teardown
app_image_size:      dq 0         ; +136  CHIP8.BIN bytes read from the FS
app_kbd_consumed:    dq 0         ; +144  READ_KEY cursor into input_kbd_buf
app_interactive:     dq 0         ; +152  1 after the Enter make was seen
app_fd_swept:        dq 0         ; +160  fds closed by the post-exit sweep
app_echo_saved:      dq 0         ; +168  1 when the echo line was saved

; the mm_vmm_resolve result record, 64 bytes
app_resolve_rec:     db 64 dup 0  ; +176

; the fs_stat output buffer for the program size gate
app_stat_buf:        db FS_STAT_SIZE dup 0   ; +240
if defined K64_RUNTIME
include '../drivers/platform/acpi-power-state.inc'
APP_TASK_STATE_SIZE = app_resolve_rec - app_stage
end if

; tail padding of the state page, emitted as real zero bytes
        db (4096 - (($ - app_data_start) and 4095)) and 4095 dup 0

; pages 1-2: the 516 leaf frames, physical addresses
app_pages:           dq APP_LAUNCH_PAGES dup 0
        db (8192 - (APP_LAUNCH_PAGES * 8)) dup 0

; page 3: the BLIT row bounce page
app_bounce:          db 4096 dup 0

; pages 4-19: the echo first line save, 64512 bytes + tail padding
app_echo_save:       db APP_ECHO_SAVE_BYTES dup 0
        db (65536 - APP_ECHO_SAVE_BYTES) dup 0

; page 20: the fsprobe guest evidence snapshot. app_launch copies the
; fsys_bounce probe snapshot here BEFORE the hosted program runs: the
; program's own file syscalls reuse fsys_bounce as their payload page
; and would otherwise clobber the guest evidence the QEMU judge reads.
app_fs_snapshot:     db 4096 dup 0

; page 21: the private SYSCALL stack, growing down from app_data_end
app_syscall_stack:   db APP_SYSCALL_STACK dup 0
app_syscall_stack_top:
if defined K64_RUNTIME
align 8
app_image_row:        rb VIDEO_MAX_WIDTH * 4
app_task_switches:    dq 0
app_user_page_faults: dq 0
service_sequence dq 0
service_slots rb SERVICE_BYTES*DRIVER_SERVICE_LIMIT
app_task_running:     dq 0
app_thread_running:   dq 0
app_window_running:   dq 0
; At most one partial head plus ceil(row bytes / page) spans per row.
app_upload_source:    dq 0
app_upload_step:      dq 0
app_upload_target:    dq 0
app_upload_pitch:     dd 0
app_upload_width:     dd 0
app_upload_last:      dq 0
app_upload_pt:        dq 0
app_upload_stripes:   rq (DISPLAY_MAX_HEIGHT+VIDEO_STRIPE_ROWS-1)/VIDEO_STRIPE_ROWS
; Two dword row bounds and a 256-bit mask, one cache line per band.
align 64
app_upload_bands:     rq 8*((DISPLAY_MAX_HEIGHT+7)/8)
app_upload_pages:     rq DISPLAY_MAX_HEIGHT*(1+(DISPLAY_MAX_WIDTH*4+4095)/4096)
app_shared_futex_queue: dq app_shared_futex_queue, app_shared_futex_queue
app_futex_serial:     dq 0
app_next_tid:         dq 0
app_next_pid:         dq 0
app_next_exit:        dq 0
app_exit_records:     db APP_EXIT_COUNT * APP_EXIT_SIZE dup 0
app_proc_buffer:      db APP_ARGUMENT_MAX dup 0
        align 8
app_ipc_scratch:      rb IPC_MAX_BYTES
        align 8
app_bsp_runtime_tsc:  dq 0
app_idle_next_tick:   dq 0
app_idle_last_tsc:    dq 0
app_idle_last_bsp:    dq 0
app_idle_last_ap:     dq 0
app_idle_last_count:  dq 0
app_idle_bsp:         dq 0
app_idle_interval:    dq 0
app_idle_total:       dq 0
app_idle_budget:      dq 0
app_boot_tsc:         dq 0
app_uptime_ns:        dq 0
app_uptime_ticks:     dq 0
app_uptime_coarse:    dq 0
app_process_snapshot: db SYSTEM_MAX_PROCESSES * SYSTEM_PROCESS_RUNTIME_SIZE dup 0
app_clip_slots:       db CLIPBOARD_MAX_ITEMS * CLIP_SLOT_SIZE dup 0
; Default.SKN, skins/Leency/Shkvorka/colors.dtp.asm
app_button_style: dd 0
app_redraw_generation: dd 0
app_work_left dd 0
app_work_top dd 0
app_work_width dd DESKTOP_SCREEN_W
app_work_height dd CLASSIC_BAR_Y
app_colors:
        dd 0x586786,0xfefefe,0xc5bdb9,0xf2efec,0x333333
        dd 0xddd7cf,0x7887a6,0xfefefe,0x000000,0x7e7e7e
        assert $ - app_colors = SC_BASE_SIZE
        db SC_MAX_SIZE - SC_BASE_SIZE dup 0
        align 8
app_screen_readback:  rd SCREEN_READ_MAX_PIXELS
app_screen_owner:     dq 0
app_capture_width:    dd 0
app_capture_height:   dd 0
app_cursor_saved:       dq 0
app_cursor_saved_x:     dd 0
app_cursor_saved_y:     dd 0
app_cursor_saved_w:     dd 0
app_cursor_saved_h:     dd 0
app_cursor_input_x:     dd -1
app_cursor_input_y:     dd -1
app_cursor_dirty:       db 0
        align 4
app_cursor_background:  rd WINDOW_CURSOR_MAX * WINDOW_CURSOR_MAX
app_cursor_composite:   rd WINDOW_CURSOR_MAX * WINDOW_CURSOR_MAX
        align 8
app_cursor_serial:      dq 0
app_cursor_staging:     rd WINDOW_CURSOR_MAX * WINDOW_CURSOR_MAX
app_fullscreen_owner: dq 0
app_fullscreen_buffer: dq 0
app_fullscreen_width: dd 0
app_fullscreen_height: dd 0
app_fullscreen_mapped: dd 0
app_fullscreen_rows:  dd 0
app_fullscreen_visible: db 0
app_fullscreen_hidden: db 0
app_input_panel:      dq 0
app_clip_revision:    dq 0
app_paste_owner:      dq 0
app_paste_target:     dq 0
app_paste_tick:       dq 0
app_paste_page:       dq 0
app_paste_index:      dd 0
app_paste_left:       dd 0
app_clip_count:       dd 0
app_thread_id:        dd 0
app_task_host_rsp:    dq 0
app_task_host_rsp0:   dq 0
app_tasks_ready:      db 0
app_smp_enabled:      db 0
app_smp_reported:     db 0
app_window_dirty:    db 0
        align 8
app_smp_pending_cpu:  dq 0
app_smp_pending_id:   dd 0
        align 8
app_window_edge_read: dq 0
app_window_front:     dq 0
app_task_menu_tid:    dq 0
app_task_menu_x:      dd 0
app_task_menu_y:      dd 0
app_popup_selection:  dd 0
app_popup_point:      dd 0
app_popup_rows        dq 0
app_popup_icon        dq 0
app_popup_revision    dq 0
app_popup_width       dd 0
app_popup_count       dd 0
app_popup_height      dd 0
app_popup_argument    rb 24
app_window_order:     dq 0
app_window_drag_owner: dq 0
app_drag_saved:        dq 0
app_drag_mapped:       dd 0
app_drag_anchor_x:     dd 0
app_drag_anchor_y:     dd 0
app_drag_x:            dd 0
app_drag_y:            dd 0
app_drag_w:            dd 0
app_drag_h:            dd 0
app_drag_moved:        dd 0
app_drag_title_ink:    dd 0
app_drag_title_font:   dw 0
app_drag_title_valid:  db 0
        align 8
app_motion_maps:       dq 0
app_motion_colors:     dq 0
app_motion_capture:    dq 0
app_motion_probe:      dq 0
app_motion_stride:     dd 0
app_motion_repair:     db 0
app_motion_reseed:     dd 0
        align 8
app_motion_record:     dq 0
app_motion_lookup:     dq 0
app_motion_pitch:      dd 0
app_motion_plane:      dd 0
app_motion_bytes:      dd 0
app_motion_count:      dd 0
app_motion_next:       dd 0
app_motion_keys:       rd APP_MOTION_SLOTS
app_motion_slot:       dd 0
app_motion_omitted:    dd 0
app_motion_credit:     rd APP_MOTION_SLOTS
app_motion_gain:       rd (DISPLAY_MAX_HEIGHT+VIDEO_STRIPE_ROWS-1) shr VIDEO_STRIPE_SHIFT
app_motion_dx:         dd 0
app_motion_dy:         dd 0
app_motion_left:       dd 0
app_motion_right:      dd 0
app_motion_top:        dd 0
app_motion_bottom:     dd 0
app_motion_active:     db 0
app_motion_pending:    db 0
        align 8
app_window_shape_scratch: dq 0
app_window_shape_slots:   dq APP_WINDOW_LIMIT dup 0
app_window_shape_xmap:    dd DISPLAY_MAX_WIDTH dup 0
app_skin_sources:    rq 6
app_skin_buttons:    rd 2
app_skin_tile_width: rd 2
app_skin_margins:    dq 0
app_skin_decoded:    rb SKIN_MAX_BYTES
app_skin_input:      rb SKIN_MAX_BYTES+1
        align 16
acpi_info_records:   rb ACPI_INFO_LIMIT*ACPI_INFO_SIZE
acpi_info_count:     dd 0
        align 16
platform_aml_registry:    db 81920 dup 0
        align 8
app_skin_pixels:     rd 2 * SKIN_PIXELS
app_skin_title:      rd DISPLAY_MAX_WIDTH * APP_WINDOW_TITLE_H
app_window_row:      dd DISPLAY_MAX_WIDTH dup 0
app_use_xsave:       db 0
        align 64
app_task_host_fx:
        db APP_TASK_FX_SIZE dup 0
; Each task is 64-byte aligned. The final byte makes fasm2 emit the gap
; as zeros in one operation, instead of evaluating one operand per word.
app_surface_mapped:  dd APP_WINDOW_LIMIT dup 0
        align 16
app_cwd_encoded:     rb FS_PATH_MAX*2
app_cwd_slots:       rq APP_THREAD_LIMIT*APP_PROCESS_LIMIT
        align 64
app_task_slots:      rb APP_TASK_SIZE * APP_PROCESS_LIMIT - 1
                     db 0
app_aux_windows:     rb APP_AUX_WINDOW_SIZE * APP_AUX_WINDOW_LIMIT
app_paint_list:      rq APP_WINDOW_LIMIT
; New blockers + old upper windows + titles + sparse source updates.
app_window_covers:   rd 4*(3*APP_WINDOW_LIMIT+APP_DAMAGE_LIMIT)
app_saved_covers:    rd 4*APP_WINDOW_LIMIT
app_old_rects:       rd 4*APP_WINDOW_LIMIT
app_old_owners:      rb 16*APP_WINDOW_LIMIT ; TID, mode, signed layer
app_title_rects:     rd 4*APP_WINDOW_LIMIT
app_title_bytes:     dd 0
        align 8
app_scale_pixels:    dq 0
app_scale_left:      dd 0
app_scale_top:       dd 0
app_scale_width:     dd 0
app_scale_height:    dd 0
app_scale_columns:   dd 0
app_scale_rows:      dd 0
app_scale_map:       rd DISPLAY_MAX_WIDTH
app_scale_active:    db 0
        align 8
app_replay_grab:     dq 0
app_old_bytes:       dd 0
app_base_mapped:     dd 0
app_base_stride:     dd 0
app_base_width:      dd 0
app_base_height:     dd 0
app_overlay_rects:   rd 5*APP_OVERLAY_LIMIT
app_overlay_count:   dd 0
app_overlay_used:    dd 0
app_overlay_mapped:  dd 0
app_overlay_width:   dd 0
app_overlay_height:  dd 0
app_overlay_changed: db 0
app_overlay_kept:    db 0
app_replaying:       db 0
        align 8
app_button_tid:      rq APP_WINDOW_LIMIT
app_button_list:     rq APP_WINDOW_LIMIT
app_button_count:    dq 0
app_shared_slots:    db MM_NATIVE_SHARED_SLOTS * APP_SHARED_SLOT_BYTES dup 0
        align 8
app_sized_regions:   db MM_NATIVE_REGION_SLOTS * APP_SIZED_REGION_BYTES dup 0
app_pipe_next:     dq 2          ; first pair is 4/5, reserve stdio 0..2
app_pipe_buckets:  dq APP_ENDPOINT_BUCKETS dup 0
app_library_next:  dq 0
app_library_stages: dq MM_NATIVE_LIBRARY_SLOTS * 2 dup 0
app_library_cache: rb APP_LIBRARY_CACHE_LIMIT * APP_LIBRARY_CACHE_BYTES - 1
                   db 0
app_library_images: rb MM_NATIVE_LIBRARY_SLOTS * APP_LIBRARY_INLINE - 1
                    db 0
app_library_paths: db MM_NATIVE_LIBRARY_SLOTS * FS_PATH_MAX dup 0
app_library_tx_mask: dd 0
include '../drivers/serial/uart-service-data.inc'
include '../drivers/sensors/it87-state.inc'
include '../drivers/sensors/winbond-state.inc'
include '../drivers/sensors/uguru-state.inc'
include '../net/data.inc'
        db (4096 - (($ - app_data_start) and 4095)) and 4095 dup 0
end if
app_data_end:

if (app_data_end - app_data_start) mod 4096
        display "app data block is not page aligned", 13, 10
        err
end if
if app_syscall_stack_top - app_data_start <> APP_DATA_PAGES_TOTAL * 4096
        display "app data budget changed from the frozen 22 pages", 13, 10
        err
end if
if (app_pages - app_data_start) <> 4096
        display "the frame array must start at the second page", 13, 10
        err
end if
if (app_bounce - app_data_start) <> 3 * 4096
        display "the bounce page must be the fourth page", 13, 10
        err
end if
if (app_echo_save - app_data_start) <> 4 * 4096
        display "the echo save must start at the fifth page", 13, 10
        err
end if
if (app_fs_snapshot - app_data_start) <> 20 * 4096
        display "the fsprobe snapshot must be the twenty-first page", 13, 10
        err
end if
if (app_syscall_stack - app_data_start) <> 21 * 4096
        display "the syscall stack must be the last page", 13, 10
        err
end if
if ~ defined K64_RUNTIME
        if app_syscall_stack_top <> app_data_end
                display "the syscall stack top must close the region", 13, 10
                err
        end if
end if
if app_syscall_stack_top and 15
        display "the syscall stack top must be 16 byte aligned", 13, 10
        err
end if
if app_resolve_rec - app_data_start <> 176
        display "app_resolve_rec must sit at +176", 13, 10
        err
end if
if app_stat_buf - app_data_start <> 240
        display "app_stat_buf must sit at +240", 13, 10
        err
end if
