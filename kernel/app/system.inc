include 'put-image.inc'
include 'blitter.inc'
include 'draw-primitives.inc'
include 'draw-text.inc'
include 'background-read.inc'

; Original kernel/trunk/const.inc kernel_version. Build metadata is
; optional. Never advertise the release or ABI of the i386 distribution.
align 8
app_kernel_version:
if defined K64_RELEASE
        dd K64_RELEASE
else
        dd 0
end if
if defined K64_BUILD_TAG
        db K64_BUILD_TAG
else
        db 0
end if
        db 0                     ; minor
        dw 1                     ; K64APP01 v1.0
if defined K64_BUILD_COMMIT
        dd K64_BUILD_COMMIT
else
        dd 0
end if
        dw 0                     ; reserved
if defined K64_BUILD_OFFSET
        dw K64_BUILD_OFFSET
else
        dw 0
end if
assert $ - app_kernel_version = KERNEL_VERSION_SIZE

; Syscall 13: RDI operation, RSI/RDX arguments.
app_h_system:
        app_enter
        mov     r12, rcx
        mov     rax, [rcx + CPU_FRAME_RDI]
        cmp     rax,SYSTEM_DRAW_TEXT
        je      app_draw_text
        cmp     rax,SYSTEM_DRAW_NUMBER
        je      app_draw_text
        lea     rdx,[rax-SYSTEM_PUT_PIXEL]
        cmp     rdx,SYSTEM_DRAW_LINE-SYSTEM_PUT_PIXEL
        jbe     app_draw_primitive
        cmp     rax,SYSTEM_BLIT_BITMAP
        je      app_blitter
        cmp     rax,SYSTEM_PUT_IMAGE
        je      app_put_image
        cmp     rax,SYSTEM_NET_RECONFIGURE
        jne     .not_reconfigure
        call    net_reconfigure
        jmp     .signed
.not_reconfigure:
        cmp     rax,SYSTEM_DESKTOP_ICONS
        jne     .not_icons
        call    desktop_icons_request
        jmp     .out
.not_icons:
        cmp     rax,SYSTEM_TOUCHPAD_RELOAD
        jne     .not_touchpad
        call    desktop_touchpad_reload
        jmp     .out
.not_touchpad:
        cmp     rax,SYSTEM_INPUT_SESSION
        jne     .not_session
        call    app_input_session
        jmp     .out
.not_session:
        cmp     rax,SYSTEM_READ_KEY_TEXT
        je      app_h_read_key.text
        cmp     rax,SYSTEM_READ_KEY_EVENT
        je      app_h_read_key.event
        cmp     rax,SYSTEM_USB_HOST_STATUS
        je      .usb_host
        lea     rdx,[rax-SYSTEM_PPPOE_OPEN]
        cmp     rdx,SYSTEM_PPPOE_CLOSE-SYSTEM_PPPOE_OPEN
        ja      .not_pppoe
        call    app_h_pppoe
        jmp     .out
.not_pppoe:
        cmp     rax, SYSTEM_NET_ARP
        je      .network
        cmp     rax, SYSTEM_NET_DIAGNOSTICS
        je      .network
        cmp     rax, SYSTEM_NET_INTERFACES
        je      .network
        lea     rdx, [rax - SYSTEM_NET_DHCP_START]
        cmp     rdx, SYSTEM_NET_DHCP_STATUS - SYSTEM_NET_DHCP_START
        jbe     .dhcp
        movzx   edx, byte [net_dhcp_state]
        dec     edx
        cmp     edx, DHCP_REQUEST - DHCP_DISCOVER
        jbe     .no_new_network
        cmp     dword [net_ipv4], 0
        jne     .dispatch
.no_new_network:
        ; Bind/listen are also used by the loopback interface. Only
        ; operations requiring an external route wait for configuration.
        ; UDP checks the effective destination after resolving a connected peer.
        cmp     rax, SYSTEM_NET_ECHO
        je      .check_peer
        cmp     rax, SYSTEM_NET_PING
        je      .check_peer
        cmp     rax, SYSTEM_NET_TRACE
        je      .check_peer
        cmp     rax, SYSTEM_NET_TCP_CONNECT
        je      .check_peer
        cmp     rax, SYSTEM_NET_STREAM_CONNECT
        je      .check_peer
        cmp     rax, SYSTEM_NET_STREAM_OPEN
        jne     .dispatch
.check_peer:
        cmp     byte [r12 + CPU_FRAME_RSI], 127
        jne     .network_unavailable
.dispatch:
        lea     rdx,[rax-SYSTEM_NET_STREAM_BIND]
        cmp     rdx,SYSTEM_NET_STREAM_ENDPOINT-SYSTEM_NET_STREAM_BIND
        jbe     .tcp
        cmp     rax,SYSTEM_NET_DGRAM_BIND
        je      .udp
        cmp     rax,SYSTEM_NET_TCP_TRANSFER
        je      .tcp
        cmp     rax,SYSTEM_NET_DGRAM_TTL
        je      .udp
        cmp     rax,SYSTEM_NET_STREAM_TTL
        je      .tcp
        cmp     rax,SYSTEM_NET_DGRAM_CONNECT
        je      .udp
        cmp     rax,SYSTEM_NET_STREAM_PEEK
        je      .tcp
        cmp     rax,SYSTEM_NET_DGRAM_PEEK
        je      .udp
        lea     rdx,[rax-SYSTEM_NET_DGRAM_OPEN]
        cmp     rdx,SYSTEM_NET_DGRAM_CLOSE-SYSTEM_NET_DGRAM_OPEN
        jbe     .udp
        lea     rdx, [rax - SYSTEM_NET_TCP_LISTEN]
        cmp     rdx, SYSTEM_NET_TCP_ACCEPT - SYSTEM_NET_TCP_LISTEN
        jbe     .tcp_listen
        lea     rdx,[rax-SYSTEM_NET_STREAM_OPEN]
        cmp     rdx,SYSTEM_NET_STREAM_STATUS-SYSTEM_NET_STREAM_OPEN
        jbe     .tcp
        cmp     rax,SYSTEM_NET_TCP_STATUS
        je      .tcp
        lea     rdx, [rax - SYSTEM_NET_TCP_CONNECT]
        cmp     rdx, SYSTEM_NET_TCP_CLOSE - SYSTEM_NET_TCP_CONNECT
        jbe     .tcp
        cmp     rax,SYSTEM_POINTER_EXT
        jne     .wheel
        mov     rcx,[app_window_running]
        mov     edx,[rcx+window_ext_head]
        xor     eax,eax
        cmp     edx,[rcx+window_ext_tail]
        je      .out
        inc     dword [rcx+window_ext_head]
        and     edx,WINDOW_EXT_BUTTON_CAP-1
        shl     edx,4
        lea     rcx,[rcx+window_ext_queue+rdx]
        mov     edx,[rcx]
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     rdx,[rcx+8]
        mov     [r12+CPU_FRAME_R8],rdx
        mov     eax,[rcx+4]
        jmp     .out
.wheel:
        cmp     rax,SYSTEM_POINTER_WHEEL
        jne     .client_wheel
        ; gui/mouse.inc .msz, now shared by all threads of this window.
        xor     eax,eax
        mov     rcx,[app_window_running]
        cmp     rcx,[app_window_front]
        jne     .out
        cmp     qword [desktop_menu_flag],0
        jne     .out
        cmp     qword [app_task_menu_tid],0
        jne     .out
        xchg    eax,dword [input_mouse_scroll_v]
        jmp     .out
.client_wheel:
        cmp     rax,SYSTEM_POINTER_SCROLL
        je      .vertical_scroll
        cmp     rax,SYSTEM_POINTER_HSCROLL
        jne     .config
        mov     rcx,[app_window_running]
        add     rcx,window_hscroll
        jmp     .scroll
.vertical_scroll:
        mov     rcx,[app_window_running]
        add     rcx,window_scroll
