; Enumerate the root ports and hand USB 2.0 hubs to the downstream driver.
; Release unused device contexts only after Disable Slot.
XHCI_PORT_CONNECT  = 1
XHCI_PORT_ENABLED  = 2
XHCI_PORT_OVERCURRENT = 1 shl 3
XHCI_PORT_RESET    = 1 shl 4
XHCI_PORT_PLS      = 15 shl 5
XHCI_PORT_U3       = 3 shl 5
XHCI_PORT_RESUME   = 15 shl 5
XHCI_PORT_LWS      = 1 shl 16
XHCI_PORT_PLC      = 1 shl 22
XHCI_PORT_WAKE_BITS = 7 shl 25
XHCI_PORT_POWER    = 1 shl 9
XHCI_PORT_CHANGES  = 0x00fe0000
XHCI_PORT_CONNECT_CHANGE = 1 shl 17
XHCI_PORT_ENABLE_CHANGE = 1 shl 18
XHCI_PORT_WARM_RESET_CHANGE = 1 shl 19
XHCI_PORT_OVERCURRENT_CHANGE = 1 shl 20
XHCI_PORT_RESET_CHANGE = 1 shl 21
XHCI_PORT_WARM_RESET = 1 shl 31
XHCI_PORT_INDICATOR = 3 shl 14
XHCI_PORT_PRESERVE = XHCI_PORT_POWER or XHCI_PORT_INDICATOR or XHCI_PORT_WAKE_BITS
XHCI_PORT_ATTACH_CHANGES = XHCI_PORT_CONNECT_CHANGE or XHCI_PORT_OVERCURRENT_CHANGE
XHCI_CAP_PROTOCOL  = 2
XHCI_CAP_PPC       = 1 shl 3
XHCI_CAP_CTX64     = 1 shl 2

XHCI_TRB_ADDRESS   = 11
XHCI_TRB_EVALUATE  = 13
XHCI_TRB_STOP_EP   = 15
USB_DESCRIPTOR_DEVICE = 1
USB_DESCRIPTOR_CONFIG = 2
USB_DESCRIPTOR_INTERFACE = 4
USB_BOOT_KEYBOARD  = 1
USB_BOOT_MOUSE     = 2
USB_MASS_STORAGE   = 4
USB_HUB_DEVICE     = 8
XHCI_ROUTE_MASK    = 0xfffff
XHCI_SLOT_MTT      = 1 shl 25
XHCI_SLOT_PUBLISHED = 20
XHCI_DEVICE_CONTEXTS = 4 + XHCI_HID_ENDPOINTS + USB_BOT_LIMIT + XHCI_HUB_LIMIT
assert XHCI_DEVICE_CONTEXTS < 32

macro xhci_note_overcurrent port*
        bts     qword [xhci_root_no_repower],port
if defined K64_USB_DIAG
        bts     qword [xhci_oc_history],port
        jc      @f
        mov     byte [app_window_dirty],1
@@:
end if
end macro

; Restore software-controlled power with the controller running.
; Leave ports reporting overcurrent to the controller's protection logic.
xhci_restore_root_power:
        mov     rax, XHCI_MMIO_VA
        test    dword [rax + XHCI_HCCPARAMS1], XHCI_CAP_PPC
        jz      .done
        mov     byte [xhci_ports_ppc], 1
        mov     ecx,[xhci_ports]
        test    ecx,ecx
        jz      .done
        mov     rdx,[xhci_operational]
        add     rdx,XHCI_PORTSC
.power:
        mov     eax,[rdx]
        test    eax,XHCI_PORT_OVERCURRENT or XHCI_PORT_OVERCURRENT_CHANGE
        jz      .check_power
        mov     r8d,[xhci_ports]
        sub     r8d,ecx
        inc     r8d
        xhci_note_overcurrent r8
        jmp     .next_power
.check_power:
        test    eax,XHCI_PORT_POWER
        jnz     .next_power
        ; A controller reset can clear an overcurrent latch observed at handoff.
        mov     r8d,[xhci_ports]
        sub     r8d,ecx
        inc     r8d
        bt      qword [xhci_root_no_repower],r8
        jc      .next_power
        and     eax, XHCI_PORT_INDICATOR or XHCI_PORT_WAKE_BITS
        or      eax, XHCI_PORT_POWER
        mov     [rdx],eax
.next_power:
        add     rdx,XHCI_PORT_STRIDE
        dec     ecx
        jnz     .power
.done:
        ret

