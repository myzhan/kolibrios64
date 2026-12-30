;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; All mutable data of the desktop module, the last bytes it emits.
;;
;; The region starts and ends 4 KiB aligned, every byte is really emitted
;; (dq 0 / dq ... dup 0, never rb) and starts as zero, so the flat binary
;; carries the whole block and the layout test can prove it. The labels
;; are public facts: the gdbstub smoke reads desktop_test_selftest_mask,
;; desktop_test_stage, desktop_test_keys and desktop_test_cursor_x/y
;; straight out of guest memory.
;;
;; The sprite pattern and the title text are constants and live in
;; cursor.inc / echo.inc (code side), the same split the video module
;; uses for its font: the data region stays all zero at load time.
;; The save/draw buffers hold packed BGRX dwords, one dword per sprite
;; pixel, exactly the compact layout video_blit_rect consumes and
;; video_readback_rect produces (12 dword rows of 18).
;;

align DESKTOP_DATA_ALIGN
desktop_data_start:

desktop_state:              dq 0        ; desktop_init succeeded once
desktop_test_selftest_mask: dq 0        ; failed leg bits, 0 on success
desktop_test_stage:         dq 0        ; host handshake, ends at 5
desktop_test_keys:          dq 0        ; echoed printable chars, frozen at 2
desktop_test_cursor_x:      dq 0        ; clamped cursor X evidence, frozen 557
desktop_test_cursor_y:      dq 0        ; clamped cursor Y evidence, frozen 411
desktop_cursor_x:           dq 0        ; the drawn cursor position X
desktop_cursor_y:           dq 0        ; the drawn cursor position Y
desktop_echo_col:           dq 0        ; echo text column, 0..125
desktop_echo_row:           dq 0        ; echo text row, 0..44 (44 = full)
desktop_echo_drops:         dq 0        ; chars dropped on a full screen
desktop_kbd_consumed:       dq 0        ; private input buffer consumed index
desktop_echo_char:          dq 0        ; one char scratch cell for video_puts
; task 102: the foundation GUI frame evidence handshake lives in the
; first reserved slot: 1 = pattern frame ready, host captures it and
; writes 2 = release, the guest then publishes 3 = done. The desktop
; module itself never touches it; the layout and size stay frozen.
desktop_gui_frame_stage:    dq 0        ; foundation GUI frame handshake
desktop_reserved:           dq 4 dup 0  ; 112..143, keep the buffers aligned

; the cursor background save and the composited draw buffer, each one
; packed sprite rectangle: DESKTOP_SPRITE_BYTES dwords of BGRX
desktop_cursor_save:        dd DESKTOP_SPRITE_BYTES dup 0
desktop_cursor_draw:        dd DESKTOP_SPRITE_BYTES dup 0

; diagnostics, ASCII only, printed on the failure path only
msg_desktop_selftest  db 'K64-DESKTOP-SELFTEST failed legs = ', 0
msg_desktop_nl        db 13, 10, 0

; one alignment byte: the v1 messages end at 1911, the v2 qword block
; is pinned to the 8 byte boundary 1912
        db 0

; DESKTOP-v2 state, appended AFTER the frozen v1 block (0..1911):
; the private button edge memory, the menu flag, the launch request
; label task 125 wires to the loader, and the two click evidences
desktop_prev_buttons:         dq 0      ; 1912, input_mouse_buttons & 1 edge memory
desktop_menu_flag:            dq 0      ; 1920, 1 while the menu is drawn
desktop_app_launch_requested: dq 0      ; 1928, CHIP-8 entry clicked (task 125)
desktop_test_clicks:          dq 0      ; 1936, press edges, frozen 1 after ST
desktop_test_menu_opens:      dq 0      ; 1944, menu opens, frozen 0 after ST

; task 125 evidence, appended AFTER the frozen v2 qwords: the start
; button and CHIP-8 entry press edges, the app_launch invocations and
; the clean teardowns (a relaunch after ESC advances them again)
desktop_test_start_clicks:    dq 0      ; 1952, start button press edges
desktop_test_entry_clicks:    dq 0      ; 1960, CHIP-8 entry press edges
desktop_test_app_runs:        dq 0      ; 1968, app_launch invocations
desktop_test_app_exits:       dq 0      ; 1976, clean app teardowns

; page 1 tail padding, emitted as data so every zero byte stays real
        db (DESKTOP_PAGE_SIZE - (($ - desktop_data_start) and (DESKTOP_PAGE_SIZE - 1))) and (DESKTOP_PAGE_SIZE - 1) dup 0

