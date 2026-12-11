; AHCI physical media changes are serialized with filesystem syscalls.
; Finish removals before allocating slots for new devices.
fs_ahci_poll:
        mov     rax,[irq_tick_count]
        cmp     rax,[ahci_poll_due]
        jb      .idle
        add     rax,AHCI_HOTPLUG_TICKS
        mov     [ahci_poll_due],rax
        cmp     dword [fs_active_volume],0
        jl      .idle
        fs_enter
        cmp     byte [ahci_runtime_ready],0
        jne     .devices
        mov     byte [ahci_runtime_ready],1
        ; Discover controllers even when boot could stop after finding its
        ; root disk, or when all SATA ports were empty.
.discover:
        call    ahci_scan_next
        test    rax,rax
        jnz     .discover
.devices:
        lea     r12,[ahci_devices]
        xor     ebx,ebx
.device:
        cmp     byte [r12+AHCI_DEVICE_PHASE],AHCI_PHASE_BOUND
        jne     .next_device
        ; Fatal I/O errors also retire the cached volume. An attached
        ; device is probed again via COMRESET, without replaying writes.
        mov     eax,ebx
        call    ahci_check_index
        jnc     .next_device
        mov     r11,[r12+AHCI_DEVICE_PORT]
        mov     rdx,[r12+AHCI_DEVICE_HBA]
        call    ahci_port_number
        btr     dword [rdx+AHCI_HBA_SEEN],eax
        call    fs_ahci_retire
.next_device:
        add     r12,AHCI_DEVICE_BYTES
        inc     ebx
        cmp     ebx,BLK_MAX_MEDIA
        jb      .device

        lea     r12,[ahci_devices]
        xor     ebx,ebx
.pending:
        movzx   eax,byte [r12+AHCI_DEVICE_PHASE]
        cmp     eax,AHCI_PHASE_RESET
        je      .reset
        cmp     eax,AHCI_PHASE_LINK
        jne     .next_pending
        mov     r11,[r12+AHCI_DEVICE_PORT]
        call    ahci_probe_ready
        test    eax,eax
        jnz     .probe
.deadline:
        mov     rax,[irq_tick_count]
        cmp     rax,[r12+AHCI_DEVICE_DUE]
        jb      .next_pending
        jmp     .failed
.reset:
        mov     rax,[irq_tick_count]
        cmp     rax,[r12+AHCI_DEVICE_DUE]
        jb      .next_pending
        mov     r11,[r12+AHCI_DEVICE_PORT]
        call    ahci_reset_release
        add     rax,AHCI_LINK_TIMEOUT_TICKS
        mov     [r12+AHCI_DEVICE_DUE],rax
        mov     byte [r12+AHCI_DEVICE_PHASE],AHCI_PHASE_LINK
        jmp     .next_pending
.probe:
        ; COMRESET has its own change latches. Once acknowledged, an
        ; IDENTIFY and every subsequent command check them independently.
        call    ahci_clear_port_status
        call    fs_ahci_mount
        jmp     .next_pending
.failed:
        call    ahci_release_port
.next_pending:
        add     r12,AHCI_DEVICE_BYTES
        inc     ebx
        cmp     ebx,BLK_MAX_MEDIA
        jb      .pending

        lea     rbp,[ahci_controllers]
.controller:
        mov     r13,[rbp+AHCI_HBA_ABAR]
        test    r13,r13
        jz      .out
        mov     r12d,[r13+0x0c]
.port:
        test    r12d,r12d
        jz      .next_controller
        bsf     esi,r12d
        btr     r12d,esi
        mov     eax,esi
        shl     eax,7
        lea     r11,[r13+rax+0x100]
        call    fs_ahci_start
        jmp     .port
.next_controller:
        add     rbp,AHCI_HBA_BYTES
        lea     rax,[ahci_controllers + BLK_MAX_MEDIA*AHCI_HBA_BYTES]
        cmp     rbp,rax
        jb      .controller