xhci_enumerate:
        input_enter
        call    xhci_read_protocols
        mov     r12, [xhci_operational]
        add     r12, XHCI_PORTSC
        mov     r13d, [xhci_ports]
        test    r13d, r13d
        jz      .done
        ; Let port power stabilize and allow time for USB attach debounce.
        mov     ecx,120
        call    xhci_delay_ms
        mov     r14d, 1
.port:
        mov     eax, [r12]
        test    eax,XHCI_PORT_OVERCURRENT or XHCI_PORT_OVERCURRENT_CHANGE
        jz      .check_connection
        xhci_note_overcurrent r14
.check_connection:
        and     eax,XHCI_PORT_POWER or XHCI_PORT_CONNECT or XHCI_PORT_OVERCURRENT
        cmp     eax,XHCI_PORT_POWER or XHCI_PORT_CONNECT
        jne     .next
        mov     rcx, r12
        mov     edx, r14d
        ; A failed descriptor read is still a scanned attachment. Do not
        ; turn a local enumeration failure into periodic reset attempts.
        bts     qword [xhci_root_present],r14
        call    xhci_enumerate_port
        test    eax, eax
        jnz     .out
.next:
        add     r12, XHCI_PORT_STRIDE
        inc     r14d
        cmp     r14d, r13d
        jbe     .port
.done:
        xor     eax, eax
.out:
        mov     ebx, eax
        ; Sample after enumeration, before a failed controller is halted.
        call    xhci_capture_ports
        call    xhci_report_ports
        mov     eax, ebx
        input_leave
        ret

; Caller has validated the PORTSC aperture. PP is reported state, not a
; measurement of VBUS. Only volatile registers are used.
xhci_capture_ports:
        mov     rdx, [xhci_operational]
; RDX = validated operational base, including before ownership.
xhci_capture_ports_at:
if defined K64_USB_DIAG
        mov     dword [xhci_root_pp],0
        mov     dword [xhci_root_ccs],0
        mov     dword [xhci_root_oc],0
        mov     dword [xhci_root_enabled],0
        mov     dword [xhci_root_u3],0
        mov     r9d,1                   ; bit zero = root port 1
end if
        mov     byte [xhci_ports_powered], 0
        mov     byte [xhci_ports_connected], 0
        mov     byte [xhci_ports_overcurrent], 0
        mov     ecx, [xhci_ports]
        test    ecx, ecx
        jz      .done
        add     rdx, XHCI_PORTSC
.next:
        mov     eax, [rdx]
        cmp     eax, -1
        je      .advance
        test    eax,XHCI_PORT_OVERCURRENT or XHCI_PORT_OVERCURRENT_CHANGE
        jz      .count
        mov     r8d,[xhci_ports]
        sub     r8d,ecx
        inc     r8d
        xhci_note_overcurrent r8
.count:
        test    eax, XHCI_PORT_POWER
        setnz   r8b
        add     [xhci_ports_powered], r8b
        test    eax, XHCI_PORT_CONNECT
        setnz   r8b
        add     [xhci_ports_connected], r8b
        test    eax, XHCI_PORT_OVERCURRENT
        setnz   r8b
        add     [xhci_ports_overcurrent], r8b
if defined K64_USB_DIAG
        test    eax,XHCI_PORT_POWER
        jz      .connection
        or      [xhci_root_pp],r9d
.connection:
        test    eax,XHCI_PORT_CONNECT
        jz      .overcurrent
        or      [xhci_root_ccs],r9d
        test    eax,XHCI_PORT_ENABLED
        jz      .link
        or      [xhci_root_enabled],r9d
.link:
        mov     r10d,eax
        and     r10d,XHCI_PORT_PLS
        cmp     r10d,XHCI_PORT_U3
        jne     .overcurrent
        or      [xhci_root_u3],r9d
.overcurrent:
        test    eax,XHCI_PORT_OVERCURRENT
        jz      .advance
        or      [xhci_root_oc],r9d
end if
.advance:
if defined K64_USB_DIAG
        shl     r9d,1                   ; higher ports still included in totals
end if
        add     rdx, XHCI_PORT_STRIDE
        dec     ecx
        jnz     .next
.done:
        ret

; Read the Supported Protocol ranges before interpreting PORTSC speed IDs.
xhci_read_protocols:
        mov     r8, XHCI_MMIO_VA
        mov     eax, [r8 + XHCI_HCCPARAMS1]
        shr     eax, 16
        shl     eax, 2
        cmp     eax, 0x20
        jb      .done
        lea     r9, [xhci_port_protocol]
        mov     r11d, 256
