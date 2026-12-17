; xHCI host controller transport. See xHCI 1.2, sections 4.2, 4.6,
; 5.3 through 5.6, and 7.1. Polling here runs on the BSP at boot, before
; the desktop reprograms the LAPIC timer for its periodic interrupts.

XHCI_PCI_CLASS     = 0x0c0330
XHCI_PCI_MEMORY    = 2
XHCI_PCI_MASTER    = 4
XHCI_PCI_NO_INTX   = 0x400
XHCI_MMIO_VA       = 0xFFFFC00022000000 + XHCI_INSTANCE * XHCI_MMIO_MAX
XHCI_MMIO_MAX      = 0x100000

XHCI_HCSPARAMS1    = 4
XHCI_HCSPARAMS2    = 8
XHCI_HCCPARAMS1    = 0x10
XHCI_DBOFF         = 0x14
XHCI_RTSOFF        = 0x18
XHCI_USBCMD        = 0
XHCI_USBSTS        = 4
XHCI_PAGESIZE      = 8
XHCI_CRCR          = 0x18
XHCI_DCBAAP        = 0x30
XHCI_CONFIG        = 0x38
XHCI_PORTSC        = 0x400
XHCI_PORT_STRIDE   = 16
XHCI_RUN           = 1
XHCI_RESET         = 2
XHCI_HALTED        = 1
XHCI_NOT_READY     = 1 shl 11
XHCI_FATAL_STATUS  = (1 shl 2) or (1 shl 12)
XHCI_LEGACY_ID     = 1
XHCI_BIOS_OWNED    = 1 shl 16
XHCI_OS_OWNED      = 1 shl 24
XHCI_IMAN          = 0x20
XHCI_ERSTSZ        = 0x28
XHCI_ERSTBA        = 0x30
XHCI_ERDP          = 0x38
XHCI_EHB           = 8

XHCI_TRB_BYTES     = 16
XHCI_TRB_LINK      = 6
XHCI_TRB_ENABLE    = 9
XHCI_TRB_DISABLE   = 10
XHCI_TRB_NOP       = 23
XHCI_TRB_TRANSFER  = 32
XHCI_TRB_COMPLETE  = 33
XHCI_TRB_TOGGLE    = 2
XHCI_TRB_SUCCESS   = 1
XHCI_RING_TRBS     = 64
XHCI_MAX_SCRATCH   = 1023

XHCI_ABSENT        = 0
XHCI_READY         = 1
XHCI_FAILED        = 2

XHCI_STAGE_ABSENT  = 0
XHCI_STAGE_BAR     = 1
XHCI_STAGE_REGS    = 2
XHCI_STAGE_HANDOFF = 3
XHCI_STAGE_RESET   = 4
XHCI_STAGE_DMA     = 5
XHCI_STAGE_COMMAND = 6
XHCI_STAGE_ENUM    = 7
XHCI_STAGE_READY   = 8

; Return XHCI_ABSENT, XHCI_READY or XHCI_FAILED. Activate one controller.
xhci_init:
        input_enter
        mov     r12d,[xhci_scan_next]
.scan:
        mov     ecx, r12d
        call    pci_next_function
        test    eax, eax
        jz      .absent
        lea     r12d, [rdx + 1]
        mov     ebx, r8d
        lea     ecx, [rbx + 8]
        call    pci_cfg_read
        shr     eax, 8
        cmp     eax, XHCI_PCI_CLASS
        jne     .scan

        mov     ecx, ebx
        call    pci_cfg_read
        mov     [xhci_scan_next],r12d
        mov     [xhci_host_id], eax
        mov     eax, ebx
        shr     eax, 8
        mov     [xhci_host_bdf], ax
        mov     byte [xhci_host_stage], XHCI_STAGE_BAR
        call    xhci_map_bar
        test    eax, eax
        jnz     .fail
        mov     r12, XHCI_MMIO_VA

        ; Validate each register block before taking ownership.
        mov     byte [xhci_host_stage], XHCI_STAGE_REGS
        mov     eax, [r12]
        cmp     eax, -1
        je      .restore
        movzx   eax, al
        cmp     eax, 0x20
        jb      .restore
        test    al, 3
        jnz     .restore
        lea     r13, [r12 + rax]
        mov     ecx, [r12 + XHCI_HCSPARAMS1]
        test    cl, cl
        jz      .restore
        movzx   edx, cl
        mov     [xhci_slots], edx
        shr     ecx, 24
        mov     [xhci_ports], ecx
        shl     ecx, 4
        lea     eax, [rax + rcx + XHCI_PORTSC]
        cmp     eax, [xhci_bar_size]
        ja      .restore

        mov     eax, [r12 + XHCI_DBOFF]
        and     eax, -4
        cmp     eax, 0x20
        jb      .restore
        mov     ecx, [xhci_slots]
        lea     rdx, [rax + rcx*4 + 4]
        cmp     rdx, [xhci_bar_size]
        ja      .restore
        add     rax, r12
        mov     [xhci_doorbells], rax

        mov     eax, [r12 + XHCI_RTSOFF]
        and     eax, -32
        cmp     eax, 0x20
        jb      .restore
        lea     rdx, [rax + XHCI_ERDP + 8]
        cmp     rdx, [xhci_bar_size]
        ja      .restore
        lea     r14, [r12 + rax]
        mov     [xhci_runtime], r14

        ; The IRQ self-test leaves a masked periodic timer. The waits
        ; below require a masked one-shot which stays at zero on expiry.
        mov     rax, IRQ_LAPIC_VA