; data page 2: the menu background save, one packed BGRX dword per
; pixel of the frozen (0,32,200,34) rectangle, exactly the compact
; layout video_readback_rect produces and video_blit_rect consumes
desktop_menu_save:            dd (DESKTOP_MENU_W * DESKTOP_MENU_ACTIVE_H) dup 0

; tail padding, emitted as data so the file keeps every zero byte
        db (DESKTOP_PAGE_SIZE - (($ - desktop_data_start) and (DESKTOP_PAGE_SIZE - 1))) and (DESKTOP_PAGE_SIZE - 1) dup 0
if defined K64_RUNTIME
        align 8
desktop_notices: rb NOTICE_SLOTS * NOTICE_BYTES
desktop_notice_scratch: rb NOTICE_BYTES
desktop_notice_request: rb NOTICE_REQ_TEXT + NOTICE_TEXT_MAX
desktop_notice_serial: rq 1
classic_unavailable:   dq 0
classic_last_shortcut: dq 0
classic_shortcut_tick: dq 0
classic_clock_next:    dq 0
classic_clock_minute:  dd -1
classic_clock_text:    db '00:00', 0
        align 4
classic_page:          dd 0
classic_depth:         dd 0
classic_hover_point:   dd -1
classic_parents:       dd CLASSIC_MENU_PANELS - 1 dup 0
align 8
classic_selection:     dq CLASSIC_MENU_PANELS dup 0
align 8
desktop_saver_interval dq 0
desktop_saver_deadline dq 0
desktop_saver_last     dq 0
desktop_saver_pid      dq 0
desktop_saver_program  db FS_PATH_MAX dup 0
desktop_saver_text     db DESKTOP_SYSTEM_INI_CAP+1 dup 0
desktop_saver_ready    db 0
desktop_language       db 0
desktop_font_height    db 16
desktop_font_smoothing db 0
desktop_lba_flag       db 0
desktop_pci_access     db 1
align 8
include '../drivers/audio/state.inc'
desktop_background_buffer dq 0
desktop_background_active db 0
align 4
desktop_tile_width dd 0
desktop_tile_height dd 0
desktop_background_header dd BACKGROUND_HEADER_BYTES / 4 dup 0
align 8
desktop_hotkey_table dd HOTKEY_MAGIC, HOTKEY_LIMIT
        db HOTKEY_TABLE_BYTES - 8 dup 0
desktop_hotkey_stage db HOTKEY_TABLE_BYTES + 1 dup 0
align 8
desktop_hotkey_owner dq 0
desktop_hotkey_captured dd 0
desktop_hotkey_mods dd 0
desktop_super_down dd 0
desktop_super_used db 0
desktop_layout_pending db 0
desktop_switch_release_pending db 0
align 8
desktop_switch_release_at dd 0
desktop_switch_count dd 0
desktop_switch_index dd 0
desktop_switch_tid dq 0
desktop_switch_commit_tid dq 0
desktop_switch_list dq APP_WINDOW_LIMIT dup 0
desktop_hotkey_read dd 0
desktop_hotkey_write dd 0
desktop_hotkey_capture_mode db 0
desktop_hotkey_queue db HOTKEY_QUEUE_SIZE dup 0
desktop_hotkey_down db HOTKEY_KEY_COUNT dup 0
align 4
desktop_angles dd HOT_ANGLES_WIDE_MAGIC, HOT_ANGLES_OFF, 57, 10
repeat HOT_ANGLES_COUNT
        db '/PROGRAMS/HACONFIG.BIN',0
        db HOT_ANGLES_WIDE_ACTION_BYTES-23 dup 0