.scroll:
        xor     eax,eax
        xchg    eax,[rcx]
        cdqe
        mov     edx,[rcx+4]
        mov     [r12+CPU_FRAME_RDX],rdx
        jmp     .out
.config:
        cmp     rax,SYSTEM_NOTICE_POST
        je      .notice_post
        cmp     rax,SYSTEM_NOTICE_UPDATE
        je      .notice_update
        cmp     rax,SYSTEM_NOTICE_CLOSE
        je      .notice_close
        cmp     rax,SYSTEM_NOTIFY
        jne     .aux_dir
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,[r12+CPU_FRAME_RDX]
        mov     r8,[r12+CPU_FRAME_R10]
        call    desktop_notify_post
        jmp     .signed
.notice_post:
        xor     edx,edx
        jmp     .notice_submit
.notice_update:
        mov     rdx,[r12+CPU_FRAME_RDX]
        test    rdx,rdx
        jz      .invalid
.notice_submit:
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    desktop_notice_submit
        jmp     .out
.notice_close:
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    desktop_notice_close
        jmp     .out
.aux_dir:
        cmp     rax,SYSTEM_BIND_DIRECTORY
        jne     .aux_legacy
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,[r12+CPU_FRAME_RDX]
        mov     r8,[r12+CPU_FRAME_R10]
        call    fsys_bind_directory
        jmp     .signed
.aux_legacy:
        cmp     rax,SYSTEM_FIND_AUX_DIR
        je      .find_aux_dir
        cmp     rax,SYSTEM_SET_AUX_DIR
        jne     .pointer_config
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    fsys_set_system_dir
        jmp     .signed
.find_aux_dir:
        call    fsys_find_system_dir
        jmp     .signed
.pointer_config:
        cmp     rax, SYSTEM_POINTER_CONFIG
        jne     .not_pointer_config
        mov     rcx,[r12+CPU_FRAME_RSI]
        cmp     rcx,POINTER_SETTING_COUNT
        jae     .invalid
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,-1
        jne     .pointer_value
        ; Return a PID, never the task address used internally for ownership.
        cmp     ecx,POINTER_NUMPAD
        je      .pad_owner
        cmp     ecx,POINTER_WRAP
        jne     .pointer_value
        mov     rax,[input_mad_mouse_owner]
        jmp     .owner_pid
.pad_owner:
        mov     rax,[input_numpad_owner]
.owner_pid:
        test    rax,rax
        jz      .return_owner
        mov     rax,[rax+task_pid]
.return_owner:
        mov     [r12+CPU_FRAME_RDX],rax
.pointer_value:
        call    input_pointer_config
        jmp     .signed
.not_pointer_config:
        cmp     rax, SYSTEM_CPU_DTS_INDEX
        je      .cpu_dts_index
        cmp     rax, SYSTEM_CPU_DTS
        je      .cpu_dts
        cmp     rax, SYSTEM_CPU_TCTL
        je      .cpu_tctl
        cmp     rax, SYSTEM_AMD_THERMAL
        je      .amd_thermal
        cmp     rax, SYSTEM_CPU_ONLINE
        je      .cpu_online
        cmp     rax, SYSTEM_DATE
        je      .date
        cmp     rax,SYSTEM_PROCESSES
        je      .processes
        cmp     rax,SYSTEM_PROCESS_DETAILS
        je      .process_details
        cmp     rax,SYSTEM_PROCESS_RUNTIME
        je      .process_runtime
        cmp     rax,SYSTEM_VOLUME_SPACE
        je      .volume_space
        cmp     rax,SYSTEM_VOLUME_LABEL
        je      .volume_label
        cmp     rax,SYSTEM_HOT_ANGLES
        je      .hot_angles
        cmp     rax,SYSTEM_GRAPHICS_INFO
        je      .graphics_info
        cmp     rax,SYSTEM_DISPLAY_MODE
        je      .display_mode
        cmp     rax,SYSTEM_DOCK
        je      .dock
        cmp     rax,SYSTEM_TASKBAR
        je      .taskbar_config
        cmp     rax,SYSTEM_KEYBOARD_LAYOUT
        je      .keyboard_layout
        cmp     rax,SYSTEM_KEYBOARD_MAP
        je      .keyboard_map
        cmp     rax,SYSTEM_NUMPAD_POINTER
        je      .numpad_pointer
        cmp     rax,SYSTEM_MAD_MOUSE
        je      .mad_mouse
        cmp     rax,SYSTEM_THREAD_INFO
        je      .thread_info
        cmp     rax,SYSTEM_DRIVER_POLL
        je      .service
        lea     rdx,[rax-SYSTEM_DRIVER_LOAD]
        cmp     rdx,SYSTEM_DRIVER_INFO-SYSTEM_DRIVER_LOAD
        jbe     .service
        cmp     rax,SYSTEM_TASK_SWITCHES
        je      .switches
        cmp     rax,SYSTEM_RAM_INFO
        je      .ram_info
        cmp     rax,SYSTEM_HIGH_MEMORY
        je      .high_memory
        cmp     rax,SYSTEM_MEMORY
        je      .memory
        cmp     rax,SYSTEM_UPTIME
        je      .uptime
        cmp     rax,SYSTEM_IDLE_CYCLES
        je      .idle_cycles
        cmp     rax,SYSTEM_RUNTIME_CLOCK
        je      .runtime_clock
        cmp     rax,SYSTEM_TSC_FREQUENCY
        je      .tsc_frequency
        cmp     rax,SYSTEM_BOARD_SENSORS
        je      .board_sensors
        cmp     rax,SYSTEM_SETUP
        je      .setup
        cmp     rax,SYSTEM_KERNEL_VERSION
        je      .kernel_version
        cmp     rax,SYSTEM_NATIVE_ABI
        je      .native_abi
        cmp     rax,SYSTEM_SOCKET_SNAPSHOT
        je      .record_snapshot
        cmp     rax,SYSTEM_ACPI_SNAPSHOT
        je      .record_snapshot
        cmp     rax,SYSTEM_DRIVER_SNAPSHOT
        je      .record_snapshot
        cmp     rax, SYSTEM_TERMINATE
        je      .terminate
        cmp     rax, SYSTEM_TIME
        je      .time
        cmp     rax, SYSTEM_SERIAL
        je      .serial
        cmp     rax, SYSTEM_RTC_SET
        je      .rtc_set
        cmp     rax,SYSTEM_BUS_DISCONNECT
        je      .bus_disconnect
        cmp     rax, SYSTEM_PCI_EXT_CAPS
        je      .pci_ext
        cmp     rax, SYSTEM_PCI_DETAILS
        je      .pci
        cmp     rax, SYSTEM_PCI_RESOURCES
        je      .pci
        cmp     rax, SYSTEM_PCI_NEXT
        je      .pci
        cmp     rax, SYSTEM_PCI_READ
        je      .pci_config
        cmp     rax, SYSTEM_PCI_WRITE
        je      .pci_config
        cmp     rax, SYSTEM_FULLSCREEN
        je      .fullscreen
        cmp     rax, SYSTEM_RAMDISK_READ
        je      .ramdisk
        cmp     rax, SYSTEM_RAMDISK_FLOPPY
        je      .floppy
        cmp     rax, SYSTEM_DISK_INFO
        je      .disk
        cmp     rax, SYSTEM_OPTICAL_TRAY
        je      .tray
        cmp     rax,SYSTEM_BATTERY
        je      .battery
        cmp     rax, SYSTEM_ATA_DIAG
        je      .ata_diag
        cmp     rax,SYSTEM_NVME_HEALTH
        je      .nvme_health
        cmp     rax, SYSTEM_READDIR_UTF8
        je      .readdir
        cmp     rax, SYSTEM_READDIR_UTF8_LONG
        je      .readdir
        cmp     rax, SYSTEM_CURSOR_LOAD
        je      .cursor_handle
        cmp     rax, SYSTEM_CURSOR_SELECT
        je      .cursor_handle
        cmp     rax, SYSTEM_CURSOR_DELETE
        je      .cursor_handle
        cmp     rax, SYSTEM_WINDOW_CURSOR
        je      .window_cursor
        cmp     rax, SYSTEM_WINDOW_PLACE
        je      .screen
        cmp     rax, SYSTEM_POINTER_WINDOW
        je      .screen
        cmp     rax, SYSTEM_SCREEN_PICK
        je      .screen
        cmp     rax, SYSTEM_SCREEN_OWNER
        je      .screen
        cmp     rax, SYSTEM_SCREEN_PIXEL
        je      .screen
        cmp     rax, SYSTEM_CENTER_POINTER
        je      .screen
        cmp     rax, SYSTEM_SET_WORKAREA
        je      .screen
        cmp     rax, SYSTEM_SCREEN_WORKAREA
        je      .screen
        cmp     rax, SYSTEM_SCREEN_READ_CLEAN
        je      .screen
        cmp     rax, SYSTEM_BACKGROUND
        je      .background
        cmp     rax, SYSTEM_POWER
        je      .power
        cmp     rax,SYSTEM_PCM_CAPTURE
        je      .pcm_capture
        cmp     rax,SYSTEM_PCM_WRITE
        je      .pcm_write
        cmp     rax,SYSTEM_HDA_DP
        je      .hda_dp
        cmp     rax,SYSTEM_HDA_INFO
        je      .hda_info
        cmp     rax,SYSTEM_PCM_PENDING
        je      .pcm_pending
        cmp     rax,SYSTEM_PCM_POSITION
        je      .pcm_position
        cmp     rax,SYSTEM_PCM_STOP
        je      .pcm_stop
        cmp     rax,SYSTEM_PCM_VOLUME
        je      .pcm_volume
        cmp     rax, SYSTEM_SPEAKER_SEQUENCE
        je      .sequence
        cmp     rax, SYSTEM_SPEAKER_CONTROL
        je      .speaker_control
        cmp     rax, SYSTEM_SPEAKER_NOTE
        je      .note
        cmp     rax, SYSTEM_MPU401
        je      .mpu401
        cmp     rax, SYSTEM_BACKGROUND_DAMAGE
        je      .background_damage
        cmp     rax, SYSTEM_BACKGROUND_REDRAW
        je      .background_redraw
        cmp     rax, SYSTEM_BACKGROUND_SET_PIXEL
        je      .background_read
        cmp     rax, SYSTEM_BACKGROUND_WRITE
        je      .background_read
        cmp     rax, SYSTEM_BACKGROUND_MODE
        je      .background_read
        cmp     rax, SYSTEM_BACKGROUND_PIXEL
        je      .background_read
        cmp     rax, SYSTEM_BACKGROUND_RECT
        je      .background_read
        cmp     rax, SYSTEM_BACKGROUND_ROW
        je      .background_row
        cmp     rax, SYSTEM_RELOAD_SAVER
        je      .reload_saver
        cmp     rax, SYSTEM_GET_BUTTON_STYLE
        je      .button_get
        cmp     rax, SYSTEM_SET_BUTTON_STYLE
        je      .button_set
        cmp     rax, SYSTEM_SKIN_MARGINS
        je      .skin_margins
        cmp     rax, SYSTEM_SET_SKIN_PATH
        je      .skin_path
        cmp     rax, SYSTEM_SET_SKIN
        je      .skin
        cmp     rax, SYSTEM_GET_COLORS
        je      .colors
        cmp     rax, SYSTEM_SET_COLORS
        je      .colors
        cmp     rax, SYSTEM_REFRESH_SCREEN
        je      .refresh_screen
        cmp     rax, SYSTEM_NET_ECHO
        je      .network
        cmp     rax, SYSTEM_NET_TRACE
        je      .network
        cmp     rax, SYSTEM_CONTROL_KEYS
        jne     .activity
        call    input_side_modifiers
        mov     edx,eax
        and     eax,63
        and     edx,INPUT_SIDE_LWIN or INPUT_SIDE_RWIN
        shl     edx,3
        or      eax,edx
        mov     edx,[input_kbd_mods]
        and     edx,INPUT_ACTIVITY_LOCKS
        shl     edx,2
        or      eax,edx
        jmp     .out
