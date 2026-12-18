; Port ownership and hot-plug are serviced on the same BSP as block I/O.
; Never reuse a receive/command buffer until the port engines stop.
AHCI_HOTPLUG_TICKS = 4
AHCI_RESET_HOLD_TICKS = 1              ; at least 1 ms of COMRESET
AHCI_LINK_TIMEOUT_TICKS = 2 * IRQ_TICK_HZ

ahci_prepare_medium:
        blk_enter
        call    ahci_medium
        mov     r12,rax
        mov     rcx,rdx
        sub     rsp,96
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        mov     rdx,[rsp+80]
        add     rsp,96
        test    eax,eax
        jnz     .out
        mov     [r12+AHCI_DEVICE_PHYS],rdx
.out:
        blk_leave
        ret

; R12 device record, R11 its port. Start only the FIS receiver.
ahci_start_fis:
        blk_enter
        mov     rax,[r12+AHCI_DEVICE_PHYS]
        add     rax,AHCI_DMA_BYTES-1
        shr     rax,32
        jz      .stop
        mov     rax,[r12+AHCI_DEVICE_HBA]
        mov     rax,[rax+AHCI_HBA_ABAR]
        test    dword [rax],0x80000000       ; CAP.S64A
        jz      .unused
.stop:
        call    ahci_stop
        test    eax,eax
        jnz     .unused
        mov     dword [r11+0x14],0
        and     dword [r11+AHCI_CMD],not ((1 shl 26) or (1 shl 27)) ; ALPE / ASP
        or      dword [r11+AHCI_SCTL],0x300  ; prevent Partial and Slumber transitions
        mov     rax,[r12+AHCI_DEVICE_PHYS]
        mov     [r11],eax
        mov     rdx,rax
        shr     rdx,32
        mov     [r11+4],edx
        add     rax,AHCI_DMA_RECEIVED
        mov     [r11+8],eax
        shr     rax,32
        mov     [r11+12],eax
        mov     rdx,[r12+AHCI_DEVICE_HBA]
        call    ahci_port_number
        bts     dword [rdx+AHCI_HBA_OWNED],eax
        mov     dword [r11+AHCI_SERR],-1
        mov     dword [r11+AHCI_IS],-1
        or      dword [r11+AHCI_CMD],0x10
        call    ahci_wake_link
        xor     eax,eax
        jmp     .out
.unused:
        ; No DMA buffer was installed during this attempt.
        mov     qword [r12+AHCI_DEVICE_PORT],0
        mov     eax,BLK_EIO
.out:
        blk_leave
        ret

; R12 device record. Start commands and identify the disk or optical drive.
ahci_probe_device:
        blk_enter
        mov     r14,[r12+AHCI_DEVICE_HBA]
        mov     r11,[r12+AHCI_DEVICE_PORT]
        mov     ebp,0xec
        cmp     dword [r11+AHCI_SIG],AHCI_ATA_SIG
        je      .start
        cmp     dword [r11+AHCI_SIG],ATAPI_SATA_SIGNATURE
        jne     .invalid
        mov     ebp,ATAPI_IDENTIFY
.start:
        call    ahci_check_link
        jc      .invalid
        and     dword [r11+AHCI_CMD],not (1 shl 24)
        cmp     ebp,ATAPI_IDENTIFY
        jne     .engine
        or      dword [r11+AHCI_CMD],1 shl 24