.out:
        fs_leave
.idle:
        ret

; RBP is the controller, ESI is the port number and R11 its MMIO base.
fs_ahci_start:
        fs_enter
        mov     rdi,r11
        ; A bound, resetting or quarantined port owns a dedicated slot.
        lea     rcx,[ahci_devices]
.in_use:
        cmp     [rcx+AHCI_DEVICE_PORT],rdi
        je      .out
        add     rcx,AHCI_DEVICE_BYTES
        lea     rax,[ahci_devices+BLK_MAX_MEDIA*AHCI_DEVICE_BYTES]
        cmp     rcx,rax
        jb      .in_use
        bt      dword [rbp+AHCI_HBA_OWNED],esi
        jc      .candidate
        mov     eax,[rdi+AHCI_CI]
        or      eax,[rdi+AHCI_SACT]
        jnz     .out                   ; do not reset another owner's command
        mov     rdx,rbp
        call    ahci_spinup_port
.candidate:
        call    ahci_link_candidate
        test    eax,eax
        jnz     .present
        btr     dword [rbp+AHCI_HBA_SEEN],esi
        jmp     .out
.present:
        test    dword [rdi+AHCI_SERR],AHCI_LINK_CHANGE
        jz      .seen
        btr     dword [rbp+AHCI_HBA_SEEN],esi
.seen:
        bt      dword [rbp+AHCI_HBA_SEEN],esi
        jc      .out
        mov     r15d,[blk_active_medium]
        mov     eax,[rbp+AHCI_HBA_MEDIA+rsi*4]
        dec     eax
        call    fs_removable_slot
        jc      .out
        mov     r14d,[fs_active_volume]
        call    fs_removable_select
        call    ahci_prepare_medium
        test    eax,eax
        jnz     .restore
        call    ahci_medium
        mov     r12,rax
        mov     [r12+AHCI_DEVICE_HBA],rbp
        mov     [r12+AHCI_DEVICE_PORT],rdi
        bts     dword [rbp+AHCI_HBA_SEEN],esi
        mov     r11,rdi
        call    ahci_start_fis
        test    eax,eax
        jnz     .restore
        call    ahci_reset_assert
        mov     rax,[irq_tick_count]
        add     rax,AHCI_RESET_HOLD_TICKS
        mov     [r12+AHCI_DEVICE_DUE],rax
        mov     byte [r12+AHCI_DEVICE_PHASE],AHCI_PHASE_RESET
.restore:
        ; No filesystem was changed while reserving a DMA buffer.
        call    fs_removable_restore_state
.out:
        fs_leave
        ret

; EBX medium, R12 device record. Publish only after IDENTIFY and then
; mount through the same FAT32/ISO code used at boot.
fs_ahci_mount:
        fs_enter
        mov     r14d,[fs_active_volume]
        mov     r15d,[blk_active_medium]
        call    fs_removable_select
        call    ahci_probe_device
        test    eax,eax
        jnz     .reject
        call    ahci_publish
        call    fs_scan_medium
        test    eax,eax
        jz      .restore
        cmp     qword [blk_backend],atapi_read
        je      .restore               ; a connected optical drive can be empty
.reject:
        call    ahci_release_port
        call    fs_ahci_clear
.restore:
        call    fs_removable_restore
        fs_leave
        ret

fs_ahci_retire:
        fs_enter
        mov     r14d,[fs_active_volume]
        mov     r15d,[blk_active_medium]
        call    fs_removable_select
        mov     ecx,ebx
        call    fs_forget_removable_medium
        call    ahci_release_port
        call    fs_ahci_clear
        call    fs_removable_restore
        fs_leave
        ret

fs_ahci_clear:
        xor     eax,eax
        mov     [blk_ready],rax
        mov     [blk_backend],rax
        mov     [blk_write_backend],rax
        mov     [blk_capacity],rax
        mov     [blk_readonly],al
        ret