.activity:
        cmp     rax, SYSTEM_INPUT_ACTIVITY
        jne     .not_activity
        mov     rdx, [input_kbd_mods]
        and     edx,not INPUT_MOD_CTRL
        call    input_side_modifiers
        mov     [r12 + CPU_FRAME_R8],rax
        test    eax,12
        jz      .activity_ready
        or      edx,INPUT_MOD_CTRL
.activity_ready:
        mov     [r12 + CPU_FRAME_RDX], rdx
        mov     rax, [input_activity_sequence]
        jmp     .out
.not_activity:
        cmp     rax, SYSTEM_POINTER_BUTTONS
        je      .pointer_buttons
        cmp     rax, SYSTEM_POINTER_CLIENT
        je      .screen
        cmp     rax, SYSTEM_WINDOW_GEOMETRY
        je      .screen
        cmp     rax, SYSTEM_WINDOW_TITLE
        je      .screen
        cmp     rax, SYSTEM_WINDOW_VISIBLE
        je      .screen
        cmp     rax, SYSTEM_WINDOW_CONTROL
        je      .screen
        cmp     rax, SYSTEM_WINDOW_COMPOSITE
        je      .screen
        cmp     rax, SYSTEM_DIGITIZER_SAMPLE
        je      .screen
        cmp     rax, SYSTEM_WINDOW_SHAPE
        je      .window_shape
        cmp     rax, SYSTEM_WINDOW_CLOSE_EVENTS
        je      .window_close_events
        cmp     rax, SYSTEM_TMPDISK
        je      .tmpdisk
        cmp     rax, SYSTEM_VIRTDISK
        je      .virtdisk
        cmp     rax,SYSTEM_CLIP_CAPTURE
        je      .clipboard
        cmp     rax,SYSTEM_CLIP_PASTE_HOTKEY
        je      .clipboard
        cmp     rax,SYSTEM_CLIP_PUSH_BLOCK
        je      .clipboard
        cmp     rax,SYSTEM_CLIP_TYPED_SNAPSHOT
        je      .clipboard
        cmp     rax,SYSTEM_CLIP_POP_AT
        je      .clipboard
        cmp     rax,SYSTEM_CLIP_PUSH_TEXT
        je      .clipboard
        cmp     rax,SYSTEM_CLIP_SNAPSHOT
        je      .clipboard
        cmp     rax,SYSTEM_CLIP_SLICE
        je      .clipboard
        cmp     rax,SYSTEM_HEAP_RESIZE
        je      .workspace
        cmp     rax, SYSTEM_WORKSPACE
        je      .workspace
        cmp     rax, SYSTEM_HOTKEYS
        je      .hotkeys
        cmp     rax, SYSTEM_DEBUG_BYTE
        je      .debuglog
        cmp     rax, SYSTEM_DEBUG_READ
        je      .debuglog
        cmp     rax, SYSTEM_DEBUG_WRITE
        je      .debuglog
        sub     rax, SYSTEM_CLIP_COUNT
        cmp     rax, SYSTEM_CLIP_CLEAR - SYSTEM_CLIP_COUNT
        jbe     .clipboard
        sub     rax, SYSTEM_SCREEN_INFO - SYSTEM_CLIP_COUNT
        cmp     rax, SYSTEM_SCREEN_WINDOW - SYSTEM_SCREEN_INFO
        jbe     .screen
        sub     rax, SYSTEM_INPUT_PANEL - SYSTEM_SCREEN_INFO
        cmp     rax, SYSTEM_INPUT_TAP - SYSTEM_INPUT_PANEL
        jbe     .keypanel
        sub     rax, SYSTEM_NET_INFO - SYSTEM_INPUT_PANEL
        cmp     rax, SYSTEM_NET_RESULT - SYSTEM_NET_INFO
        jbe     .network
        sub     rax, SYSTEM_NET_UDP_OPEN - SYSTEM_NET_INFO
        cmp     rax, SYSTEM_NET_UDP_CLOSE - SYSTEM_NET_UDP_OPEN
        jbe     .udp
        sub     rax, SYSTEM_NET_CONFIG - SYSTEM_NET_UDP_OPEN
        cmp     rax, SYSTEM_NET_CONFIG_SET - SYSTEM_NET_CONFIG
        jbe     .net_config
        mov     rax, APP_EINVAL
        jmp     .out
