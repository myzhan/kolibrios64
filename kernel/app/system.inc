; Syscall 13: RDI operation, RSI/RDX arguments.
app_h_system:
        app_enter
        mov     r12, rcx
        mov     rax, [rcx + CPU_FRAME_RDI]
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
        cmp     rax, SYSTEM_NET_PING
        je      .network_unavailable
        cmp     rax, SYSTEM_NET_UDP_OPEN
        je      .network_unavailable
        cmp     rax, SYSTEM_NET_TCP_CONNECT
        je      .network_unavailable
        cmp     rax, SYSTEM_NET_STREAM_OPEN
        je      .network_unavailable
        cmp     rax, SYSTEM_NET_TCP_LISTEN
        je      .network_unavailable
.dispatch:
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
        cmp     rax,SYSTEM_POINTER_SCROLL
        je      .vertical_scroll
        cmp     rax,SYSTEM_POINTER_HSCROLL
        jne     .config
        mov     rcx,[app_task_running]
        add     rcx,window_hscroll
        jmp     .scroll
.vertical_scroll:
        mov     rcx,[app_task_running]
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
        call    input_pointer_config
        jmp     .signed
.not_pointer_config:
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
        cmp     rax,SYSTEM_HOT_ANGLES
        je      .hot_angles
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
        cmp     rax,SYSTEM_THREAD_INFO
        je      .thread_info
        cmp     rax,SYSTEM_MEMORY
        je      .memory
        cmp     rax,SYSTEM_NATIVE_ABI
        je      .native_abi
        cmp     rax,SYSTEM_DRIVER_SNAPSHOT
        je      .drivers
        cmp     rax, SYSTEM_TERMINATE
        je      .terminate
        cmp     rax, SYSTEM_TIME
        je      .time
        cmp     rax, SYSTEM_SERIAL
        je      .serial
        cmp     rax, SYSTEM_RTC_SET
        je      .rtc_set
        cmp     rax, SYSTEM_PCI_NEXT
        je      .pci
        cmp     rax, SYSTEM_FULLSCREEN
        je      .fullscreen
        cmp     rax, SYSTEM_RAMDISK_READ
        je      .ramdisk
        cmp     rax, SYSTEM_DISK_INFO
        je      .disk
        cmp     rax, SYSTEM_OPTICAL_TRAY
        je      .tray
        cmp     rax, SYSTEM_ATA_DIAG
        je      .ata_diag
        cmp     rax, SYSTEM_READDIR_UTF8
        je      .readdir
        cmp     rax, SYSTEM_READDIR_UTF8_LONG
        je      .readdir
        cmp     rax, SYSTEM_WINDOW_CURSOR
        je      .window_cursor
        cmp     rax, SYSTEM_WINDOW_PLACE
        je      .screen
        cmp     rax, SYSTEM_POINTER_WINDOW
        je      .screen
        cmp     rax, SYSTEM_SCREEN_PICK
        je      .screen
        cmp     rax, SYSTEM_BACKGROUND
        je      .background
        cmp     rax, SYSTEM_POWER
        je      .power
        cmp     rax,SYSTEM_PCM_WRITE
        je      .pcm_write
        cmp     rax,SYSTEM_PCM_PENDING
        je      .pcm_pending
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
        cmp     rax, SYSTEM_INPUT_ACTIVITY
        jne     .not_activity
        mov     rdx, [input_kbd_mods]
        and     edx,not INPUT_MOD_CTRL
        test    dword [desktop_hotkey_mods],12
        jz      .activity_ready
        or      edx,INPUT_MOD_CTRL
.activity_ready:
        mov     [r12 + CPU_FRAME_RDX], rdx
        mov     rax, [input_activity_sequence]
        jmp     .out
