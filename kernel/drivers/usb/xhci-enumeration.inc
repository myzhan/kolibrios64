; Enumerate the root ports and hand USB 2.0 hubs to the downstream driver.
; Release unused device contexts only after Disable Slot.
XHCI_PORT_CONNECT  = 1
XHCI_PORT_ENABLED  = 2
XHCI_PORT_OVERCURRENT = 1 shl 3
XHCI_PORT_RESET    = 1 shl 4
XHCI_PORT_POWER    = 1 shl 9
XHCI_PORT_CHANGES  = 0x00fe0000
XHCI_PORT_CONNECT_CHANGE = 1 shl 17
XHCI_PORT_OVERCURRENT_CHANGE = 1 shl 20
XHCI_PORT_RESET_CHANGE = 1 shl 21
XHCI_PORT_WARM_RESET = 1 shl 31
XHCI_PORT_INDICATOR = 3 shl 14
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
XHCI_SLOT_PUBLISHED = 20
XHCI_DEVICE_CONTEXTS = 6 + USB_BOT_LIMIT + XHCI_HUB_LIMIT

xhci_enumerate:
        input_enter
        call    xhci_read_protocols
        mov     r12, [xhci_operational]
        add     r12, XHCI_PORTSC
        mov     r13d, [xhci_ports]
        test    r13d, r13d
        jz      .done
        mov     rax, XHCI_MMIO_VA
        test    dword [rax + XHCI_HCCPARAMS1], XHCI_CAP_PPC
        jz      .settle
        mov     byte [xhci_ports_ppc], 1
        xor     ecx, ecx
.power:
        mov     rdx, rcx
        shl     rdx, 4
        mov     eax, [r12 + rdx]
        test    eax, XHCI_PORT_POWER
        jnz     .next_power
        and     eax, XHCI_PORT_INDICATOR
        or      eax, XHCI_PORT_POWER
        mov     [r12 + rdx], eax
.next_power:
        inc     ecx
        cmp     ecx, r13d
        jb      .power
.settle:
        ; Allow newly powered ports to debounce before reset.
        mov     rax, IRQ_LAPIC_VA
        mov     ecx, [irq_calib_hz]
        imul    rcx, rcx, 110
        mov     edx, 1000
        mov     r8, rax
        mov     rax, rcx
        mov     ecx, edx
        xor     edx, edx
        div     rcx
if defined K64_RUNTIME
        lapic_write r8, IRQ_LAPIC_INIT_COUNT, eax
else
        mov     [r8 + IRQ_LAPIC_INIT_COUNT], eax
end if
        mov     ecx, 0x1000000
.debounce:
if defined K64_RUNTIME
        lapic_cmp r8, IRQ_LAPIC_CUR_COUNT, 0
else
        cmp     dword [r8 + IRQ_LAPIC_CUR_COUNT], 0
end if
        je      .start
        pause
        dec     ecx
        jnz     .debounce
.start:
if defined K64_RUNTIME
        lapic_write r8, IRQ_LAPIC_INIT_COUNT, 0
else
        mov     dword [r8 + IRQ_LAPIC_INIT_COUNT], 0
end if
        mov     r14d, 1
.port:
        mov     eax, [r12]
        test    eax, XHCI_PORT_CONNECT
        jz      .next
        mov     rcx, r12
        mov     edx, r14d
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
        mov     byte [xhci_ports_powered], 0
        mov     byte [xhci_ports_connected], 0
        mov     byte [xhci_ports_overcurrent], 0
        mov     ecx, [xhci_ports]
        test    ecx, ecx
        jz      .done
        mov     rdx, [xhci_operational]
        add     rdx, XHCI_PORTSC
.next:
        mov     eax, [rdx]
        cmp     eax, -1
        je      .advance
        test    eax, XHCI_PORT_POWER
        setnz   r8b
        add     [xhci_ports_powered], r8b
        test    eax, XHCI_PORT_CONNECT
        setnz   r8b
        add     [xhci_ports_connected], r8b
        test    eax, XHCI_PORT_OVERCURRENT
        setnz   r8b
        add     [xhci_ports_overcurrent], r8b
.advance:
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
        mov     r12, rcx
        mov     r13d, edx
        lea     rax, [xhci_port_protocol]
        movzx   ebx, word [rax + r13*2]

        mov     eax, [r12]
        and     eax, XHCI_PORT_POWER or XHCI_PORT_INDICATOR or XHCI_PORT_CHANGES
        mov     [r12], eax              ; clear stale W1C indications
        and     eax, XHCI_PORT_POWER or XHCI_PORT_INDICATOR
        or      eax, XHCI_PORT_RESET
        cmp     bl, 3
        jb      .reset
        test    dword [r12], XHCI_PORT_ENABLED
        jnz     .reset
        xor     eax, XHCI_PORT_RESET or XHCI_PORT_WARM_RESET
.reset:
        mov     [r12], eax
        mov     rcx, r12
        mov     edx, XHCI_PORT_RESET or XHCI_PORT_RESET_CHANGE
        mov     r8d, XHCI_PORT_RESET_CHANGE
        call    xhci_wait_tsc
        test    eax, eax
        jnz     .skip
        mov     eax, [r12]
        mov     edx, eax
        and     edx, XHCI_PORT_POWER or XHCI_PORT_INDICATOR or XHCI_PORT_CHANGES
        mov     [r12], edx
        ; USB 2.0 requires reset recovery before the host sends SET_ADDRESS.
        ; Re-read PORTSC afterwards: the device may drop off during recovery.
        cmp     bl, 3
        jae     .read_status
        mov     ecx, 10
        call    xhci_delay_ms
.read_status:
        mov     eax, [r12]
        mov     edx, eax
        and     eax, XHCI_PORT_CONNECT or XHCI_PORT_ENABLED
        cmp     eax, XHCI_PORT_CONNECT or XHCI_PORT_ENABLED
        jne     .skip
        shr     edx, 10
        and     edx, 15
        jz      .skip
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
        jmp     .out
.skip:
        xor     eax,eax
.out:
        input_leave
        ret

; EBX = root port protocol/slot type, EBP = initial EP0 packet size,
; R12D = route string, R13D = root port, R14D = speed, EDI = TT fields.
xhci_enumerate_device:
        input_enter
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
        call    xhci_address_port
        test    eax, eax
        jnz     .release
        mov     eax,r13d
        shl     eax,24
        or      eax,r12d
        lea     rcx,[xhci_slot_paths]
        mov     [rcx+r15*4],eax
        call    xhci_identify_device
        test    eax, eax
        jnz     .abort_control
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
        xor     eax, eax
        jmp     .out
.fatal:
        mov     eax, -1
.out:
        input_leave
        ret

; Shared register convention during enumeration: EBX = context size,
; EBP = EP0 MaxPacket, R12D = route, R13D = root port,
; R14D = speed, R15D = slot, EDI = transaction translator context.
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
        mov     [r10 + rbx], eax
        mov     eax, r13d
        shl     eax, 16
        mov     [r10 + rbx + 4], eax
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