.window_close_events:
        mov     rax, [r12 + CPU_FRAME_RSI]
        cmp     rax, 1
        ja      .invalid
        mov     rdx, [app_window_running]
        cmp     qword [rdx + task_console_owner], 0
        jne     .invalid
        test    eax,eax
        jnz     .set_close_events
        cmp     byte [rdx+task_status],APP_TASK_WINDOW
        je      .invalid
.set_close_events:
        mov     [rdx + window_close_events], al
        test    eax, eax
        jnz     .close_events_ok
        mov     byte [rdx + window_close_pending], 0
.close_events_ok:
        xor     eax, eax
        jmp     .out
.window_shape:
        mov     rcx,r12
        call    app_h_window_shape
        jmp     .out
.power:
        mov     rbp, [app_task_running]
        mov     rax, [app_window_running]
        cmp     qword [rbp + task_console_owner], 0
        jz      .power_focus
        mov     rcx, rbp
        call    app_console_endpoint
        test    rax, rax
        jz      .denied
.power_focus:
        cmp     rax, [app_window_front]
        jne     .denied
        cmp     qword [desktop_menu_flag], 0
        jne     .denied
        ; A background stream can own a detached FAT chain between syscalls.
        ; Wait for its application to publish or discard it before shutdown.
        lea     rax, [app_task_slots]
        mov     ecx, APP_PROCESS_LIMIT
.power_writer:
        cmp     byte [rax + task_status], APP_TASK_LIVE
        jne     .power_next
        cmp     byte [rax+task_tree_live],0
        jne     .power_busy
        cmp     byte [rax + task_fs_stream + FS_STREAM_PATH], 0
        jne     .power_busy
.power_next:
        add     rax, APP_TASK_SIZE
        loop    .power_writer
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    platform_power
        jmp     .out
.power_busy:
        mov     rax, FS_EBUSY
        jmp     .out
.kernel_version:
        cmp     qword [r12+CPU_FRAME_RDX],KERNEL_VERSION_SIZE
        jb      .invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     edx,KERNEL_VERSION_SIZE
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rcx,[r12+CPU_FRAME_RSI]
        lea     rdx,[app_kernel_version]
        mov     r8d,KERNEL_VERSION_SIZE
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .signed
        mov     rdx,APP_EXEC_MAGIC
        mov     [r12+CPU_FRAME_RDX],rdx
        jmp     .out
.native_abi:
        mov     rax, APP_EXEC_MAGIC
        jmp     .out
.service:
        call    service_syscall
        jmp     .out
.record_snapshot:
        mov     rcx,r12
        call    app_h_snapshot
        jmp     .out
.cpu_dts_index:
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    coretemp_index
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     [r12+CPU_FRAME_R8],r8
        jmp     .out
.cpu_dts:
        call    coretemp_read
        jmp     .out
.cpu_tctl:
        call    k10temp_read
        jmp     .out
.amd_thermal:
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,AMD_THERMAL_NODES
        jae     .invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     edx,AMD_THERMAL_SIZE
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rdx,[r12+CPU_FRAME_RDX]
        sub     rsp,AMD_THERMAL_SIZE
        lea     rdi,[rsp+32]
        mov     ecx,AMD_THERMAL_SIZE/8
        xor     eax,eax
        cld
        rep stosq
        lea     rcx,[rsp+32]
        call    k10temp_snapshot
        test    eax,eax
        jnz     .amd_thermal_done
        mov     rcx,[r12+CPU_FRAME_RSI]
        lea     rdx,[rsp+32]
        mov     r8d,AMD_THERMAL_SIZE
        call    fsys_copy_to_user
.amd_thermal_done:
        add     rsp,AMD_THERMAL_SIZE
        jmp     .signed
.setup:
        cmp     qword [r12+CPU_FRAME_RSI],SETUP_GET
        je      .get_setup
        cmp     qword [r12+CPU_FRAME_RSI],SETUP_RELOAD
        jne     .apply_setup
        call    desktop_setup_restore
        mov     byte [app_window_dirty],1
        jmp     .get_setup
.apply_setup:
        cmp     qword [r12+CPU_FRAME_RSI],SETUP_APPLY
        jne     .invalid
        mov     r8,[r12+CPU_FRAME_R10]
        lea     rax,[r8-1]
        cmp     rax,SETUP_ALL-1
        ja      .invalid
        mov     rdx,[r12+CPU_FRAME_RDX]
        mov     rax,rdx
        shr     rax,32
        test    rax,not 0x0101
        jnz     .invalid
        cmp     dl,SETUP_LANGUAGE_COUNT
        jae     .invalid
        cmp     dh,1
        ja      .invalid
        mov     r9d,edx
        shr     r9d,16
        test    r8d,SETUP_FONT_HEIGHT
        jz      .validate_smooth
        cmp     r9b,SETUP_FONT_MIN
        jb      .invalid
        cmp     r9b,SETUP_FONT_MAX
        ja      .invalid
.validate_smooth:
        mov     ecx,r9d
        shr     ecx,8
        cmp     ecx,2
        ja      .invalid
        test    r8d,SETUP_LANGUAGE
        jz      .set_height
        mov     [desktop_language],dl
.set_height:
        test    r8d,SETUP_FONT_HEIGHT
        jz      .set_smooth
        mov     [desktop_font_height],r9b
.set_smooth:
        test    r8d,SETUP_FONT_SMOOTH
        jz      .mute_setup
        mov     [desktop_font_smoothing],cl
.mute_setup:
        test    r8d,SETUP_LBA
        jz      .set_pci
        mov     [desktop_lba_flag],al
.set_pci:
        test    r8d,SETUP_PCI
        jz      .redraw_setup
        shr     eax,8
        mov     [desktop_pci_access],al
.redraw_setup:
        test    r8d,SETUP_FONT_HEIGHT or SETUP_FONT_SMOOTH
        jz      .set_speaker
        mov     byte [app_window_dirty],1
.set_speaker:
        test    r8d,SETUP_SPEAKER
        jz      .get_setup
        movzx   ecx,dh
        call    pc_speaker_mute
.get_setup:
        movzx   eax,byte [desktop_pci_access]
        shl     eax,8
        mov     al,[desktop_lba_flag]
        shl     eax,8
        mov     al,[desktop_font_smoothing]
        shl     rax,8
        mov     al,[desktop_font_height]
        shl     rax,8
        mov     al,[pc_speaker_muted]
        shl     rax,8
        mov     al,[desktop_language]
        jmp     .out
.board_sensors:
        mov     rax,FS_EOVERFLOW
        cmp     qword [r12+CPU_FRAME_RDX],BOARD_SENSOR_SIZE
        jb      .out
        mov     r13d,BOARD_SENSOR_SIZE
        mov     eax,BOARD_SENSOR_EXT_SIZE
        cmp     [r12+CPU_FRAME_RDX],rax
        cmovae  r13d,eax
        mov     eax,BOARD_SENSOR_FULL_SIZE
        cmp     [r12+CPU_FRAME_RDX],rax
        cmovae  r13d,eax
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     edx,r13d
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        sub     rsp,BOARD_SENSOR_FULL_SIZE
        mov     dword [rsp+32+BOARD_SENSOR_FAN_EXT],BOARD_SENSOR_MISSING
        mov     dword [rsp+32+BOARD_SENSOR_FAN_EXT+4],BOARD_SENSOR_MISSING
        mov     dword [rsp+32+BOARD_SENSOR_VOLT_EXT],BOARD_SENSOR_MISSING
        mov     dword [rsp+32+BOARD_SENSOR_EXT_SIZE-4],0
        mov     dword [rsp+32+BOARD_SENSOR_VOLT_LAST],BOARD_SENSOR_MISSING
        mov     dword [rsp+32+BOARD_SENSOR_FULL_SIZE-4],0
        lea     rcx,[rsp+32]
        call    it87_snapshot
        cmp     eax,APP_ENOENT
        jne     .board_copy
        lea     rcx,[rsp+32]
        call    winbond_snapshot
        cmp     eax,APP_ENOENT
        jne     .board_copy
        mov     rdx,[mm_boot_state+MM_BOOT_STATE.bootinfo_phys]
        test    byte [rdx+K64BOOTINFO.flags],K64BOOTINFO_FLAG_ABIT_BOARD
        jz      .board_copy
        lea     rcx,[rsp+32]
        call    uguru_snapshot
