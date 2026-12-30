;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Desktop shell: bring-up gate, the bounded handshake wait, the
;; main-loop pump and the resident event loop.
;;
;; The normal kernel polls host controllers on timer wakeup. In the
;; smoke kernel the timer stays masked and the debugger posts events
;; through the input mailbox. Drawing stays in the desktop loop.

; ------------------------------------------------------------------
; bring-up gate
; in
; nothing; the video module must have initialised
; out
; eax = DESKTOP_OK, or DESKTOP_ENOTSUP when the framebuffer is not
; ready or the geometry is not the frozen 1024x768 reference (the
; foundation turns that into the non fatal K64-DESKTOP-SKIP)
; ------------------------------------------------------------------

desktop_init:
        desktop_enter
        cld
        cmp     dword [video_fb_state + VIDEO_FB_STATE.ready], 0
        je      .notsup
        cmp     dword [video_fb_state + VIDEO_FB_STATE.width], DESKTOP_SCREEN_W
        jne     .notsup
        cmp     dword [video_fb_state + VIDEO_FB_STATE.height], DESKTOP_SCREEN_H
        jne     .notsup
        mov     qword [desktop_state], 1
        xor     eax, eax
        desktop_leave
        ret
.notsup:
        mov     eax, DESKTOP_ENOTSUP
        desktop_leave
        ret

; ------------------------------------------------------------------
; wait until a public counter reaches a target, in bounded chunks
; in
; rcx = counter address, rdx = target
; out
; eax = DESKTOP_OK or DESKTOP_EIO; IF is 0 on return
; every round pumps the echo/cursor first, so the counter the host
; watches advances inside the wait; the interrupt window itself goes
; through the exported irq_sti_wait, never a private STI
; ------------------------------------------------------------------

desktop_wait_count:
        desktop_enter
        cld
        mov     r12, rcx
        mov     r13, rdx
        mov     r14d, DESKTOP_POLL_ROUNDS
.loop:
        call    desktop_pump
        cmp     [r12], r13
        jae     .ok
        xor     ecx, ecx
        mov     rdx, DESKTOP_POLL_CHUNK
        mov     r8d, 1
        call    irq_sti_wait
        dec     r14d
        jnz     .loop
        mov     eax, DESKTOP_EIO
        desktop_leave
        ret
.ok:
        xor     eax, eax
        desktop_leave
        ret

; ------------------------------------------------------------------
; the main-loop redraw pass, DESKTOP-v2 frozen order:
;   1. restore the cursor OLD position (blit of the save buffer)
;   2. desktop_click_pump: the menu / taskbar click operations
;   3. desktop_echo_pump: consume the new key buffer entries
;   4. place the cursor at the NEW position (save + composite + draw)
; The clamp/evidence publication mirrors desktop_cursor_sync, which
; stays frozen for the app POLL path. Task 143 (DEFECT-1): EVERY pass
; restores the OLD sprite first, stationary included, so no readback
; save (menu_open / cursor_place) ever captures a live cursor; a menu
; redraw under a stationary cursor also forces the re-place
; (click_pump returns eax = 1).
; in
; nothing; runs with IF = 0 (self test wait or resident loop context)
; out
; eax = DESKTOP_OK
; ------------------------------------------------------------------

desktop_pump:
if defined K64_RUNTIME
        desktop_enter
        call    desktop_notify_expire
        cmp     byte [desktop_menu_key_pending],0
        je      .dock
        mov     byte [desktop_menu_key_pending],0
        ; Starting a task immediately raises its window. Suspend the old
        ; focus before launch so @MENU does not receive its own dismissal.
        call    app_window_suspend_input
        call    desktop_classic_toggle_state
        or      byte [app_window_dirty],APP_OVERLAY
.dock:
        call    desktop_dock_update
        call    app_window_pump
        cmp     qword [desktop_menu_flag], 0
        jne     .menu_keys
        cmp     qword [app_window_front], 0
        je      .discard_keys
        jmp     .done
.menu_keys:
        call    desktop_classic_menu_keys
        jmp     .done
.discard_keys:
        mov     rax, [input_kbd_used]
        mov     [input_kbd_head], rax
.done:
        xor     eax, eax
        desktop_leave
        ret