end repeat
desktop_angles_stage db HOT_ANGLES_WIDE_BYTES+1 dup 0
align 4
desktop_angle_x dd 0
desktop_angle_y dd 0
desktop_angle_state db 0
include 'dock-data.inc'
include 'icon-settings-data.inc'
align 8
desktop_taskbar dd TASKBAR_MAGIC,TASKBAR_DEFAULT,TASKBAR_DEFAULT_HEIGHT,4,3,0
; Original INI-only values are outside the 24-byte BarsCfg record.
desktop_bar_bottom_offset dd 3
desktop_bar_show_apps dd 1
desktop_bar_show_desktop dd 1
desktop_bar_width_request dd 0
desktop_bar_w dd DESKTOP_SCREEN_W
desktop_bar_folded dd 0            ; -1 left, +1 right
desktop_bar_first dd 0
desktop_bar_capacity dd APP_PROCESS_LIMIT
desktop_bar_slots dd APP_PROCESS_LIMIT
desktop_bar_tasks_left dd APP_WINDOW_TASK_X
desktop_bar_task_step dd 78
desktop_bar_palette:
desktop_bar_menu_color dd 0x006400
desktop_bar_clean_color dd 0x0080ff
desktop_bar_clock_color dd 0x0080ff
desktop_bar_cpu_color dd 0x3cb05c
desktop_bar_idle_color dd 0xb02326
desktop_bar_lang_color dd 0x0080ff
desktop_bar_page_color dd 0xffffff
desktop_bar_text_color dd 0xffffff
desktop_bar_switch_color dd 0xff8000
desktop_bar_fold_color dd 0x687796
; Snapshot the initial INI defaults once, before the first disk read.
desktop_bar_defaults db (TASKBAR_KEYBOARD+16+36) dup 0
desktop_taskbar_text db TASKBAR_INI_CAP+1 dup 0
desktop_taskbar_stage db TASKBAR_BYTES+1 dup 0
desktop_clock_program db FS_PATH_MAX dup 0
desktop_monitor_program db FS_PATH_MAX dup 0
desktop_run_program db FS_PATH_MAX dup 0
desktop_end_program db FS_PATH_MAX dup 0
desktop_menu_program db FS_PATH_MAX dup 0
desktop_shot_program db FS_PATH_MAX dup 0
desktop_mouse_program db FS_PATH_MAX dup 0
align 8
desktop_menu_pid dq 0
desktop_menu_original db 0
desktop_menu_argument db 25 dup 0
align 4
classic_shortcut_step dd CLASSIC_CELL
classic_menu_left dd CLASSIC_MENU_X
classic_menu_row_h dd CLASSIC_ROW_H
desktop_bar_x dd 0
desktop_bar_inset_y dd 0
desktop_bar_y dd CLASSIC_BAR_Y
desktop_bar_h dd TASKBAR_DEFAULT_HEIGHT
desktop_bar_button_y dd CLASSIC_BAR_Y+3
desktop_bar_button_h dd 22
desktop_bar_label_y dd CLASSIC_BAR_Y+9
desktop_work_top dd 0
desktop_work_bottom dd CLASSIC_BAR_Y
desktop_keyboard_layout dd KEYBOARD_EN
desktop_keyboard_cycle_keys db KEYBOARD_EN,KEYBOARD_RU,-1
desktop_keyboard_alt_keys db KEYBOARD_EN,KEYBOARD_RU,KEYBOARD_UA,KEYBOARD_DE,KEYBOARD_FR,KEYBOARD_ET,KEYBOARD_FI,KEYBOARD_IT,KEYBOARD_BE,-1
desktop_menu_key_pending db 0
align 8
desktop_idle_start dq 0
desktop_tick_cycles      dq 0
desktop_service_deadline dq 0
desktop_service_count    dd 0
desktop_wake_count       dd 0
desktop_burst            db 0
desktop_fast_timer       db 0
desktop_display_wake     db 0
desktop_subticks         db 0
desktop_scene_changed    db 0
desktop_frame_pending    db 0
align 8
desktop_idle_tsc dq 0
desktop_cpu_next_tick dq 0
desktop_cpu_last_tsc dq 0
desktop_cpu_last_idle dq 0
desktop_cpu_last_ap dq 0
desktop_cpu_last_count dd 0
desktop_cpu_percent dd 0
        db (DESKTOP_PAGE_SIZE - (($ - desktop_data_start) and (DESKTOP_PAGE_SIZE - 1))) and (DESKTOP_PAGE_SIZE - 1) dup 0
end if
desktop_data_end:

if (desktop_data_start and (DESKTOP_DATA_ALIGN - 1)) <> 0
        err 'the desktop data region must start page aligned'
end if
if (desktop_data_end - desktop_data_start) mod DESKTOP_PAGE_SIZE
        err 'the desktop data region must end page aligned'
end if
if desktop_state - desktop_data_start <> DESKTOP_DATA_OFF_STATE
        err 'DESKTOP data state label offset'
end if
if desktop_test_selftest_mask - desktop_data_start <> DESKTOP_DATA_OFF_TEST_MASK
        err 'DESKTOP data selftest mask label offset'
end if
if desktop_test_stage - desktop_data_start <> DESKTOP_DATA_OFF_TEST_STAGE
        err 'DESKTOP data handshake stage label offset'
end if
if desktop_test_keys - desktop_data_start <> DESKTOP_DATA_OFF_TEST_KEYS
        err 'DESKTOP data echoed keys label offset'