.board_copy:
        test    eax,eax
        jnz     .board_done
        mov     rcx,[r12+CPU_FRAME_RSI]
        lea     rdx,[rsp+32]
        mov     r8d,r13d
        call    fsys_copy_to_user
.board_done:
        add     rsp,BOARD_SENSOR_FULL_SIZE
        jmp     .signed
.cpu_online:
        mov     eax, [smp_online_count]
        mov     edx, [smp_cpu_count]
        mov     [r12+CPU_FRAME_RDX], rdx
        jmp     .out
.skin_margins:
        mov     eax,dword [app_skin_margins]
        mov     edx,dword [app_skin_margins+4]
        mov     [r12+CPU_FRAME_RDX],rdx
        jmp     .out
.skin_path:
        mov     rdx,[r12+CPU_FRAME_RDX]
        cmp     rdx,FILE_PATH_UTF8
        ja      .invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    fsys_expand_input
        test    eax,eax
        jnz     .signed
        lea     rcx,[fsys_path_buf]
        call    app_skin_load
        jmp     .skin_done
.skin:
        mov     r13,[r12+CPU_FRAME_RDX]
        cmp     r13,SKIN_MAX_BYTES
        ja      .invalid
        cmp     r13,20
        jb      .invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,r13
        xor     r8d,r8d
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rcx,[r12+CPU_FRAME_RSI]
        lea     rdx,[app_skin_input]
        mov     r8,r13
        call    app_copy_from_user
        test    eax,eax
        jnz     .signed
        lea     rcx,[app_skin_input]
        mov     edx,r13d
        call    app_skin_install
.skin_done:
        test    eax,eax
        jnz     .signed
        mov     byte [app_window_dirty],1
        jmp     .refresh_screen
.colors:
        mov     r13, [r12 + CPU_FRAME_RDX]
        cmp     r13, SC_MAX_SIZE
        ja      .invalid
        xor     eax, eax
        test    r13, r13
        jz      .out
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r13
        xor     r8d, r8d
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_GET_COLORS
        sete    r8b
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     r8, r13
        cmp     qword [r12 + CPU_FRAME_RDI], SYSTEM_GET_COLORS
        jne     .write_colors
        lea     rdx, [app_colors]
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .signed
        jmp     .colors_done
.write_colors:
        ; Stage the entire prefix before publishing, including split pages.
        sub     rsp, SC_MAX_SIZE + 32
        lea     rdx, [rsp+32]
        call    app_copy_from_user
        test    eax, eax
        jnz     .release_colors
        lea     rsi, [rsp+32]
        lea     rdi, [app_colors]
        mov     ecx, r13d
        cld
        rep     movsb
.release_colors:
        add     rsp, SC_MAX_SIZE + 32
        test    eax, eax
        jnz     .signed
.colors_done:
        mov     eax, r13d
        jmp     .out
.background_damage:
        mov     rcx,[app_thread_running]
        xor     eax,eax
        xor     edx,edx
        xor     r8d,r8d
        cmp     byte [rcx+thread_bgr_state],0
        je      .damage_result
        mov     byte [rcx+thread_bgr_state],0
        mov     eax,[rcx+thread_bgr_x]
        mov     edx,[rcx+thread_bgr_y]
        inc     r8d
.damage_result:
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     [r12+CPU_FRAME_R8],r8
        jmp     .out
.background_redraw:
        call    app_background_redraw
        jmp     .signed
.background_read:
        call    app_background_read
        jmp     .signed
.background_row:
        mov     r13,[r12+CPU_FRAME_RDX]
        cmp     r13,-1
        je      .background_info
        cmp     r13,10000h
        jae     .strip_row
        cmp     r13,DESKTOP_SCREEN_H
        jae     .invalid
        cmp     qword [r12+CPU_FRAME_R10],DESKTOP_SCREEN_W*4
        jb      .invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     edx,DESKTOP_SCREEN_W*4
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        lea     rdx,[desktop_wallpaper]
        cmp     byte [desktop_background_active],0
        cmovne  rdx,[desktop_background_buffer]
        imul    r13,r13,DESKTOP_SCREEN_W*4
        add     rdx,r13
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     r8d,DESKTOP_SCREEN_W*4
        call    fsys_copy_to_user
        jmp     .signed
.background_info:
        ; Only raster modes have recoverable source dimensions.
        movzx   eax,byte [desktop_background_active]
        cmp     eax,BACKGROUND_TILE
        je      .raster_info
        cmp     eax,BACKGROUND_STRETCH
        je      .raster_info
        xor     eax,eax
        jmp     .out
.raster_info:
        shl     rax,16
        or      eax,[desktop_tile_height]
        shl     rax,16
        mov     ax,word [desktop_tile_width]
        jmp     .out
.strip_row:
        sub     r13,10000h
        cmp     byte [desktop_background_active],0
        je      .invalid
        mov     eax,[desktop_tile_height]
        cmp     r13,rax
        jae     .invalid
        mov     ebx,[desktop_tile_width]
        cmp     ebx,DESKTOP_SCREEN_W
        jbe     .invalid
        shl     ebx,2
        cmp     [r12+CPU_FRAME_R10],rbx
        jb      .invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     edx,ebx
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        imul    r13,rbx
        mov     rdx,[desktop_background_buffer]
        lea     rdx,[rdx+r13+BACKGROUND_FRAME_BYTES]
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     r8d,ebx
        call    fsys_copy_to_user
        jmp     .signed
.reload_saver:
        call    desktop_saver_reload
        jmp     .out
.button_get:
        mov     eax,[app_button_style]
        jmp     .out
.button_set:
        mov     eax,[r12 + CPU_FRAME_RSI]
        and     eax,1
        mov     [app_button_style],eax
.refresh_screen:
        inc     dword [app_redraw_generation]
        call    video_request_full_redraw
        xor     eax, eax
        jmp     .out
.mpu401:
        mov     rcx, [app_task_running]
        mov     rdx, [r12 + CPU_FRAME_RSI]
        mov     r8, [r12 + CPU_FRAME_RDX]
        mov     r9, [r12 + CPU_FRAME_R10]
        call    mpu401_control
        jmp     .out
.pcm_position:
        call    pcm_prepare
        test    eax,eax
        jnz     .signed
        call    pcm_position
        jmp     .signed
.hda_dp:
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    hda_dp_control
        jmp     .signed
.hda_info:
        cmp     byte [pcm_backend],PCM_HDA
        jne     .missing
        movzx   edx,byte [hda_jack_active]
        shl     edx,8
        or      dl,byte [hda_line_pin]
        shl     edx,8
        or      dl,byte [hda_headphone]
        shl     edx,8
        or      dl,byte [hda_speaker]
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     edx,[hda_codec]
        mov     [r12+CPU_FRAME_R8],rdx
        mov     eax,[hda_codec_id]
        jmp     .out