.engine:
        or      dword [r11+AHCI_CMD],1
        mov     byte [r12+AHCI_DEVICE_LIVE],1
        mov     byte [r12+AHCI_DEVICE_NCQ],0
        lea     rdi,[ata_capacity]
        xor     eax,eax
        mov     ecx,(ata_device_end-ata_capacity)/8
        cld
        rep stosq
        mov     eax,ebp
        xor     ecx,ecx
        mov     r8d,1
        xor     r9d,r9d
        call    ahci_issue
        test    eax,eax
        jnz     .out
        call    ahci_medium
        lea     rdi,[ata_ident]
        lea     rsi,[rdx+AHCI_DMA_BUFFER]
        mov     ecx,64
        rep movsq
        cmp     ebp,ATAPI_IDENTIFY
        je      .packet
        call    ata_decode_identify
        test    eax,eax
        jnz     .out
        mov     rax,[r14+AHCI_HBA_ABAR]
        test    dword [rax],AHCI_CAP_NCQ
        jz      .number
        cmp     byte [ata_lba48],0
        je      .number
        mov     ax,[ata_ident+76*2]     ; SATA capabilities
        cmp     ax,0xffff              ; unreported IDENTIFY word
        je      .number
        test    ax,1 shl 8
        setnz   byte [r12+AHCI_DEVICE_NCQ]
.number:
        mov     rdx,r14
        mov     r11,[r12+AHCI_DEVICE_PORT]
        call    ahci_port_number
        mov     ecx,[r14+AHCI_HBA_NAMES+rax*4]
        test    ecx,ecx
        jnz     .name
        mov     ecx,[ahci_sata_count]
        inc     ecx
        mov     [ahci_sata_count],ecx
        mov     [r14+AHCI_HBA_NAMES+rax*4],ecx
.name:
        dec     ecx
        mov     [ata_legacy_index],ecx
        xor     eax,eax
        jmp     .out
.packet:
        lea     rcx,[atapi_sata_packet]
        call    atapi_setup
        jmp     .out
.invalid:
        mov     eax,BLK_ENOTREADY
.out:
        blk_leave
        ret

ahci_publish:
        mov     r11,[r12+AHCI_DEVICE_PORT]
        mov     rdx,[r12+AHCI_DEVICE_HBA]
        call    ahci_port_number
        mov     ecx,[blk_active_medium]
        inc     ecx
        mov     [rdx+AHCI_HBA_MEDIA+rax*4],ecx
        mov     eax,[rdx+AHCI_HBA_PCI]
        mov     [ata_pci],eax
        mov     byte [r12+AHCI_DEVICE_PHASE],AHCI_PHASE_BOUND
        cmp     qword [ata_packet_exec],atapi_sata_packet
        je      atapi_publish
        mov     rax,[ata_capacity]
        mov     [blk_capacity],rax
        mov     qword [blk_backend],ahci_read
        mov     qword [blk_write_backend],ahci_write
        mov     byte [blk_readonly],0
        mov     qword [blk_ready],1
        xor     eax,eax
        ret

; RDX controller record, R11 port base. EAX = port number.
ahci_port_number:
        mov     rax,r11
        sub     rax,[rdx+AHCI_HBA_ABAR]
        sub     eax,0x100
        shr     eax,7
        ret

; R11 port base. EAX = the SATA interface's detection state.
ahci_link_status:
        mov     eax,[r11+AHCI_SSTS]
        and     eax,15
        ret

; DET=1/3 or a non-active power state can represent an attached device.
ahci_link_candidate:
        sub     rsp,40
        call    ahci_link_status
        lea     rsp,[rsp+40]
        cmp     eax,3
        je      .present
        cmp     eax,1
        je      .present
        xor     eax,eax
        test    dword [r11+AHCI_SSTS],0xe00
        setnz   al
        ret
.present:
        mov     eax,1
        ret

; RDX controller record, R11 idle port. Request staggered spin-up once.
ahci_spinup_port:
        mov     rax,[rdx+AHCI_HBA_ABAR]
        test    dword [rax],1 shl 27    ; CAP.SSS
        jz      .not_requested
        mov     eax,[r11+AHCI_CMD]
        test    eax,2                  ; PxCMD.SUD
        jnz     .not_requested
        or      eax,2
        test    eax,1 shl 20            ; cold presence detection supports POD
        jz      .start
        or      eax,4
.start:
        mov     [r11+AHCI_CMD],eax
        mov     eax,1
        ret
.not_requested:
        xor     eax,eax
        ret

include 'ahci-power.inc'