if defined K64_RUNTIME
        lapic_write rax, IRQ_LAPIC_LVT_TIMER, IRQ_LVT_MASK
else
        mov     dword [rax + IRQ_LAPIC_LVT_TIMER], IRQ_LVT_MASK
end if
        mov     byte [xhci_host_stage], XHCI_STAGE_HANDOFF
        test    dword [r13 + XHCI_USBSTS], XHCI_NOT_READY
        jnz     .handoff
        ; Retain the firmware's port state before requesting ownership.
        mov     rdx, r13
        call    xhci_capture_ports_at
        movzx   eax, byte [xhci_ports_powered]
        mov     [xhci_pp_before_handoff], ax
if defined K64_USB_DIAG
        mov     eax,[xhci_root_pp]
        mov     [xhci_fw_pp],eax
        mov     eax,[xhci_root_ccs]
        mov     [xhci_fw_ccs],eax
end if
.handoff:
        call    xhci_take_ownership
        test    eax, eax
        jnz     .restore
        mov     [xhci_operational], r13
        lea     ecx, [rbx + 4]
        mov     edx, [xhci_pci_command]
        and     edx, not XHCI_PCI_MASTER
        or      edx, XHCI_PCI_MEMORY or XHCI_PCI_NO_INTX
        call    pci_cfg_write

        mov     byte [xhci_host_stage], XHCI_STAGE_RESET
        call    xhci_calibrate_tsc
        test    eax, eax
        jnz     .restore
        lea     rcx, [r13 + XHCI_USBSTS]
        mov     edx, XHCI_NOT_READY
        xor     r8d, r8d
        call    xhci_wait
        test    eax, eax
        jnz     .restore
        mov     dword [r13 + XHCI_USBCMD], 0
        lea     rcx, [r13 + XHCI_USBSTS]
        mov     edx, XHCI_HALTED
        mov     r8d, edx
        call    xhci_wait
        test    eax, eax
        jnz     .restore
        call    xhci_capture_ports
        movzx   eax,byte [xhci_ports_powered]
        mov     [xhci_pp_before_reset],ax
if defined K64_USB_DIAG
        mov     eax,[xhci_root_pp]
        mov     [xhci_pre_pp],eax
        mov     eax,[xhci_root_ccs]
        mov     [xhci_pre_ccs],eax
end if
        mov     dword [r13 + XHCI_USBCMD], XHCI_RESET
        ; Intel xHC can hang if any register is accessed immediately after
        ; HCRST. Use the boot-calibrated TSC, with no xHC reads in the delay.
        cmp     word [xhci_host_id], 0x8086
        jne     .wait_reset
        mov     ecx, 1
        call    xhci_delay_ms
.wait_reset:
        lea     rcx, [r13 + XHCI_USBCMD]
        mov     edx, XHCI_RESET
        xor     r8d, r8d
        call    xhci_wait
        test    eax, eax
        jnz     .restore
        lea     rcx, [r13 + XHCI_USBSTS]
        mov     edx, XHCI_NOT_READY
        xor     r8d, r8d
        call    xhci_wait
        test    eax, eax
        jnz     .restore
        test    dword [r13 + XHCI_PAGESIZE], 1
        jz      .restore

        call    xhci_capture_ports
        movzx   eax,byte [xhci_ports_powered]
        mov     [xhci_pp_after_reset],ax
if defined K64_USB_DIAG
        mov     eax,[xhci_root_pp]
        mov     [xhci_post_pp],eax
        mov     eax,[xhci_root_ccs]
        mov     [xhci_post_ccs],eax