.pcm_pending:
        call    pcm_prepare
        test    eax,eax
        jnz     .signed
        call    pcm_pending
        test    eax,eax
        js      .signed
        jz      .pcm_depth
        mov     rcx,[app_task_running]
        cmp     rdx,[rcx+task_pid]
        je      .pcm_depth
        mov     eax,FS_EBUSY
        jmp     .signed
.pcm_depth:
        ; HDA advances a continuous DMA cursor, even across empty slots.
        ; Allow a longer lead there than on the two-period adapters.
        mov     edx,2
        cmp     byte [pcm_backend],PCM_HDA
        jne     .pcm_limit
        mov     edx,4
.pcm_limit:
        mov     [r12+CPU_FRAME_RDX],rdx
        jmp     .out
.pcm_volume:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     r8, [r12 + CPU_FRAME_R10]
        call    pcm_volume_control
        jmp     .out
.pcm_stop:
        mov     rcx, [app_task_running]
        mov     rcx, [rcx + task_pid]
        call    pcm_stop
        jmp     .signed
.pcm_capture:
        mov     rcx,[app_task_running]
        mov     rdx,[r12+CPU_FRAME_RSI]
        mov     r8,[r12+CPU_FRAME_RDX]
        mov     r9,[r12+CPU_FRAME_R10]
        call    pcm_capture_control
        jmp     .signed
.pcm_write:
        mov     r13,[r12+CPU_FRAME_RDX]
        mov     r14,[r12+CPU_FRAME_R10]
        lea     rax,[r14-1]
        cmp     rax,1
        ja      .invalid
        lea     rax,[r14+r14-1]
        test    r13,rax
        jnz     .invalid
        mov     rax,r14
        shl     eax,11
        cmp     r13,rax
        ja      .invalid
        test    r13,r13
        jz      .invalid
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,r13
        xor     r8d,r8d
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        call    pcm_prepare
        test    eax,eax
        jnz     .signed
        mov     r15,[app_task_running]
        mov     r15,[r15+task_pid]
        mov     rsi,[r12+CPU_FRAME_RSI]
        call    pcm_write
        jmp     .signed
.sequence:
        mov     r13,[r12+CPU_FRAME_RDX]
        lea     rax,[r13-1]
        cmp     rax,SPEAKER_SEQUENCE_LIMIT-1
        ja      .invalid
        cmp     qword [r12+CPU_FRAME_R10], SPEAKER_SEQUENCE_IF_IDLE
        je      .sequence_owner
        cmp     qword [r12+CPU_FRAME_R10], SPEAKER_SEQUENCE_BOUND
        jne     .sequence_copy
.sequence_owner:
        mov     rcx, [app_task_running]
        mov     rcx, [rcx+task_pid]
        xor     edx, edx
        call    pc_speaker_control
        test    rax, rax
        js      .out
.sequence_copy:
        lea     r14,[r13+r13*2]
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,r14
        xor     r8d,r8d
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rcx,[r12+CPU_FRAME_RSI]
        lea     rdx,[pc_speaker_pending]
        mov     r8,r14
        call    app_copy_from_user
        test    eax,eax
        jnz     .signed
        mov     ecx,r13d
        mov     rdx,[app_task_running]
        mov     rdx,[rdx+task_pid]
        mov     r8,[r12+CPU_FRAME_R10]
        call    pc_speaker_sequence_start
        jmp     .out
.note:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     r10, [app_task_running]
        mov     r10, [r10 + task_pid]
        call    pc_speaker_play
        jmp     .out
.speaker_control:
        mov     rdx, [r12 + CPU_FRAME_RSI]
        cmp     rdx, SPEAKER_STOP
        ja      .invalid
        mov     rcx, [app_task_running]
        mov     rcx, [rcx + task_pid]
        call    pc_speaker_control
        jmp     .out
.debuglog:
        mov     rcx, r12
        call    app_h_debuglog
        jmp     .out
.hotkeys:
        call    desktop_hotkey_system
        jmp     .out
.hot_angles:
        call    desktop_angles_system
        jmp     .out
.graphics_info:
        call    video_graphics_info
        jmp     .out
.display_mode:
        call    video_display_mode
        jmp     .out
.dock:
        call    desktop_dock_system
        jmp     .out
.taskbar_config:
        call    desktop_taskbar_control
        jmp     .out
.keyboard_layout:
        mov     rax,[r12+CPU_FRAME_RSI]
        cmp     rax,-1
        je      .layout_current
        cmp     rax,KEYBOARD_LAYOUT_COUNT
        jae     .invalid
        call    desktop_keyboard_select
.layout_current:
        mov     eax,[desktop_keyboard_layout]
        jmp     .out
.keyboard_map:
        mov     r13,[r12+CPU_FRAME_RDX]
        sub     r13,KEYBOARD_MAP_NORMAL
        cmp     r13,KEYBOARD_MAP_ALT-KEYBOARD_MAP_NORMAL
        ja      .invalid
        mov     r14,[r12+CPU_FRAME_RSI]
        cmp     r14,KEYBOARD_MAP_RESET
        ja      .invalid
        je      .map_reset
        mov     r15,r13
        shl     r15,7
        mov     rcx,[r12+CPU_FRAME_R10]
        mov     edx,KEYBOARD_MAP_BYTES
        xor     r8d,r8d
        cmp     r14d,KEYBOARD_MAP_GET
        sete    r8b
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        cmp     r14d,KEYBOARD_MAP_GET
        je      .map_get
        mov     rcx,[r12+CPU_FRAME_R10]
        lea     rdx,[input_keymap_staging]
        mov     r8d,KEYBOARD_MAP_BYTES
        call    app_copy_from_user
        test    eax,eax
        jnz     .signed
        lea     rsi,[input_keymap_staging]
        lea     rdi,[input_custom_keymaps+r15]
        mov     ecx,KEYBOARD_MAP_BYTES/8
        cld
        rep     movsq
        bts     [input_keymap_overrides],r13d
        jmp     .out
.map_get:
        lea     rdx,[input_custom_keymaps+r15]
        bt      [input_keymap_overrides],r13d
        jc      .map_copy
        imul    edx,[desktop_keyboard_layout],KEYBOARD_LAYOUT_BYTES
        add     rdx,[input_stock_keymaps_active]
        add     rdx,r15
.map_copy:
        mov     rcx,[r12+CPU_FRAME_R10]
        mov     r8d,KEYBOARD_MAP_BYTES
        call    fsys_copy_to_user
        jmp     .signed
.map_reset:
        btr     [input_keymap_overrides],r13d
        xor     eax,eax
        jmp     .out
.numpad_pointer:
        lea     rcx,[input_numpad_owner]
        jmp     .claim_pointer
.mad_mouse:
        lea     rcx,[input_mad_mouse_owner]
.claim_pointer:
        mov     rdx,[app_task_running]
        mov     rax,[rcx]
        test    rax,rax
        jz      .set_pointer_owner
        cmp     rax,rdx
        je      .set_pointer_owner
        mov     rax,FS_EBUSY
        jmp     .out
.set_pointer_owner:
        mov     [rcx],rdx
        xor     eax,eax
        jmp     .out
.floppy:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    fdc_save_image
        jmp     .out
.ramdisk:
        mov     rcx, r12
        call    app_h_ramdisk_read
        jmp     .out
.disk:
        mov     rcx, r12
        call    app_h_disk_info
        jmp     .out
.tray:
        mov     rcx,r12
        call    app_h_optical_tray
        jmp     .signed
.battery:
        mov     rcx,r12
        call    platform_battery_read
        jmp     .signed
.nvme_health:
        mov     rcx,r12
        call    app_h_nvme_health
        jmp     .signed
.ata_diag:
        mov     rcx,r12
        call    app_h_ata_diag
        jmp     .signed
.readdir:
        mov     rcx, r12
        call    fsys_h_readdir_utf8
        jmp     .out
.fullscreen:
        mov     rcx, r12
        call    app_h_fullscreen
        jmp     .out
.pci_ext:
        cmp     byte [desktop_pci_access],0
        je      .pci_disabled
        mov     rcx,r12
        call    app_h_pci_ext_caps
        jmp     .out