.next:
        lea     rdx, [rax + 4]
        cmp     rdx, [xhci_bar_size]
        ja      .done
        mov     ecx, [r8 + rax]
        cmp     cl, XHCI_CAP_PROTOCOL
        jne     .advance
        lea     rdx, [rax + 16]
        cmp     rdx, [xhci_bar_size]
        ja      .done
        cmp     dword [r8 + rax + 4], 'USB '
        jne     .advance
        mov     edx, [r8 + rax + 8]
        movzx   r10d, dl
        test    r10d, r10d
        jz      .advance
        movzx   edx, dh
        add     edx, r10d
        dec     edx
        cmp     edx, [xhci_ports]
        ja      .advance
        ; Combine the major protocol number and slot type.
        push    rax
        mov     eax, [r8 + rax + 12]
        and     eax, 31
        shl     eax, 8
        shr     ecx, 24
        or      eax, ecx
        cmp     r10d, edx
        ja      .range_done
.port:
        mov     [r9 + r10*2], ax
        inc     r10d
        cmp     r10d, edx
        jbe     .port
.range_done:
        pop     rax
        mov     ecx, [r8 + rax]
.advance:
        movzx   ecx, ch
        test    ecx, ecx
        jz      .done
        lea     eax, [rax + rcx * 4]
        dec     r11d
        jnz     .next
.done:
        ret

; RCX = PORTSC, EDX = one-based root port. Device errors are local.
xhci_enumerate_port:
        input_enter
        mov     rsi, rcx
        xor     r15d,r15d
        mov     r13d, edx
        btr     qword [xhci_root_retry_pending],r13
        setc    r15b
        lea     rax, [xhci_port_protocol]
        movzx   ebx, word [rax + r13*2]
.attempt:
        mov     r12,rsi

        mov     eax, [r12]
        ; An earlier reset may outlive handoff or the first wait timeout.
        ; Leave the controller to finish it without blocking other ports.
        cmp     eax,-1
        je      .skip
        test    eax, XHCI_PORT_RESET or XHCI_PORT_WARM_RESET
        jnz     .reset_busy
        mov     edx, eax
        and     edx, XHCI_PORT_POWER or XHCI_PORT_CONNECT or XHCI_PORT_OVERCURRENT
        cmp     edx, XHCI_PORT_POWER or XHCI_PORT_CONNECT
        jne     .skip
        test    eax,XHCI_PORT_OVERCURRENT_CHANGE
        jz      .ack_initial
        xhci_note_overcurrent r13
.ack_initial:
        mov     edx, eax
        and     edx, XHCI_PORT_PRESERVE or XHCI_PORT_CHANGES
        mov     [r12], edx              ; clear stale W1C indications
        cmp     bl, 3
        jb      .usb2_reset
        test    eax, XHCI_PORT_ENABLED
        jnz     .read_status           ; SuperSpeed link trained by hardware
        and     eax, XHCI_PORT_PRESERVE
        or      eax, XHCI_PORT_WARM_RESET
        mov     edx, XHCI_PORT_RESET or XHCI_PORT_WARM_RESET or XHCI_PORT_WARM_RESET_CHANGE
        mov     r8d, XHCI_PORT_WARM_RESET_CHANGE
        jmp     .reset
.usb2_reset:
        and     eax, XHCI_PORT_PRESERVE
        or      eax, XHCI_PORT_RESET
        mov     edx, XHCI_PORT_RESET or XHCI_PORT_RESET_CHANGE
        mov     r8d, XHCI_PORT_RESET_CHANGE
.reset:
        mov     [r12], eax
        mov     rcx, r12
        call    xhci_wait_tsc
        test    eax, eax
        jnz     .reset_failed
        mov     eax, [r12]
        mov     edx, eax
        ; Leave a new CSC/OCC for event dispatch or desktop reconciliation.
        and     edx, XHCI_PORT_PRESERVE or (XHCI_PORT_CHANGES and not XHCI_PORT_ATTACH_CHANGES)
        mov     [r12], edx
        ; USB 2.0 requires reset recovery before the host sends SET_ADDRESS.
        ; Re-read PORTSC afterwards: the device may drop off during recovery.
        cmp     bl, 3
        jae     .read_status
        mov     ecx, 10
        call    xhci_delay_ms