else
        desktop_enter
        cld
        ; clamp the accumulated input coordinates, publish the evidence
        mov     r12, [input_mouse_x]
        cmp     r12, DESKTOP_CURSOR_XMAX
        jbe     .x_ok
        mov     r12, DESKTOP_CURSOR_XMAX
.x_ok:
        mov     r13, [input_mouse_y]
        cmp     r13, DESKTOP_CURSOR_YMAX
        jbe     .y_ok
        mov     r13, DESKTOP_CURSOR_YMAX
.y_ok:
        mov     [desktop_test_cursor_x], r12
        mov     [desktop_test_cursor_y], r13
        xor     r14d, r14d              ; redraw-needed flag
        cmp     r12, [desktop_cursor_x]
        jne     .moved
        cmp     r13, [desktop_cursor_y]
        jne     .moved
        ; task 143 (DEFECT-1): the stationary path FALLS THROUGH to the
        ; OLD restore as well. A start press with a stationary cursor
        ; opens the menu: menu_open's readback and the place readback
        ; below must never capture the live sprite (the task-125 gate
        ; only covered the menu-CLOSE sister). Restoring first keeps
        ; EVERY readback save sprite-free; the forced re-place is
        ; pixel-neutral because the cursor is drawn last.
.moved:
        mov     r14d, 1
        ; 1. restore the background under the OLD position first
        lea     rcx, [desktop_cursor_save]
        mov     rdx, [desktop_cursor_x]
        mov     r8, [desktop_cursor_y]
        mov     r9d, DESKTOP_SPRITE_W
        mov     dword [rsp+32], DESKTOP_SPRITE_H
        call    video_blit_rect
.restored:
        ; 2. the menu / taskbar click operations
        call    desktop_click_pump
        or      r14d, eax
        ; 3. the keyboard echo
        call    desktop_echo_pump
        ; 4. save + composite + draw at the NEW position
        test    r14d, r14d
        jz      .out
        mov     rcx, r12
        mov     rdx, r13
        call    desktop_cursor_place
        mov     [desktop_cursor_x], r12
        mov     [desktop_cursor_y], r13
.out:
        xor     eax, eax
        desktop_leave
        ret
end if

; ------------------------------------------------------------------
; the resident event loop, the normal end of a successful boot
; in
; nothing; desktop_selftest must have succeeded in smoke builds (LVT
; timer masked, IF = 0, all counters frozen)
; out
; never returns
; ------------------------------------------------------------------

desktop_run:
        desktop_enter
        cld
        cli
        ; The runtime arms the desktop timer after device initialization.
        mov     rax, DESKTOP_LAPIC_VA
if defined K64_RUNTIME
        lapic_write rax, DESKTOP_LAPIC_LVT_TIMER, DESKTOP_LVT_MASK
else
        mov     dword [rax + DESKTOP_LAPIC_LVT_TIMER], DESKTOP_LVT_MASK
end if
if defined K64_RUNTIME
        call    sb16_init               ; reserve low ISA DMA memory before apps run
        call    app_runtime_init
        call    fsys_start_system_dir_search
        call    net_init
        call    net_configure_boot
        mov     rax, [input_mouse_edge_write]
        mov     [app_window_edge_read], rax
        call    video_gpu_init
        call    cfl_init
        cmp     byte [xhci_online],0
        je      .usb_secondary
        call    xhci_hid_start
        mov     byte [xhci_ports_live],1
.usb_secondary:
        cmp     byte [xhci2.xhci_online],0
        je      .usb_started
        call    xhci2.xhci_hid_start
        mov     byte [xhci2.xhci_ports_live],1
.usb_started:
        call    desktop_background_restore
        call    pcm_volume_restore
        call    desktop_hotkey_restore
        call    desktop_angles_restore
        call    desktop_keyboard_restore
        call    desktop_taskbar_ini_restore
        call    desktop_taskbar_restore
        call    desktop_dock_restore
        call    desktop_icons_restore
        call    desktop_fixed_restore
        call    desktop_setup_restore
        ; A verified Coffee Lake primary plane already scans out at the
        ; monitor's resolution. Match it before starting any applications.
        call    video_boot_desktop
        call    desktop_saver_configure
        call    desktop_start_timer
        call    desktop_start_autorun
        movzx   r15d, byte [input_usb_devices]
        ; The first desktop frame is submitted by the running input loop.
        mov     byte [video_gpu_dirty], 1