.pci:
        cmp     byte [desktop_pci_access],0
        je      .pci_disabled
        mov     rcx, r12
        call    app_h_pci_next
        jmp     .out
.bus_disconnect:
        cmp     byte [desktop_pci_access],0
        je      .pci_disabled
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rdx,[r12+CPU_FRAME_RDX]
        call    bridge_disconnect
        mov     [r12+CPU_FRAME_RDX],rdx
        jmp     .signed
.pci_config:
        cmp     byte [desktop_pci_access],0
        je      .pci_disabled
        mov     rcx,r12
        call    app_h_pci_config
        jmp     .out
.pci_disabled:
        mov     rax,PCI_ACCESS_DISABLED
        jmp     .out
.dhcp:
        cmp     rax, SYSTEM_NET_DHCP_STATUS
        je      .dhcp_status
        call    net_dhcp_start
        jmp     .out
.dhcp_status:
        movzx   eax, byte [net_dhcp_state]
        mov     edx, DHCP_BOUND
        cmp     eax, DHCP_RENEW
        cmovae  eax, edx
        xor     edx, edx
        cmp     eax, DHCP_BOUND
        cmove   edx, [net_dhcp_lease]
        mov     [r12 + CPU_FRAME_RDX], rdx
        jmp     .out
.network_unavailable:
        cmp     edx, DHCP_REQUEST - DHCP_DISCOVER
        mov     rax, APP_ENOTREADY
        mov     rcx, FS_EBUSY
        cmovbe  rax, rcx
        jmp     .out
.net_config:
        mov     rcx, r12
        call    app_h_net_config
        jmp     .out
.tcp_listen:
        mov     rcx, r12
        call    app_h_tcp_listen
        jmp     .out
.tcp:
        mov     rcx, r12
        call    app_h_tcp
        jmp     .out
.udp:
        mov     rcx, r12
        call    app_h_udp
        jmp     .out
.network:
        mov     rcx, r12
        call    app_h_network
        jmp     .out
.keypanel:
        mov     rcx, r12
        call    app_h_keypanel
        jmp     .out
.cursor_handle:
        call    app_cursor_handle
        jmp     .out
.pointer_buttons:
        ; Packed BTN_DOWN layout from 37.3, without consuming any edge
        ; records. Native callers can also read all 32 button transitions.
        mov     edx,[input_mouse_buttons]
        mov     r9d,[input_mouse_transition]
        mov     r8d,r9d
        and     r8d,edx
        xor     r9d,r8d
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     [r12+CPU_FRAME_R8],r8
        mov     [r12+CPU_FRAME_R9],r9
        movzx   eax,dl
        and     r8d,7
        and     r9d,7
        shl     r8d,8
        shl     r9d,16
        or      eax,r8d
        or      eax,r9d
        or      eax,[input_mouse_report_flags]
        jmp     .out
.window_cursor:
        mov     rcx,r12
        call    app_h_window_cursor
        jmp     .out
.screen:
        mov     rcx, r12
        call    app_h_screen
        jmp     .out
.background:
        mov     rcx, r12
        call    desktop_background_set
        jmp     .out
.workspace:
        mov     rcx, r12
        call    app_h_workspace
        jmp     .out
.clipboard:
        mov     rcx, r12
        call    app_h_clipboard
        jmp     .out
.serial:
        mov     rcx, r12
        call    app_h_serial
        jmp     .out
.rtc_set:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     r8, [r12 + CPU_FRAME_R10]
        call    app_rtc_set
        jmp     .out
.time:
        call    app_rtc_time
        jmp     .out
.date:
        call    app_rtc_date
        jmp     .out
.uptime:
        call    app_uptime
        jmp     .out
.idle_cycles:
        mov     rax,[app_idle_bsp]
        mov     rdx,[app_idle_interval]
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     r8,[app_idle_total]
        mov     [r12+CPU_FRAME_R8],r8
        mov     r9,[app_idle_budget]
        mov     [r12+CPU_FRAME_R9],r9
        jmp     .out
.runtime_clock:
        call    app_runtime_clock
        xor     eax,eax
        jmp     .out
.tsc_frequency:
        mov     rax,[irq_tsc_hz]
        jmp     .out
.switches:
        mov     rax,[app_task_switches]
        jmp     .out
.ram_info:
        cmp     qword [r12+CPU_FRAME_RDX],RAM_INFO_SIZE
        jb      .overflow
        cmp     qword [mm_pmm_state+MM_PMM_STATE.ready],0
        je      .memory_not_ready
        cmp     qword [mm_heap_state+MM_HEAP_STATE.ready],0
        je      .memory_not_ready
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     edx,RAM_INFO_SIZE
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        ; Materialize any reserved destination before sampling the PMM.
        ; The kernel heap grows linearly and has no internal free list.
        sub     rsp,32+((RAM_INFO_SIZE+15) and -16)
        lea     rdx,[rsp+32]
        mov     r13,[mm_pmm_state+MM_PMM_STATE.total_pages]
        add     r13,[mm_high_total]
        mov     [rdx+RAM_INFO_TOTAL_PAGES],r13
        mov     rax,[mm_pmm_state+MM_PMM_STATE.free_pages]
        add     rax,[mm_high_free]
        mov     [rdx+RAM_INFO_FREE_PAGES],rax
        mov     rax,[app_user_page_faults]
        mov     [rdx+RAM_INFO_FAULTS],rax
        mov     rax,[mm_heap_state+MM_HEAP_STATE.mapped_end]
        mov     rcx,rax
        sub     rcx,[mm_heap_state+MM_HEAP_STATE.base]
        mov     [rdx+RAM_INFO_HEAP_BYTES],rcx
        sub     rax,[mm_heap_state+MM_HEAP_STATE.brk]
        mov     [rdx+RAM_INFO_HEAP_FREE],rax
        mov     [rdx+RAM_INFO_LARGEST_FREE],rax
        setnz   al
        movzx   eax,al
        mov     [rdx+RAM_INFO_FREE_BLOCKS],rax
        add     rax,[mm_heap_allocs]
        mov     [rdx+RAM_INFO_BLOCKS],rax
        mov     rax,[mm_heap_largest_alloc]
        mov     [rdx+RAM_INFO_LARGEST_ALLOC],rax
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     r8d,RAM_INFO_SIZE
        call    fsys_copy_to_user
        add     rsp,32+((RAM_INFO_SIZE+15) and -16)
        test    eax,eax
        jnz     .signed
        mov     rax,r13
        jmp     .out
.high_memory:
        mov     rax,[mm_high_total]
        mov     rdx,[mm_high_free]
        jmp     .memory_bytes
.memory:
        ; Fast allocator counters, sampled together on the BSP.
        cmp     qword [mm_pmm_state+MM_PMM_STATE.ready],0
        je      .memory_not_ready
        mov     rax,[mm_pmm_state+MM_PMM_STATE.total_pages]
        add     rax,[mm_high_total]
        mov     rdx,[mm_pmm_state+MM_PMM_STATE.free_pages]
        add     rdx,[mm_high_free]
.memory_bytes:
        shl     rax,MM_PAGE_SHIFT
        shl     rdx,MM_PAGE_SHIFT
        mov     [r12+CPU_FRAME_RDX],rdx
        jmp     .out
.memory_not_ready:
        mov     eax,APP_ENOTREADY
        jmp     .signed
.processes:
        mov     r15d,SYSTEM_PROCESS_SIZE
        jmp     .snapshot
.process_details:
        mov     r15d,SYSTEM_PROCESS_DETAILS_SIZE
        jmp     .snapshot
.process_runtime:
        mov     r15d,SYSTEM_PROCESS_RUNTIME_SIZE
.snapshot:
        lea     rdi,[app_process_snapshot]
        imul    ecx,r15d,SYSTEM_MAX_PROCESSES
        shr     ecx,3
        xor     eax, eax
        rep     stosq
        lea     rdi, [app_process_snapshot]
        lea     rbp, [app_task_slots]
        mov     r13d, APP_PROCESS_LIMIT
        xor     r14d, r14d