.read_status:
        mov     eax, [r12]
        test    eax,XHCI_PORT_ATTACH_CHANGES
        jnz     .skip
        bt      qword [xhci_root_rescan],r13
        jc      .skip
        mov     edx, eax
        and     eax, XHCI_PORT_POWER or XHCI_PORT_CONNECT or XHCI_PORT_ENABLED or XHCI_PORT_OVERCURRENT
        cmp     eax, XHCI_PORT_POWER or XHCI_PORT_CONNECT or XHCI_PORT_ENABLED
        jne     .reset_failed
        shr     edx, 10
        and     edx, 15
        jz      .reset_failed
        mov     r14d, edx                ; PSIV for the Slot Context

        mov     ebp, 8
        cmp     bl, 3
        jae     .superspeed
        cmp     edx, 3
        jb      .root_slot
        je      .high_speed
        test    bl, bl
        jnz     .skip                    ; unsupported USB2 speed ID
.superspeed:
        mov     ebp, 512
        jmp     .root_slot
.high_speed:
        mov     ebp, 64
.root_slot:
        xor     r12d,r12d                ; no route string on a root port
        xor     edi,edi                  ; no transaction translator
        call    xhci_enumerate_device
        test    eax,eax
        jnz     .out
        test    edx,edx
        jz      .out
        ; The failed slot has been fenced. Share one retry across reset,
        ; addressing, identification and HID control transfers.
        jmp     .retry
.reset_busy:
        test    eax,XHCI_PORT_OVERCURRENT or XHCI_PORT_OVERCURRENT_CHANGE
        jz      .defer
        xhci_note_overcurrent r13
        jmp     .skip
.defer:
        and     eax,XHCI_PORT_POWER or XHCI_PORT_CONNECT
        cmp     eax,XHCI_PORT_POWER or XHCI_PORT_CONNECT
        jne     .skip
        test    r15d,r15d
        jz      .queue
        bts     qword [xhci_root_retry_pending],r13
.queue:
        mov     rax,[irq_tick_count]
        add     rax,11
        lea     rcx,[xhci_root_due]
        mov     [rcx+r13*8],rax
        bts     qword [xhci_root_pending],r13
        jmp     .skip
.reset_failed:
        mov     edx,3
.retry:
        xor     eax,eax
        cmp     bl,3
        jae     .out
        mov     ecx,[rsi]
        and     ecx,XHCI_PORT_POWER or XHCI_PORT_CONNECT or XHCI_PORT_OVERCURRENT or XHCI_PORT_OVERCURRENT_CHANGE
        cmp     ecx,XHCI_PORT_POWER or XHCI_PORT_CONNECT
        jne     .out
        mov     dword [xhci_retry_route],0
        mov     [xhci_retry_port],r13b
        mov     [xhci_retry_stage],dl
        test    r15d,r15d
        jnz     .exhausted
        inc     r15d
        mov     ecx,100
        call    xhci_delay_ms
        test    dword [rsi],XHCI_PORT_OVERCURRENT_CHANGE
        jnz     .skip
        jmp     .attempt
.exhausted:
if defined K64_USB_DIAG
        bts     qword [xhci_failed_history],r13
        mov     byte [app_window_dirty],1
end if
        or      byte [xhci_retry_stage],8
        jmp     .out
.skip:
        xor     eax,eax
.out:
        input_leave
        ret

; EBX = root port protocol/slot type, EBP = initial EP0 packet size,
; R12D = route string, R13D = root port, R14D = speed, EDI = TT fields.
; On local failure EAX stays zero. EDX signals retryable address (1)
; identification (2) or HID setup (4) failure only after slot teardown.
xhci_enumerate_device:
        input_enter
        mov     dword [rsp+32],0
        mov     eax,[xhci_retained_slots]
        cmp     eax,[xhci_slots]
        jae     .skip
        cmp     dword [xhci_device_used],(1 shl XHCI_DEVICE_CONTEXTS)-1
        je      .skip
        mov     r8d, ebx
        shr     r8d, 8
        shl     r8d, 16
        or      r8d, XHCI_TRB_ENABLE shl 10
        xor     ecx, ecx
        xor     edx, edx
        call    xhci_command
        test    eax, eax
        jnz     .fatal
        test    edx, edx
        jz      .fatal
        cmp     edx, [xhci_slots]
        ja      .fatal
        mov     r15d, edx
        mov     ebx, 32
        mov     rax, XHCI_MMIO_VA
        test    dword [rax + XHCI_HCCPARAMS1], XHCI_CAP_CTX64
        jz      .context
        mov     ebx, 64