.not_activity:
        cmp     rax, SYSTEM_WINDOW_GEOMETRY
        je      .screen
        cmp     rax, SYSTEM_WINDOW_TITLE
        je      .screen
        cmp     rax, SYSTEM_WINDOW_VISIBLE
        je      .screen
        cmp     rax, SYSTEM_WINDOW_CONTROL
        je      .screen
        cmp     rax, SYSTEM_WINDOW_SHAPE
        je      .window_shape
        cmp     rax, SYSTEM_WINDOW_CLOSE_EVENTS
        je      .window_close_events
        cmp     rax, SYSTEM_TMPDISK
        je      .tmpdisk
        cmp     rax, SYSTEM_VIRTDISK
        je      .virtdisk
        cmp     rax,SYSTEM_CLIP_SLICE
        je      .clipboard
        cmp     rax,SYSTEM_HEAP_RESIZE
        je      .workspace
        cmp     rax, SYSTEM_WORKSPACE
        je      .workspace
        cmp     rax, SYSTEM_HOTKEYS
        je      .hotkeys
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
        mov     rdx, [app_task_running]
        cmp     qword [rdx + task_console_owner], 0
        jne     .invalid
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
        mov     rax, rbp
        mov     rcx, [rbp + task_console_owner]
        test    rcx, rcx
        jz      .power_focus
        call    app_task_lookup
        test    rax, rax
        jz      .denied
        mov     rcx, [rbp + task_pid]
        cmp     [rax + task_console_child], rcx
        jne     .denied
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
.native_abi:
        mov     rax, APP_EXEC_MAGIC
        jmp     .out
.drivers:
        mov     rcx,r12
        call    app_h_drivers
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
.cpu_online:
        mov     eax, [smp_online_count]
        mov     edx, [smp_cpu_count]
        mov     [r12+CPU_FRAME_RDX], rdx
        jmp     .out
.pcm_pending:
        call    pcm_prepare
        test    eax,eax
        jnz     .signed
        call    pcm_pending
        test    eax,eax
        js      .signed
        jz      .out
        mov     rcx,[app_task_running]
        cmp     rdx,[rcx+task_pid]
        je      .out
        mov     eax,FS_EBUSY
        jmp     .signed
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
        cmp     rax,31
        ja      .invalid
        cmp     qword [r12+CPU_FRAME_R10], SPEAKER_SEQUENCE_IF_IDLE
        jne     .sequence_copy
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
.display_mode:
        call    video_display_mode
        jmp     .out
.dock:
        call    desktop_dock_system
        jmp     .out
.taskbar_config:
        call    desktop_taskbar_system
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
        mov     rdx,[app_task_running]
        mov     rax,[input_numpad_owner]
        test    rax,rax
        jz      .claim_numpad
        cmp     rax,rdx
        je      .claim_numpad
        mov     rax,FS_EBUSY
        jmp     .out
.claim_numpad:
        mov     [input_numpad_owner],rdx
        xor     eax,eax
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
.pci:
        mov     rcx, r12
        call    app_h_pci_next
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
.memory:
        ; Fast allocator counters, sampled together on the BSP.
        cmp     qword [mm_pmm_state+MM_PMM_STATE.ready],0
        je      .memory_not_ready
        mov     rax,[mm_pmm_state+MM_PMM_STATE.total_pages]
        mov     rdx,[mm_pmm_state+MM_PMM_STATE.free_pages]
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
        cmp     rax, TMPDISK_REMOVE
        je      .tmpdisk_remove
        cmp     rax, TMPDISK_CREATE
        jne     .invalid
        mov     rdx, [r12 + CPU_FRAME_R10]
        cmp     rdx, TMPDISK_MAX_MIB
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
include 'thread-info.inc'
include 'runtime-clock.inc'
include '../drivers/sensors/coretemp.inc'
include '../drivers/rtc/cmos.inc'
include '../drivers/audio/pc-speaker.inc'
include '../drivers/audio/ac97.inc'
include '../drivers/audio/hda.inc'
include '../drivers/audio/pcm-delay.inc'
include '../drivers/audio/pcm-resample.inc'
include '../drivers/audio/sb16.inc'
include '../drivers/audio/es137x.inc'
include '../drivers/audio/cmi8x38.inc'
include '../drivers/audio/fm801.inc'
include '../drivers/audio/via-ac97.inc'
include '../drivers/audio/pcm.inc'
include 'virtdisk.inc'

include 'pci.inc'