end if
if desktop_test_cursor_x - desktop_data_start <> DESKTOP_DATA_OFF_TEST_CURSOR_X
        err 'DESKTOP data cursor X evidence label offset'
end if
if desktop_test_cursor_y - desktop_data_start <> DESKTOP_DATA_OFF_TEST_CURSOR_Y
        err 'DESKTOP data cursor Y evidence label offset'
end if
if desktop_cursor_x - desktop_data_start <> DESKTOP_DATA_OFF_CURSOR_X
        err 'DESKTOP data cursor X label offset'
end if
if desktop_cursor_y - desktop_data_start <> DESKTOP_DATA_OFF_CURSOR_Y
        err 'DESKTOP data cursor Y label offset'
end if
if desktop_echo_col - desktop_data_start <> DESKTOP_DATA_OFF_ECHO_COL
        err 'DESKTOP data echo column label offset'
end if
if desktop_echo_row - desktop_data_start <> DESKTOP_DATA_OFF_ECHO_ROW
        err 'DESKTOP data echo row label offset'
end if
if desktop_echo_drops - desktop_data_start <> DESKTOP_DATA_OFF_ECHO_DROPS
        err 'DESKTOP data echo drop count label offset'
end if
if desktop_kbd_consumed - desktop_data_start <> DESKTOP_DATA_OFF_KBD_CONSUMED
        err 'DESKTOP data consumed index label offset'
end if
if desktop_echo_char - desktop_data_start <> DESKTOP_DATA_OFF_ECHO_CHAR
        err 'DESKTOP data echo scratch label offset'
end if
if desktop_gui_frame_stage - desktop_data_start <> DESKTOP_DATA_OFF_GUI_FRAME
        err 'DESKTOP data GUI frame handshake label offset'
end if
if desktop_cursor_save - desktop_data_start <> DESKTOP_DATA_OFF_CURSOR_SAVE
        err 'DESKTOP data cursor save buffer label offset'
end if
if desktop_cursor_draw - desktop_data_start <> DESKTOP_DATA_OFF_CURSOR_DRAW
        err 'DESKTOP data cursor draw buffer label offset'
end if
if msg_desktop_selftest - desktop_data_start <> DESKTOP_DATA_OFF_MESSAGES
        err 'the DESKTOP messages must follow the draw buffer'
end if
if desktop_prev_buttons - desktop_data_start <> DESKTOP_DATA_OFF_PREV_BUTTONS
        err 'DESKTOP v2 prev_buttons label offset'
end if
if desktop_menu_flag - desktop_data_start <> DESKTOP_DATA_OFF_MENU_FLAG
        err 'DESKTOP v2 menu flag label offset'
end if
if desktop_app_launch_requested - desktop_data_start <> DESKTOP_DATA_OFF_APP_LAUNCH
        err 'DESKTOP v2 launch request label offset'
end if
if desktop_test_clicks - desktop_data_start <> DESKTOP_DATA_OFF_TEST_CLICKS
        err 'DESKTOP v2 click evidence label offset'
end if
if desktop_test_menu_opens - desktop_data_start <> DESKTOP_DATA_OFF_TEST_MENU_OPENS
        err 'DESKTOP v2 menu open evidence label offset'
end if
if desktop_test_start_clicks - desktop_data_start <> DESKTOP_DATA_OFF_TEST_START_CLICKS
        err 'DESKTOP task 125 start click evidence label offset'
end if
if desktop_test_entry_clicks - desktop_data_start <> DESKTOP_DATA_OFF_TEST_ENTRY_CLICKS
        err 'DESKTOP task 125 entry click evidence label offset'
end if
if desktop_test_app_runs - desktop_data_start <> DESKTOP_DATA_OFF_TEST_APP_RUNS
        err 'DESKTOP task 125 app run evidence label offset'
end if
if desktop_test_app_exits - desktop_data_start <> DESKTOP_DATA_OFF_TEST_APP_EXITS
        err 'DESKTOP task 125 app exit evidence label offset'
end if
if desktop_menu_save - desktop_data_start <> DESKTOP_DATA_OFF_MENU_SAVE
        err 'the DESKTOP v2 menu save must own data page 2'
end if
if ~ defined K64_RUNTIME & desktop_data_end - desktop_data_start <> DESKTOP_DATA_PAGES * DESKTOP_PAGE_SIZE
        err 'the DESKTOP v2 data region is exactly 8 pages'
end if
if desktop_data_end <= desktop_data_start
        err 'the desktop data region must not be empty'
end if