.context:
        mov     dword [rsp+32],1
        call    xhci_address_port
        test    eax, eax
        jnz     .release
        mov     eax,r13d
        shl     eax,24
        or      eax,r12d
        lea     rcx,[xhci_slot_paths]
        mov     [rcx+r15*4],eax
        ; Give the device time to switch to the newly assigned address.
        mov     ecx,10
        call    xhci_delay_ms
        mov     dword [rsp+32],2
        call    xhci_identify_device
        test    eax, eax
        jnz     .abort_control
        mov     dword [rsp+32],0
        test    edx,USB_HUB_DEVICE
        jz      .endpoint
        call    xhci_hub_attach
        test    eax,eax
        jz      .skip
        js      .fatal
        jmp     .release
.endpoint:
        call    usb_bot_attach
        test    eax, eax
        jz      .published
        js      .release
        call    usb_ftdi_attach
        test    eax,eax
        jz      .published
        js      .release
        call    usb_acm_attach
        test    eax,eax
        jz      .published
        js      .release
        call    usb_net_attach
        test    eax,eax
        jz      .published
        js      .release
        call    xhci_hid_attach
        cmp     eax,XHCI_HID_CONTROL_FAILED
        jne     .hid_result
        mov     dword [rsp+32],4
        jmp     .abort_control
.hid_result:
        test    eax, eax
        jnz     .release
.published:
        lea     rax,[xhci_slot_paths]
        bts     dword [rax+r15*4],XHCI_SLOT_PUBLISHED
        jmp     .skip
.abort_control:
        ; A timeout may leave EP0 active, so request Stop Endpoint before
        ; disabling the slot. Disable Slot is the final DMA lifetime fence.
        mov     r8d, r15d
        shl     r8d, 24
        or      r8d, (1 shl 16) or (XHCI_TRB_STOP_EP shl 10)
        xor     ecx, ecx
        xor     edx, edx
        call    xhci_command
.release:
        mov     r8d, r15d
        shl     r8d, 24
        or      r8d, XHCI_TRB_DISABLE shl 10
        xor     ecx, ecx
        xor     edx, edx
        call    xhci_command
        test    eax, eax
        jnz     .fatal
        mov     ecx,r15d
        call    xhci_free_device_context
.skip:
        mov     edx,[rsp+32]
        xor     eax, eax
        jmp     .out
.fatal:
        mov     eax, -1
.out:
        input_leave
        ret

; Shared register convention during enumeration: EBX = context size,
; EBP = EP0 MaxPacket, R12D = route, R13D = root port,
; R14D = speed, R15D = slot, EDI = TT slot/port plus XHCI_SLOT_MTT.
xhci_address_port:
        input_enter
        mov     esi,edi
        xor     eax, eax
        lea     rdi, [xhci_input_ctx]
        mov     ecx, 4096 / 8
        rep stosq
        mov     edx,[xhci_device_used]
        not     edx
        bsf     edx,edx
        bts     dword [xhci_device_used],edx
        lea     rax,[xhci_device_slots]
        mov     [rax+rdx*4],r15d
        lea     rcx,[xhci_slot_context]
        lea     eax,[rdx+1]
        mov     [rcx+r15],al
        shl     edx,13
        xor     eax,eax
        lea     rdi, [xhci_device_pages]
        add     rdi, rdx
        mov     [xhci_current_device], rdi
        mov     ecx, 8192 / 8
        rep stosq
        mov     dword [xhci_control_index], 0
        mov     dword [xhci_control_cycle], 1
        lea     r10, [xhci_input_ctx]
        mov     dword [r10 + 4], 3
        mov     eax, r14d
        shl     eax, 20
        or      eax, 1 shl 27
        or      eax,r12d
        mov     edx, esi
        and     edx, XHCI_SLOT_MTT
        or      eax, edx
        mov     [r10 + rbx], eax
        mov     eax, r13d
        shl     eax, 16
        mov     [r10 + rbx + 4], eax
        and     esi, 0xffff
        mov     [r10 + rbx + 8], esi
        lea     r9, [r10 + rbx*2]
        mov     eax, ebp
        shl     eax, 16
        or      eax, (4 shl 3) or (3 shl 1)
        mov     [r9 + 4], eax
        mov     rax, [xhci_current_device]
        add     rax, 4096
        add     rax, [xhci_dma_delta]
        or      eax, 1
        mov     [r9 + 8], rax
        mov     dword [r9 + 16], 8
        mov     rax, [xhci_current_device]
        add     rax, [xhci_dma_delta]
        lea     rdx, [xhci_dcbaa]
        mov     [rdx + r15*8], rax
        mov     r8d, r15d
        shl     r8d, 24
        or      r8d, XHCI_TRB_ADDRESS shl 10
        xor     edx, edx
        lea     rcx, [xhci_input_ctx]
        add     rcx, [xhci_dma_delta]
        call    xhci_command
        input_leave
        ret