ahci_reset_assert:
        mov     eax,[r11+AHCI_SCTL]
        and     eax,not 15
        or      eax,1
        mov     [r11+AHCI_SCTL],eax
        ret

ahci_reset_release:
        and     dword [r11+AHCI_SCTL],not 15
        ret

ahci_clear_port_status:
        mov     dword [r11+AHCI_SERR],-1
        mov     dword [r11+AHCI_IS],-1
        ret

; R11 port with an installed FIS receiver. Return a supported signature
; when communication is active, or zero while a device has yet to report.
ahci_probe_signature:
        sub     rsp,40
        call    ahci_link_status
        lea     rsp,[rsp+40]
        cmp     eax,3
        jne     .pending
        test    dword [r11+AHCI_SSTS],0xe00
        jnz     .pending
        mov     eax,[r11+AHCI_SIG]
        cmp     eax,AHCI_ATA_SIG
        je      .out
        cmp     eax,ATAPI_SATA_SIGNATURE
        je      .out
.pending:
        xor     eax,eax
.out:
        ret

ahci_probe_ready:
        test    dword [r11+AHCI_TFD],0x88 ; BSY or DRQ
        jz      ahci_probe_signature
        xor     eax,eax
        ret

; Before the desktop timer is active, use the PIT for real deadlines.
; After a reset the DMA-backed FIS receiver must remain enabled so the
; device can send its signature. Release DET even if the timer fails.
ahci_boot_link:
        sub     rsp,40
        call    ahci_probe_signature
        test    eax,eax
        jnz     .wait_setup
        call    ahci_reset_assert
        mov     ecx,23864               ; hold COMRESET for at least 20 ms
        call    pit_poll_delay
        setc    byte [rsp+32]
        call    ahci_reset_release
        cmp     byte [rsp+32],0
        jne     .missing
.wait_setup:
        mov     r9d,200                ; poll for up to two seconds
.wait:
        call    ahci_probe_ready
        test    eax,eax
        jnz     .ready
        mov     ecx,11932               ; 10 ms between polls
        call    pit_poll_delay
        jc      .missing
        dec     r9d
        jnz     .wait
.missing:
        xor     eax,eax
        jmp     .out
.ready:
        call    ahci_clear_port_status
.out:
        add     rsp,40
        ret

; CF marks media that can no longer safely serve its cached filesystem.
; A change latch is kept until the desktop poll has retired the medium.
ahci_check_index:
        imul    eax,AHCI_DEVICE_BYTES
        cmp     byte [ahci_devices+rax+AHCI_DEVICE_LIVE],0
        je      ahci_link_missing
        mov     r11,[ahci_devices+rax+AHCI_DEVICE_PORT]
ahci_check_link:
        test    dword [r11+AHCI_SERR],AHCI_LINK_CHANGE
        jnz     ahci_link_missing
        push    rax
        call    ahci_link_status
        cmp     eax,3
        pop     rax
        jne     ahci_link_missing
        clc
        ret
ahci_link_missing:
        stc
        ret

; R12 record. If stopping fails, retain the DMA reservation.
ahci_release_port:
        mov     byte [r12+AHCI_DEVICE_LIVE],0
        mov     r11,[r12+AHCI_DEVICE_PORT]
        test    r11,r11
        jz      .idle
        sub     rsp,40
        call    ahci_stop
        add     rsp,40
        test    eax,eax
        jnz     .pinned
        ; Once stopped there are no commands to protect. Leave an absent
        ; port's SEEN bit clear so its next connection can be probed.
        mov     dword [r11+AHCI_SERR],AHCI_LINK_CHANGE
        mov     qword [r12+AHCI_DEVICE_PORT],0
        sub     rsp,40
        call    ahci_release_batch
        add     rsp,40
.idle:
        mov     byte [r12+AHCI_DEVICE_PHASE],0
        xor     eax,eax
        ret
.pinned:
        mov     byte [r12+AHCI_DEVICE_PHASE],AHCI_PHASE_DEAD
        ret