end if

        ; ERSTBA publication can trigger DMA before Run is set.
        mov     byte [xhci_host_stage], XHCI_STAGE_DMA
        lea     ecx, [rbx + 4]
        mov     edx, [xhci_pci_command]
        or      edx, XHCI_PCI_MEMORY or XHCI_PCI_MASTER or XHCI_PCI_NO_INTX
        call    pci_cfg_write
        call    xhci_setup_dma
        test    eax, eax
        jnz     .stop
        test    dword [r13 + XHCI_USBSTS], XHCI_FATAL_STATUS
        jnz     .stop
        mov     dword [r13 + XHCI_USBCMD], XHCI_RUN
        lea     rcx, [r13 + XHCI_USBSTS]
        mov     edx, XHCI_HALTED
        xor     r8d, r8d
        call    xhci_wait
        test    eax, eax
        jnz     .stop

        ; PORTSC writes require HCHalted cleared. Power up before debounce.
        call    xhci_restore_root_power
        call    xhci_capture_ports

        mov     byte [xhci_host_stage], XHCI_STAGE_COMMAND
        xor     ecx, ecx
        xor     edx, edx
        mov     r8d, XHCI_TRB_NOP shl 10
        call    xhci_command
        test    eax, eax
        jnz     .stop

        ; Exercise a slot allocation and return it before USB enumeration.
        xor     ecx, ecx
        xor     edx, edx
        mov     r8d, XHCI_TRB_ENABLE shl 10
        call    xhci_command
        test    eax, eax
        jnz     .stop
        test    edx, edx
        jz      .stop
        cmp     edx, [xhci_slots]
        ja      .stop
        mov     r8d, edx
        shl     r8d, 24
        or      r8d, XHCI_TRB_DISABLE shl 10
        xor     ecx, ecx
        xor     edx, edx
        call    xhci_command
        test    eax, eax
        jnz     .stop

        ; Stop legacy emulation before probing physical PS/2 devices.
        ; The input layer merges their events with native USB HID.
        call    input_ps2_probe_once
        mov     byte [xhci_host_stage], XHCI_STAGE_ENUM
        call    xhci_enumerate
        test    eax, eax
        jnz     .stop
        mov     byte [xhci_online],1
        mov     byte [xhci_host_stage], XHCI_STAGE_READY
        mov     eax, [r13 + XHCI_USBSTS]
        mov     [xhci_host_status], eax
        mov     eax,XHCI_READY
        jmp     .out
.stop:
        mov     eax, [r13 + XHCI_USBSTS]
        mov     [xhci_host_status], eax
        call    usb_bot_abandon_init
        ; Enumeration may already have published these before a later
        ; controller error. Never expose their queues to desktop services.
        mov     dword [usb_serial_ftdi+usb_serial_slot],0
        mov     dword [usb_serial_acm+usb_serial_slot],0
        mov     dword [usb_net_slot],0
        mov     byte [xhci_host_devices], 0
        call    xhci_merge_devices
        mov     qword [xhci_hub_probe_mask],0
        ; Reclaim scratchpads only after the controller confirms its halt.
        mov     dword [r13 + XHCI_USBCMD], 0
        lea     rcx, [r13 + XHCI_USBSTS]
        mov     edx, XHCI_HALTED
        mov     r8d, edx
        call    xhci_wait
        mov     r15d, eax
        lea     ecx, [rbx + 4]
        mov     edx, [xhci_pci_command]
        and     edx, not XHCI_PCI_MASTER
        or      edx, XHCI_PCI_NO_INTX
        call    pci_cfg_write
        test    r15d, r15d
        jnz     .fail
        call    xhci_free_scratch
        jmp     .fail
.restore:
        lea     ecx, [rbx + 4]
        mov     edx, [xhci_pci_command]
        ; After ownership, old firmware DMA rings are no longer valid.
        cmp     qword [xhci_operational], 0
        je      .write_command
        mov     eax, [r13 + XHCI_USBSTS]
        mov     [xhci_host_status], eax
        and     edx, not XHCI_PCI_MASTER
        or      edx, XHCI_PCI_NO_INTX
.write_command:
        call    pci_cfg_write
.fail:
        mov     eax, XHCI_FAILED
        jmp     .out
.absent:
        mov     eax, XHCI_ABSENT
.out:
        mov     r15d, eax
        cmp     word [xhci_pp_before_handoff],0x100
        jne     .report_power
        cmp     word [xhci_pp_before_reset],0x100
        je      .report_host
.report_power:
        call    xhci_report_reset_power
.report_host:
if XHCI_INSTANCE <> 0
        test    r15d,r15d
        jz      .no_host
end if
        call    xhci_report_host
.no_host:
        mov     eax, r15d
        input_leave
        ret

include 'xhci-pci.inc'
include 'xhci-rings.inc'
include 'xhci-enumeration.inc'
include 'xhci-control.inc'
include 'xhci-diagnostics.inc'
include 'xhci-hub.inc'
include 'xhci-hub-runtime.inc'
include 'xhci-slots.inc'
include 'xhci-root-runtime.inc'
include 'xhci-hid.inc'
include 'xhci-root-resume.inc'
include 'hid-boot-keys.inc'
include 'xhci-ctl-clock.inc'
include 'mass-storage-bot.inc'
include 'xhci-bulk.inc'
include 'cdc-notify.inc'
include 'serial-bulk.inc'
include 'ftdi-serial.inc'
include 'cdc-acm.inc'
include 'cdc-ecm.inc'
include 'cdc-ncm.inc'
include 'rndis.inc'
include 'network-bulk.inc'
include 'network-notify.inc'