end if
.loop:
if defined K64_RUNTIME
        call    desktop_read_tsc
        mov     [desktop_idle_start],rax
        mov     byte [desktop_display_wake],0
else
        pause
        call    input_test_pointer_poll
end if
if defined K64_RUNTIME
        sti
        hlt
        cli
        call    desktop_read_tsc
        sub     rax,[desktop_idle_start]
        add     [desktop_idle_tsc],rax
        cmp     byte [desktop_display_wake],0
        je      .service
        call    desktop_frame_wake
        jnc     .loop
.service:
        call    app_idle_sample
        call    i2chid_poll
        call    serial_mouse_poll
        call    serial_uart_pump
        call    fs_usb_poll
        call    xhci_poll
        call    xhci2.xhci_poll
        call    net_usb_refresh
        call    fs_sdhci_poll
        call    fs_ahci_poll
        call    atapi_poll_events
        call    fsys_poll_system_dir_search
        cmp     r15b, [input_usb_devices]
        je      .input_ready
        movzx   r15d, byte [input_usb_devices]
        mov     byte [app_window_dirty], 1
.input_ready:
end if
        call    desktop_pump
        ; task 125: consume a CHIP-8 launch request in the same IF = 0
        ; window (click mode: publish the APP_RUNNING/APP_EXIT stages)
        mov     ecx, 1
        call    desktop_launch_pump
if defined K64_RUNTIME
        ; Present an already due, captured drag before dispatching a
        ; potentially CPU-bound user slice. Release and resize stay on
        ; the normal path so their events and geometry remain ordered.
        cmp     dword [app_drag_moved],0
        je      .apps
        cmp     qword [app_window_drag_owner],0
        je      .apps
        cmp     byte [video_gpu_online],0
        jne     .apps
        call    desktop_frame_pass
.apps:
        call    desktop_hotkey_pump
        call    desktop_angles_pump
        call    desktop_saver_pump
        call    pc_speaker_tick
        call    hda_jack_tick
        call    pcm_pending              ; drain accepted PCM after its owner exits
        call    app_tasks_pump
        call    video_follow_pump
        call    desktop_cpu_meter_update
        call    desktop_classic_clock
        call    desktop_frame_pass
        call    net_pump
        call    tcp_input_drain
        call    net_frag_tick
        call    net_dhcp_tick
        call    net_ipv4ll_tick
        call    net_ping_tick
        call    net_pppoe_tick
        call    net_udp_tick
        call    net_tcp_tick
        call    video_gpu_pump
        call    cfl_poll
        call    cfl_flip_poll
        call    hda_dp_autostart
        call    hda_dp_poll
end if
        jmp     .loop

if defined K64_RUNTIME
desktop_start_autorun:
        sub     rsp,40+FS_STAT_SIZE
        ; An explicitly empty original list also overrides the native fallback.
        lea     rcx,[desktop_autorun_original]
        lea     rdx,[rsp+32]
        call    fs_stat
        cmp     eax,FS_ENOENT
        jne     .check
        lea     rcx,[desktop_autorun_config]
        lea     rdx,[rsp+32]
        call    fs_stat
.check:
        test    eax,eax
        jnz     .out
        test    byte [rsp+32+8],FS_ATTR_DIRECTORY
        jnz     .out
        cmp     qword [rsp+32],0
        je      .out
        lea     rcx,[desktop_launcher_original]
        lea     rdx,[rsp+32]
        call    fs_stat
        lea     rcx,[desktop_launcher_original]
        cmp     eax,FS_ENOENT
        jne     .start
        lea     rcx,[desktop_autorun_program]
.start:
        xor     edx,edx
        xor     r8d,r8d
        xor     r9d,r9d
        xor     r10d,r10d
        call    app_task_start_path
.out:
        add     rsp,40+FS_STAT_SIZE
        ret

desktop_autorun_original db '/SYS/SETTINGS/AUTORUN.DAT',0
desktop_launcher_original db '/SYS/LAUNCHER',0
desktop_autorun_config db '/SETTINGS/AUTORUN.DAT',0
desktop_autorun_program db '/PROGRAMS/LAUNCHER.BIN',0

include 'frame.inc'
include '../drivers/platform/lapic-desktop-timer.inc'
end if