.task:
        cmp     byte [rbp + task_status], APP_TASK_LIVE
        jne     .next
        mov     rax, [rbp + task_pid]
        mov     [rdi + SYSTEM_PROCESS_PID], rax
        mov     rsi, [rbp + task_title]
        xor     ecx, ecx
.name:
        mov     al, [rsi + rcx]
        test    al, al
        jz      .threads
        mov     [rdi + SYSTEM_PROCESS_NAME + rcx], al
        inc     ecx
        cmp     ecx, SYSTEM_PROCESS_NAME_BYTES - 1
        jb      .name
.threads:
        lea     rsi, [rbp + task_threads]
        mov     ecx, APP_THREAD_LIMIT
        xor     eax, eax
.thread:
        movzx   edx, byte [rsi + thread_live]
        add     eax, edx
        add     rsi, THREAD_SIZE
        dec     ecx
        jnz     .thread
        mov     [rdi + SYSTEM_PROCESS_THREADS], eax
        movzx   eax, byte [rbp + window_mode]
        cmp     qword [rbp + task_console_owner], 0
        je      .window_mode
        mov     eax, SYSTEM_PROCESS_CONSOLE
.window_mode:
        cmp     byte [rbp + window_close], 0
        je      .mode
        mov     eax, SYSTEM_PROCESS_CLOSING
.mode:
        mov     [rdi+SYSTEM_PROCESS_MODE],eax
        cmp     r15d,SYSTEM_PROCESS_DETAILS_SIZE
        jb      .record_ready
        call    app_task_private_kib
        mov     [rdi+SYSTEM_PROCESS_PRIVATE_KIB],rax
        cmp     r15d,SYSTEM_PROCESS_RUNTIME_SIZE
        jne     .record_ready
        mov     rax,[rbp+task_runtime_tsc]
        mov     [rdi+SYSTEM_PROCESS_CYCLES],rax
.record_ready:
        inc     r14d
        add     rdi,r15
.next:
        add     rbp, APP_TASK_SIZE
        dec     r13d
        jnz     .task
        mov     r13d,r14d
        imul    r13d,r15d
        cmp     [r12 + CPU_FRAME_RDX], r13
        jb      .overflow
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rdx, r13
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [r12 + CPU_FRAME_RSI]
        lea     rdx, [app_process_snapshot]
        mov     r8, r13
        call    fsys_copy_to_user
        test    eax, eax
        jnz     .signed
        cmp     r15d,SYSTEM_PROCESS_RUNTIME_SIZE
        jne     .snapshot_ready
        call    app_runtime_clock
.snapshot_ready:
        mov     eax, r14d
        jmp     .out
.volume_space:
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    fs_volume_space
        mov     [r12+CPU_FRAME_RDX],rdx
        mov     [r12+CPU_FRAME_R8],r8
        jmp     .out
.volume_label:
        mov     rcx,[r12+CPU_FRAME_RSI]
        call    fsys_copy_path
        test    eax,eax
        jnz     .signed
        lea     rcx,[fsys_path_buf]
        call    fs_volume_label
        test    eax,eax
        js      .signed
        mov     r15,rdx
        mov     r13d,eax
        lea     r14,[r13+1]
        cmp     r14,[r12+CPU_FRAME_R10]
        ja      .overflow
        mov     rcx,[r12+CPU_FRAME_RDX]
        mov     rdx,r14
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .signed
        mov     rcx,[r12+CPU_FRAME_RDX]
        mov     rdx,r15
        mov     r8,r14
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .signed
        mov     eax,r13d
        jmp     .out
.thread_info:
        mov     rcx,r12
        call    app_thread_info
        jmp     .signed
.virtdisk:
        mov     rcx, r12
        call    app_h_virtdisk
        jmp     .out
.tmpdisk:
        mov     rax, [r12 + CPU_FRAME_RSI]
        test    rax, rax
        jz      .tmpdisk_list
        mov     rcx, [r12 + CPU_FRAME_RDX]
        cmp     rcx, TMPDISK_COUNT
        jae     .invalid
        cmp     rax, TMPDISK_INFO
        je      .tmpdisk_info
        cmp     rax, TMPDISK_INFO_SECTORS
        je      .tmpdisk_info
        cmp     rax, TMPDISK_REMOVE
        je      .tmpdisk_remove
        mov     rdx, [r12 + CPU_FRAME_R10]
        cmp     rax, TMPDISK_CREATE_SECTORS
        je      .tmpdisk_sectors
        cmp     rax, TMPDISK_CREATE
        jne     .invalid
        cmp     rdx, TMPDISK_MAX_MIB
        ja      .invalid
        imul    edx, TMPDISK_SECTORS_MIB
.tmpdisk_sectors:
        cmp     rdx, TMPDISK_MAX_MIB*TMPDISK_SECTORS_MIB
        ja      .invalid
        call    fs_tmpdisk_create
        jmp     .signed
.tmpdisk_remove:
        call    fs_tmpdisk_remove
        jmp     .signed
.tmpdisk_info:
        bt      dword [tmpdisk_present], ecx
        jnc     .missing
        add     ecx, BLK_MAX_MEDIA
        imul    ecx, BLK_MEDIUM_BYTES
        mov     rax, [blk_media + rcx + BLK_MEDIUM_CAPACITY]
        cmp     qword [r12 + CPU_FRAME_RSI], TMPDISK_INFO_SECTORS
        je      .out
        shr     rax, 11
        jmp     .out
.tmpdisk_list:
        mov     eax, [tmpdisk_present]
        jmp     .out
.terminate:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    app_task_lookup
        test    rax, rax
        jz      .missing
        cmp     rax, [app_task_running]
        je      .denied
        mov     byte [rax + window_close], 1
        xor     eax, eax
        jmp     .out
.usb_host:
        mov     rax,[r12 + CPU_FRAME_RSI]
        cmp     rax,1
        ja      .invalid
        je      .secondary
        call    xhci_status_snapshot
        jmp     .host_status
.secondary:
        call    xhci2.xhci_status_snapshot
.host_status:
        test    al,al
        jz      .missing
        mov     [r12 + CPU_FRAME_RDX],rdx
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .signed
.overflow:
        mov     eax, FS_EOVERFLOW
        jmp     .signed
.missing:
        mov     eax, APP_ENOENT
        jmp     .signed
.denied:
        mov     eax, APP_EPERM
.signed:
        cdqe
.out:
        app_leave
        ret

include '../drivers/sensors/k10temp.inc'
include '../../user/common/board-sensors.inc'
include '../../user/common/setup.inc'
include '../drivers/sensors/it87.inc'
include '../drivers/sensors/winbond.inc'
include '../drivers/sensors/uguru.inc'
include 'thread-info.inc'
include 'runtime-clock.inc'
include '../drivers/sensors/coretemp.inc'
include '../drivers/sensors/coretemp-smp.inc'
include '../drivers/rtc/cmos.inc'
include '../drivers/audio/pc-speaker.inc'
include '../drivers/audio/mpu401.inc'
include '../drivers/audio/ac97.inc'
include '../drivers/audio/hda.inc'
include '../drivers/audio/hda-dp.inc'
include '../drivers/audio/pcm-delay.inc'
include '../drivers/audio/pcm-resample.inc'
include '../drivers/audio/sb16.inc'
include '../drivers/audio/es137x.inc'
include '../drivers/audio/cmi8x38.inc'
include '../drivers/audio/fm801.inc'
include '../drivers/audio/via-ac97.inc'
include '../drivers/audio/pcm-dma-ring.inc'
include '../drivers/audio/emu10k1x.inc'
include '../drivers/audio/geode-ac97.inc'
include '../drivers/audio/pcm.inc'
include 'virtdisk.inc'

include 'pci.inc'
include '../drivers/platform/bus-disconnect.inc'
